# KH Days sound core (AWDS adapter)

Source: https://github.com/Yokimitsuro/khdays-port, version 0.1.5, archive commit `2037f79a171524eafcf40a1d641b16da14667a64`, supplied in the user's audio source extraction. The files here were taken from upstream `port/sound/`. See the retained MIT LICENSE (Copyright 2026 Yokimitsuro and contributors).

The hardware channels, DS/PC mixers and ARM7 sequence-driver modules are reused. AWDS-specific adaptations include the mapped ARM7 table addresses, memory-access helpers, driver initialisation, portable noreturn and table lookup. The KH command protocol is not invoked by the AWDS runtime; the new adapter starts sequences directly. Original KH addresses in comments and unused interface constants are provenance, not AWDS addresses. The adapter loads AWDS’s original 724-byte ARM9 volume lookup table, used by its original channel volume calculation. ROM-derived tables and audio data are prepared locally and are not included.

No KH runtime, SDL3, optional external replacement decoders or original game assets are bundled here. See [native audio driver](../../docs/native-audio-driver.md) for the integration and limitations.
