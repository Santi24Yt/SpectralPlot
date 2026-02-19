#pragma once

#include "cyElement.h"
#include <imgui.h>
#include <string>

class CyBar : public CyElement
{
  public:
    CyBar();
    CyBar(std::string title, ImVec2 iniPos, ImVec2 iniSiz, float val, bool log = false);
    CYRETCODE update() override;
    void setMax(float m);
    float val = 1.0f;

  private:
    std::string title;
    ImVec2 iniPos;
    ImVec2 iniSiz;
    float max = 10000.0f;
    bool islog = false;
};