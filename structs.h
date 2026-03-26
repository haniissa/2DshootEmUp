#include <SDL2/SDL.h>
// c style
//  typedef struct {

// } App;

struct App {
  SDL_Renderer *renderer;
  SDL_Window *window;
};

struct Entity {
  int x;
  int y;
  SDL_Texture *texture;
};
