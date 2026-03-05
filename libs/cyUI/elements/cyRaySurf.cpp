#include "cyRaySurf.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "r3d/r3d_draw.h"
#include "r3d/r3d_environment.h"
#include "r3d/r3d_material.h"
#include "r3d/r3d_mesh.h"
#include "raylib.h"
#include "raymath.h"
#include "util/center.h"
#include <rlImGui.h>

CyRaySurf::CyRaySurf(std::string tit, std::string yl, std::string xl, std::string zl, ImVec2 iniSiz)
{
  ylabel = yl;
  xlabel = xl;
  zlabel = zl;
  title = tit;
  initialSize = iniSiz;
  view = LoadRenderTexture(iniSiz.x, iniSiz.y);
  R3D_Init(iniSiz.x, iniSiz.y);
  cam.position = raylib::Vector3(15.0f, 13.0f, 15.0f);
  cam.target = raylib::Vector3(0.0f, 5.0f, 0.0f);
  cam.up = raylib::Vector3(0.0f, 1.0f, 0.0f);
  cam.fovy = 60.0f;
  cam.projection = CAMERA_PERSPECTIVE;
  flags |= ImGuiWindowFlags_NoScrollbar;
}

void CyRaySurf::initR3D()
{
  view = LoadRenderTexture(ImGui::GetWindowSize().x, ImGui::GetWindowSize().y);
  R3D_Init(ImGui::GetWindowSize().x, ImGui::GetWindowSize().y);
  
  lights();
}

void CyRaySurf::lights()
{
  // Setup lighting
  R3D_ENVIRONMENT_SET(background.color, (Color){0, 0, 0, 0});
  R3D_ENVIRONMENT_SET(ambient.color, (Color){10, 10, 10, 255});
  R3D_Light light = R3D_CreateLight(R3D_LIGHT_SPOT);
  R3D_LightLookAt(light, (Vector3){15, 20, 15}, (Vector3){0});
  R3D_SetLightActive(light, true);
  R3D_Light light2 = R3D_CreateLight(R3D_LIGHT_SPOT);
  R3D_LightLookAt(light2, (Vector3){15, 20, -15}, (Vector3){0});
  R3D_SetLightActive(light2, true);
  R3D_Light light3 = R3D_CreateLight(R3D_LIGHT_SPOT);
  R3D_LightLookAt(light3, (Vector3){-15, 20, -15}, (Vector3){0});
  R3D_SetLightActive(light3, true);
  R3D_Light light4 = R3D_CreateLight(R3D_LIGHT_SPOT);
  R3D_LightLookAt(light4, (Vector3){-15, 20, 15}, (Vector3){0});
  R3D_SetLightActive(light4, true);
}

CYRETCODE CyRaySurf::update()
{
  CYRETCODE r = CYRETCODE::OK;

  if (ImGui::IsKeyPressed(ImGuiKey_Escape))
  {
      ImGui::SetWindowFocus(nullptr);
  }

  if (ImGui::IsWindowFocused())
  {
    if (ImGui::GetMousePos().y > ImGui::GetWindowPos().y+20 && ImGui::GetMousePos().x < ImGui::GetWindowPos().x+ImGui::GetWindowSize().x-10)
    {
      cam.Update(CAMERA_THIRD_PERSON);
      ImVec2 center = windowCenter();
      ImGui::SetWindowFocus(nullptr);
      if (!once)
      {
        SetMousePosition(center.x, center.y+13);
        once = true;
        ImGui::SetWindowFocus();
      }
      setPos(pos);
      ImGui::SetWindowFocus();
    }
  } else {
    cam.Update(CAMERA_ORBITAL);
    once = false;
  }

  if (view.texture.height != size.y || view.texture.width != size.x)
  {
    initR3D();
  }

  updateSurf();

  view.BeginMode();
    ClearBackground(BLACK);
    R3D_BeginEx(view, cam);
      R3D_DrawMesh(surf, matSurf, {0, 0, 0}, 1.0f);
    R3D_End();
  view.EndMode();

  view.BeginMode();
    cam.BeginMode();
      DrawGrid(12, 1.0f);
      DrawSphereWires({0, 20, 15}, 0.3f, 5, 5, WHITE);
      DrawLine3D({-6, 0, 0}, {6, 0, 0}, {128, 128, 128, 255});
      DrawLine3D({0, 0, -6}, {0, 0, 6}, {128, 128, 128, 255});
    cam.EndMode();
    DrawFPS(10, 10);
  view.EndMode();

  rlImGuiImageRenderTextureFit(&view, true);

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
  lights();
  image = raylib::Image(xn, yn, {0, 0, 0, 255});
  imgmembuf = image.ExportToMemory(".png", &imgmembufsiz);
  surf = R3D_GenMeshHeightmap(image, (Vector3){10, 10, 10});
  matSurf = R3D_MATERIAL_BASE;
  matSurf.transparencyMode = R3D_TRANSPARENCY_DISABLED;
  matSurf.albedo.color = (Color){255, 255, 255, 196};
  matSurf.albedo = R3D_LoadAlbedoMapFromMemory(".png", imgmembuf, imgmembufsiz, WHITE);
  matSurf.orm.occlusion = 1.0f;
  matSurf.orm.roughness = 0.2f;
  matSurf.orm.metalness = 0.2f;
}

void CyRaySurf::updateSurf()
{
  if (!datachange) return;

  image = raylib::Image(xn, yn, {0, 0, 0, 255});

  for (int x = 0; x < xn; x++)
  {
    for (int y = 0; y < yn; y++)
    {
      unsigned char v = ((int)((zdata[y][x]/zmax)*255)) % 256;
      image.DrawPixel(x, y, Color{v ,v , v, 255});
    }
  }

  imgmembuf = image.ExportToMemory(".png", &imgmembufsiz);
  surf = R3D_GenMeshHeightmap(image, (Vector3){10, 10, 10});
  matSurf.albedo = R3D_LoadAlbedoMapFromMemory(".png", imgmembuf, imgmembufsiz, WHITE);
  datachange = false;
}

void CyRaySurf::setzdata(std::vector<std::vector<float>> data)
{
  zdata = data;
  datachange = true;
}

void CyRaySurf::setzelem(int x, int y, float e)
{
  zdata[y][x] = e;
  datachange = true;
}
