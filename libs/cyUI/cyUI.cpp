#include "cyUI.h"
#include "elements/cy3DView.h"
#include "elements/cyElement.h"
#include "elements/cyGauge.h"
#include "elements/cySerialMenuBar.h"
#include "elements/cyRealtimePlot.h"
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
