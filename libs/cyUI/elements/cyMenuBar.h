#pragma once

#include "cyElement.h"
#include <vector>
#include <serial_cpp/serial.h>

class CyMenubar : public CyElement
{
  public:
    CyMenubar();
    CYRETCODE update() override;
    void setDevices(std::vector<serial_cpp::PortInfo> devs);
    void setSerialP(serial_cpp::Serial* sp);

  private:
    std::vector<serial_cpp::PortInfo> devicesActive;
    int portcombosel = -1;
    bool isportsel = false;
    serial_cpp::Timeout serto = serial_cpp::Timeout::simpleTimeout(200);
    serial_cpp::Serial* serialp;
    std::string et;
    bool ee = false;
};