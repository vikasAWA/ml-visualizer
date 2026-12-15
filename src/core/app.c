#include "core/app.h"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>

bool app_init(
    App *app, 
    const char *title, 
    int width, 
    int height) 
{

  // intialize application state
  *app = (App){0};

  // intialize SDL
  if(!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL intializatioin failed: %s", SDL_GetError());
    return false;
  }
  
  // window creation
  app->window = SDL_CreateWindow(
      title, 
      width, 
      height, 
      SDL_WINDOW_RESIZABLE);

  if(!app->window)
  {
    SDL_Log("Window creation failed: %s", SDL_GetError());
    SDL_Quit();
    return false;
  }

  // renderer creation 
  app->renderer = SDL_CreateRenderer(app->window, 
      NULL);

  if(!app->renderer)
  {
    SDL_Log("Renderer Creation failed: %s", SDL_GetError());
    SDL_DestroyWindow(app->window);
    SDL_Quit();
    return false;
  }
  
  // state 
  app->running = true;

  return true;
}


void app_poll_events(App *app){
  SDL_Event event;
  while(SDL_PollEvent(&event)){
    if(event.type == SDL_EVENT_QUIT){
      app->running = false;
    }
  }
}

void app_begin_frame(App *app)
{
  SDL_SetRenderDrawColor(app->renderer, 20, 20, 25, 255);
  SDL_RenderClear(app->renderer);
}

void app_end_frame(App *app) {
  SDL_RenderPresent(app->renderer);
}

void app_shutdown(App *app){
  if(app->renderer){
    SDL_DestroyRenderer(app->renderer);
    app->renderer = NULL;
  }

  if(app->window){
    SDL_DestroyWindow(app->window);
    app->window = NULL;
  }
  SDL_Quit();
  app->running = false;
}



























