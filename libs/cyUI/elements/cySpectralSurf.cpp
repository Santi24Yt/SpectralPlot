#include "cySpectralSurf.h"
#include "imgui.h"
#include "implot.h"
#include "implot3d.h"

CySpectralSurfPlot::CySpectralSurfPlot()
{

}

CySpectralSurfPlot::CySpectralSurfPlot(std::string tit, std::string yl, std::string xl, std::string zl)
{
  ylabel = yl;
  xlabel = xl;
  zlabel = zl;
  title = tit;
}

CYRETCODE CySpectralSurfPlot::update()
{
  CYRETCODE r = CYRETCODE::OK;

  ImGui::SetNextWindowSize(ImVec2(607, 460), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowPos(iniPos, ImGuiCond_FirstUseEver);
  ImGui::Begin(title.c_str());

  ImGui::SetCursorPosX(10);
  
  ImPlot3D::PushStyleColor(ImPlot3DCol_FrameBg, 0x00000000);
  if (ImPlot3D::BeginPlot(("##"+title).c_str(), ImVec2(-1, -1), ImPlot3DFlags_NoTitle))
  {
    ImPlot3D::SetupAxesLimits(0, xmax, 0, ymax, 0, 2048);
    ImPlot3D::PushStyleVar(ImPlot3DStyleVar_FillAlpha, 0.7f);

    
    for (int i = 0; i < xdatas.size(); i++)
    {
      std::vector<float> xdata = xdatas[i];   
      std::vector<float> ydata = ydatas[i];   
      std::vector<float> zdata = zdatas[i];   
      if (xdata.size() > 1 && ydata.size() > 1 && zdata.size() > 1)
      {
        ImVec4 col = ImVec4(1.0f/xdatas.size()*i,1.0f,1.0f,1.0f);
        ImPlot3D::SetNextFillStyle(col);
        ImPlot3D::PlotSurface((std::to_string(i).c_str()), xdata.data(), ydata.data(), zdata.data(), 50, 50, 0.0, 0.0, ImPlot3DSurfaceFlags_NoMarkers | ImPlot3DSurfaceFlags_NoLines);
      }
    }
    ImPlot3D::PopStyleVar();
    ImPlot3D::EndPlot();
  }
  ImPlot3D::PopStyleColor();

  ImGui::End();

  return r;
}

void CySpectralSurfPlot::setPos(ImVec2 p)
{
  iniPos = p;
}