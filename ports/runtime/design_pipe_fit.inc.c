/* Host adaptation of src/game/ov006/ov006_fit_pipe_cell.c.
 * Original decision tree retained; only draft access and local names changed. */
/* Map cell codes. The cell set is 32 cells wide: the four corners form a 2x2
 * block at rows 10-11, with the straight pieces and the seams beside them.
 * Taken as pipes because Ov006_GetPipeSeamCell turns 0x142 into the seam
 * 0x162 and 0x143 into 0x163. */
#define PIPE_CORNER_RD 0x140
#define PIPE_CORNER_LD 0x141
#define PIPE_H 0x142
#define PIPE_V 0x143
#define PIPE_CORNER_RU 0x160
#define PIPE_CORNER_LU 0x161
#define PIPE_SEAM_H 0x162 /* PIPE_SEAM_VERTICAL is 0x163 */
#define PIPE_CELL_122 0x122      /* fallbacks no neighbour count can reach */
#define PIPE_CELL_123 0x123

/* Preserve the retail numeric indexes: these legacy labels are not compass directions.
 * Actual index order is left, right, up, down. */
#define DIR_LEFT 0
#define DIR_RIGHT 1
#define DIR_UP 2
#define DIR_DOWN 3

#define LINKS(dir) pipe_hold(d,x,y,dir)

/* Picks the pipe cell for tile x, y from its four neighbours. A seam is
 * kept unless replaceSeam is set. With one neighbour the pipe runs toward
 * it. With more, neighbours of kind 2 win, then the pair with the weakest
 * links (Ov006_GetPipeNeighborHold below 2), giving a straight piece or a corner. */
