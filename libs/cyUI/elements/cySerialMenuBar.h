#pragma once

#include "cyElement.h"
#include <vector>
#include <serial_cpp/serial.h>

class CySerialMenubar : public CyElement
{
  public:
    CySerialMenubar();
    CYRETCODE render();

    void setDevices(std::vector<serial_cpp::PortInfo> devs);
    void setSerialPort(serial_cpp::Serial* sp);

  private:
    CYRETCODE update() override;

    std::vector<serial_cpp::PortInfo> devicesActive;
    bool noPortsCont = false;

    int portComboSelection = -1;
    bool isPortSelected = false;

    serial_cpp::Timeout serialTimeout = serial_cpp::Timeout::simpleTimeout(200);
    serial_cpp::Serial* serialPort;

    std::string exceptext;
    bool exceptexists = false;
};