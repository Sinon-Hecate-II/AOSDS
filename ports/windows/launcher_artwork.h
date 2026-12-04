#ifndef AWDS_LAUNCHER_ARTWORK_H
#define AWDS_LAUNCHER_ARTWORK_H
#include <windows.h>
#include "launcher_logo_resource.h"
/* Owned premultiplied BGRA bitmap decoded from the built-in PNG resource. */
typedef struct LauncherArtwork {
 HBITMAP bitmap;
 int width,height;
} LauncherArtwork;
int launcher_artwork_load(LauncherArtwork *art);
void launcher_artwork_clear(LauncherArtwork *art);
#endif
