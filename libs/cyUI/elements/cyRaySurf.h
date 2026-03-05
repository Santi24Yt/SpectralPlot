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

    void initR3D();
    void lights();

    void loadSurf();
    void updateSurf();

    void setzdata(std::vector<std::vector<float>> data);

    void setzelem(int x, int y, float e);

  private:
    std::string ylabel;
    std::string xlabel;
    std::string zlabel;

    int xn = 50;
    int yn = 50;
    float zmax = 2048.0f;

    std::vector<std::vector<float>> zdata = std::vector<std::vector<float>>(
      yn,
      std::vector<float>(xn)
    );

    CYRETCODE prextra() override;
    CYRETCODE extra() override;

    raylib::RenderTexture view;
    raylib::Camera3D cam;

    raylib::Image image;
    unsigned char* imgmembuf;
    int imgmembufsiz = 0;
    R3D_Mesh surf;
    R3D_Material matSurf;

    bool once = false;
    bool datachange = false;
};