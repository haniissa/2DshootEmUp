#include "main.h"
#include "common.h"
#include "init.h"
#include "input.h"
#include <SDL2/SDL_render.h>
#include <cmath>



// SDL2 on Windows requires SDL_main instead of main
int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;

  initSDL();
  atexit(cleanup);

  player.texture = loadTexture("gfx/ships/Gray1.png");
  player.x = 100;
  player.y = SCREEN_HEIGHT * 3 / 4;
  // C\gfx\Pixel SHMUP Free\projectile_1.png
  bullet.texture = loadTexture("gfx/Pixel SHMUP Free/projectile_1.png");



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

    if(app.fire and bullet.health == 0){
        bullet.x = player.x;
        bullet.y = player.y;
        bullet.dx = 16;
        bullet.dy = 0;
        bullet.health = 1;
    }

    bullet.x += bullet.dx ;
    bullet.y += bullet.dy;

    if(bullet.x > SCREEN_WIDTH)
        bullet.health = 0;

    blit(player.texture, player.x, player.y,3, 3, 90);
    // blitRotated(player.texture, player.x, player.y, 90);

    if(bullet.health > 0){
        blit(bullet.texture, bullet.x, bullet.y, 1, 1, 90);
        blit(bullet.texture, bullet.x, bullet.y + 20, 1, 1, 90);
        blit(bullet.texture, bullet.x, bullet.y + 40, 1, 1, 90);
    }
        // blitRotated(bullet.texture, bullet.x, bullet.y, 90);

    presentScene();
    SDL_Delay(16);
  }
  return 0;
}
