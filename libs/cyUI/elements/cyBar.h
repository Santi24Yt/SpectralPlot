#pragma once

#include "cyElement.h"
#include <imgui.h>
#include <string>

class CyBar : public CyElement
{
  public:
    CyBar(std::string tit, float val, bool log = false);
    CYRETCODE update() override;
    void setMax(float m);
    float getMax();
    float getVal();

  private:
    float val = 1.0f;
    float max = 10000.0f;
    bool islog = false;
};