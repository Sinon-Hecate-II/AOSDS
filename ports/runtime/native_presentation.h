#ifndef AWDS_NATIVE_PRESENTATION_H
#define AWDS_NATIVE_PRESENTATION_H

#include "types.h"

typedef struct PortTitleGlyph {
    u32 ch, width;
    u8 tiles[512];
} PortTitleGlyph;

typedef struct PortCampaignMission {
    u32 id, x, y;
} PortCampaignMission;

typedef struct PortCampaignFrontMission {
    u32 name, enemy, first, count, song;
} PortCampaignFrontMission;

typedef struct CampaignDialogue {
    u32 picture, text, song, screen, army;
} CampaignDialogue;

#define CAMPAIGN_FRONT_SLOT_COUNT 28

#define PRESENTATION(type, name, dimensions) extern type name dimensions;
#include "presentation_layout.inc"
#undef PRESENTATION

int port_native_presentation_load(void);
int port_native_bind_unit_terrain(void);

#endif
