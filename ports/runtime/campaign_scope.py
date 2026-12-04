"""Normal story missions and their optional lab maps."""
FIRST_MAP=224
MISSION_COUNT=25
LAST_MAP=FIRST_MAP+MISSION_COUNT-1
LAB_MAP_IDS = (0x0f9, 0x0fa, 0x0fb)
MAP_IDS = (*range(FIRST_MAP, LAST_MAP + 1), *LAB_MAP_IDS)

# Linked missions require both battlefield contexts.
LINKED_MAPS = {232: 252, 234: 253, 238: 254, 245: 255, 248: 256}
BLOCKED_MAPS = set(LINKED_MAPS)
PLAYABLE_MAP_IDS=tuple(mid for mid in MAP_IDS if mid not in BLOCKED_MAPS)
