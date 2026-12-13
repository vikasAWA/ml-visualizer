#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <math.h>
#include <stdlib.h>
#include "math/vector2.h"
#define WIDTH 900
#define HEIGHT 600

void draw_circle(SDL_Renderer *renderer,
    float cx, 
    float cy, 
    float radius
    ) 
{
  const float PI = 3.14159265f;
  for(float angle =0; angle < 2*PI; angle += 0.01f)
  {
    float x = cx + radius * cosf(angle);
    float y = cy + radius * sinf(angle);
    SDL_RenderPoint(renderer, x, y);
  }
}

void draw_grid(SDL_Renderer *renderer, 
    int width,
    int height
    ) {
  SDL_SetRenderDrawColor(renderer, 55,55,55, 255);
  int cx = width/2;
  int cy = height/2;

  for(int x = cx; x < width; x += 50){
    SDL_RenderLine(renderer, x, 0, x, height);
  }
  for(int x = cx; x > 0; x -= 50){
    SDL_RenderLine(renderer, x, 0, x, height);
  }
  for(int y = cy; y < height; y += 50){
    SDL_RenderLine(renderer, 0, y, width, y);
  }
  for(int y = cy; y > 0; y -= 50){
    SDL_RenderLine(renderer, 0, y, width, y);

  }

  //coordinate axes
  SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
  SDL_RenderLine(renderer, cx, 0, cx, height);

  SDL_RenderLine(renderer, 0, cy, width, cy);
}


int main() {
  if(!SDL_Init(SDL_INIT_VIDEO)){
    SDL_Log("SDL initialization failed: %s", SDL_GetError());
    return 1;
  }

  SDL_Window* window = SDL_CreateWindow(
      "Particles",
      WIDTH, 
      HEIGHT, 
      SDL_WINDOW_RESIZABLE
      );
  if(!window){
    SDL_Log("SDL window creation failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  SDL_Renderer *renderer = SDL_CreateRenderer(window,NULL);
  if(!renderer){
    SDL_Log("SDL renderer creation failed: %s", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  SDL_Event event;
  bool running = true;
  Vector2 a = {1.0f, 0.0f};
  Vector2 b = {0.0f, 1.0f};

  SDL_Log("Cross: %.1f", vector2_cross(a, b)); 
  while(running){
    while(SDL_PollEvent(&event)){
      if (event.type == SDL_EVENT_QUIT){
        running = false;
      }
    }
    // getting window size 
    int width, height;
    SDL_GetRenderOutputSize(renderer, &width, &height);

    // getting mouse positions
    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // marker
    SDL_FRect marker = {
      mouse_x - 5,
      mouse_y - 5, 
      10, 
      10
    };

    float world_x = mouse_x - width/2.0f;
    float world_y = height/2.0f - mouse_y;


    draw_grid(renderer, width, height);
     
    SDL_SetRenderDrawColor(renderer, 255, 100,  50, 255);    
    SDL_RenderFillRect(renderer, &marker);
    SDL_Log("world_x: %.1f, world_y: %.1f", world_x, world_y);
    
    SDL_RenderPresent(renderer);
   
  }
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}

