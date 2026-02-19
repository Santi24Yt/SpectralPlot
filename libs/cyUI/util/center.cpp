#include "center.h"

ImVec2 windowCenter()
{
  ImVec2 wpos = ImGui::GetWindowPos();
  ImVec2 wsize = ImGui::GetWindowSize();

  ImVec2 wcenter;
  wcenter.x = wpos.x + (wsize.x / 2.0f);
  wcenter.y = wpos.y + (wsize.y / 2.0f);

  return wcenter;
}

ImVec2 _windowRelativeCenter()
{
  ImVec2 wsize = ImGui::GetWindowSize();

  ImVec2 wcenter;
  wcenter.x = wsize.x / 2.0f;
  wcenter.y = wsize.y / 2.0f;

  return wcenter;
}

ImVec2 absToRel(ImVec2 abs)
{
  ImVec2 wpos = ImGui::GetWindowPos();

  ImVec2 wcenter = ImVec2(
    abs.x - wpos.x,
    abs.y - wpos.y
  );

  return wcenter;
}