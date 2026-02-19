#pragma once

#include "cyElement.h"
#include <imgui.h>
#include <string>
#include <vector>

class CyGauge : public CyElement
{
  public:
    CyGauge();
    CyGauge(std::string name);
    CYRETCODE update() override;

    void setVal(float v);

  private:
    float val = 0.0f;
    float valmin = 0.0f;
    float valmax = 10.0f;

    int nticks = 10;
    float step = (valmax-valmin)/(float)(nticks);

    std::string unit = "n/a";
    std::string title = "";

    ImColor colnum = ImColor(255, 255, 255);
    std::vector<ImColor> colors = {
      ImColor(0,0,255),
      ImColor(0,255,0),
      ImColor(255,255,0),
      ImColor(255,0,0)
    };

    float radiusnum = 90.0f;
    float thicknum = 5.0f;
    float radiuscol = 40.0f;
    float thickcol = 15.0f;
    
    float tickwidth = 3.0f;
    float tickheight = 10.0f;


  float _anglemin = 3.1415f * 0.75f;
  float _anglemax = 3.1415f * 2.25f;
  float _absangle = _anglemax - _anglemin;
};