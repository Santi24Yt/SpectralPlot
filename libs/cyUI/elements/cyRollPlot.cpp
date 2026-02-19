#include "cyRollPlot.h"
#include <imgui.h>
#include <implot.h>
#include <cmath>

CyRollPlot::CyRollPlot()
{

}

CyRollPlot::CyRollPlot(std::string yl, std::string xl, std::string tit)
{
  ylabel = yl;
  xlabel = xl;
  title = tit;
  data.AddPoint(0.0f, 0.0f);
}

CYRETCODE CyRollPlot::update()
{
  CYRETCODE r = CYRETCODE::OK;

  ImGui::SetNextWindowSize(ImVec2(607, 204), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowPos(iniPos, ImGuiCond_FirstUseEver);
  ImGui::Begin((title + " " + ylabel + "/" + xlabel).c_str());

  if (ImPlot::BeginPlot(("##"+title).c_str(), ImVec2(-1,-1), ImPlotFlags_NoLegend | ImPlotFlags_NoBoxSelect | ImPlotFlags_NoFrame)) {
    ImPlot::SetupAxes(nullptr, nullptr, ImPlotAxisFlags_Lock, ImPlotAxisFlags_Lock | ImPlotAxisFlags_Opposite);
    ImPlot::SetupAxisLimits(ImAxis_X1, 0, range, ImGuiCond_Always);
    ImPlot::SetupAxisLimits(ImAxis_Y1,0,2048);
    ImPlot::PlotLine("", &data.Data[0].x, &data.Data[0].y, data.Data.size(), 0, 0, 2 * sizeof(float));
    ImPlot::PlotText(std::to_string(data.avg).c_str(), 500, 1024);
    ImPlot::EndPlot();
  }

  ImGui::End();

  return r;
}

void CyRollPlot::addPoint(float x, float y)
{
  data.AddPoint(x, y);
  if (!acdata)
  {
    ymax = y;
    ymin = y-yspan*0.1f;
  }
  lastx = x;
  ymax = std::max(ymax, y);
  ymin = std::min(ymin, y);
  acdata = true;
  yspan = std::abs((!acdata ? 1.0f : ymax) - ymin);
}

void CyRollPlot::setPos(ImVec2 p)
{
  iniPos = p;
}