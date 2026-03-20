#include "cy3DView.h"
#include "cyRETCODE.h"
#include "imgui.h"
#include "raylib.h"
#include "raylib-cpp.hpp"
#include <rlImGui.h>

Cy3DView::Cy3DView(std::string name)
{
  title = name;
  initialSize = ImVec2(400, 400);
  view = LoadRenderTexture(400, 400);
  cam.position = raylib::Vector3(5.0f, 4.0f, 5.0f);
  cam.target = raylib::Vector3(0.0f, 2.0f, 0.0f);
  cam.up = raylib::Vector3(0.0f, 1.0f, 0.0f);
  cam.fovy = 45.0f;
  cam.projection = CAMERA_PERSPECTIVE;
  flags |= ImGuiWindowFlags_NoScrollbar;
}

CYRETCODE Cy3DView::update()
{
  CYRETCODE r = CYRETCODE::OK;

  cam.Update(CAMERA_ORBITAL);

  view.BeginMode();
  ClearBackground(BLACK);
  cam.BeginMode();
  {
    DrawGrid(10, 1.0f);
    model.Draw({0,0,0});
  }
  rlImGuiImageRenderTextureFit(&view, true);
  cam.EndMode();
  view.EndMode();

  return r;
}

CYRETCODE Cy3DView::prextra()
{
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
  return CYRETCODE::OK;
}

CYRETCODE Cy3DView::extra()
{
  ImGui::PopStyleVar();
  return CYRETCODE::OK;
}

void Cy3DView::loadModels()
{
  // model.Load("resources/bunny.obj");
  // model.Load("resources/sierra_i/sierra_i.gltf");
  model.Load("resources/rocket1glb.glb");
  // shader.Load("resources/")
}