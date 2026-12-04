#!/usr/bin/env bash
# Optional alternative to the Gyan binary; does NOT overwrite V15 tools.
set -euo pipefail
if [[ $# != 2 ]]; then echo "Usage: $0 /path/to/clean/FFmpeg-git-checkout /path/to/new/output-directory" >&2; exit 2; fi
[[ "${MSYSTEM:-}" == MINGW64 ]] || { echo 'Run in MSYS2 MINGW64.' >&2; exit 2; }
root=$(cd "$(dirname "$0")/../.." && pwd)
src=$(cd "$1" && pwd)
[[ ! -e "$2" ]] || { echo 'Output directory must not exist.' >&2; exit 2; }
mkdir -p "$2"
out=$(cd "$2" && pwd)
rev=$(git -C "$src" rev-parse HEAD)
[[ "$rev" == 74e4393595* ]] || { echo "Expected FFmpeg revision 74e4393595, got $rev" >&2; exit 1; }
[[ -z "$(git -C "$src" status --porcelain --untracked-files=all)" ]] || { echo 'Use a clean FFmpeg checkout.' >&2; exit 1; }
for tool in gcc make git python objdump sha256sum; do command -v "$tool" >/dev/null; done
mkdir "$out/build" "$out/source"
git -C "$src" archive --format=tar.gz --prefix="ffmpeg-$rev/" -o "$out/source/ffmpeg-$rev.tar.gz" HEAD
cp "$root/ports/windows/build-ffmpeg-native-only.sh" "$root/ports/tools/check_audio_encoder.py" "$out/source/"
# Build GPLv3 deliberately, as for the existing executable, but without optional external libraries.
# Native codecs retained to avoid an unnecessarily fragile codec whitelist.
cd "$out/build"
"$src/configure" --enable-gpl --enable-version3 --disable-nonfree \
  --disable-autodetect --disable-network --disable-ffplay --disable-ffprobe \
  --disable-doc --disable-debug --disable-x86asm --enable-static --disable-shared \
  --extra-ldflags=-static-libgcc 2>&1 | tee "$out/configure.log"
make -j"${JOBS:-4}" ffmpeg.exe
cp ffmpeg.exe "$out/ffmpeg.exe"
cp config.h ffbuild/config.mak "$out/source/"
cp "$src/COPYING.GPLv3" "$out/source/"
"$out/ffmpeg.exe" -version > "$out/version.txt" 2>&1
"$out/ffmpeg.exe" -buildconf > "$out/buildconf.txt" 2>&1
"$out/ffmpeg.exe" -L > "$out/license-report.txt" 2>&1
objdump -p "$out/ffmpeg.exe" > "$out/pe-imports.txt"
gcc --version > "$out/compiler.txt"
pacman -Q > "$out/packages.txt"
python "$root/ports/tools/check_audio_encoder.py" "$out/ffmpeg.exe" | tee "$out/conversion-test.txt"
(cd "$out" && sha256sum ffmpeg.exe source/* > SHA256.txt)
echo "Candidate built at $out. Review actual configuration, imports and corresponding source; test on Windows with AWDS before replacing the V15 executable."
