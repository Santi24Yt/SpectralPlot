#pragma once

#include "cyElement.h"
#include <cmath>
#include <implot.h>
#include <string>

// utility structure for realtime plot
struct RollingBuffer {
    float Span;
    float tot;
    float avg;
    int nmes;
    ImVector<ImVec2> Data;
    RollingBuffer() {
        Span = 1000.0f;
        Data.reserve(1000);
        tot  = 0.0f;
        avg = 0.0f;
        nmes = 0;
    }
    void AddPoint(float x, float y) {
        float xmod = fmodf(x, Span);
        if (!Data.empty() && xmod < Data.back().x)
            Data.shrink(0);
        if (nmes >= Span)
        {
            tot  = 0.0f;
            avg = 0.0f;
            nmes = 0;
        }
        Data.push_back(ImVec2(xmod, y));
        tot += y;
        avg = tot/Data.Size;
        nmes++;
    }
};

class CyRollPlot : public CyElement
{
  public:
    CyRollPlot();
    CyRollPlot(std::string ylabel, std::string xlabel, std::string title);
    CYRETCODE update() override;
    void addPoint(float x, float y);
    void setPos(ImVec2 p);

  private:
    RollingBuffer data;
    std::string ylabel;
    std::string xlabel;
    std::string title;
    float ymin = 0.0f;
    float ymax = 0.0f;
    float range = 1000.0f;
    float lastx = 0.0f;
    bool acdata = false;
    float yspan = std::abs((!acdata ? 1.0f : ymax) - ymin);
    ImVec2 iniPos = ImVec2(5, 375);
};