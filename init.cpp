#include "init.h"
#include "common.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>

void initSDL() {
  int renderFlags, windowFlags;
  renderFlags = SDL_RENDERER_ACCELERATED;
  windowFlags = 0;

  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    fmt::print("Couldn't initialize SDL: {}\n", SDL_GetError());
    exit(1);
  }

  IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG);
  app.window = SDL_CreateWindow("Shooter 02", SDL_WINDOWPOS_UNDEFINED,
                                SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH,
                                SCREEN_HEIGHT, windowFlags);
  if (!app.window) {
    fmt::println("Failed to open {} x {} window: {}\n", SCREEN_WIDTH,
                 SCREEN_HEIGHT, SDL_GetError());
  }

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
  app.renderer = SDL_CreateRenderer(app.window, -1, renderFlags);

  if (!app.renderer) {
    fmt::print("Failed to create renderer: {}\n", SDL_GetError());
    exit(1);
  }
}

void cleanup() {
  SDL_DestroyRenderer(app.renderer);
  SDL_DestroyWindow(app.window);
  IMG_Quit();
  SDL_Quit();
}
