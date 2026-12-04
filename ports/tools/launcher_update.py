"""CC0 launcher update worker. No ROM data is read, uploaded or modified."""
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import re
import shutil
import stat
import subprocess
import sys
import tempfile
import time
import urllib.request
import urllib.error
from urllib.parse import urlsplit
import zipfile

ASSET = 'AOSDS-Windows-x64.zip'
LIMIT = 512 * 1024 * 1024
REPO = re.compile(r'[A-Za-z0-9_-]+/[A-Za-z0-9_.-]+\Z')
TAG = re.compile(r'v(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)(?:-rc([1-9][0-9]*))?\Z')
REQUIRED = {'awds_launcher.exe', 'awds_battle_live.exe', 'SDL2.dll'}
ROOT_TEXT = {'LICENSE', 'NOTICE.md', 'README.txt'}
HOSTS = {'api.github.com', 'github.com', 'release-assets.githubusercontent.com', 'objects.githubusercontent.com'}


def version(tag):
    m = TAG.fullmatch(tag)
    if not m:
        raise ValueError('Unsupported version tag: ' + str(tag))
    a, b, c, rc = m.groups()
    return (int(a), int(b), int(c), rc is None, int(rc or 0))


def select_release(release, repo, current):
    if not REPO.fullmatch(repo) or repo.split('/')[1] in ('.', '..'):
        raise ValueError('Invalid update repository')
    tag = release['tag_name']
    if release.get('draft') is not False or release.get('prerelease') is not False:
        raise ValueError('Not a published stable release')
    if '-rc' in tag:
        raise ValueError('Release candidate is not a stable release')
    if version(tag) <= version(current):
        return None
    assets = [a for a in release['assets'] if a.get('name') == ASSET]
    if len(assets) != 1:
        raise ValueError('Release must contain exactly one Windows x64 ZIP')
    asset = assets[0]
    digest = asset.get('digest') or ''
    url = f'https://github.com/{repo}/releases/download/{tag}/{ASSET}'
    if (asset.get('state') != 'uploaded' or asset.get('browser_download_url') != url
            or not re.fullmatch(r'sha256:[a-f0-9]{64}', digest)
            or type(asset.get('size')) is not int or not 0 < asset['size'] <= LIMIT):
        raise ValueError('Release asset URL, size or SHA-256 is invalid')
    return tag, url, asset['size'], digest[7:]


def trusted_url(url):
    p = urlsplit(url)
    return p.scheme == 'https' and p.hostname in HOSTS and p.netloc == p.hostname


class GitHubRedirect(urllib.request.HTTPRedirectHandler):
    def redirect_request(self, req, fp, code, msg, headers, newurl):
        if not trusted_url(newurl):
            raise ValueError('Unexpected update redirect')
        return super().redirect_request(req, fp, code, msg, headers, newurl)


def fetch(url):
    if not trusted_url(url):
        raise ValueError('Unexpected update URL')
    opener = urllib.request.build_opener(GitHubRedirect())
    return opener.open(urllib.request.Request(url, headers={
        'User-Agent': 'AOSDS-Updater',
        'Accept': 'application/vnd.github+json' if url.startswith('https://api.github.com/') else 'application/octet-stream',
    }), timeout=20)


def sha(path):
    h = hashlib.sha256()
    with path.open('rb') as f:
        for block in iter(lambda: f.read(1024 * 1024), b''):
            h.update(block)
    return h.hexdigest()


def safe_part(part):
    return (bool(re.fullmatch(r'[A-Za-z0-9_. ()+-]+', part))
            and part not in ('.', '..') and not part.endswith(('.', ' '))
            and part.split('.')[0].upper() not in
            {'CON', 'PRN', 'AUX', 'NUL', *(f'COM{i}' for i in range(1, 10)), *(f'LPT{i}' for i in range(1, 10))})


