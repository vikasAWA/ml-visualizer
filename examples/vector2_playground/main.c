#include "core/app.h"
#include "math/vector2.h"
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include "math/coordinates.h"
#include <stdio.h>

#define WIDTH 900
#define HEIGHT 600

int main()
{
  App app;

  if(!app_init(&app, "Vector Playround", WIDTH, HEIGHT)) return 1;
  Vector2 origin = {450.0f, 300.0f};
  Vector2 ihat = {1.0f, 0.0f};
  Vector2 jhat = {0.0f, 1.0f};

  while(app.running){
    app_poll_events(&app);
    app_begin_frame(&app);
    
    // Drawing logic
    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);

    Vector2 mouse_screen = {mouse_x, mouse_y};

    Vector2 world_origin = screen_to_world(origin, 
        WIDTH, HEIGHT);
    
    Vector2 world_mouse = screen_to_world(mouse_screen, 
        WIDTH, HEIGHT);

    Vector2 direction = vector2_sub(world_mouse, world_origin);
    Vector2 x_comp = vector2_scale(ihat, direction.x);
    Vector2 y_comp = vector2_scale(jhat, direction.y);
    
    Vector2 x_end = vector2_add(world_origin, x_comp);
    Vector2 end = vector2_add(x_end, y_comp);

    Vector2 screen_x_end = world_to_screen(x_end, 
        WIDTH, HEIGHT);
    Vector2 screen_y_end = world_to_screen(end, 
        WIDTH, HEIGHT); 

    Vector2 world_end = vector2_add(world_origin, direction);
    Vector2 screen_end = world_to_screen(world_end, 
        WIDTH, HEIGHT);

    SDL_SetRenderDrawColor(app.renderer, 133, 100, 50, 100);
    SDL_RenderLine(app.renderer, 
        origin.x, 
        origin.y,
        screen_end.x, 
        screen_end.y);

    
    SDL_SetRenderDrawColor(app.renderer, 13, 200, 150, 100);
    SDL_RenderLine(app.renderer, 
        origin.x, origin.y, 
        screen_x_end.x, screen_x_end.y);

    SDL_SetRenderDrawColor(app.renderer, 13, 10, 150, 100);
    
    SDL_RenderLine(app.renderer, 
        screen_x_end.x, screen_x_end.y, 
        screen_y_end.x, screen_y_end.y);
    
    // end frame
    app_end_frame(&app);
  }
  app_shutdown(&app);
  return 0;

}
