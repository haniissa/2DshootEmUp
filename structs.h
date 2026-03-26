#include <SDL2/SDL.h>

struct App {
  SDL_Renderer *renderer;
  SDL_Window *window;
};

struct Entity {
  int x;
  int y;
  SDL_Texture *texture;
};