def allowed(name):
    parts = name.split('/')
    if not all(safe_part(p) for p in parts):
        return False
    if len(parts) == 1:
        return name in REQUIRED | ROOT_TEXT or bool(re.fullmatch(r'[A-Za-z0-9_.+-]+\.dll', name, re.I))
    return (parts[0] == 'third-party-notices' and len(parts) <= 12
            and PurePosixPath(name).suffix.lower() in ('', '.txt', '.md', '.html', '.htm',
                '.json', '.gplv3', '.gplv2', '.lgplv3', '.1', '.xiph', '.0bsd', '.runtime', '.mit', '.bzip2', '.rtf', '.rst'))


def exists(path):
    return os.path.lexists(path)


def no_link(path):
    if exists(path):
        s = path.lstat()
        if stat.S_ISLNK(s.st_mode) or getattr(s, 'st_file_attributes', 0) & 0x400:
            raise ValueError('Refusing symbolic link or reparse point: ' + str(path))


def target(root, name):
    if not allowed(name):
        raise ValueError('Unexpected update file: ' + name)
    p = root
    for part in name.split('/'):
        p = p / part
        no_link(p)
    return p


def workspace(root):
    p = root / '.awds-update'
    no_link(p)
    p.mkdir(exist_ok=True)
    return p


def write_json(path, value):
    tmp = path.with_suffix('.tmp')
    no_link(tmp)
    with tmp.open('w', encoding='utf-8') as f:
        json.dump(value, f, sort_keys=True)
        f.flush()
        os.fsync(f.fileno())
    os.replace(tmp, path)


def read_json(path):
    no_link(path)
    return json.loads(path.read_text(encoding='utf-8'))


def clear_path(path):
    no_link(path)
    if path.is_dir():
        shutil.rmtree(path)
    elif exists(path):
        path.unlink()


def unpack(archive, payload):
    files = {}
    seen = set()
    with zipfile.ZipFile(archive) as z:
        total = 0
        for info in z.infolist():
            name = info.filename
            if info.is_dir():
                if not name.startswith('third-party-notices/') or not all(safe_part(p) for p in name.rstrip('/').split('/')):
                    raise ValueError('Unexpected ZIP directory: ' + name)
                continue
            if (not allowed(name) or name.casefold() in seen or info.flag_bits & 1
                    or stat.S_IFMT(info.external_attr >> 16) not in (0, stat.S_IFREG)):
                raise ValueError('Unsafe or unexpected ZIP member: ' + name)
            seen.add(name.casefold())
            total += info.file_size
            if len(seen) > 4000 or total > LIMIT:
                raise ValueError('Update archive exceeds size limit')
            p = target(payload, name)
            p.parent.mkdir(parents=True, exist_ok=True)
            with z.open(info) as source, p.open('xb') as out:
                shutil.copyfileobj(source, out, 1024 * 1024)
            files[name] = sha(p)
    if not (REQUIRED | ROOT_TEXT) <= files.keys() or not any(n.startswith('third-party-notices/') for n in files):
        raise ValueError('Update is missing required binaries or licence notices')
    for name in REQUIRED:
        with (payload / name).open('rb') as f:
            if f.read(2) != b'MZ':
                raise ValueError('Not a Windows executable: ' + name)
    return files


def check(root, repo, current):
    if not REPO.fullmatch(repo) or repo.split('/')[1] in ('.', '..'):
        raise ValueError('Invalid update repository')
    version(current)
    work = workspace(root)
    no_link(work / 'pending.json')
    if (work / 'pending.json').exists():
        return 10
    # Clear only private staging paths; never touch generated data or saves.
    for name in ('payload', 'backup', 'release.zip', 'journal.json', 'replacement.tmp'):
        clear_path(work / name)
    try:
        with fetch(f'https://api.github.com/repos/{repo}/releases/latest') as response:
            data = response.read(2 * 1024 * 1024 + 1)
    except urllib.error.HTTPError as e:
        if e.code == 404:  # No accessible public stable release.
            return 2
        raise
    if len(data) > 2 * 1024 * 1024:
        raise ValueError('Release metadata too large')
    selected = select_release(json.loads(data), repo, current)
    if selected is None:
        return 0
    tag, url, size, digest = selected
    archive = work / 'release.zip'
    h = hashlib.sha256()
    total = 0
    deadline = time.monotonic() + 900
    with fetch(url) as response, archive.open('xb') as out:
        while True:
            block = response.read(1024 * 1024)
            if not block:
                break
            total += len(block)
            if total > size or time.monotonic() > deadline:
                raise ValueError('Download exceeded size or time limit')
            h.update(block)
            out.write(block)
    if total != size or h.hexdigest() != digest:
        raise ValueError('Update SHA-256 or size mismatch')
    payload = work / 'payload'
    payload.mkdir()
    files = unpack(archive, payload)
    write_json(work / 'pending.json', {'tag': tag, 'files': files})
    archive.unlink()
    return 10


