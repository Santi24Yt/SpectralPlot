#pragma once

#include <imgui.h>
#include <vector>

ImColor lerp2color(ImColor c1, ImColor c2, float fact);
ImColor colormap(float i, std::vector<ImColor>& cols);
ImColor unevencolmap(float x, std::vector<ImColor>& cols, std::vector<float>& vals);