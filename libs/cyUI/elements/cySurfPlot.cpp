#include "cySurfPlot.h"
#include "imgui.h"
#include "implot.h"
#include "implot3d.h"

CySurfPlot::CySurfPlot()
{

}

CySurfPlot::CySurfPlot(std::string tit, std::string yl, std::string xl, std::string zl)
{
  ylabel = yl;
  xlabel = xl;
  zlabel = zl;
  title = tit;
}

CYRETCODE CySurfPlot::update()
{
  CYRETCODE r = CYRETCODE::OK;

  ImGui::SetNextWindowSize(ImVec2(607, 460), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowPos(iniPos, ImGuiCond_FirstUseEver);
  ImGui::Begin(title.c_str());

  ImGui::SetCursorPosX(10);
  
  ImPlot3D::PushColormap("Greys");
  ImPlot3D::PushStyleColor(ImPlot3DCol_FrameBg, 0x00000000);
  if (ImPlot3D::BeginPlot(("##"+title).c_str(), ImVec2(-1, -1), ImPlot3DFlags_NoTitle | ImPlot3DFlags_NoLegend))
  {
    ImPlot3D::SetupAxesLimits(0, xmax, 0, ymax, 0, 2048);
    ImPlot3D::PushStyleVar(ImPlot3DStyleVar_FillAlpha, 0.7f);

    if (xdata.size() > 1 && ydata.size() > 1 && zdata.size() > 1)
    {
      ImPlot3D::PlotSurface("", xdata.data(), ydata.data(), zdata.data(), 50, 50, 0.0, 0.0, ImPlot3DSurfaceFlags_NoMarkers | ImPlot3DSurfaceFlags_NoLines);
    }

    ImPlot3D::PopStyleVar();
    ImPlot3D::EndPlot();
  }
  ImPlot3D::PopColormap();
  ImPlot3D::PopStyleColor();

  ImGui::End();

  return r;
}

void CySurfPlot::setPos(ImVec2 p)
{
  iniPos = p;
}