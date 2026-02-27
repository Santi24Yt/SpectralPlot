#include "cyBar.h"
#include "cyRETCODE.h"
#include "imgui.h"

CyBar::CyBar(std::string tit, float v, bool log)
{
  title = tit;
  val = v;
  islog = log;
}

CYRETCODE CyBar::update()
{
  CYRETCODE r = CYRETCODE::OK;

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

  return r;
}

void CyBar::setMax(float m)
{
  max = m;
}

float CyBar::getMax()
{
  return max;
}

float CyBar::getVal()
{
  return val;
}
