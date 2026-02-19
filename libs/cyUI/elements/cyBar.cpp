#include "cyBar.h"
#include "cyRETCODE.h"
#include "imgui.h"

CyBar::CyBar(std::string tit, ImVec2 inpos, ImVec2 insiz, float v, bool log)
{
  title = tit;
  iniPos = inpos;
  iniSiz = insiz;
  val = v;
  islog = log;
}

CYRETCODE CyBar::update()
{
  CYRETCODE r = CYRETCODE::OK;

  ImGui::SetNextWindowPos(iniPos, ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(iniSiz, ImGuiCond_FirstUseEver);
  ImGui::Begin(title.c_str());

  ImGui::PushItemWidth(-1.0f);
  ImGuiSliderFlags flags = ImGuiSliderFlags_AlwaysClamp;
  if (islog)
  {
    flags |= ImGuiSliderFlags_Logarithmic;
  }
  ImGui::SliderFloat(("##slider"+title).c_str(), &val, 0.0f, max, "%.1f", flags);
  ImGui::PopItemWidth();
  if (islog)
  {
    ImGui::SetItemTooltip("Logarithmic scale, Ctrl+Click to set value");
  } else {
    ImGui::SetItemTooltip("Ctrl+Click to set value");
  }

  ImGui::End();

  return r;
}

void CyBar::setMax(float m)
{
  max = m;
}