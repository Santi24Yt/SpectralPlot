#pragma once

#include "cyElement.h"
#include <implot.h>
#include <raylib.h>
#include <raylib-cpp.hpp>
#include <string>
#include <vector>
#include <r3d/r3d.h>

class CySpectralRaySurf : public CyElement
{
  public:
    CySpectralRaySurf(std::string title, std::string ylabel, std::string xlabel, std::string zlabel, ImVec2 iniSiz = ImVec2(400, 400));
    CYRETCODE update() override;
    std::vector<std::vector<float>> xdatas;
    std::vector<std::vector<float>> ydatas;
    std::vector<std::vector<float>> zdatas;
    void loadSurf();

  private:
    std::string ylabel;
    std::string xlabel;
    std::string zlabel;

    int xn = 50;
    int yn = 50;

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
};