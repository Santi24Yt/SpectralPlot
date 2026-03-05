#include "cyElement.h"
#include "cyRETCODE.h"
#include "imgui.h"

CyElement::~CyElement() = default;

CyElement::CyElement()
{

}

CyElement::CyElement(std::string tit, ImVec2 iniPos, ImVec2 iniSize, ImGuiWindowFlags f)
{
  title = tit;
  initialPos = iniPos;
  initialSize = iniSize;
  flags = f;
}


CYRETCODE CyElement::render()
{
  CYRETCODE rpe = prextra();
  if (rpe != CYRETCODE::OK) return rpe;

  CYRETCODE ri = _init();
  if (ri != CYRETCODE::OK)
  {
    ImGui::End();
    return ri;
  }

  CYRETCODE re = extra();
  if (re != CYRETCODE::OK)
  {
    ImGui::End();
    return re;
  }

  CYRETCODE rp = _post();
  if (rp != CYRETCODE::OK) return rp;

  return CYRETCODE::OK;
}

CYRETCODE CyElement::_init()
{
  ImGui::SetNextWindowPos(initialPos, ImGuiCond_Once);
  ImGui::SetNextWindowSize(initialSize, ImGuiCond_Once);

  if (_pospending)
  {
    ImGui::SetNextWindowPos(pos);
    _pospending = false;
  }

  if (_sizepending)
  {
    ImGui::SetNextWindowSize(size);
    _sizepending = false;
  }

  if (ImGui::Begin(title.c_str(), nullptr, flags))
  {
    CYRETCODE ru = update();
    if (ru != CYRETCODE::OK) return ru;
  }

  return CYRETCODE::OK;
}

CYRETCODE CyElement::prextra()
{
  return CYRETCODE::OK;
}

CYRETCODE CyElement::extra()
{
  return CYRETCODE::OK;
}

CYRETCODE CyElement::_post()
{
  pos = ImGui::GetWindowPos();
  size = ImGui::GetWindowSize();
  ImGui::End();
  return  CYRETCODE::OK;
}

void CyElement::setInitialPos(ImVec2 p)
{
  initialPos = p;
}

ImVec2 CyElement::getInitialPos()
{
  return initialPos;
}

ImVec2 CyElement::getPos()
{
  return pos;
}

void CyElement::setPos(ImVec2 p)
{
  _pospending = true;
  pos = p;
}

void CyElement::setInitialSize(ImVec2 s)
{
  initialSize = s;
}

ImVec2 CyElement::getInitialSize()
{
  return initialSize;
}

ImVec2 CyElement::getSize()
{
  return size;
}

void CyElement::setSize(ImVec2 s)
{
  _sizepending = true;
  size = s;
}

void CyElement::setTitle(std::string t)
{
  title = t;
}

std::string CyElement::getTitle()
{
  return title;
}

void CyElement::setFlags(ImGuiWindowFlags f)
{
  flags = f;
}

void CyElement::reset()
{
  setPos(initialPos);
  setSize(initialSize);
}
