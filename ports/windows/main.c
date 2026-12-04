#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "original.h"
#include "assets.h"

static u16 read_keys(void) {
  const Uint8 *k = SDL_GetKeyboardState(NULL);
  return (k[SDL_SCANCODE_Z] ? PAD_BUTTON_A : 0) |
         (k[SDL_SCANCODE_X] ? PAD_BUTTON_B : 0) |
         (k[SDL_SCANCODE_A] ? PAD_BUTTON_Y : 0) |
         (k[SDL_SCANCODE_S] ? PAD_BUTTON_X : 0) |
         (k[SDL_SCANCODE_Q] ? PAD_BUTTON_L : 0) |
         (k[SDL_SCANCODE_W] ? PAD_BUTTON_R : 0) |
         (k[SDL_SCANCODE_RETURN] ? PAD_BUTTON_START : 0) |
         (k[SDL_SCANCODE_RSHIFT] ? PAD_BUTTON_SELECT : 0) |
         (k[SDL_SCANCODE_LEFT] ? PAD_KEY_LEFT : 0) |
         (k[SDL_SCANCODE_RIGHT] ? PAD_KEY_RIGHT : 0) |
         (k[SDL_SCANCODE_UP] ? PAD_KEY_UP : 0) |
         (k[SDL_SCANCODE_DOWN] ? PAD_KEY_DOWN : 0);
}

static void layout_rects(int layout, int width, int height, SDL_Rect rects[2]) {
  int logical_width = layout == 1 ? 512 : 256;
  int logical_height = layout == 0 ? 384 : 192;
  int scale = width / logical_width, other = height / logical_height;
  int ox, oy;
  if (other < scale) scale = other;
  if (scale < 1) scale = 1;
  ox = (width - logical_width * scale) / 2;
  oy = (height - logical_height * scale) / 2;
  rects[0] = (SDL_Rect){ox, oy, 256 * scale, 192 * scale};
  rects[1] = rects[0];
  if (layout == 0) rects[1].y += 192 * scale;
  if (layout == 1) rects[1].x += 256 * scale;
  if (layout == 2) rects[1] = (SDL_Rect){ox + 160 * scale, oy + 120 * scale, 96 * scale, 72 * scale};
}

int main(int argc, char **argv) {
  PortLayerAsset layer = {0};
  PortSpriteAsset sprites = {0};
  PortComposeWork *work = NULL;
  PortBackground backgrounds[4] = {{0}};
  Keypad pad = {0};
  SDL_Window *window = NULL;
  SDL_Renderer *renderer = NULL;
  SDL_Texture *texture = NULL;
  uint32_t pixels[256 * 192];
  unsigned scroll_x = 0, scroll_y = 0;
  int running = 1, layout = 0, single_bottom = 0, status = 1;
  if (argc < 2 || argc > 3) { fprintf(stderr, "Usage: awds_asset_viewer WALLPAPER.awbg [PORTRAIT.awsp]\n"); return 1; }
  if (port_load_layer(argv[1], &layer)) { fprintf(stderr, "Cannot read AWBG resource\n"); return 1; }
  if (argc == 3 && port_load_sprites(argv[2], 96, 0, &sprites)) {
    fprintf(stderr, "Cannot read sprite fixture\n"); port_free_layer(&layer); return 1;
  }
  work = malloc(sizeof(*work));
  if (!work) { port_free_layer(&layer); port_free_sprites(&sprites); return 1; }
  backgrounds[0] = layer.background;
  SDL_SetMainReady();
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_TIMER)) goto done;
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
  window = SDL_CreateWindow("AWDS native asset/input diagnostic - F1-F4 layout", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 512, 768, SDL_WINDOW_RESIZABLE);
  if (!window) goto done;
  SDL_SetWindowMinimumSize(window, 512, 384);
  renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
  if (!renderer) goto done;
  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 256, 192);
  if (!texture) goto done;
  SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
  pad.repeatDelay = 20;
  pad.repeatInterval = 4;
  while (running) {
    Uint64 started = SDL_GetPerformanceCounter();
    SDL_Event event;
    SDL_Rect rects[2];
    int width, height;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) running = 0;
      if (event.type == SDL_KEYDOWN) {
        if (event.key.keysym.sym == SDLK_ESCAPE) running = 0;
        if (event.key.keysym.sym >= SDLK_F1 && event.key.keysym.sym <= SDLK_F4) layout = (int)(event.key.keysym.sym - SDLK_F1);
        if (event.key.keysym.sym == SDLK_TAB) single_bottom = !single_bottom;
      }
    }
    Keypad_UpdateState(&pad, read_keys());
    if (pad.held & PAD_KEY_LEFT) --scroll_x;
    if (pad.held & PAD_KEY_RIGHT) ++scroll_x;
    if (pad.held & PAD_KEY_UP) --scroll_y;
    if (pad.held & PAD_KEY_DOWN) ++scroll_y;
    backgrounds[0].scroll_x = scroll_x;
    backgrounds[0].scroll_y = scroll_y;
    if (port_compose(backgrounds, sprites.sprites, sprites.count, 0, pixels, work)) {
      fprintf(stderr, "Unsupported or invalid background\n"); goto done;
    }
    SDL_UpdateTexture(texture, NULL, pixels, 256 * (int)sizeof(uint32_t));
    SDL_GetRendererOutputSize(renderer, &width, &height);
    layout_rects(layout, width, height, rects);
    SDL_SetRenderDrawColor(renderer, 18, 20, 25, 255);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, &rects[0]);
    if (layout != 3) SDL_RenderCopy(renderer, texture, NULL, &rects[1]);
    {
      int mx, my, ww, wh;
      Uint32 buttons = SDL_GetMouseState(&mx, &my);
      SDL_Rect *bottom = layout == 3 ? &rects[0] : &rects[1];
      SDL_GetWindowSize(window, &ww, &wh);
      mx = mx * width / ww; my = my * height / wh;
      if ((buttons & SDL_BUTTON_LMASK) && (layout != 3 || single_bottom) &&
          mx >= bottom->x && my >= bottom->y && mx < bottom->x + bottom->w && my < bottom->y + bottom->h) {
        char title[128];
        snprintf(title, sizeof(title), "AWDS diagnostic | bottom touch %d,%d | held %04x",
                 (mx - bottom->x) * 256 / bottom->w, (my - bottom->y) * 192 / bottom->h, pad.held);
        SDL_SetWindowTitle(window, title);
      }
    }
    SDL_RenderPresent(renderer);
    {
      double elapsed = (double)(SDL_GetPerformanceCounter() - started) / (double)SDL_GetPerformanceFrequency();
      if (elapsed < 1.0 / 60.0) SDL_Delay((Uint32)((1.0 / 60.0 - elapsed) * 1000));
    }
  }
  status = 0;
done:
  if (status) fprintf(stderr, "SDL error: %s\n", SDL_GetError());
  if (texture) SDL_DestroyTexture(texture);
  if (renderer) SDL_DestroyRenderer(renderer);
  if (window) SDL_DestroyWindow(window);
  SDL_Quit();
  free(work);
  port_free_layer(&layer);
  port_free_sprites(&sprites);
  return status;
}
