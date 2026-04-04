#include "main.h"
#include "common.h"
#include "init.h"
#include "input.h"

int main(int argc, char *argv[]) {
  // memset(&app, 0, sizeof(App));
  // App app{};
  initSDL();
  atexit(cleanup);

  player.texture = loadTexture("gfx/ships/Gray1.png");
  player.x = 100;
  player.y = SCREEN_HEIGHT * 3 / 4;

  while (1) {
    prepareScene();
    doInput();
    if(app.up)
        player.y -=4;
    if(app.down)
        player.y += 4;
    if(app.left)
        player.x -= 4;
    if(app.right)
        player.x += 4;

    blit(player.texture, player.x, player.y);
    presentScene();
    SDL_Delay(16);
  }
  return 0;
}
