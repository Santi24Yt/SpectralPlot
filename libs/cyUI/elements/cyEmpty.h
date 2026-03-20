#pragma once

#include "cyElement.h"
#include <implot.h>
#include <string>

class CyEmpty : public CyElement
{
  public:
    CyEmpty(std::string title);
    CYRETCODE update() override;

  private:
    
};