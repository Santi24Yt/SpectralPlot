#pragma once

#include <vector>
#include <unordered_map>
#include "cyRETCODE.h"
#include "elements/cyElement.h"
#include "elements/cyBar.h"
#include "elements/cyRollPlot.h"
#include "elements/cySpectralPlot.h"
#include "elements/cyEmpty.h"
#include "elements/cySpectralRaySurf.h"
#include "elements/cySerialCombo.h"
#include "elements/cyRaySurf.h"
#include "elements/cyGauge.h"
#include "elements/cySerialMenuBar.h"
#include "elements/cyRealtimePlot.h"
#include "elements/cy3DView.h"

class CyUI
{
  public:
    CyUI();

    CySerialMenubar menubar;

    std::vector<CYRETCODE> updateAll();

    void addElement(std::string name, CyElement* ce);

    CyElement* getElement(std::string name);
    CyRealtimePlot* getRTPlot(std::string name);
    CyGauge* getGauge(std::string name);
    Cy3DView* get3DView(std::string name);
    CyBar* getBar(std::string name);
    CyRollPlot* getRollPlot(std::string name);
    CySpectralPlot* getSpectralPlot(std::string name);
    CyEmpty* getEmpty(std::string name);

    CyRaySurf* getSurf(std::string name);
    CySpectralRaySurf* getSpectralSurf(std::string name);

    void resetAll();

  private:
    std::unordered_map<std::string, CyElement*> elements;
};