#include "cyRealtimePlot.h"
#include <imgui.h>
#include <implot.h>
#include <cmath>

CyRealtimePlot::CyRealtimePlot()
{

}

CyRealtimePlot::CyRealtimePlot(std::string yl, std::string xl, std::string tit)
{
  ylabel = yl;
  xlabel = xl;
  title = tit;
  data.AddPoint(0.0f, 0.0f);
}

CYRETCODE CyRealtimePlot::update()
{
  CYRETCODE r = CYRETCODE::OK;

  ImGui::SetNextWindowSize(ImVec2(270, 260));
  ImGui::Begin((title + " " + ylabel + "/" + xlabel).c_str());

  ImGui::SetNextItemWidth(-1);
  ImGui::SliderFloat("##Range",&range,1,30,"%.1f s");

  if (ImPlot::BeginPlot(("##"+title).c_str(), ImVec2(-1,180), ImPlotFlags_NoLegend | ImPlotFlags_NoBoxSelect | ImPlotFlags_NoFrame | ImPlotFlags_NoMouseText)) {
    ImPlot::SetupAxes(nullptr, nullptr, 0, 0);
    ImPlot::SetupAxisLimits(ImAxis_X1, lastx - range, lastx, ImGuiCond_Always);
    ImPlot::SetupAxisLimits(ImAxis_Y1,ymin - yspan*0.1f, !acdata ? 1.0f : (ymax + yspan*0.1f), ImGuiCond_Always);
    ImPlot::PlotShaded("", &data.Data[0].x, &data.Data[0].y, data.Data.size(), -INFINITY, 0, data.Offset, 2 * sizeof(float));
    ImPlot::EndPlot();
  }

  ImGui::TextColored(ImVec4(1.0f, 0.0f, 1.0f, 0.7f), "Max: %.3f ", ymax);
  ImGui::SameLine();
  ImGui::TextColored(ImVec4(0.0f, 1.0f, 1.0f, 0.7f), "Min: %.3f ", ymin);
  ImGui::SameLine();
  ImGui::TextColored(ImVec4(1.0f, 1.0f, 0.0f, 1.0f), "Act: %.4f", data.Data[data.Data.size()-1].y);

  ImGui::End();

  return r;
}

void CyRealtimePlot::addPoint(float x, float y)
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