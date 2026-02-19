#include "cyUI.h"
// #include "elements/cyElement.h"
#include "elements/cyMenuBar.h"
#include "elements/cyRealtimePlot.h"
#include "imgui.h"
#include "serial_cpp/serial.h"
// #include <memory>

CyUI::CyUI()
{
  menubar = CyMenubar();
  // elements.push_back(std::make_unique<CyMenubar>());
  vel.setMax(120.0f);
  spectr.setPos(ImVec2(5, 585));
}

CYRETCODE CyUI::update()
{
  CYRETCODE r = CYRETCODE::OK;
  if (portsInfo.size() <= 1 && !noPortsCont)
  {
    ImGui::OpenPopup("Warning");
  }

  if (ImGui::BeginPopupModal("Warning", NULL, ImGuiWindowFlags_AlwaysAutoResize))
  {
    ImGui::Text("No active serial devices detected\nContinue?");

    if (ImGui::Button("OK"))
    {
      noPortsCont = true;
      ImGui::CloseCurrentPopup();
    }
    
    ImGui::SameLine();
    if (ImGui::Button("Re-Scan"))
    {
      r = CYRETCODE::NO_PORTS;
      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }

  return r;
}

std::vector<CYRETCODE> CyUI::updateAll()
{
  std::vector<CYRETCODE> rs;
  rs.push_back(update());
  // for (auto& e : elements)
  // {
  //   rs.push_back(e->update());
  // }
  rs.push_back(menubar.update());
  rs.push_back(umpp.update());
  rs.push_back(npixx.update());
  rs.push_back(npixy.update());
  rs.push_back(vel.update());
  rs.push_back(intens.update());
  rs.push_back(spectr.update());
  rs.push_back(temp.update());
  // if (nf % 10 == 0)
  // {
    rs.push_back(surf.update());
    rs.push_back(specsurf.update());
  //   nf = 1;
  // }
  // nf++;
  rs.push_back(quant.update());
  return rs;
}

void CyUI::setSerialDevicesInfo(std::vector<serial_cpp::PortInfo> ports)
{
  portsInfo = ports;
  serial_cpp::PortInfo demop;
  demop.port = "demo";
  demop.description = "Demo";
  demop.hardware_id = "n/a";
  portsInfo.push_back(demop);
  menubar.setDevices(portsInfo);
}

void CyUI::setSerialP(serial_cpp::Serial* sp)
{
  serialp = sp;
  menubar.setSerialP(sp);
}