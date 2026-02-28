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
  R3D_Init(iniSiz.x, iniSiz.y);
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
  UpdateCamera(&camera, CAMERA_ORBITAL);

  view.BeginMode();
  ClearBackground(BLACK);
  // cam.BeginMode();
  // {
  //   DrawGrid(12, 1.0f);
  //   DrawModelEx(model, {-5.0f, 0.0f, -5.0f}, {0.0f, 1.0f, 0.0f}, 0.0f, {1.0f, 1.0f, 1.0f}, {255, 0, 0, 64});
  // }
  // rlImGuiImageRenderTextureFit(&view, true);
  // cam.EndMode();
      R3D_BeginEx(view, camera);
          R3D_DrawMesh(plane, matPlane, (Vector3){0, -0.5f, 0}, 1.0f);
          R3D_DrawMesh(sphere, matSphere, Vector3Zero(), 1.0f);
          R3D_DrawMesh(cube, matCube, Vector3Zero(), 1.0f);
      R3D_End();
    rlImGuiImageRenderTextureFit(&view, true);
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
  // raylib::Image image = raylib::LoadImage("resources/heightmap.png");
  // texture = LoadTextureFromImage(image);
  // mesh = GenMeshHeightmap(image, (Vector3){10, 10, 10});
  // model = LoadModelFromMesh(mesh);
  // model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = texture;

  // Create cube model
  cube = R3D_GenMeshCube(1, 1, 1);
  matCube = R3D_MATERIAL_BASE;
  matCube.transparencyMode = R3D_TRANSPARENCY_ALPHA;
  matCube.albedo.color = (Color){150, 150, 255, 100};
  matCube.orm.occlusion = 1.0f;
  matCube.orm.roughness = 0.2f;
  matCube.orm.metalness = 0.2f;

  // Create plane model
  plane = R3D_GenMeshPlane(1000, 1000, 1, 1);
  matPlane = R3D_MATERIAL_BASE;
  matPlane.orm.occlusion = 1.0f;
  matPlane.orm.roughness = 1.0f;
  matPlane.orm.metalness = 0.0f;

  // Create sphere model
  sphere = R3D_GenMeshSphere(0.5f, 64, 64);
  matSphere = R3D_MATERIAL_BASE;
  matSphere.orm.occlusion = 1.0f;
  matSphere.orm.roughness = 0.25f;
  matSphere.orm.metalness = 0.75f;

  // Setup camera
  camera = {
      .position = {0, 2, 2},
      .target = {0, 0, 0},
      .up = {0, 1, 0},
      .fovy = 60
  };

  // Setup lighting
  R3D_ENVIRONMENT_SET(ambient.color, (Color){10, 10, 10, 255});
  R3D_Light light = R3D_CreateLight(R3D_LIGHT_SPOT);
  R3D_LightLookAt(light, (Vector3){0, 10, 5}, (Vector3){0});
  R3D_SetLightActive(light, true);
  R3D_EnableShadow(light);
}