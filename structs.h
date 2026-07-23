#include <SDL2/SDL.h>
#include <vector>
#include <string>
#include "common.h"

struct Delegate{
    void(*logic)(void);
    void(*draw)(void);
};

struct App {
  SDL_Renderer *renderer;
  SDL_Window *window;
  std::vector<uint8_t> keyboard;
  // uint8_t keyboard[MAX_KEYBOARD_KEYS];
  Delegate delegate;
  int up;
  int down;
  int left;
  int right;
  int fire;
};

struct Entity {
  int x;
  int y;
  float dx;
  float dy;
  int health;
  int reload;
  int w;
  int h;
  SDL_Texture *texture;
  Entity *next;
  std::string name;
};

struct Stage{
    Entity fighterHead, *fighterTail;
    Entity bulletHead, *bulletTail;
};
