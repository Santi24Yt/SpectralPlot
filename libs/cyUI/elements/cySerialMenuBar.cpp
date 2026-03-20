#include "cySerialMenuBar.h"
#include "cyRETCODE.h"
#include <serial_cpp/serial.h>
#include <exception>
#include <imgui.h>
#include <iostream>

CySerialMenubar::CySerialMenubar()
{
  
}

void CySerialMenubar::setDevices(std::vector<serial_cpp::PortInfo> devs)
{
  devicesActive = devs;
}

void CySerialMenubar::setSerialPort(serial_cpp::Serial* sp)
{
  serialPort = sp;
}

CYRETCODE CySerialMenubar::render()
{
  return update();
}

CYRETCODE CySerialMenubar::update()
{
  CYRETCODE r = CYRETCODE::OK;

  if (devicesActive.size() <= 1 && !noPortsCont)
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

  if (ImGui::BeginMainMenuBar())
  {
      bool wasdisabled = false;
      if (!isPortSelected || serialPort->isOpen())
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

      if (wasdisabled)
      {
        ImGui::EndDisabled();
        wasdisabled = false;
      }

      if (serialPort->isOpen())
      {
        ImGui::BeginDisabled(true);
        wasdisabled = true;
      }
      
      if (ImGui::BeginCombo("Port", 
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

      ImGui::SameLine(ImGui::GetWindowWidth() - (ImGui::CalcTextSize("Reset").x + ImGui::CalcTextSize("Disconnect").x * 2));
      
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
      
      if (ImGui::BeginMenu("Reset"))
      {
        if (ImGui::MenuItem("Yes"))
        {
          std::cout << "Reseting\n";
          r = CYRETCODE::RESETALL;
        }
        ImGui::MenuItem("No");

        ImGui::EndMenu();
      }

      ImGui::EndMainMenuBar();
  }

  return r;
}