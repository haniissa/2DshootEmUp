#include "common.h"


void prepareScene() {
  SDL_SetRenderDrawColor(app.renderer, 96, 128, 255, 255);
  SDL_RenderClear(app.renderer);
}

void presentScene() { SDL_RenderPresent(app.renderer); }

// loadTextur is a function that loads an image and converts it to a texture
SDL_Texture *loadTexture(const char *filename) {
  SDL_Texture *texture;
  SDL_LogMessage(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_INFO,
                 "Loading %s", filename);
  texture = IMG_LoadTexture(app.renderer, filename);
  return texture;
}

// blit function is used to draw a texture to the screen
void blit(SDL_Texture *texture, int x, int y,  int width, int height, double angle = 0) {
  // SDL_Rect dest;
  SDL_Rect dest = { x - (width/2), y - (height/2), width, height };
  SDL_Point center = { width/2, height/2 };

  dest.x = x;
  dest.y = y;
  SDL_QueryTexture(texture, nullptr, nullptr, &dest.w, &dest.h);
  dest.w *= width;
  dest.h *= height;
  // SDL_RenderCopy(app.renderer, texture, nullptr, &dest);
  SDL_RenderCopyEx(app.renderer, texture, nullptr, &dest, angle, &center, SDL_FLIP_NONE);
}
