#ifndef APP_H
#define APP_H
#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>

typedef struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  bool running;
} App;

bool app_init(App *app, const char *title, int width, int height);
void app_poll_events(App *app);
void app_begin_frame(App *app);
void app_end_frame(App *app);
void app_shutdown(App *app);

#endif


