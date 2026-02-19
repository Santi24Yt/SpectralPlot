#include "text.h"

void centeredText(std::string text, ImVec2 pos, ImColor col)
{
  ImVec2 txtsize = ImGui::CalcTextSize(text.c_str());
  ImVec2 txtpos = ImVec2(
    pos.x - txtsize.x/2,
    pos.y - txtsize.y/2
  );

  ImGui::SetCursorPos(txtpos);
  ImGui::TextColored(col, "%s", text.c_str());
}