#include "cySpectralRaySurf.h"
#include "imgui.h"
#include "r3d/r3d_draw.h"
#include "r3d/r3d_environment.h"
#include "r3d/r3d_material.h"
#include "r3d/r3d_mesh.h"
#include "raylib.h"
#include "util/center.h"
#include <cstdlib>
#include <iostream>
#include <rlImGui.h>

CySpectralRaySurf::CySpectralRaySurf(std::string tit, std::string yl, std::string xl, std::string zl, ImVec2 iniSiz)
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

CYRETCODE CySpectralRaySurf::update()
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

  view.BeginMode();
    ClearBackground(BLACK);
    R3D_BeginEx(view, cam);
      R3D_DrawMesh(surf, matSurf, {0, 0, 0}, 1.0f);
      
      // R3D_DrawMeshEx(surf, matSurf, {0, 0, 0}, QuaternionFromAxisAngle({0, 1, 0}, 3.1416/2), {1, 1, 1});
    R3D_End();
  view.EndMode();

  view.BeginMode();
    cam.BeginMode();
      DrawGrid(12, 1.0f);
      DrawSphereWires({0, 20, 15}, 0.3f, 5, 5, WHITE);
      DrawLine3D({-6, 0, 0}, {6, 0, 0}, {128, 128, 128, 255});
      DrawLine3D({0, 0, -6}, {0, 0, 6}, {128, 128, 128, 255});
    cam.EndMode();
  view.EndMode();

  rlImGuiImageRenderTextureFit(&view, true);

  return r;
}

CYRETCODE CySpectralRaySurf::prextra()
{
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
  return CYRETCODE::OK;
}

CYRETCODE CySpectralRaySurf::extra()
{
  ImGui::PopStyleVar();
  return CYRETCODE::OK;
}

void CySpectralRaySurf::loadSurf()
{
  image = raylib::Image(xn, yn, {128, 128, 128, 255});
  imgmembuf = image.ExportToMemory(".png", &imgmembufsiz);
  surf = R3D_GenMeshHeightmap(image, (Vector3){10, 10, 10});
  matSurf = R3D_MATERIAL_BASE;
  matSurf.transparencyMode = R3D_TRANSPARENCY_ALPHA;
  matSurf.albedo.color = (Color){255, 0, 0, 196};
  matSurf.albedo = R3D_LoadAlbedoMapFromMemory(".png", imgmembuf, imgmembufsiz, RED);
  matSurf.orm.occlusion = 1.0f;
  matSurf.orm.roughness = 0.2f;
  matSurf.orm.metalness = 0.2f;
  // matSurf.blendMode = R3D_BLEND_PREMULTIPLIED_ALPHA;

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