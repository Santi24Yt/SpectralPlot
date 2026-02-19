#include "poly.h"

void filledPoly(std::vector<ImVec2>& points, ImColor color)
{
  ImDrawList* drawlist = ImGui::GetWindowDrawList();

  drawlist->AddConvexPolyFilled(points.data(), points.size(), color);
}