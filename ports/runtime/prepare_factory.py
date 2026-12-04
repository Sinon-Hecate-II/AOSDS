"""Resolve original INTEL picture filenames and OAM lists to native data."""
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[2]
def scalar(symbol,section="ov000"):
    text=(ROOT/f'extracted/AWRE/data/{section}/{symbol}.inc.c').read_text()
    kind=re.search(r'bytes of (u32|u16|u8)',text)
    if not kind: raise ValueError('Unknown picture scalar '+symbol)
    width=int(kind[1][1:])//8
    values=re.sub(r'/\*.*?\*/','',text,flags=re.S).replace('{','').replace('}','')
    return b''.join(int(value.strip(),0).to_bytes(width,'little') for value in values.split(',') if value.strip())
def main():
    """Factory tables are loaded from factory.bin; scalar remains for legacy generators."""
    pass
if __name__=='__main__':main()
