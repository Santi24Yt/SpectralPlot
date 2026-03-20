#pragma once

#include "cyElement.h"
#include <implot.h>
#include <raylib.h>
#include <raylib-cpp.hpp>
#include <string>
#include <unordered_map>
#include <vector>
#include <r3d/r3d.h>

class CySpectralRaySurf : public CyElement
{
  public:
    CySpectralRaySurf(std::string title, std::string ylabel, std::string xlabel, std::string zlabel, ImVec2 iniSiz = ImVec2(400, 400));
    CYRETCODE update() override;

    void initR3D();
    void lights();

    void loadSurfs();
    void updateSurfs();

    class zdata : public std::vector<std::vector<float>> {
      public:
      zdata() : std::vector<std::vector<float>>(
        50,
        std::vector<float>(50)
      ) {}
      using std::vector<std::vector<float>>::vector;
    };

    void setzdatas(std::unordered_map<int, zdata> datas);
    void setzdata(int i, zdata data);
    void setzelem(int i, int x, int y, float e);

  private:
    std::string ylabel;
    std::string xlabel;
    std::string zlabel;

    int xn = 50;
    int yn = 50;
    float zmax = 2048.0f;

    std::unordered_map<int, zdata> zdatas;

    CYRETCODE prextra() override;
    CYRETCODE extra() override;
    
    raylib::RenderTexture view;
    raylib::Camera3D cam;

    std::unordered_map<int, raylib::Image> images;
    std::unordered_map<int, unsigned char*> imgmembufs;
    std::unordered_map<int, int> imgmembufsizs;
    std::unordered_map<int, R3D_Mesh> surfs;
    std::unordered_map<int, R3D_Material> matSurfs;

    bool once = false;
    bool datachange = false;

    // TODO: Full res colormap
    std::vector<ImColor> cols = {
      ImColor(0.7f, 0.7f, 0.7f, 1.0f),
      ImColor(1.0f, 0.0f, 0.0f, 1.0f),
      ImColor(1.0f, 0.6471f, 0.0f),
      ImColor(1.0f, 1.0f, 0.0f),
      ImColor(0.0f, 1.0f, 0.0f, 1.0f),
      ImColor(0.0f, 1.0f, 1.0f, 1.0f),
      ImColor(0.0f, 0.0f, 1.0f, 1.0f),
      ImColor(0.505f, 0.101f, 0.909f,1.0f),
      ImColor(0.5f, 0.0f, 1.0f, 1.0f),
      ImColor(0.5686f, 0.3216f, 1.0f, 1.0f)
    };
    std::vector<float> valcols = {
      380.0f,
      440.0f,
      495.0f,
      520.0f,
      555.0f,
      610.0f,
      645.0f,
      730.0f,
      790.0f,
    };
};