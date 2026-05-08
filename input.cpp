#include "common.h"
#include <SDL2/SDL_scancode.h>
#include "input.h"


void doInput() {
  SDL_Event e;
  while (SDL_PollEvent(&e) != 0) {
    switch (e.type) {
    case SDL_QUIT:
      exit(0);
      break;
    case SDL_KEYDOWN:
      doKeyDown(&e.key);
      break;
    case SDL_KEYUP:
      doKeyUp(&e.key);
      break;
    default:
      break;
    }
  }
}

void doKeyDown(SDL_KeyboardEvent *e) {
  if (e->repeat == 0) {
    if (e->keysym.scancode == SDL_SCANCODE_UP)
      app.up = 1;
    if (e->keysym.scancode == SDL_SCANCODE_DOWN)
      app.down = 1;
    if (e->keysym.scancode == SDL_SCANCODE_LEFT)
      app.left = 1;
    if (e->keysym.scancode == SDL_SCANCODE_RIGHT)
      app.right = 1;
    if(e->keysym.scancode == SDL_SCANCODE_LCTRL)
        app.fire = 1;
  }
}

void doKeyUp(SDL_KeyboardEvent* e){
  if(e->repeat == 0){
      if(e->keysym.scancode == SDL_SCANCODE_UP)
          app.up = 0;
      if(e->keysym.scancode == SDL_SCANCODE_DOWN)
          app.down = 0;
      if(e->keysym.scancode == SDL_SCANCODE_LEFT)
          app.left = 0;
      if(e->keysym.scancode == SDL_SCANCODE_RIGHT)
          app.right = 0;
      if(e->keysym.scancode == SDL_SCANCODE_LCTRL)
          app.fire = 0;
  }
}