static int pipe_fit(const PipeDraft *d,int x, int y, int replaceSeam) {
  u8 n[4];
  int count = 0;
  int i;

  /* needed to match: the seam test adds a u16 constant */
  if (replaceSeam == 0 &&
      (u16)(pipe_cell(d,x,y) + (u16)-PIPE_SEAM_H) <= 1) {
    return pipe_seam(d,x,y);
  }
  if (pipe_connected(d,x,y)) {
    return pipe_cell(d,x,y);
  }
  for (i = 0; i <= DESIGN_DIR_COUNT - 1; i++) {
    n[i] = pipe_link(d,x,y,i);
    if (n[i] != 0) {
      count++;
    }
  }
  if (count == 0) {
    return PIPE_H;
  }
  if (count == 1) {
    if (n[DIR_LEFT] != 0 || n[DIR_RIGHT] != 0) {
      return PIPE_H;
    }
    return PIPE_V;
  }
  if (count == 2) {
    if (n[DIR_LEFT] != 0 && n[DIR_RIGHT] != 0) {
      return PIPE_H;
    }
    if (n[DIR_UP] != 0 && n[DIR_DOWN] != 0) {
      return PIPE_V;
    }
    if (n[DIR_LEFT] != 0 && n[DIR_UP] != 0) {
      if (LINKS(DIR_LEFT) < 2 && LINKS(DIR_UP) < 2) {
        return PIPE_CORNER_LU;
      }
      if (LINKS(DIR_LEFT) < 2) {
        return PIPE_H;
      }
      return LINKS(DIR_UP) < 2 ? PIPE_V : PIPE_H;
    }
    if (n[DIR_LEFT] != 0 && n[DIR_DOWN] != 0) {
      if (LINKS(DIR_LEFT) < 2 && LINKS(DIR_DOWN) < 2) {
        return PIPE_CORNER_LD;
      }
      if (LINKS(DIR_LEFT) < 2) {
        return PIPE_H;
      }
      return LINKS(DIR_DOWN) < 2 ? PIPE_V : PIPE_H;
    }
    if (n[DIR_RIGHT] != 0 && n[DIR_UP] != 0) {
      if (LINKS(DIR_RIGHT) < 2 && LINKS(DIR_UP) < 2) {
        return PIPE_CORNER_RU;
      }
      if (LINKS(DIR_RIGHT) < 2) {
        return PIPE_H;
      }
      return LINKS(DIR_UP) < 2 ? PIPE_V : PIPE_H;
    }
    if (n[DIR_RIGHT] != 0 && n[DIR_DOWN] != 0) {
      if (LINKS(DIR_RIGHT) < 2 && LINKS(DIR_DOWN) < 2) {
        return PIPE_CORNER_RD;
      }
      if (LINKS(DIR_RIGHT) < 2) {
        return PIPE_H;
      }
      return LINKS(DIR_DOWN) < 2 ? PIPE_V : PIPE_H;
    }
    return PIPE_CELL_122;
  }
  if (count == 3) {
    if (n[DIR_LEFT] == 2 && n[DIR_RIGHT] == 2) {
      return PIPE_H;
    }
    if (n[DIR_UP] == 2 && n[DIR_DOWN] == 2) {
      return PIPE_V;
    }
    if (n[DIR_LEFT] == 2 && n[DIR_UP] == 2) {
      return PIPE_CORNER_LU;
    }
    if (n[DIR_LEFT] == 2 && n[DIR_DOWN] == 2) {
      return PIPE_CORNER_LD;
    }
    if (n[DIR_RIGHT] == 2 && n[DIR_UP] == 2) {
      return PIPE_CORNER_RU;
    }
    if (n[DIR_RIGHT] == 2 && n[DIR_DOWN] == 2) {
      return PIPE_CORNER_RD;
    }
    if (n[DIR_LEFT] == 2) {
      if (n[DIR_RIGHT] != 0) {
        if (LINKS(DIR_RIGHT) < 2) {
          return PIPE_H;
        }
        if (n[DIR_UP] != 0) {
          return LINKS(DIR_UP) < 2 ? PIPE_CORNER_LU : PIPE_H;
        }
        if (n[DIR_DOWN] != 0) {
          return LINKS(DIR_DOWN) < 2 ? PIPE_CORNER_LD : PIPE_H;
        }
        return PIPE_CELL_122;
      }
      if (LINKS(DIR_UP) < 2 && LINKS(DIR_DOWN) < 2) {
        return LINKS(DIR_UP) < LINKS(DIR_DOWN) ? PIPE_CORNER_LU
                                                  : PIPE_CORNER_LD;
      }
      if (LINKS(DIR_UP) < 2) {
        return PIPE_CORNER_LU;
      }
      return LINKS(DIR_DOWN) < 2 ? PIPE_CORNER_LD : PIPE_H;
    }
    if (n[DIR_RIGHT] == 2) {
      if (n[DIR_LEFT] != 0) {
        if (LINKS(DIR_LEFT) < 2) {
          return PIPE_H;
        }
        if (n[DIR_UP] != 0) {
          return LINKS(DIR_UP) < 2 ? PIPE_CORNER_RU : PIPE_H;
        }
        if (n[DIR_DOWN] != 0) {
          return LINKS(DIR_DOWN) < 2 ? PIPE_CORNER_RD : PIPE_H;
        }
        return PIPE_CELL_122;
      }
      if (LINKS(DIR_UP) < 2 && LINKS(DIR_DOWN) < 2) {
        return LINKS(DIR_UP) < LINKS(DIR_DOWN) ? PIPE_CORNER_RU
                                                  : PIPE_CORNER_RD;
      }
      if (LINKS(DIR_UP) < 2) {
        return PIPE_CORNER_RU;
      }
      return LINKS(DIR_DOWN) < 2 ? PIPE_CORNER_RD : PIPE_H;
    }
    if (n[DIR_UP] == 2) {
      if (n[DIR_DOWN] != 0) {
        if (LINKS(DIR_DOWN) < 2) {
          return PIPE_V;
        }
        if (n[DIR_LEFT] != 0) {
          return LINKS(DIR_LEFT) < 2 ? PIPE_CORNER_LU : PIPE_V;
        }
        if (n[DIR_RIGHT] != 0) {
          return LINKS(DIR_RIGHT) < 2 ? PIPE_CORNER_RU : PIPE_V;
        }
        return PIPE_CELL_123;
      }
      if (LINKS(DIR_LEFT) < 2 && LINKS(DIR_RIGHT) < 2) {
        return LINKS(DIR_LEFT) < LINKS(DIR_RIGHT) ? PIPE_CORNER_LU : PIPE_CORNER_RU;
      }
      if (LINKS(DIR_LEFT) < 2) {
        return PIPE_CORNER_LU;
      }
      return LINKS(DIR_RIGHT) < 2 ? PIPE_CORNER_RU : PIPE_V;
    }
    if (n[DIR_DOWN] == 2) {
      if (n[DIR_UP] != 0) {
        if (LINKS(DIR_UP) < 2) {
          return PIPE_V;
        }
        if (n[DIR_LEFT] != 0) {
          return LINKS(DIR_LEFT) < 2 ? PIPE_CORNER_LD : PIPE_V;
        }
        if (n[DIR_RIGHT] != 0) {
          return LINKS(DIR_RIGHT) < 2 ? PIPE_CORNER_RD : PIPE_V;
        }
        return PIPE_CELL_123;
      }
      if (LINKS(DIR_LEFT) < 2 && LINKS(DIR_RIGHT) < 2) {
        return LINKS(DIR_LEFT) < LINKS(DIR_RIGHT) ? PIPE_CORNER_LD
                                               : PIPE_CORNER_RD;
      }
      if (LINKS(DIR_LEFT) < 2) {
        return PIPE_CORNER_LD;
      }
      return LINKS(DIR_RIGHT) < 2 ? PIPE_CORNER_RD : PIPE_V;
    }
    if (LINKS(DIR_LEFT) < 2 && LINKS(DIR_RIGHT) < 2) {
      return PIPE_H;
    }
    if (LINKS(DIR_UP) < 2 && LINKS(DIR_DOWN) < 2) {
      return PIPE_V;
    }
    if (LINKS(DIR_LEFT) < 2 && LINKS(DIR_UP) < 2) {
      return PIPE_CORNER_LU;
    }
    if (LINKS(DIR_LEFT) < 2 && LINKS(DIR_DOWN) < 2) {
      return PIPE_CORNER_LD;
    }
    if (LINKS(DIR_RIGHT) < 2 && LINKS(DIR_UP) < 2) {
      return PIPE_CORNER_RU;
    }
    if (LINKS(DIR_RIGHT) < 2 && LINKS(DIR_DOWN) < 2) {
      return PIPE_CORNER_RD;
    }
    if (LINKS(DIR_LEFT) < 2 || LINKS(DIR_RIGHT) < 2) {
      return PIPE_H;
    }
    if (LINKS(DIR_UP) < 2 || LINKS(DIR_DOWN) < 2) {
      return PIPE_V;
    }
    return PIPE_H;
  }
  if (count == 4) {
    if (n[DIR_LEFT] == 2 && n[DIR_RIGHT] == 2) {
      return PIPE_H;
    }
    if (n[DIR_UP] == 2 && n[DIR_DOWN] == 2) {
      return PIPE_V;
    }
    if (n[DIR_LEFT] == 2 && n[DIR_UP] == 2) {
      return PIPE_CORNER_LU;
    }
    if (n[DIR_LEFT] == 2 && n[DIR_DOWN] == 2) {
      return PIPE_CORNER_LD;
    }
    if (n[DIR_RIGHT] == 2 && n[DIR_UP] == 2) {
      return PIPE_CORNER_RU;
    }
    if (n[DIR_RIGHT] == 2 && n[DIR_DOWN] == 2) {
      return PIPE_CORNER_RD;
    }
    if (n[DIR_LEFT] == 2) {
      if (LINKS(DIR_RIGHT) < 1) {
        return PIPE_H;
      }
      if (LINKS(DIR_UP) < 1) {
        return PIPE_CORNER_LU;
      }
      if (LINKS(DIR_DOWN) < 1) {
        return PIPE_CORNER_LD;
      }
      if (LINKS(DIR_RIGHT) < 2) {
        return PIPE_H;
      }
      if (LINKS(DIR_UP) < 2) {
        return PIPE_CORNER_LU;
      }
      return LINKS(DIR_DOWN) < 2 ? PIPE_CORNER_LD : PIPE_H;
    }
    if (n[DIR_RIGHT] == 2) {
      if (LINKS(DIR_LEFT) < 1) {
        return PIPE_H;
      }
      if (LINKS(DIR_UP) < 1) {
        return PIPE_CORNER_RU;
      }
      if (LINKS(DIR_DOWN) < 1) {
        return PIPE_CORNER_RD;
      }
      if (LINKS(DIR_LEFT) < 2) {
        return PIPE_H;
      }
      if (LINKS(DIR_UP) < 2) {
        return PIPE_CORNER_RU;
      }
      return LINKS(DIR_DOWN) < 2 ? PIPE_CORNER_RD : PIPE_H;
    }
    if (n[DIR_UP] == 2) {
      if (LINKS(DIR_DOWN) < 1) {
        return PIPE_V;
      }
      if (LINKS(DIR_LEFT) < 1) {
        return PIPE_CORNER_LU;
      }
      if (LINKS(DIR_RIGHT) < 1) {
        return PIPE_CORNER_RU;
      }
      if (LINKS(DIR_DOWN) < 2) {
        return PIPE_V;
      }
      if (LINKS(DIR_LEFT) < 2) {
        return PIPE_CORNER_LU;
      }
      return LINKS(DIR_RIGHT) < 2 ? PIPE_CORNER_RU : PIPE_V;
    }
    if (n[DIR_DOWN] == 2) {
      if (LINKS(DIR_UP) < 1) {
        return PIPE_V;
      }
      if (LINKS(DIR_LEFT) < 1) {
        return PIPE_CORNER_LD;
      }
      if (LINKS(DIR_RIGHT) < 1) {
        return PIPE_CORNER_RD;
      }
      if (LINKS(DIR_UP) < 2) {
        return PIPE_V;
      }
      if (LINKS(DIR_LEFT) < 2) {
        return PIPE_CORNER_LD;
      }
      return LINKS(DIR_RIGHT) < 2 ? PIPE_CORNER_RD : PIPE_V;
    }
    if (LINKS(DIR_LEFT) < 2 && LINKS(DIR_RIGHT) < 2) {
      return PIPE_H;
    }
    if (LINKS(DIR_UP) < 2 && LINKS(DIR_DOWN) < 2) {
      return PIPE_V;
    }
    if (LINKS(DIR_LEFT) < 2 && LINKS(DIR_UP) < 2) {
      return PIPE_CORNER_LU;
    }
    if (LINKS(DIR_LEFT) < 2 && LINKS(DIR_DOWN) < 2) {
      return PIPE_CORNER_LD;
    }
    if (LINKS(DIR_RIGHT) < 2 && LINKS(DIR_UP) < 2) {
      return PIPE_CORNER_RU;
    }
    if (LINKS(DIR_RIGHT) < 2 && LINKS(DIR_DOWN) < 2) {
      return PIPE_CORNER_RD;
    }
    if (LINKS(DIR_LEFT) < 2 || LINKS(DIR_RIGHT) < 2) {
      return PIPE_H;
    }
    if (LINKS(DIR_UP) < 2 || LINKS(DIR_DOWN) < 2) {
      return PIPE_V;
    }
    return PIPE_H;
  }
  return -1;
}

#undef PIPE_CORNER_RD
#undef PIPE_CORNER_LD
#undef PIPE_H
#undef PIPE_V
#undef PIPE_CORNER_RU
#undef PIPE_CORNER_LU
#undef PIPE_SEAM_H
#undef PIPE_CELL_122
#undef PIPE_CELL_123
#undef DIR_LEFT
#undef DIR_RIGHT
#undef DIR_UP
#undef DIR_DOWN
#undef LINKS
