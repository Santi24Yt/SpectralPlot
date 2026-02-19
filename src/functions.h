#pragma once

#include <memory>
#include <raylib-cpp.hpp>
#include <rlImGui.h>
#include <imgui.h>
#include <implot.h>
#include <vector>
#include <serial_cpp/serial.h>

using namespace serial_cpp;

typedef std::shared_ptr<raylib::Window> Winp;

Winp createWindow(int w, int h, std::string title, int fps, unsigned int flags = 0);
void startFrame(Winp win);
void endFrame(Winp win);
void closeWindow(Winp win);

std::vector<PortInfo> getSerialDevicesInfo();