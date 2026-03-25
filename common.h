#pragma once
#include "defs.h"
#include "structs.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <cstdio>
#include <cstdlib>
#include <fmt/base.h>
#include <fmt/color.h>

// Global app instance - defined once in main.cpp shared across all files
extern App app;