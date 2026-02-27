#include "functions.h"
#include "implot3d.h"

Winp createWindow(int w, int h, std::string title, int fps, unsigned int flags)
{
  Winp window = std::make_shared<raylib::Window>(w, h, title, flags);
  window->SetMinSize(w, h);
  window->SetTargetFPS(fps);
  window->SetExitKey(KEY_NULL);

  rlImGuiSetup(true);

  ImGuiIO& io = ImGui::GetIO();
  io.FontGlobalScale = 2.0f;
  ImFontConfig config;
  config.OversampleH = 2;
  config.OversampleV = 2;
  io.Fonts->AddFontDefault(&config);
  io.Fonts->Build();

  ImPlot::CreateContext();
  ImPlot3D::CreateContext();

  return  window;
}

void startFrame(Winp win)
{
  win->BeginDrawing();
  win->ClearBackground(raylib::Color::Black());
  rlImGuiBegin();
}

void endFrame(Winp win)
{
  rlImGuiEnd();
  win->EndDrawing();
}

void closeWindow(Winp win)
{
  ImPlot::DestroyContext();
  ImPlot3D::DestroyContext();
  rlImGuiShutdown();
  win->Close();
}

std::vector<PortInfo> getSerialDevicesInfo()
{
  std::vector<PortInfo> devicesFound = list_ports();
  std::vector<PortInfo> devicesActive;

  for (PortInfo d : devicesFound)
  {
    if (d.hardware_id != "n/a" ||
        d.description.find("SIM") != d.description.npos ||
        d.description.find("ACM") != d.description.npos ||
        d.description.find("USB") != d.description.npos
      )
    {
      devicesActive.push_back(d);
    }
  }

  return devicesActive;
}