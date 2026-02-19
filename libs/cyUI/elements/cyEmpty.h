#pragma once

#include "cyElement.h"
#include <implot.h>
#include <string>

class CyEmpty : public CyElement
{
  public:
    CyEmpty();
    CyEmpty(std::string title, ImVec2 pos);
    CYRETCODE update() override;
    void setPos(ImVec2 p);

  private:
    std::string title;
    ImVec2 iniPos = ImVec2(5, 375);
};