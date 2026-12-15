#include "core/app.h"
#include "math/vector2.h"
#include <SDL3/SDL_mouse.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

int main()
{
  App app;

  if(!app_init(&app, "Vector Playround", 900, 600)) return 1;

  while(app.running){
    app_poll_events(&app);
    app_begin_frame(&app);
    
    // Drawing logic 
    float mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    
    Vector2 origin = {400.0f, 250.0f};
    Vector2 mouse_pos = {mouse_x, mouse_y};
    Vector2 direction = vector2_sub(mouse_pos, origin);

    SDL_SetRenderDrawColor(app.renderer, 80, 200, 255, 255);

    SDL_RenderLine(app.renderer, 
        origin.x, origin.y, 
        origin.x + direction.x, 
        origin.y + direction.y);


    app_end_frame(&app);
  }
  app_shutdown(&app);
  return 0;

}
