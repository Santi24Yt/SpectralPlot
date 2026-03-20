#pragma once

#include "cyElement.h"
#include <implot.h>
#include <string>
#include <vector>

class CySpectralPlot : public CyElement
{
  public:
    CySpectralPlot(std::string name, std::string ylabel, std::string xlabel);
    CYRETCODE update() override;
    void setData(std::vector<ImVec2> d);

  private:
    std::vector<ImVec2> data;
    std::string ylabel;
    std::string xlabel;

    // TODO: Full res colormap
    std::vector<ImColor> cols = {
      ImColor(0.7f, 0.7f, 0.7f, 1.0f),
      ImColor(1.0f, 0.0f, 0.0f, 1.0f),
      ImColor(1.0f, 0.6471f, 0.0f),
      ImColor(1.0f, 1.0f, 0.0f),
      ImColor(0.0f, 1.0f, 0.0f, 1.0f),
      ImColor(0.0f, 1.0f, 1.0f, 1.0f),
      ImColor(0.0f, 0.0f, 1.0f, 1.0f),
      ImColor(0.505f, 0.101f, 0.909f,1.0f),
      ImColor(0.5f, 0.0f, 1.0f, 1.0f),
      ImColor(0.5686f, 0.3216f, 1.0f, 1.0f)
    };
    std::vector<float> valcols = {
      380.0f,
      440.0f,
      495.0f,
      520.0f,
      555.0f,
      610.0f,
      645.0f,
      730.0f,
      790.0f,
    };
};