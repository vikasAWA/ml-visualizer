#ifndef COORDINATES_H
#define COORDINATES_H

#include "math/vector2.h"

Vector2 world_to_screen(Vector2 world, int width, int height);
Vector2 screen_to_world(Vector2 screen, int width, int height);

#endif
