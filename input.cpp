
#include <SDL2/SDL.h>
void doInput() {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    switch (e.type) {
    case SDL_QUIT:
      exit(0);
      break;
    default:
      break;
    }
  }
}