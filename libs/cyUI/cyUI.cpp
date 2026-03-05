#include "cyUI.h"
#include "elements/cy3DView.h"
#include "elements/cyElement.h"
#include "elements/cyEmpty.h"
#include "elements/cyGauge.h"
#include "elements/cyRollPlot.h"
#include "elements/cySerialMenuBar.h"
#include "elements/cyRealtimePlot.h"
#include "elements/cySpectralPlot.h"
#include <imgui.h>
#include <serial_cpp/serial.h>

CyUI::CyUI()
{
  menubar = CySerialMenubar();
}

std::vector<CYRETCODE> CyUI::updateAll()
{
  std::vector<CYRETCODE> rs;
  rs.push_back(menubar.render());
  for (auto& e : elements)
  {
    rs.push_back(e.second->render());
  }
  return rs;
}

void CyUI::addElement(std::string name, CyElement* ce)
{
  elements[name] = ce;
}

CyElement* CyUI::getElement(std::string name)
{
  return elements[name];
}

CyRealtimePlot* CyUI::getRTPlot(std::string name)
{
  return dynamic_cast<CyRealtimePlot*>(elements[name]);
}

CyGauge* CyUI::getGauge(std::string name)
{
  return dynamic_cast<CyGauge*>(elements[name]);
}

Cy3DView* CyUI::get3DView(std::string name)
{
  return dynamic_cast<Cy3DView*>(elements[name]);
}

CyBar* CyUI::getBar(std::string name)
{
  return dynamic_cast<CyBar*>(elements[name]);
}

CyRollPlot* CyUI::getRollPlot(std::string name)
{
  return dynamic_cast<CyRollPlot*>(elements[name]);
}

CySpectralPlot* CyUI::getSpectralPlot(std::string name)
{
  return dynamic_cast<CySpectralPlot*>(elements[name]);
}

CyEmpty* CyUI::getEmpty(std::string name)
{
  return dynamic_cast<CyEmpty*>(elements[name]);
}


CyRaySurf* CyUI::getSurf(std::string name)
{
  return dynamic_cast<CyRaySurf*>(elements[name]);
}

CySpectralRaySurf* CyUI::getSpectralSurf(std::string name)
{
  return dynamic_cast<CySpectralRaySurf*>(elements[name]);
}

void CyUI::resetAll()
{
  for (auto e : elements)
  {
    e.second->reset();
  }
}
