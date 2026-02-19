#pragma once

#include "RenderTexture.hpp"
#include "cyElement.h"
#include "cyRETCODE.h"
#include <imgui.h>
#include <raylib-cpp.hpp>
#include <raylib.h>

class Cy3DView : public CyElement
{
  public:
    Cy3DView(std::string name);
    void loadModels();

  private:
    CYRETCODE update() override;
    raylib::RenderTexture view;
    raylib::Camera3D cam;
    CYRETCODE prextra() override;
    CYRETCODE extra() override;
    raylib::Model model;
    raylib::Shader shader;
};