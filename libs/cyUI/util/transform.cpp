#include "transform.h"
#include <cmath>

void rotate(std::vector<ImVec2>& points, float angle, ImVec2 center)
{
  for (ImVec2& p : points)
  {
    p.x -= center.x;
    p.y -= center.y;

    float nx = p.x*cosf(angle) - p.y*sinf(angle);
    float ny = p.x*sinf(angle) + p.y*cosf(angle);

    nx += center.x;
    ny += center.y;

    p.x = nx;
    p.y = ny;
  }
}