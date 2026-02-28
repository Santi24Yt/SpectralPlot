#pragma once

#include "cyElement.h"
#include <implot.h>
#include <raylib.h>
#include <raylib-cpp.hpp>
#include <string>
#include <vector>
#include <r3d/r3d.h>

class CyRaySurf : public CyElement
{
  public:
    CyRaySurf(std::string title, std::string ylabel, std::string xlabel, std::string zlabel, ImVec2 iniSiz = ImVec2(400, 400));
    CYRETCODE update() override;
    std::vector<float> xdata;
    std::vector<float> ydata;
    std::vector<float> zdata;
    void loadSurf();

  private:
    std::string ylabel;
    std::string xlabel;
    std::string zlabel;

    float xmax = 50.0f;
    float ymax = 50.0f;

    raylib::RenderTexture view;
    raylib::Camera3D cam;
    CYRETCODE prextra() override;
    CYRETCODE extra() override;
    Model model;
    Texture2D texture;
    Shader shader;
    Mesh mesh;

    R3D_Mesh cube;
    R3D_Material matCube;
    R3D_Mesh plane;
    R3D_Material matPlane;
    R3D_Mesh sphere;
    R3D_Material matSphere;
    Camera3D camera;
};