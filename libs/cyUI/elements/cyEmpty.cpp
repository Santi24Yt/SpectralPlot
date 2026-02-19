#include "cyEmpty.h"
#include "imgui.h"

CyEmpty::CyEmpty()
{

}

CyEmpty::CyEmpty(std::string tit, ImVec2 pos)
{
  title = tit;
  iniPos = pos;
}

CYRETCODE CyEmpty::update()
{
  CYRETCODE r = CYRETCODE::OK;

  ImGui::SetNextWindowSize(ImVec2(607, 460), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowPos(iniPos, ImGuiCond_FirstUseEver);
  ImGui::Begin(title.c_str());

  ImGui::End();

  return r;
}

void CyEmpty::setPos(ImVec2 p)
{
  iniPos = p;
}