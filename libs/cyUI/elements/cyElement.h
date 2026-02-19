#pragma once

#include "../cyRETCODE.h"
#include <imgui.h>
#include <string>

class CyElement
{
  public:
    CyElement();
    CyElement(std::string tit, ImVec2 iniPos = ImVec2(5, 25), ImVec2 iniSize = ImVec2(-1, -1), ImGuiWindowFlags f = ImGuiWindowFlags_None);
    virtual ~CyElement();

    CYRETCODE render();

    void setInitialPos(ImVec2 p);
    ImVec2 getInitialPos();
    ImVec2 getPos();
    void setPos(ImVec2 p);

    void setInitialSize(ImVec2 s);
    ImVec2 getInitialSize();
    ImVec2 getSize();
    void setSize(ImVec2 s);

    void setTitle(std::string t);
    std::string getTitle();

    void setFlags(ImGuiWindowFlags f);

  protected:
    ImVec2 initialPos = ImVec2(5, 25);
    ImVec2 initialSize = ImVec2(-1, -1);
    std::string title = "Element"+std::to_string((unsigned long long)this);
    ImVec2 pos = initialPos;
    ImVec2 size = initialSize;

    ImGuiWindowFlags flags = ImGuiWindowFlags_None;

    bool _pospending = false;
    bool _sizepending = false;

  private:
    CYRETCODE _init();
    virtual CYRETCODE prextra();
    virtual CYRETCODE update() = 0;
    virtual CYRETCODE extra();
    CYRETCODE _post();

    CYRETCODE reset();

};