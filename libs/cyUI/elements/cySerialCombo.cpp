#include "cySerialCombo.h"
#include "cyRETCODE.h"
#include <serial_cpp/serial.h>
#include <exception>
#include <imgui.h>
#include <iostream>

CySerialCombo::CySerialCombo(std::string tit)
{
  title = tit;
}

void CySerialCombo::setDevices(std::vector<serial_cpp::PortInfo> devs)
{
  devicesActive = devs;
}

void CySerialCombo::setSerialPort(serial_cpp::Serial* sp)
{
  serialPort = sp;
}

CYRETCODE CySerialCombo::update()
{
  CYRETCODE r = CYRETCODE::OK;

  if (serialPort == nullptr) return r;

  ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
  ImGui::SetNextWindowSize(ImVec2(400, -1), ImGuiCond_Appearing);
  if (ImGui::BeginPopupModal("Error", NULL, ImGuiWindowFlags_AlwaysAutoResize))
  {
    ImGui::TextWrapped("%s", exceptext.c_str());

    if (ImGui::Button("OK"))
    {
      ImGui::CloseCurrentPopup();
      exceptexists = false;
      exceptext = "";
    }
    
    ImGui::EndPopup();
  }

  bool wasdisabled = false;

  if (!serialPort->isOpen())
  {
    if (!isPortSelected)
    {
      ImGui::BeginDisabled(true);
      wasdisabled = true;
    }

    if (ImGui::Button("Connect"))
    {
      try {
        serialPort->setPort(devicesActive[portComboSelection].port);
        serialPort->setBaudrate(115200);
        serialPort->setTimeout(serialTimeout);
        serialPort->open();
      } catch (std::exception &e) {
        ImGui::OpenPopup("Error");
        exceptexists = true;
        exceptext = std::string(e.what());
        std::cerr << e.what() << std::endl;
      }
    }

    if (wasdisabled)
    {
      ImGui::EndDisabled();
      wasdisabled = false;
    }
  } else {
    if (!isPortSelected || !serialPort->isOpen())
    {
      ImGui::BeginDisabled(true);
      wasdisabled = true;
    }

    if (ImGui::Button("Disconnect"))
    {
      serialPort->close();
    }

    if (wasdisabled)
    {
      ImGui::EndDisabled();
      wasdisabled = false;
    }
  }

  if (serialPort->isOpen())
  {
    ImGui::BeginDisabled(true);
    wasdisabled = true;
  }
  
  ImGui::SameLine();
  ImGui::SetNextItemWidth(350);
  if (ImGui::BeginCombo("##Port", 
    portComboSelection < 0 || portComboSelection > devicesActive.size() ? "None" : devicesActive[portComboSelection].port.c_str()))
  {
    int i = 0;
    for (serial_cpp::PortInfo pi : devicesActive)
    {
      if(ImGui::Selectable(pi.port.c_str()))
      {
        portComboSelection = i;
        isPortSelected = true;
        break;
      }
      i++;
    }

    ImGui::EndCombo();
  }
  
  ImGui::SameLine();
  if (ImGui::Button("Refresh"))
  {
    r = CYRETCODE::NO_PORTS;
    portComboSelection = -1;
    isPortSelected = false;
  }

  if (wasdisabled)
  {
    ImGui::EndDisabled();
    wasdisabled = false;
  }

  return r;
}