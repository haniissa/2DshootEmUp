#include "main.h"
#include "common.h"
#include "init.h"
#include "input.h"

int main(int argc, char *argv[]) {
  // memset(&app, 0, sizeof(App));
  // App app{};
  initSDL();
  atexit(cleanup);

  while (1) {
    prepareScene();
    doInput();
    presentScene();
    SDL_Delay(16);
  }
  return 0;
}