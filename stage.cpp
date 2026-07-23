#include <SDL2/SDL_scancode.h>
#include <algorithm>
#include <cstring>
#include <iostream>

static void initStage();
static void initPlayer(); // this line fix the initPlayer pointer -> or .
static void logic();
static void draw();
static void doPlayer();
static void doBullets();
static void doFighters();
static void fireBullet();
static void drawPlayer();
static void drawBullets();
static void drawFighter();
static void spawnEnemies();


#include "common.h"
#include <SDL2/SDL_render.h>

static SDL_Texture* bulletTexture;
static SDL_Texture* enemyTexture;
int enemySpawnTimer{};


void initStage(void){
    app.delegate.logic = logic;
    app.delegate.draw = draw;


    // stage.fighterHead = stage.fighterHead;
    stage.fighterTail = &stage.fighterHead;
    stage.bulletTail = &stage.bulletHead;

    initPlayer();

    bulletTexture = loadTexture("gfx/Pixel SHMUP Free/projectile_1.png");
    enemyTexture = loadTexture("gfx/Pixel SHMUP Free/enemy_1_1.png");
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
    doFighters();
    doBullets();
    spawnEnemies();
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

    player->x = std::clamp(player->x ,  (player->w/ 2) , SCREEN_WIDTH - player->w);
    player->y = std::clamp(player->y ,   (player->h / 2), SCREEN_HEIGHT - player->h);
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
static void doFighters(void){
	Entity *e, *prev;
	prev = &stage.fighterHead;
	player->name = "player";


	for(e = stage.fighterHead.next; e != nullptr; e = e->next){
		e-> x += e->dx;
		e-> y += e->dy;

		//Keep ONLY enemy vertical position (y) inside the screen
		if(e != player)
			e->y = std::clamp(e->y, (e->h / 2), SCREEN_HEIGHT - (e->h/2));
		if(e != player and e->x < -e->w){
			if(e == stage.fighterTail){
				stage.fighterTail = prev;
			}

			prev->next = e->next;
			delete e;
			e = prev;
		}
		prev = e;
	}
}
//create an enemy between 0.5 to 1.5 seconds
static void spawnEnemies(void){
	if(--enemySpawnTimer <= 0){
		//1. Only allocate memory when it's time to spawn
		Entity *enemy = new Entity;

		//2. Set the texture before querying its width and height
		enemy->texture = enemyTexture;
		SDL_QueryTexture(enemy->texture, nullptr, nullptr, &enemy->w, &enemy->h);

		//3. Set enemy properties
		enemy->x = SCREEN_WIDTH; // add enemy at right edge
		//Keep the enemy fully on the screen vertically
		enemy->y = rand() % (SCREEN_HEIGHT - enemy->h);
		enemy->dx = -(2 + (rand() % 5)); // speed
		// enemy->dy = (rand() % 7) - 3;
		enemy->dy = ((rand() % 300) / 100.0F) - 1.5F;
		enemy->health = 1;
		enemy->next = nullptr;

		//4. Append to the TATL of the fighter list (don't overwrite the head)
		stage.fighterTail->next = enemy;
		stage.fighterTail = enemy;
		enemy->name = "enemy";

		//5. Reset spawn timer
		enemySpawnTimer = 10 + (rand() % 60);
	}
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


static void draw(void){
    // drawPlayer(); // moving drawPlayer  to drawFighter
    drawFighter();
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

static void drawFighter(void){
	Entity* e;
	for(e = stage.fighterHead.next; e != nullptr; e = e->next){
		if(e == player)
			blit(e->texture, e->x, e->y, e->w + 10, e->h + 10, 90);
		else
			blit(e->texture, e->x, e->y, e->w, e->h, 90);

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
