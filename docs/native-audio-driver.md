# Native real-time SDAT audio

The KH Days-derived driver uses the original AWRE sequence/instrument data, adapted sequencer and 16-channel mixer. The ARM7 tables and 724-byte ARM9 `SND_CalcChannelVolume` table at `0x02151634` determine gain. The driver starts sequences directly rather than executing the full retail ARM7 command scheduler.

The runtime separates SDAT INFO volume and game-level fade from SSEQ master volume. The game-level amplitude conversion is `round(200 log10(v/127))` (zero maps to -723); `python ports/audio_driver/check_volume_table.py AWDS.nds` checks the separate 128-entry game-level player-volume table at `0x02151534`. Explicit effect handles use archive group capacities (1 BGM, 2 SE, 2 SE_HI); lower priorities may be refused and equal priorities evict the oldest. The full AWD4 pack is loaded into RAM. Missing or invalid data disables audio. The worker validates source ROM identity and the runtime validates a fixed FNV-1a payload checksum; this protects against accidental corruption, not hostile mod inputs. Runtime data is generated into `awds-data-v15` by launcher setup. `--check-data` validates the installed data.

## Developer setup

```
python ports/tools/setup_native_assets.py AWDS.nds --runtime-only
```

Omit `--runtime-only` for the full developer source data preparation. `--driver-audio` remains accepted. Alternatively, with original ARM7/ARM9 and SDAT already extracted, `python ports/audio_driver/prepare_driver_data.py` regenerates the pack. The default development path is `build/native-audio-driver/awds.bin`; `AWDS_AUDIO_DRIVER_PACK` can override it. This contains local game data; never redistribute it. Installed Windows games use the local v15 cache.

## Verification

With a Linux build (or corresponding Windows EXEs):

```
python ports/audio_driver/check_driver.py <path-to-awds_audio_probe> build/native-audio-driver/awds.bin
<path-to-awds_audio_runtime_checks> build/native-audio-driver/awds.bin
python ports/audio_driver/check_release_worker.py AWDS.nds <path-to-awds_audio_probe>
<path-to-awds_battle_live> --audio-smoke
```

The catalogue has 363 entries including silent variable initialiser 235. Test deterministic playback, overlapping effects, looping, tempo changes, fades, handles, glyph bursts and pack memory. WAV output from the probe is diagnostic only; it is not a game backend. Use actual melonDS recordings for timing/waveform comparisons, and do not equate resolved requests with audible parity. Audio is accepted for the present development scope; selective sample loading, custom music and exact ARM7 scheduler fidelity are possible future work. The final Windows package still needs device/worker verification as part of release testing.

See [assets and audio](contributors/assets-audio.md), [setup](setup.md) and [sound core provenance](../third_party/khdays-sound/README.md).
