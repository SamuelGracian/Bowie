#include <iostream>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <chrono>

#include "assimp/Importer.hpp"
#include "assimp/scene.h"
#include "assimp/postprocess.h"

#include <imgui.h>
#include "backends/imgui_impl_dx11.h"
#include "backends/imgui_impl_win32.h"

#include "bowActor.h"
#include "bowBoundingBoxComponent.h"
#include "bowComponent.h"
#include "bowCube.h"
#include "bowGraphicsAPI.h"
#include "bowDx11GraphicsAPI.h"
#include "bowRenderTargetView.h"
#include "bowIndexBuffer.h"
#include "bowVertexBuffer.h"
#include "bowMaterial.h"
#include "bowMath.h"
#include "bowMatrix.h"
#include "bowModel.h"
#include "bowModelComponent.h"
#include "bowScene.h"
#include "bowSceneManager.h"
#include "bowSwapChain.h"
#include "bowTransform.h"
#include "bowVector4.h"
#include "bowVector3.h"
#include "bowWindow.h"

#include "bowDynamicLibrary.h"

using namespace bowEngineSDK;


struct GeneralConstBuffer
{
  Matrix4 View;
  Matrix4 Perspective;
  Matrix4 worldMatrix;
  Matrix4 shadowView;
  Matrix4 shadowProjection;

  Vector3 cameraPosition;
  float Shininess;
};

Vector<String> defines { "#define BOWIE_TEST" };
Vector<uint8_t> neutralNormal = { 127, 127, 255, 255 };
Vector<uint8_t> whitePixel = { 255, 255, 255, 255 };

struct MoveVertex
{
  float cosValue;
  float amplitude;
  float c;
  float d;
};

SPtr<SwapChain> g_swapChain = nullptr;
SPtr<PixelShader> g_pixelShader = nullptr;
SPtr<VertexShader> g_vertexShader = nullptr;
SPtr<DepthStencilView> g_depthSV = nullptr;
SPtr<SamplerState> g_sampler = nullptr;
SPtr<ConstBuffer> g_constBufferCamera = nullptr;
SPtr<RasterizerState> g_rasterizer = nullptr;
Vector<WeakPtr<RenderTargetView>> gRenderTVS;
GeneralConstBuffer cameraData;


String
readFileToString(const WString& _filePath) {
  const std::filesystem::path filePath(_filePath);
  const std::filesystem::path absolutePath =
    std::filesystem::absolute(filePath);

  std::ifstream file(absolutePath, std::ios::in | std::ios::binary);

  if (!file.is_open()) {
    std::wcerr
      << L"Unable to open file: "
      << absolutePath.wstring()
      << L"\nCurrent working directory: "
      << std::filesystem::current_path().wstring()
      << L"\n";

    return {};
  }

  std::stringstream buffer;
  buffer << file.rdbuf();

  if (file.fail() && !file.eof()) {
    std::wcerr
      << L"Error while reading file: "
      << absolutePath.wstring()
      << L"\n";

    return {};
  }

  return buffer.str();
}

void updateCameraInput(float deltaTime,
                       Vector3& eye,
                       Vector3& at,
                       const Vector3& up) {
  constexpr float cameraSpeed = 20.0f;

  Vector3 forward = at - eye;
  forward.y = 0.0f;

  if (forward.sqrMagnitude() <= PlatformMath::KINDA_SMALL_NUMBER) {
    return;
  }

  forward = forward.normalize();

  Vector3 right = forward.cross(up);

  if (right.sqrMagnitude() <= PlatformMath::KINDA_SMALL_NUMBER) {
    return;
  }

  right = right.normalize();

  Vector3 movement(0.0f, 0.0f, 0.0f);

  if ((GetAsyncKeyState('W') & 0x8000) != 0) {
    movement = movement + forward;
  }

  if ((GetAsyncKeyState('S') & 0x8000) != 0) {
    movement = movement - forward;
  }

  if ((GetAsyncKeyState('D') & 0x8000) != 0) {
    movement = movement + right;
  }

  if ((GetAsyncKeyState('A') & 0x8000) != 0) {
    movement = movement - right;
  }

  if (movement.sqrMagnitude() <= PlatformMath::KINDA_SMALL_NUMBER) {
    return;
  }

  movement = movement.normalize();

  eye = eye + movement * cameraSpeed * deltaTime;

  at = eye + forward;
}

