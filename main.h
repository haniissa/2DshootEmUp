#pragma once

#include <SDL2/SDL_render.h>
void prepareScene();
void presentScene();

SDL_Texture *loadTexture(const char *filename);
void blit(SDL_Texture *texture, int x, int y);