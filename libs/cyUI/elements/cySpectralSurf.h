#pragma once

#include "cyElement.h"
#include <implot.h>
#include <string>
#include <vector>

class CySpectralSurfPlot : public CyElement
{
  public:
    CySpectralSurfPlot();
    CySpectralSurfPlot(std::string title, std::string ylabel, std::string xlabel, std::string zlabel);
    CYRETCODE update() override;
    void setPos(ImVec2 p);
    std::vector<std::vector<float>> xdatas;
    std::vector<std::vector<float>> ydatas;
    std::vector<std::vector<float>> zdatas;

  private:
    std::string ylabel;
    std::string xlabel;
    std::string zlabel;
    std::string title;
    ImVec2 iniPos = ImVec2(1239, 500);
    float xmax = 50.0f;
    float ymax = 50.0f;
};