def replace_from(source, dest, scratch):
    no_link(dest)
    no_link(scratch)
    dest.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source, scratch)
    with scratch.open('rb+') as f:
        os.fsync(f.fileno())
    os.replace(scratch, dest)


def install(root):
    """Resume interrupted transactions; on failure restore original files."""
    work = workspace(root)
    pending = work / 'pending.json'
    journal = work / 'journal.json'
    if not pending.exists():
        return False
    files = read_json(pending)['files']
    if not (REQUIRED | ROOT_TEXT) <= files.keys() or any(not allowed(n) for n in files):
        raise ValueError('Invalid staged update')
    backup = work / 'backup'
    payload = work / 'payload'
    no_link(backup)
    no_link(payload)
    if journal.exists():
        originals = read_json(journal)
        if originals.keys() != files.keys():
            raise ValueError('Invalid recovery journal')
    else:
        clear_path(backup)
        backup.mkdir()
        originals = {}
        for name in files:
            dest = target(root, name)
            if exists(dest):
                original = target(backup, name)
                original.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(dest, original)
                originals[name] = sha(original)
            else:
                originals[name] = None
        write_json(journal, originals)
    scratch = work / 'replacement.tmp'
    try:
        for name, digest in files.items():
            if sha(target(payload, name)) != digest:
                raise ValueError('Staged file checksum mismatch: ' + name)
        # Launcher last: recovery is available from either old or new launcher.
        for name in sorted(files, key=lambda n: n == 'awds_launcher.exe'):
            dest = target(root, name)
            if dest.is_file() and sha(dest) == files[name]:
                continue
            replace_from(target(payload, name), dest, scratch)
    except Exception:
        # Do not touch unchanged locked files. Leave journal on rollback failure.
        for name, digest in originals.items():
            dest = target(root, name)
            if digest is None:
                if exists(dest):
                    dest.unlink()
            elif not dest.is_file() or sha(dest) != digest:
                original = target(backup, name)
                if sha(original) != digest:
                    raise ValueError('Recovery backup checksum mismatch: ' + name)
                replace_from(original, dest, scratch)
        pending.unlink()
        for name in ('payload', 'backup', 'journal.json', 'release.zip', 'replacement.tmp'):
            try:
                clear_path(work / name)
            except (OSError, ValueError):
                pass
        raise
    pending.unlink()
    # Successful commit; cleanup is best effort and never affects commit status.
    for name in ('payload', 'backup', 'journal.json', 'release.zip', 'replacement.tmp'):
        try:
            clear_path(work / name)
        except (OSError, ValueError):
            pass
    return True


def wait_for_launcher(pid):
    # The installation lock is released just before WinMain returns; waiting
    # on the process also guarantees Windows has unmapped the old EXE.
    from ctypes import WinDLL, wintypes, get_last_error
    k = WinDLL('kernel32', use_last_error=True)
    k.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
    k.OpenProcess.restype = wintypes.HANDLE
    k.WaitForSingleObject.argtypes = [wintypes.HANDLE, wintypes.DWORD]
    k.WaitForSingleObject.restype = wintypes.DWORD
    k.CloseHandle.argtypes = [wintypes.HANDLE]
    k.CloseHandle.restype = wintypes.BOOL
    h = k.OpenProcess(0x00100000, False, int(pid))  # SYNCHRONIZE
    if not h:
        if get_last_error() == 87:  # Already exited
            return
        raise OSError('Cannot wait for launcher process')
    try:
        if k.WaitForSingleObject(h, 30000) != 0:
            raise OSError('Launcher did not exit in time')
    finally:
        k.CloseHandle(h)


