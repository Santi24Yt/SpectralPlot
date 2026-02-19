#pragma once

#include "cyElement.h"
#include <imgui.h>
#include <string>
#include <vector>

class CyGauge : public CyElement
{
  public:
    CyGauge(std::string name, std::string unit, bool small = false);
    CyGauge(std::string name, std::string unit, float vmin, float vmax, int ntick = 10, bool small = false);

    void setValMin(float vm);
    float getValMin();
    void setValMax(float vm);
    float getValMax();

    void setVal(float v);
    float getVal();

    void setNticks(int n);
    int getNticks();

    float getStep();

    void setUnit(std::string u);
    std::string getUnit();

    void setName(std::string n);
    std::string getName();

    void setColNum(ImColor c);
    void setColors(std::vector<ImColor> cs);
    void setColNeedle(ImColor c);
    void setColorVal(ImColor c);

  private:
    CYRETCODE update() override;

    float valmin = 0.0f;
    float valmax = 10.0f;
    float val = valmin;

    int nticks = 10;
    float step = (valmax-valmin)/(float)(nticks);

    std::string unit = "n/a";
    std::string name = "";

    ImColor colnum = ImColor(255, 255, 255);
    std::vector<ImColor> colors = {
      ImColor(0,0,255),
      ImColor(0,255,0),
      ImColor(255,255,0),
      ImColor(255,0,0)
    };

    int needlerad = 10;
    ImColor needlecolor = ImColor(255, 0, 0);

    ImColor valcolor = ImColor(255, 255, 0);

    // Medium
    float radiusnum = 90.0f;
    float thicknum = 5.0f;
    float radiuscol = 40.0f;
    float thickcol = 15.0f;
    
    float tickwidth = 3.0f;
    float tickheight = 10.0f;

    // Small
    // float radiusnum = 60.0f;
    // float thicknum = 3.0f;
    // float radiuscol = 15.0f;
    // float thickcol = 7.0f;
    
    // float tickwidth = 2.0f;
    // float tickheight = 8.0f;

    float _anglemin = 3.1415f * 0.75f;
    float _anglemax = 3.1415f * 2.25f;
    float _absangle = _anglemax - _anglemin;

    int _anim = 0;
};