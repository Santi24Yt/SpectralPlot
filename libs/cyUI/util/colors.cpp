#include "colors.h"
#include <cmath>
#include <vector>

ImColor lerp2color(ImColor c1, ImColor c2, float fact)
{
  return ImColor(
    (1.0f - fact)*c1.Value.x  +  fact*c2.Value.x,
    (1.0f - fact)*c1.Value.y  +  fact*c2.Value.y,
    (1.0f - fact)*c1.Value.z  +  fact*c2.Value.z,
    (1.0f - fact)*c1.Value.w  +  fact*c2.Value.w
  );
}

ImColor colormap(float i, std::vector<ImColor>& cols)
{
  if (cols.size() < 2)
  {
    cols.push_back({0.0f, 0.0f, 0.0f});
    cols.push_back({0.0f, 0.0f, 1.0f});
    cols.push_back({0.0f, 1.0f, 1.0f});
    cols.push_back({0.0f, 1.0f, 0.0f});
    cols.push_back({1.0f, 1.0f, 0.0f});
    cols.push_back({1.0f, 0.0f, 0.0f});
    cols.push_back({1.0f, 1.0f, 1.0f});
  }

  int bmin;
  int bmax;
  float ratio = 0.0f;

  if (i <= 0.0f)
  {
    i = 0.0f;
    bmin = 0;
    bmax = 0;
  } else if (i >= 1.0) {
    i = 1.0f;
    bmin = 6;
    bmax = 6;
  } else {
    float b = i * 6;
    bmin = std::floor(b);
    bmax = bmin+1;
    ratio = b - (float)bmin;
  }

  float rn = (cols[bmax].Value.x - cols[bmin].Value.x) * ratio + cols[bmin].Value.x;
  float gn = (cols[bmax].Value.y - cols[bmin].Value.y) * ratio + cols[bmin].Value.y;
  float bn = (cols[bmax].Value.z - cols[bmin].Value.z) * ratio + cols[bmin].Value.z;
  float an = (cols[bmax].Value.w - cols[bmin].Value.w) * ratio + cols[bmin].Value.w;

  return ImColor(rn ,gn, bn, an);
}

ImColor unevencolmap(float x, std::vector<ImColor>& cols, std::vector<float>& vals)
{
  for (int i = 0; i < vals.size(); i++)
  {
    if (x <= vals[i])
    {
      if (i == 0)
      {
        return cols[i];
      }

      float r = (x - vals[i-1]) / (vals[i] - vals[i-1]);
      return lerp2color(cols[i-1], cols[i], r);
    }
  }

  float val = vals[vals.size()-1];
  float r = std::min(1.0f, (x - val) / ((val+30.0f) - val));
  return lerp2color(cols[cols.size()-2], cols[cols.size()-1], r);
}