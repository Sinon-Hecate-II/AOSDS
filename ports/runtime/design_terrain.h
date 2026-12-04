#ifndef PORT_DESIGN_TERRAIN_H
#define PORT_DESIGN_TERRAIN_H

#include <stdint.h>

enum { PORT_DESIGN_SEA_CELL = 42 };

/* Resolve map cell graphics from the terrain grid of the bound map. */
void port_design_refit_map(void);

/* Run the same pass on a detached draft with valid dimensions and cells. */
void port_design_refit_draft(uint16_t *cells, const uint8_t *terrain,
                             unsigned width, unsigned height);

/* Original pipe priority fitter and river/bridge adapter. Invalid/ambiguous
 * placements return -1. Original table lookups remain runtime ROM data. */
int port_design_is_river_mouth(unsigned cell);
int port_design_connected_cell(const uint16_t *cells,const uint8_t *types,
 unsigned width,unsigned height,unsigned x,unsigned y,unsigned terrain);
void port_design_refit_connections(uint16_t *cells,const uint8_t *types,
 unsigned width,unsigned height,unsigned x,unsigned y);
#endif
