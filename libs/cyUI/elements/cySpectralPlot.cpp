#include "cySpectralPlot.h"
#include "imgui.h"
#include "implot.h"

CySpectralPlot::CySpectralPlot()
{

}

CySpectralPlot::CySpectralPlot(std::string yl, std::string xl, std::string tit)
{
  ylabel = yl;
  xlabel = xl;
  title = tit;
  data.reserve(2048);
}

ImColor lerp2color(ImColor c1, ImColor c2, float fact)
{
  return ImColor(
    (1.0f - fact)*c1.Value.x  +  fact*c2.Value.x,
    (1.0f - fact)*c1.Value.y  +  fact*c2.Value.y,
    (1.0f - fact)*c1.Value.z  +  fact*c2.Value.z,
    (1.0f - fact)*c1.Value.w  +  fact*c2.Value.w
  );
}

ImColor lightcolor(float x)
{
  if (x <= 380.0f)
  {
    return ImColor(0.7f, 0.7f, 0.7f, 1.0f);
  }

  if (x <= 440.0f)
  {
    float r = (x - 380.0f) / (440.0f - 380.0f);
    return lerp2color(ImColor(0.7f, 0.7f, 0.7f, 1.0f), ImColor(1.0f, 0.0f, 0.0f, 1.0f), r);
  }

  if (x <= 555.0f)
  {
    float r = (x - 440.0f) / (555.0f - 440.0f);
    return lerp2color(ImColor(1.0f, 0.0f, 0.0f, 1.0f), ImColor(0.0f, 1.0f, 0.0f, 1.0f), r);
  }

  if (x <= 670.0f)
  {
    float r = (x - 555.0f) / (670.0f - 555.0f);
    return lerp2color(ImColor(0.0f, 1.0f, 0.0f, 1.0f), ImColor(0.0f, 0.0f, 1.0f, 1.0f), r);
  }

  if (x <= 750.0f)
  {
    float r = (x - 670.0f) / (750.0f - 670.0f);
    return lerp2color(ImColor(0.0f, 0.0f, 1.0f, 1.0f), ImVec4(0.505f, 0.101f, 0.909f,1.0f), r);
  }

  return ImColor(0.505f, 0.101f, 0.909f, 1.0f);
}

CYRETCODE CySpectralPlot::update()
{
  CYRETCODE r = CYRETCODE::OK;

  ImGui::SetNextWindowSize(ImVec2(607, 308), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowPos(iniPos, ImGuiCond_FirstUseEver);
  ImGui::Begin((title + " " + ylabel + "/" + xlabel).c_str());

  ImGui::SetCursorPosX(25);
  if (ImPlot::BeginPlot(("##"+title).c_str(), ImVec2(ImGui::GetWindowWidth()-50,-1), ImPlotFlags_NoLegend | ImPlotFlags_NoBoxSelect | ImPlotFlags_NoFrame))
  {
    ImPlot::SetupAxes(nullptr, nullptr, ImPlotAxisFlags_Lock, ImPlotAxisFlags_Lock | ImPlotAxisFlags_Opposite | ImPlotAxisFlags_NoTickLabels);
    ImPlot::SetupAxisLimits(ImAxis_X1, 285, 1500, ImGuiCond_Always);
    ImPlot::SetupAxisLimits(ImAxis_Y1,0,65536);
    ImPlot::SetupAxisScale(ImAxis_X1, ImPlotScale_Log10);
    double xticks[] = {285, 440, 555, 670, 1500};
    const char* xlab[] = {"285", "440", "555", "670", "1.5k"};
    // TODO: Report bug with keep_default labels
    ImPlot::SetupAxisTicks(ImAxis_X1, xticks, 5, xlab, false);
    
    ImPlot::PushStyleColor(ImPlotCol_InlayText, ImVec4(1,0,0,1));
    ImPlot::PlotText("R", 440, 60536, ImVec2(0,0));
    ImPlot::PushStyleColor(ImPlotCol_InlayText, ImVec4(0,1,0,1));
    ImPlot::PlotText("G", 555, 60536, ImVec2(0,0));
    ImPlot::PushStyleColor(ImPlotCol_InlayText, ImVec4(0,0,1,1));
    ImPlot::PlotText("B", 670, 60536, ImVec2(0,0));
    ImPlot::PushStyleColor(ImPlotCol_InlayText, ImVec4(0.7,0.7,0.7,1));
    ImPlot::PlotText("IR", 380, 60536, ImVec2(0,0));
    ImPlot::PushStyleColor(ImPlotCol_InlayText, ImVec4(0.505, 0.101, 0.909,1));
    ImPlot::PlotText("UV", 750, 60536, ImVec2(0,0));
    ImPlot::PopStyleColor(5);
    
    if (data.size() > 1)
    {
      // ImPlot::SetNextLineStyle(ImVec4(1,0,1,1));
      // ImPlot::PushStyleVar(ImPlotStyleVar_FillAlpha, 0.25f);
      // ImPlot::PlotLine("", &data[0].x, &data[0].y, data.size(), ImPlotLineFlags_Shaded, 0, 2 * sizeof(float));
      // ImPlot::PopStyleVar();

      ImPlot::PushStyleVar(ImPlotStyleVar_FillAlpha, 0.25f);
      // for (int i = 0; i < 2048-1; i+=1)
      // {
      //   // ImPlot::SetNextLineStyle(lightcolor(data[i].x));
      //   ImPlot::PlotLine("", &data[i].x, &data[i].y, 2, ImPlotLineFlags_Shaded, 0, 2 * sizeof(float));
      // }
      ImPlot::PlotLine("", &data[0].x, &data[0].y, data.size(), ImPlotLineFlags_Shaded, 0, 2 * sizeof(float));
      ImPlot::PopStyleVar();
    }
    ImPlot::EndPlot();
  }

  ImGui::End();

  return r;
}

void CySpectralPlot::setPos(ImVec2 p)
{
  iniPos = p;
}

void CySpectralPlot::setData(std::vector<ImVec2> d)
{
  if (d.size() == 2048)
    data = d;
}