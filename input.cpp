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
    if(e->repeat == 0 and e->keysym.scancode < MAX_KEYBOARD_KEYS)
        app.keyboard[e->keysym.scancode] = 1;
}

void doKeyUp(SDL_KeyboardEvent* e){
    if(e->repeat == 0 and e->keysym.scancode < MAX_KEYBOARD_KEYS)
        app.keyboard[e->keysym.scancode] = 0;
}
