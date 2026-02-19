#include "cyMenuBar.h"
#include "cyRETCODE.h"
#include <serial_cpp/serial.h>
#include <exception>
#include <imgui.h>
#include <iostream>

CyMenubar::CyMenubar()
{
  
}

void CyMenubar::setDevices(std::vector<serial_cpp::PortInfo> devs)
{
  devicesActive = devs;
}

void CyMenubar::setSerialP(serial_cpp::Serial* sp)
{
  serialp = sp;
}

CYRETCODE CyMenubar::update()
{
  CYRETCODE r = CYRETCODE::OK;

  if (ImGui::BeginMainMenuBar())
  {
      bool wasdisabled = false;
      if (!isportsel || serialp->isOpen())
      {
        ImGui::BeginDisabled(true);
        wasdisabled = true;
      }

      if (ImGui::Button("Connect"))
      {
        try {
          serialp->setPort(devicesActive[portcombosel].port);
          serialp->setBaudrate(115200);
          serialp->setTimeout(serto);
          serialp->open();

          // std::string total = "";
          // while (serialp->available() > 0)
          // {
          //   std::string t;
          //   serialp->read(t);
          //   total += t;
          // }

          // std::cout << total << std::endl;

        } catch (std::exception &e) {
          ImGui::OpenPopup("Error");
          ee = true;
          et = std::string(e.what());
          std::cerr << e.what() << std::endl;
        }
      }

      ImGui::SetNextWindowPos(ImGui::GetMainViewport()->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
      ImGui::SetNextWindowSize(ImVec2(400, -1), ImGuiCond_Appearing);
      if (ImGui::BeginPopupModal("Error", NULL, ImGuiWindowFlags_AlwaysAutoResize))
      {
        ImGui::TextWrapped("%s", et.c_str());

        if (ImGui::Button("OK"))
        {
          ImGui::CloseCurrentPopup();
          ee = false;
          et = "";
        }
        
        ImGui::EndPopup();
      }

      if (wasdisabled)
      {
        ImGui::EndDisabled();
        wasdisabled = false;
      }

      if (serialp->isOpen())
      {
        ImGui::BeginDisabled(true);
        wasdisabled = true;
      }
      
      ImGui::SetNextItemWidth(600);
      if (ImGui::BeginCombo("Port", 
        portcombosel < 0 || portcombosel > devicesActive.size() ? "None" : devicesActive[portcombosel].port.c_str()))
      {
        int i = 0;
        for (serial_cpp::PortInfo pi : devicesActive)
        {
          if(ImGui::Selectable(pi.port.c_str()))
          {
            portcombosel = i;
            isportsel = true;
            break;
          }
          i++;
        }

        ImGui::EndCombo();
      }
      
      if (ImGui::Button("Refresh"))
      {
        r = CYRETCODE::NO_PORTS;
        portcombosel = -1;
        isportsel = false;
      }

      if (wasdisabled)
      {
        ImGui::EndDisabled();
        wasdisabled = false;
      }

      ImGui::SameLine();
      ImGui::Text("   - GRBL Device");

      ImGui::SameLine(ImGui::GetWindowWidth() - (ImGui::CalcTextSize("Reset").x * 2 + ImGui::CalcTextSize("Disconnect").x));
      
      if (!isportsel || !serialp->isOpen())
      {
        ImGui::BeginDisabled(true);
        wasdisabled = true;
      }

      if (ImGui::Button("Disconnect"))
      {
        serialp->close();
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
        }
        ImGui::MenuItem("No");

        ImGui::EndMenu();
      }

      ImGui::EndMainMenuBar();
  }

  return r;
}