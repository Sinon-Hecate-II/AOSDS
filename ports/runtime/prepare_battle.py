#!/usr/bin/env python3
"""Prepare native battle and presentation tables still built from local inputs."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]

def main():
    from prepare_campaign_front import main as prepare_campaign
    prepare_campaign()
    out=ROOT/'build/gen/native-battle'
    out.mkdir(parents=True, exist_ok=True)
    import prepare_land
    prepare_land.main()
    import prepare_factory
    prepare_factory.main()
    import prepare_corner_panel
    prepare_corner_panel.main()
    import prepare_cutscene
    prepare_cutscene.main()
    import prepare_cpu
    prepare_cpu.main()
    import prepare_tile_effects
    prepare_tile_effects.main()
    import prepare_retail_capture
    prepare_retail_capture.main()
    import prepare_intro_original
    prepare_intro_original.main()
    print('Prepared remaining build-time native battle tables')
if __name__=='__main__': main()
