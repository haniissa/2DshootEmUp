#pragma once

#include "common.h"

void prepareScene();
void presentScene();

SDL_Texture *loadTexture(const char *filename);
void blit(SDL_Texture *texture, int x, int y, int width, int height, double angle = 0);
// void blitRotated(SDL_Texture *tex, int x, int y, double angle);
