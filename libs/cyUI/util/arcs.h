#pragma once

#include <imgui.h>
#include <vector>

void gradientArc2col(float radius, float thickness,
                 float angleini, float anglefin,
                 ImColor color1, ImColor color2,
                 ImVec2 center = ImVec2(0,0),
                 int ncols = 100
                );

void gradientArc(float radius, float thickness,
                 float angleini, float anglefin,
                 std::vector<ImColor>& colors,
                 ImVec2 center = ImVec2(0,0),
                 int ncols = 100
                );

void numeratedArc(float radius, float thickness,
                  float angleini, float anglefin,
                  ImColor color,
                  float tickwidth, float tickheight, int nticks, float step,
                  ImVec2 center = ImVec2(0, 0), int res = 100
                 );