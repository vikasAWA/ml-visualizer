#include "math/vector2.h"
#include <float.h>
#include <math.h>

Vector2 vector2_add(Vector2 a, Vector2 b){
  Vector2 result = {
    a.x + b.x,
    a.y + b.y
  };
  return result;
}

Vector2 vector2_sub(Vector2 a, Vector2 b){
  return (Vector2){
    a.x - b.x,
    a.y - b.y
  };
}

Vector2 vector2_scale(Vector2 v, float scalar){
  return (Vector2){v.x * scalar, v.y * scalar};
}

float vector2_length(Vector2 v){
  return sqrtf(v.x * v.x + v.y * v.y);
}

Vector2 vector2_normalize(Vector2 v){
  float len = vector2_length(v);
  if (len > FLT_EPSILON)
  {
    return (Vector2){v.x/len, v.y/len};
  }
  return (Vector2){0};
}

float vector2_dot(Vector2 a, Vector2 b){
  return a.x * b.x + a.y * b.y;
}

float vector2_distance(Vector2 a, Vector2 b){
  return vector2_length(vector2_sub(b, a));
}

float vector2_cross(Vector2 a, Vector2 b){
  return a.x * b.y - a.y * b.x;
}




