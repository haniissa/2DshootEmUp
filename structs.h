#include <SDL2/SDL.h>

struct App {
  SDL_Renderer *renderer;
  SDL_Window *window;
  int up;
  int down;
  int left;
  int right;
  int fire;
};

struct Entity {
  int x;
  int y;
  int dx;
  int dy;
  int health;
  SDL_Texture *texture;
};
