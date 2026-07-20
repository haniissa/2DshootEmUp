#include <SDL2/SDL_scancode.h>
#include <cstring>
static void initStage();
static void initPlayer(); // this line fix the initPlayer pointer -> or .
static void logic(void);
static void draw(void);
static void doPlayer();
static void doBullets();
static void fireBullet();
static void drawPlayer();
static void drawBullets();


#include "common.h"
#include <SDL2/SDL_render.h>

static SDL_Texture* bulletTexture;


void initStage(void){
    app.delegate.logic = logic;
    app.delegate.draw = draw;

    // stage.fighterHead = stage.fighterHead;
    stage.fighterTail = &stage.fighterHead;
    stage.bulletTail = &stage.bulletHead;

    initPlayer();

    bulletTexture = loadTexture("gfx/Pixel SHMUP Free/projectile_1.png");
}

static void initPlayer(){
    stage.fighterTail->next = player;
    stage.fighterTail = player;

    player->x = 100;
    player->y = 100;
    player->texture = loadTexture("gfx/ships/Gray1.png");
    SDL_QueryTexture(player->texture, nullptr, nullptr, &player->w, &player->h);
}

static void logic(void){
    doPlayer();
    doBullets();
}

static void doPlayer(void){
    player->dx = player->dy = 0;

    if(player->reload > 0)
        player->reload--;

    if(app.keyboard[SDL_SCANCODE_UP])
        player->dy = -PLAYER_SPEED;

    if(app.keyboard[SDL_SCANCODE_DOWN])
        player->dy = PLAYER_SPEED;

    if(app.keyboard[SDL_SCANCODE_LEFT])
        player->dx = -PLAYER_SPEED;

    if(app.keyboard[SDL_SCANCODE_RIGHT])
    	player->dx = PLAYER_SPEED;

    if(app.keyboard[SDL_SCANCODE_LCTRL] and player->reload == 0)
        fireBullet();

    player->x += player->dx;
    player->y += player->dy;
}

static void fireBullet(void){
    Entity *newBullet = new Entity();

    newBullet->x = player->x;
    newBullet->y = player->y;
    newBullet->dx =  PLAYER_BULLET_SPEED;
    // newBullet->dy = 0;//perfect stright ?!
    // newBullet->dy = (rand() % 7) - 3; // rand % 7 from 0-6, subtracting 3 makes it -3 to 3
    newBullet->dy = ((rand() % 300)/ 100.0F ) - 1.5F;
    newBullet->health = 1;
    newBullet->texture = bulletTexture;
    newBullet->next = nullptr; //Ensure the next pointer is null
    SDL_QueryTexture(newBullet->texture, nullptr, nullptr, &newBullet->w, &newBullet->h);

    newBullet->y += (player->h / 2) - (bullet->h / 2);
    stage.bulletTail->next = newBullet;
    stage.bulletTail = newBullet;

    //Reset player reloading delay
    player->reload = 8;
}

static void doBullets(void){
    Entity *b, *prev;

   prev = &stage.bulletHead;
   for(b = stage.bulletHead.next; b != nullptr; b = b->next){
        b->x += b->dx * 2;
        b->y += b->dy * 2;

        if(b->x > SCREEN_WIDTH){
            if(b == stage.bulletTail){
                stage.bulletTail = prev;
            }
            prev->next = b->next;
            // free(b); // mixing free with new bullet goes undefined
            delete b;
            b = prev;
        }
        prev = b;
    }
}

static void draw(void){
    drawPlayer();
    drawBullets();
}

static void drawPlayer(void){
    blit(player->texture, player->x, player->y, player->w + 10, player->h +10, 90);
}

static void drawBullets(void){
    Entity *b;
    for(b = stage.bulletHead.next; b != nullptr; b = b->next){
        blit(b->texture, b->x, b->y - 20, b->w, b->h, 90); // top
        blit(b->texture, b->x, b->y - 10, b->w, b->h, 90); // middle
        blit(b->texture, b->x, b->y , b->w, b->h, 90); // bottom
    }
}


static void capFrameRate(long *then, float *remainder){
    long wait, frametime;
    wait = 16 + *remainder;
    *remainder -= (int)*remainder;
    frametime = SDL_GetTicks() - *then;
    wait -= frametime;

    if(wait < 1){
        wait = 1;
    }
    SDL_Delay(wait);
    *remainder += 0.667;
    *then = SDL_GetTicks();
}