def lock_install(root):
    from ctypes import WinDLL, wintypes
    k = WinDLL('kernel32', use_last_error=True)
    k.CreateFileW.argtypes = [wintypes.LPCWSTR, wintypes.DWORD, wintypes.DWORD, wintypes.LPVOID,
                              wintypes.DWORD, wintypes.DWORD, wintypes.HANDLE]
    k.CreateFileW.restype = wintypes.HANDLE
    k.CloseHandle.argtypes = [wintypes.HANDLE]
    k.CloseHandle.restype = wintypes.BOOL
    import ctypes
    invalid = ctypes.c_void_p(-1).value
    path = root / '.awds-launcher.lock'
    no_link(path)
    for _ in range(300):
        h = k.CreateFileW(str(path), 0xC0000000, 0, None, 4, 0x80, None)
        if h not in (None, invalid):
            return k, h
        time.sleep(0.1)
    raise OSError('Close the launcher and retry the update')


def main(args):
    mode, root, *rest = args
    root = Path(root).resolve(strict=True)
    log = root / 'awds-update.log'
    try:
        no_link(log)
        with log.open('a', encoding='utf-8') as out:
            if mode == '--update-check':
                out.write(f'Checking {rest[0]} from {rest[1]}.\n')
                out.flush()
                status = check(root, *rest)
                out.write({0: 'Already up to date.\n', 2: 'No accessible stable GitHub release.\n', 10: 'Verified update staged.\n'}[status])
                return status
            if mode != '--update-apply' or len(rest) != 1:
                raise ValueError('Invalid updater mode')
            wait_for_launcher(rest[0])
            k, handle = lock_install(root)
            try:
                try:
                    changed = install(root)
                    out.write('Update installed.\n' if changed else 'No pending update.\n')
                except Exception as e:
                    out.write(f'Update install failed: {e}\n')
                    if (workspace(root) / 'pending.json').exists():
                        raise
                    changed = True  # Rollback succeeded; reopen original launcher.
                    from ctypes import windll
                    windll.user32.MessageBoxW(None, 'Update failed; previous files restored. See awds-update.log.', 'AWDS update', 0x10)
            finally:
                k.CloseHandle(handle)
        if changed:
            from ctypes import windll
            windll.kernel32.SetDllDirectoryW(None)
            env = {k: v for k, v in os.environ.items() if not k.startswith('_PYI_') and k != '_MEIPASS2'}
            env['PYINSTALLER_RESET_ENVIRONMENT'] = '1'
            subprocess.Popen([str(root / 'awds_launcher.exe')], cwd=root, close_fds=True, env=env)
        return 0
    except Exception as e:
        try:
            no_link(log)
            with log.open('a', encoding='utf-8') as out:
                out.write(f'Update failed: {e}\n')
        except (OSError, ValueError):
            pass
        if mode == '--update-check':
            try:
                work = workspace(root)
                if not exists(work / 'pending.json'):
                    for name in ('payload', 'backup', 'release.zip', 'journal.json', 'replacement.tmp'):
                        clear_path(work / name)
            except (OSError, ValueError):
                pass
        if mode == '--update-apply' and os.name == 'nt':
            from ctypes import windll
            windll.user32.MessageBoxW(None, 'Update could not finish. Reopen the launcher to retry; see awds-update.log.', 'AWDS update', 0x10)
        return 1


if __name__ == '__main__':
    if len(sys.argv) == 3 and sys.argv[1] == '--validate-archive':
        with tempfile.TemporaryDirectory() as directory:
            files = unpack(Path(sys.argv[2]), Path(directory))
        print(f'Validated update archive: {len(files)} allowed files')
    else:
        sys.exit(main(sys.argv[1:]))
