#pragma once

#include <vector>
// #include <memory>
#include "cyRETCODE.h"
// #include "elements/cyElement.h"
#include "elements/cyBar.h"
#include "elements/cyEmpty.h"
#include "elements/cyMenuBar.h"
#include "elements/cyRollPlot.h"
#include "elements/cySpectralPlot.h"
#include "elements/cySpectralSurf.h"
#include "elements/cySurfPlot.h"
#include "imgui.h"
#include "serial_cpp/serial.h"

class CyUI
{
  public:
    CyUI();

    CyMenubar menubar;
    CyBar npixx{"# pixeles x", ImVec2(5, 35), ImVec2(607, -1), 50.0f, false};
    CyBar npixy{"# pixeles y", ImVec2(5, 120), ImVec2(607, -1), 50.0f, false};
    CyBar umpp{"µm/pixel", ImVec2(5, 205), ImVec2(607, -1), 50.0f, true};
    CyBar vel{"feedrate mm/s", ImVec2(5, 290), ImVec2(607, -1), 80.0f, false};
    CyRollPlot intens{"", "", "Intensity average"};
    CySpectralPlot spectr{"", "THz", "Spectrogram"};
    CyEmpty temp{"Temp", ImVec2(622, 35)};
    CySurfPlot surf{"Laser level", "y", "x", ""};
    CySpectralSurfPlot specsurf{"Spectral surf", "y", "x", ""};
    CyBar quant{"n freq", ImVec2(1239, 415), ImVec2(607, -1), 5.0f, true};

    CYRETCODE update();
    std::vector<CYRETCODE> updateAll();

    void setSerialDevicesInfo(std::vector<serial_cpp::PortInfo> ports);
    void setSerialP(serial_cpp::Serial* serialp);

  private:
    // std::vector<std::unique_ptr<CyElement>> elements;
    std::vector<serial_cpp::PortInfo> portsInfo;
    bool noPortsCont = false;
    serial_cpp::Serial* serialp;
    int nf = 0;
};