#include "main.h"
#include "common.h"
#include "init.h"
#include "input.h"
#include "stage.cpp"
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_timer.h>
#include <cmath>



// SDL2 on Windows requires SDL_main instead of main
int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;


  long then = SDL_GetTicks();
  float remainder{};

  initSDL();
  atexit(cleanup);

  //1.allocate memory like malloc in C
  player = new Entity();
  bullet = new Entity();

  //2. Initialize the stage and bind delegate function
  initStage();

  // player->texture = loadTexture("gfx/ships/Gray1.png");
  // player->x = 100;
  // player->y = SCREEN_HEIGHT * 3 / 4;
  // bullet->texture = loadTexture("gfx/Pixel SHMUP Free/projectile_1.png");



  while (1) {
    prepareScene();
    doInput();

    app.delegate.logic(); //Move player and all bullets automatically
    app.delegate.draw(); // Draws player and all bullets automatically
    presentScene();
    capFrameRate(&then, &remainder);
  }
  return 0;
}
