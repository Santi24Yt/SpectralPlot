#include "cyRaySurf.h"
#include "imgui.h"
#include "raylib.h"
#include <rlImGui.h>

CyRaySurf::CyRaySurf(std::string tit, std::string yl, std::string xl, std::string zl, ImVec2 iniSiz)
{
  ylabel = yl;
  xlabel = xl;
  zlabel = zl;
  title = tit;
  initialSize = iniSiz;
  view = LoadRenderTexture(iniSiz.x, iniSiz.y);
  cam.position = raylib::Vector3(15.0f, 13.0f, 15.0f);
  cam.target = raylib::Vector3(0.0f, 5.0f, 0.0f);
  cam.up = raylib::Vector3(0.0f, 1.0f, 0.0f);
  cam.fovy = 45.0f;
  cam.projection = CAMERA_PERSPECTIVE;
  flags |= ImGuiWindowFlags_NoScrollbar;
}

CYRETCODE CyRaySurf::update()
{
  CYRETCODE r = CYRETCODE::OK;

  cam.Update(CAMERA_ORBITAL);

  view.BeginMode();
  ClearBackground(BLACK);
  cam.BeginMode();
  {
    DrawGrid(12, 1.0f);
    DrawModelEx(model, {-5.0f, 0.0f, -5.0f}, {0.0f, 1.0f, 0.0f}, 0.0f, {1.0f, 1.0f, 1.0f}, {255, 0, 0, 64});
  }
  rlImGuiImageRenderTextureFit(&view, true);
  cam.EndMode();
  view.EndMode();

  return r;
}

CYRETCODE CyRaySurf::prextra()
{
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
  return CYRETCODE::OK;
}

CYRETCODE CyRaySurf::extra()
{
  ImGui::PopStyleVar();
  return CYRETCODE::OK;
}

void CyRaySurf::loadSurf()
{
  raylib::Image image = raylib::LoadImage("resources/heightmap.png");
  texture = LoadTextureFromImage(image);
  mesh = GenMeshHeightmap(image, (Vector3){10, 10, 10});
  model = LoadModelFromMesh(mesh);
  model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texture;
}