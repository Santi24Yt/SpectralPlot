#pragma once

#include "cyElement.h"
#include <implot.h>
#include <string>

struct ScrollingBuffer {
    int MaxSize;
    int Offset;
    ImVector<ImVec2> Data;
    ScrollingBuffer(int max_size = 2000) {
        MaxSize = max_size;
        Offset  = 0;
        Data.reserve(MaxSize);
    }
    void AddPoint(float x, float y) {
        if (Data.size() < MaxSize)
            Data.push_back(ImVec2(x,y));
        else {
            Data[Offset] = ImVec2(x,y);
            Offset =  (Offset + 1) % MaxSize;
        }
    }
    void Erase() {
        if (Data.size() > 0) {
            Data.shrink(0);
            Offset  = 0;
        }
    }
};

class CyRealtimePlot : public CyElement
{
  public:
    CyRealtimePlot();
    CyRealtimePlot(std::string ylabel, std::string xlabel, std::string title);
    CYRETCODE update() override;
    void addPoint(float x, float y);

  private:
    ScrollingBuffer data;
    std::string ylabel;
    std::string xlabel;
    std::string title;
    float ymin = 0.0f;
    float ymax = 0.0f;
    float range = 10.0f;
    float lastx = 0.0f;
    bool acdata = false;
    float yspan = std::abs((!acdata ? 1.0f : ymax) - ymin);
};