void
createGraphicsResources(const SPtr<DisplaySurface>& window,
                        float width, float height) {

  using LoadPluginFunction = void (*)();
  DynamicLibrary plugin("bowDx11API.dll");
  
  if (!plugin.load()) {
    std::cout << "Failed to load library" << std::endl;
    GraphicsAPI::shutDown();
  }
  
  auto loadPlug = plugin.getSymbol<LoadPluginFunction>("loadPlugin");
  
  if (loadPlug == nullptr) {
    std::cout << "Failed to find plugin" << std::endl;
    GraphicsAPI::shutDown();
  }

  loadPlug();

  GraphicsAPI& grapi = GraphicsAPI::instance();

  /// WINDOW
  if (!grapi.init(window)) {
    std::cout << "Failed to init graphics api" << std::endl;
    GraphicsAPI::shutDown();
  }

  /// SHADERS
  g_pixelShader = grapi.createPixelShader(
                   readFileToString(L"RawData/shaders/pixelShaders/Shaders.fxh"),
                  "PShader",
                  defines,
                  4);
  if (!g_pixelShader)     {
    std::cout << "Failed to create shader" << std::endl;
    GraphicsAPI::shutDown();
  }

  g_vertexShader = grapi.createVertexShader(
    readFileToString(L"RawData//shaders/vertexShaders/VertexShader.fxh"),
    "VShader",
    defines,
    4);
  if (!g_vertexShader) {
    std::cout << "Failed to create vertex shader" << std::endl;
    GraphicsAPI::shutDown();
  }

  /// DEPTH STENCIL VIEW
  g_depthSV = grapi.createDepthStencil(window->getClientWidth(),
                                       window->getClientHeight(),
                                       TEXTURE_FORMAT::kD24_UNORM_S8_UINT);

  /// SWAP CHAIN
  g_swapChain = grapi.createSwapChain(window, TEXTURE_FORMAT::kR8G8B8A8_UNORM);

  if (!g_swapChain) {
    GraphicsAPI::shutDown();
    std::cout << "Failed to start swap chain" << std::endl;

  }

  /// RENDER TARGET VIEW  
  gRenderTVS.push_back(g_swapChain->getRenderTargetView());

  /// SAMPLER STATE
  g_sampler = grapi.createSamplerState();
  if (!g_sampler)     {
    std::cout << "Failed to create sampler" << std::endl;
    GraphicsAPI::shutDown();
  }

  Matrix4 perspective = Matrix4::perspective(Math::PI / 4.0f,
                                           width / height,
                                           0.01f, 1000.0f);
  ///const buffer for camera
  

  //cameraData.View = view;
  cameraData.Perspective = perspective;
  cameraData.worldMatrix = Matrix4::IDENTITY;
  cameraData.shadowView = Matrix4::IDENTITY;
  cameraData.shadowProjection = Matrix4::IDENTITY;
  //cameraData.cameraPosition = Eye;
  cameraData.Shininess = 2;

  g_constBufferCamera = 
    grapi.createConstBuffer(sizeof(GeneralConstBuffer));

  if (!g_constBufferCamera) {
    BOW_LOG_ERROR("Failed to create camera const buffer" << std::endl);
    GraphicsAPI::shutDown();
  }

  /// RASTERIZER STATE
  g_rasterizer = grapi.createRasterizerState(CULL_MODE::kCULL_BACK,
                                             FILL_MODE::kFILL_SOLID, true);
  if (!g_rasterizer)     {
    std::cout << "Failed to create rasterizer state" << std::endl;
    GraphicsAPI::shutDown();
  }
}


