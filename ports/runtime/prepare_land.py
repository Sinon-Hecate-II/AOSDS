"""Land data is extracted by prepare_native_battle_art; stage only declarations."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
def main():
 out=ROOT/'build/gen/native-battle';out.mkdir(parents=True,exist_ok=True)
 (out/'land_assets.inc').write_text('#include "native_battle_art.h"\n')
if __name__=='__main__':main()
