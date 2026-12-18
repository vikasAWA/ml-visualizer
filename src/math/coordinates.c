#include "math/coordinates.h"

Vector2 world_to_screen(Vector2 world, int width, int height)
{
  return (Vector2){world.x + width/2.0f, height/2.0f - world.y};
}

Vector2 screen_to_world(Vector2 screen, int width, int height)
{
  return (Vector2){screen.x - width/2.0f, height/2.0f - screen.y};
}