/**
* Input function, not actually move the actor it self
*/
void
updateActorsTransform(){}

void
moveActor(float deltaTime, const SPtr<Actor>& actor) {

  constexpr float actorSpeed = 20.0f;

  Vector3 movement(0.0f, 0.0f, 0.0f);


  if ((GetAsyncKeyState('Y') & 0x8000) != 0) {
    movement.z += 1.0f;
  }


  if ((GetAsyncKeyState('H') & 0x8000) != 0) {
    movement.z -= 1.0f;
  }


  if ((GetAsyncKeyState('G') & 0x8000) != 0) {
    movement.x -= 1.0f;
  }


  if ((GetAsyncKeyState('J') & 0x8000) != 0) {
    movement.x += 1.0f;
  }

  if (movement.sqrMagnitude() <= PlatformMath::KINDA_SMALL_NUMBER) {
    return;
  }

  movement = movement.normalize();

  const Vector3 newPosition =
    actor->getPosition() + movement * actorSpeed * deltaTime;

  actor->setTransform(newPosition, actor->getScale());
}

int main() {

  /// VARIABLES
  bool running = true;
  /* WINDOW */
  float width = 800;
  float height = 600;
  /* DELTA TIME */
  auto pre = std::chrono::high_resolution_clock::now();
  /* COLORS */
  float semiClearColor[4] = { 0.02f, 0.08f, 0.20f, 1.0f };
  /* FLAG */
  uint8 flag = CLEAR_FLAGS::kDepth | CLEAR_FLAGS::kStencil;

  /// INIT WINDOW
  auto window = makeShared<DisplaySurface>();

  if (!window->init(static_cast<int32>(width), static_cast<int32>(height),
                    "Bowie")) {

    std::cout << "Failed to start window" << std::endl;
    GraphicsAPI::shutDown();
    return -1;
  }

  createGraphicsResources(window,width,height);

  GraphicsAPI& grapi = GraphicsAPI::instance();

  /// IMGUI
  ImGui::CreateContext();

  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

  ImGui::StyleColorsDark();

  auto* dx11Api = static_cast<Dx11GraphicsAPI*>(&grapi);

  if (!ImGui_ImplWin32_Init(
    reinterpret_cast<HWND>(window->getHandle()))) {
    std::cout << "Failed to initialize ImGui Win32 backend" << std::endl;
    return -1;
  }

  if (!ImGui_ImplDX11_Init(
    dx11Api->getDevice(),
    dx11Api->getImmediateContext())) {
    std::cout << "Failed to initialize ImGui DX11 backend" << std::endl;
    return -1;
  }

  bool showImguiWindow = true;

  // Resource Loading
  /*
  *  3D MODEL
  * drakefire_pistol_low.obj
  * wood.obj
  * rex_norm.obj
  */

  SPtr<Model3D> rexModel = makeShared<Model3D>();
  if (!rexModel->load("RawData/models/rex_norm.obj")) {
    BOW_LOG_ERROR("Failed to load rex model" << std::endl);
    return -1;
  }

  if (!rexModel->createBuffers()) {
    BOW_LOG_ERROR("Failed to create rex buffers" << std::endl);
    return -1;
    GraphicsAPI::shutDown();
  }

  SPtr<Model3D> pistolModel = makeShared<Model3D>();
  if (!pistolModel->load("RawData/models/drakefire_pistol_low.obj")) {
    BOW_LOG_ERROR("Failed to load pistol model" << std::endl);
    return -1;
  }

  if (!pistolModel->createBuffers()) {
    BOW_LOG_ERROR("Failed to create pistol buffers" << std::endl);
    return -1;
   GraphicsAPI::shutDown();
  }

  /// DEFAULT TEXTURES
  SPtr<Texture2D>defaultNormalTexture = grapi.createTexture2DWithImageData(neutralNormal,
                                                                           1,
                                                                           1);

  SPtr<Texture2D>defaultSpecularTexture = grapi.createTexture2DWithImageData(whitePixel,
                                                                             1,
                                                                             1);

  SPtr<Texture2D>defaultAlbedoTexture = grapi.createTexture2DWithImageData(whitePixel,
                                                                           1,
                                                                           1);

  /// ------------------------------------------------------------------------- SCENE
  SceneManager::startUp();
  SPtr<Scene> activeScene = makeShared<Scene>();
  SceneManager::instance().setActiveScene(activeScene);
  if (!activeScene){
    BOW_LOG_ERROR("Failed to set active Scene" << std::endl);
    return -1;
  }

  SPtr<Actor> pistolActor = activeScene->createActor();
  SPtr<Actor> rexActor = activeScene->createActor();
  SPtr<Actor> staticRex = activeScene->createActor();

  /**
  * MODEL COMPONENT
  * Set the 3Dmodel inside the model component
  */
  ModelComponent* pistolModelComponent =
    pistolActor->createComponent<ModelComponent>();

  if (pistolModelComponent && !pistolModelComponent->setModel(pistolModel)) {
    BOW_LOG_ERROR("Failed to set pistol modelComponent" << std::endl);
    return -1;
    GraphicsAPI::shutDown();
  }

  ModelComponent* rexModelComponent =
    rexActor->createComponent<ModelComponent>();

  if (rexModelComponent && !rexModelComponent->setModel(rexModel)) {
    BOW_LOG_ERROR("Failed to set rex modelComponent" << std::endl);
    return -1;
    GraphicsAPI::shutDown();
  }

  ModelComponent* staticRexComponent = 
    staticRex->createComponent<ModelComponent>();

  if (staticRexComponent && !staticRexComponent->setModel(rexModel)) {
    BOW_LOG_ERROR("Failed to set rex modelComponent" << std::endl);
    return -1;
    GraphicsAPI::shutDown();
  }

  /**
  * BOUNDING BOX
  * create Bounding box
  */
  BoundingBoxComponent* pistolBoundingBoxComponent =
    pistolActor->createComponent<BoundingBoxComponent>();

  pistolBoundingBoxComponent->resizeFromVertices(pistolModelComponent->getModelVertex());

  BoundingBoxComponent* rexBoundingBoxComponent = /// rex bounding box
    rexActor->createComponent<BoundingBoxComponent>();
  rexBoundingBoxComponent->resizeFromVertices(rexModelComponent->getModelVertex());

  /**
  * MATERIAL COMPONENT
  */
  MaterialComponent* pistolMaterialComponent =
    pistolActor->createComponent<MaterialComponent>();

  pistolMaterialComponent->loadTexture({
    {MATERIAL_TEXTURES::kNormal, "RawData/Textures/base_normal.jpg"},
    {MATERIAL_TEXTURES::kAlbedo, "RawData/Textures/drakefire_pistol_low_a.jpg"},
    {MATERIAL_TEXTURES::kSpecular, "RawData/Textures/base_metallic.jpg"}
  });


  MaterialComponent* rexMaterialComponent =
    rexActor->createComponent<MaterialComponent>();

  rexMaterialComponent->loadTexture({
    {MATERIAL_TEXTURES::kNormal,"RawData/Textures/WhiteTexture.jpg"},
    {MATERIAL_TEXTURES::kAlbedo,"RawData/Textures/Rex_C.bmp"},
    {MATERIAL_TEXTURES::kSpecular,"RawData/Textures/WhiteTexture.jpg"}
  });


   rexMaterialComponent =
    staticRex->createComponent<MaterialComponent>();

   rexMaterialComponent->loadTexture({
    {MATERIAL_TEXTURES::kNormal,"RawData/Textures/WhiteTexture.jpg"},
    {MATERIAL_TEXTURES::kAlbedo,"RawData/Textures/Rex_C.bmp"},
    {MATERIAL_TEXTURES::kSpecular,"RawData/Textures/WhiteTexture.jpg"}
                                    });

  /**
  * Transform
  */
  pistolActor->setTransform(Vector3::ZERO,
                         Vector3(0.5f,0.5f,0.5f));

  staticRex->setTransform(Vector3(-4.0, 0.0f, 0.0f),
                          Vector3::ONE);

  Vector3 lookingAt = pistolBoundingBoxComponent->getCenter();
  Vector3 eye = lookingAt - Vector3(0.0f, 0.0f, pistolBoundingBoxComponent->getSize().z + 6.0f);
  Matrix4 view;

  rexActor->addChild(pistolActor);

  while (running == true) {
    if (!window->processMessages()) {
      running = false;
    }

    auto now = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> elapsed = now - pre;
    pre = now;

    const float deltaTime = elapsed.count();

    updateCameraInput(deltaTime,
                      eye,
                      lookingAt,
                      Vector3::UP);

    /// INPUT FUNCITON
    moveActor(deltaTime, rexActor);

    activeScene->update(deltaTime);

    view = Matrix4::lookAt(eye, lookingAt, Vector3::UP);
    cameraData.View = view;
    cameraData.cameraPosition = eye;

    grapi.updateConstBuffer(
      g_constBufferCamera,
      sizeof(GeneralConstBuffer),
      &cameraData);

    grapi.setRenderTargetViews(gRenderTVS,
                               g_depthSV);

    grapi.clearRenderTargetView(g_swapChain->getRenderTargetView(),
                                semiClearColor);

    grapi.clearDepthStencilView(g_depthSV,
                                static_cast<CLEAR_FLAGS::E>(flag),
                                1.0f,
                                0);

    grapi.setRasterizerState(g_rasterizer);

    grapi.setVertexShader(g_vertexShader);
    grapi.setPixelShader(g_pixelShader);

    grapi.setSamplerState(0, g_sampler);
    
    grapi.setTopology(TOPOLOGY_TYPE::kTriangleList);

    
    /// INIT IMGUI
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    ImGui::SetNextWindowSize(ImVec2(300, 200));

    if (showImguiWindow) {
      ImGui::Begin("bowie", &showImguiWindow);
      ImGui::Text("ImGui working");
      ImGui::End();
    }

    for (const SPtr<Actor>& actor : activeScene->getActorsWithComponent<ModelComponent>()) {
      if (!actor) {
        continue;
      }
      ModelComponent* modelComponent = actor->getComponent<ModelComponent>();
      if (!modelComponent) {
        continue;
      }

      MaterialComponent* material = actor->getComponent<MaterialComponent>();
      if (!material) {
        continue;
      }
      material->setTextures();

      SPtr<Model3D> model = modelComponent->getModel();
      SPtr<IndexBuffer> indexBuffer = model->getIndexBuffer();
      SPtr<VertexBuffer> vertexBuffer = model->getVertexBuffer();
      if (!model || !vertexBuffer || !indexBuffer) {
        continue;
      }

      cameraData.worldMatrix = actor->getWorldTransformAsMatrix();

      grapi.updateConstBuffer(g_constBufferCamera,
                              sizeof(GeneralConstBuffer),
                              &cameraData);

      grapi.setConstBuffer(g_constBufferCamera, 0);

      /// model buffers
      grapi.setVertexBuffer(vertexBuffer,
                            sizeof(ModelVertex),
                            0);

      grapi.setIndexBuffer(indexBuffer,
                           TEXTURE_FORMAT::kR16_UINT);

      grapi.drawIndexed(model->getIndexCount(),0);
    }
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    g_swapChain->present(1, 0);
  }

  ImGui_ImplDX11_Shutdown();
  ImGui_ImplWin32_Shutdown();
  ImGui::DestroyContext();
  GraphicsAPI::shutDown();
  return 0;
  
}
