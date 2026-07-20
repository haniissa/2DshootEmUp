#pragma once
#include "defs.h"
#include "structs.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_log.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_main.h>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <fmt/base.h>
#include <fmt/color.h>
#include <fmt/printf.h>
// Global app instance - defined once in main.cpp shared across all files
extern App app;
extern Entity* player;
extern Entity* bullet;
extern Stage stage;
