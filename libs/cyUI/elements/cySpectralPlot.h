#pragma once

#include "cyElement.h"
#include <implot.h>
#include <string>
#include <vector>

class CySpectralPlot : public CyElement
{
  public:
    CySpectralPlot();
    CySpectralPlot(std::string ylabel, std::string xlabel, std::string title);
    CYRETCODE update() override;
    void setPos(ImVec2 p);
    void setData(std::vector<ImVec2> d);

  private:
    std::vector<ImVec2> data;
    std::string ylabel;
    std::string xlabel;
    std::string title;
    ImVec2 iniPos = ImVec2(5, 375);
};