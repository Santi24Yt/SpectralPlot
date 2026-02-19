#include "arcs.h"
#include <imgui.h>
#include <cmath>
#include "center.h"
#include <iomanip>
#include <iostream>
#include <string>
#include <sstream>

// TODO: Use custom poly instead of thick line

ImColor lerp2color(ImColor c1, ImColor c2, float fact)
{
  return ImColor(
    (1.0f - fact)*c1.Value.x  +  fact*c2.Value.x,
    (1.0f - fact)*c1.Value.y  +  fact*c2.Value.y,
    (1.0f - fact)*c1.Value.z  +  fact*c2.Value.z,
    (1.0f - fact)*c1.Value.w  +  fact*c2.Value.w
  );
}

void gradientArc2col(float radius, float thickness,
                 float angleini, float anglefin,
                 ImColor color1, ImColor color2,
                 ImVec2 center,
                 int ncols
                )
{
  ImDrawList* drawlist = ImGui::GetWindowDrawList();

  float anglestep = (anglefin - angleini) / ncols;

  ImVec2 prevpoint = ImVec2(
    center.x + cosf(angleini) * radius,
    center.y + sinf(angleini) * radius
  );

  for (int i = 1; i < ncols; i++)
  {
    float lerpfact = (float)i/(float)ncols;
    ImColor color = lerp2color(color1, color2, lerpfact);    

    float angle = angleini + anglestep * i;
    ImVec2 actpoint = ImVec2(
      center.x + cosf(angle) * radius,
      center.y + sinf(angle) * radius
    );

    drawlist->AddLine(prevpoint, actpoint, color, thickness);

    prevpoint = actpoint;
  }
}

void gradientArc(float radius, float thickness,
                 float angleini, float anglefin,
                 std::vector<ImColor>& colors,
                 ImVec2 center,
                 int ncols
                )
{
  ImDrawList* drawlist = ImGui::GetWindowDrawList();

  float anglestep = (anglefin - angleini) / ncols;

  ImVec2 prevpoint = ImVec2(
    center.x + cosf(angleini) * radius,
    center.y + sinf(angleini) * radius
  );

  int icol = 0;
  for (int i = 1; i <= ncols; i++)
  {
    int npcol = ncols/(colors.size()-1) + 1;
    float lerpfact = (float)(i % npcol)/(float)npcol;
    ImColor color = lerp2color(colors[icol], colors[icol+1], lerpfact);

    float angle = angleini + anglestep * i;
    ImVec2 actpoint = ImVec2(
      center.x + cosf(angle) * radius,
      center.y + sinf(angle) * radius
    );

    drawlist->AddLine(prevpoint, actpoint, color, thickness);

    prevpoint = actpoint;

    if (i+1 >= npcol * (icol+1))
    {
      icol++;
      if (icol >= colors.size()-1)
      {
        icol = 0;
      }
    }
  }
}

void numeratedArc(float radius, float thickness,
                  float angleini, float anglefin,
                  ImColor color,
                  float tickwidth, float tickheight, int nticks, float step,
                  ImVec2 center, int res
                 )
{
  ImDrawList* drawlist = ImGui::GetWindowDrawList();

  float anglestep = (anglefin - angleini) / res;

  ImVec2 prevpoint = ImVec2(
    center.x + cosf(angleini) * radius,
    center.y + sinf(angleini) * radius
  );

  int iptick = res/nticks;
  float val = 0.0f;

  for (int i = 1; i <= res; i++)
  {
    float angle = angleini + anglestep * i;
    ImVec2 actpoint = ImVec2(
      center.x + cosf(angle) * radius,
      center.y + sinf(angle) * radius
    );

    drawlist->AddLine(prevpoint, actpoint, color, thickness);

    if (i % iptick == 0 || i == 1)
    {
      ImVec2 p1tick = ImVec2(
        center.x + cosf(angle) * radius,
        center.y + sinf(angle) * radius
      );
      ImVec2 p2tick = ImVec2(
        center.x + cosf(angle) * (radius - tickheight),
        center.y + sinf(angle) * (radius - tickheight)
      );

      drawlist->AddLine(p1tick, p2tick, color, tickwidth);

      std::string text = "-1";
      std::stringstream ss;

      ss << std::fixed << std::setprecision(2) << val;
      text = ss.str();

      ImVec2 tpos = ImVec2(
        cosf(angle) * (radius - tickheight) + (absToRel(center).x),
        sinf(angle) * (radius - tickheight) + (absToRel(center).y)
      );


      if (tpos.x > absToRel(center).x)
      {
        if (std::abs(tpos.x - absToRel(center).x) < 30.0f)
        {
          tpos.x -= ImGui::CalcTextSize(text.c_str()).x / 2.0f;
        } else {
          tpos.x -= ImGui::CalcTextSize(text.c_str()).x;
        }
      } else {
        if (std::abs(tpos.x - absToRel(center).x) < 30.0f)
        {
          tpos.x -= ImGui::CalcTextSize(text.c_str()).x / 2.0f;
        }
      }

      ImGui::SetCursorPos(tpos);
      ImGui::Text("%s", text.c_str());
      val += step;
    }

    prevpoint = actpoint;
  }
}