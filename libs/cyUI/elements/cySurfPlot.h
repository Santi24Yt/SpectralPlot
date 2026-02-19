#pragma once

#include "cyElement.h"
#include <implot.h>
#include <string>
#include <vector>

class CySurfPlot : public CyElement
{
  public:
    CySurfPlot();
    CySurfPlot(std::string title, std::string ylabel, std::string xlabel, std::string zlabel);
    CYRETCODE update() override;
    void setPos(ImVec2 p);
    std::vector<float> xdata;
    std::vector<float> ydata;
    std::vector<float> zdata;

  private:
    std::string ylabel;
    std::string xlabel;
    std::string zlabel;
    std::string title;
    ImVec2 iniPos = ImVec2(622, 500);
    float xmax = 50.0f;
    float ymax = 50.0f;
};