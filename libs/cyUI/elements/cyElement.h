#pragma once

#include "../cyRETCODE.h"

class CyElement
{
  public:
    virtual ~CyElement();
    virtual CYRETCODE update() = 0;
};