#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_wgpu.h>

#include <GLFW/glfw3.h>

#include <WebGPU/WgpContext.h>
#include <Physics/BltContext.h>

#include <States/StateMachine.h>
#include <States/Wireframe.h>
#include <States/Specularity.h>
#include <States/Compute.h>
#include <States/NormalMap.h>
#include <States/MSDFFont.h>
#include <States/InstancedCube.h>
#include <States/ImageBasedLighting.h>
#include <States/ShadowMapping.h>
#include <States/SkinnedMesh.h>
#include <States/ComputeParticleLogo.h>
#include <States/PrimitivePicking.h>
#include <States/StencilMask.h>
#include <States/DeferredRendering.h>
#include <States/VolumeRendering.h>
#include <States/OcclusionQuery.h>
#include <States/RenderBundles.h>
#include <States/NuklearUi.h>
#include <States/AudioDecode.h>
#include <States/VideoDecode.h>
#include <States/Cubes.h>
#include <States/Isometric.h>
#include <States/Menu.h>
#include <States/Controller.h>
#include <States/HDRBloom.h>
#include <States/ABuffer.h>
#include <States/ComputeParticleEasing.h>
#include <States/PristineGrid.h>
#include <States/WireframeOverlay.h>
#include <States/VolumetricTexture.h>
#include <States/ShapeCulling.h>
#include <States/AnimationCulling.h>
#include <States/KinematicCharacter.h>
#include <States/Navigation.h>

#include "Mouse.h"
#include "Keyboard.h"
#include "GamePad.h"
#include "Application.h"

GLFWwindow* Application::Window = nullptr;
StateMachine* Application::Machine = nullptr;
int Application::Width;
int Application::Height;
int Application::PrevWidth;
int Application::PrevHeight;
int Application::PosX;
int Application::PosY;
double Application::Time;
bool Application::Init = false;
float Application::ScrollDelta = 0.0f;

void glfwKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
void glfwMouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
void glfwMouseMoveCallback(GLFWwindow* window, double xpos, double ypos);
void glfwWindowScroll(GLFWwindow* window, double xoffset, double yoffset);
void glfwWindowResizeCallback(GLFWwindow* window, int width, int height);
void glfwFramebufferResizeCallback(GLFWwindow* window, int width, int height);

void Application::MessageLoop(void *arg) {
  Application* application  = reinterpret_cast<Application*>(arg);

  Time = glfwGetTime();
  application->dt = float(Time - application->last);
  application->last = Time;
  application->accumulator = application->dt > FIXED_STEP * 2.0f ? application->accumulator + FIXED_STEP: application->accumulator + application->dt;

  while(application->accumulator >= FIXED_STEP) {
    application->fdt = FIXED_STEP;
    application->fixedUpdate();
    application->accumulator -= FIXED_STEP;
  }

  application->update();
}

Application::Application(float& dt, float& fdt) : fdt(fdt), dt(dt), last(0.0), accumulator(0.0) {
  Application::Width = 1280;
  Application::Height = 720;

  initWindow();
  initWebGPU();
  initImGUI();
  bltInit();
  
  glfwSetWindowUserPointer(Window, this);
  glfwSetFramebufferSizeCallback(Window, glfwFramebufferResizeCallback);
  glfwSetCursorPosCallback(Window, glfwMouseMoveCallback);
  glfwSetMouseButtonCallback(Window, glfwMouseButtonCallback);
  glfwSetScrollCallback(Window, glfwWindowScroll);
  glfwSetKeyCallback(Window, glfwKeyCallback);
  glfwSetInputMode(Window, GLFW_STICKY_KEYS, GLFW_FALSE);

  GLFWGamePad::Initialize();
  SDLGamePad::Initialize();
  initStates();
  Application::Init = true;
  last = glfwGetTime();
}

Application::~Application() {
  Cleanup();
}

void Application::initWindow() {
  if (!glfwInit()) {
    return;
  }

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
  glfwWindowHint(GLFW_SCALE_FRAMEBUFFER, GLFW_FALSE);
  glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_FALSE);
  Window = glfwCreateWindow(Width, Height, "WebGPU", nullptr, nullptr);
  glfwGetWindowPos(Window, &PosX, &PosY);
}

void Application::initWebGPU(){
  wgpInit(Window, static_cast<uint32_t>(Application::Width), static_cast<uint32_t>(Application::Height));
  wgpContext.OnSurfaceChange = std::bind(&Application::OnSurfaceChange);
}

void Application::initImGUI() {
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
  io.IniFilename = NULL;
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
  io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

	ImGui_ImplWGPU_InitInfo initInfo = {};
	initInfo.Device = wgpContext.device;
	initInfo.RenderTargetFormat = wgpContext.colorFormat;
	initInfo.DepthStencilFormat = wgpContext.depthFormat;
  initInfo.PipelineMultisampleState.count = wgpContext.msaaSampleCount;

  ImGui_ImplGlfw_InitForOther(Window, true);
	ImGui_ImplWGPU_Init(&initInfo);
}

void Application::initStates(){
  Machine = new StateMachine(dt, fdt);
  //Machine->addStateAtTop(new Wireframe(*Machine));
  //Machine->addStateAtTop(new Specularity(*Machine));
  //Machine->addStateAtTop(new Compute(*Machine));
  //Machine->addStateAtTop(new NormalMap(*Machine));
  //Machine->addStateAtTop(new MSDFFont(*Machine));
  //Machine->addStateAtTop(new InstancedCube(*Machine));
  //Machine->addStateAtTop(new ImageBasedLighting(*Machine));
  //Machine->addStateAtTop(new ShadowMapping(*Machine));
  //Machine->addStateAtTop(new SkinnedMesh(*Machine));
  //Machine->addStateAtTop(new ComputeParticleLogo(*Machine));
  //Machine->addStateAtTop(new PrimitivePicking(*Machine));
  //Machine->addStateAtTop(new StencilMask(*Machine));
  //Machine->addStateAtTop(new DeferredRendering(*Machine));
  //Machine->addStateAtTop(new VolumeRendering(*Machine));
  //Machine->addStateAtTop(new OcclusionQuery(*Machine));
  //Machine->addStateAtTop(new RenderBundles(*Machine));
  //Machine->addStateAtTop(new NuklearUi(*Machine));
  //Machine->addStateAtTop(new AudioDecode(*Machine));
  //Machine->addStateAtTop(new VideoDecode(*Machine));
  //Machine->addStateAtTop(new Cubes(*Machine));
  //Machine->addStateAtTop(new Isometric(*Machine));
  //Machine->addStateAtTop(new Menu(*Machine));
  //Machine->addStateAtTop(new Controller(*Machine));
  //Machine->addStateAtTop(new HDRBloom(*Machine));
  //Machine->addStateAtTop(new ABuffer(*Machine));
  //Machine->addStateAtTop(new ComputeParticleEasing(*Machine));
  //Machine->addStateAtTop(new PristineGrid(*Machine));
  //Machine->addStateAtTop(new WireframeOverlay(*Machine));
  //Machine->addStateAtTop(new VolumetricTexture(*Machine));
  //Machine->addStateAtTop(new ShapeCulling(*Machine));
  //Machine->addStateAtTop(new AnimationCulling(*Machine));
  //Machine->addStateAtTop(new KinematicCharacter(*Machine));
  Machine->addStateAtTop(new Navigation(*Machine));
}

bool Application::isRunning(){
  return !glfwWindowShouldClose(Window);
}

void Application::fixedUpdate(){
  Machine->fixedUpdate();
}

void Application::update(){
    if (!Machine->isRunning()) {
        glfwSetWindowShouldClose(Window, GLFW_TRUE);
    }
    glfwPollEvents();
    Mouse::instance().update();
    Keyboard::instance().update();
    GLFWGamePad::Update();
    SDLGamePad::Update();
    Machine->update();
    Machine->render();
    ScrollDelta = 0.0f;
}

void Application::Resize(uint32_t width, uint32_t height, int deltaW, int deltaH){
  if(Init){
    wgpResize(Width, Height);
    Machine->getStates().top()->resize(deltaW, deltaH);
  }
}

bool Application::IsInitialized(){
  return Init;
}

void Application::OnSurfaceChange(){
  ImGui_ImplWGPU_Shutdown();

  ImGui_ImplWGPU_InitInfo initInfo = {};
  initInfo.Device = wgpContext.device;
  initInfo.RenderTargetFormat = wgpContext.colorFormat;
  initInfo.DepthStencilFormat = wgpContext.depthFormat;
  initInfo.PipelineMultisampleState.count = wgpContext.msaaSampleCount;
  
  ImGui_ImplWGPU_Init(&initInfo);

  bltDebugDrawerShutDown();
  bltDebugDrawerInit();
}

void Application::Cleanup(){
  delete Machine;
  bltShutDown();
  wgpShutDown();
  ImGui_ImplWGPU_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  GLFWGamePad::Shutdown();
  SDLGamePad::Shutdown();
  glfwDestroyWindow(Window);
  glfwTerminate();
}

void Application::ToggleFullscreen(GLFWwindow* window) {
    if (glfwGetWindowMonitor(Window) == nullptr) {
      PrevWidth = Width;
      PrevHeight = Height;
      GLFWmonitor* monitor = glfwGetPrimaryMonitor();
      const GLFWvidmode* mode = glfwGetVideoMode(monitor);
      glfwSetWindowMonitor(Window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
    } else {
      glfwSetWindowMonitor(Window, nullptr, PosX, PosY, PrevWidth, PrevHeight, GLFW_DONT_CARE);
    }
}

void glfwKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods){
  if(ImGui::GetIO().WantCaptureMouse){  
    ImGui_ImplGlfw_KeyCallback(window, key, scancode, action, mods);
    return;
  }

  if (action == GLFW_PRESS) {
    if (key == GLFW_KEY_ENTER && (mods & GLFW_MOD_ALT)) {
      Application::ToggleFullscreen(window);
      return;
    }
  }

  switch(key){
    case (GLFW_KEY_Z - 1):
      if(action == GLFW_PRESS)
        Application::Machine->ToggleWireframe();
      return;
    case GLFW_KEY_V:
      if(action == GLFW_PRESS)
        wgpToggleVerticalSync();
      return;
    default:{
      Event event;
      event.data.keyboard.keyCode = key;

      if (action == GLFW_PRESS){
        event.type = Event::KEYDOWN;
        Application::Machine->getStates().top()->OnKeyDown(event.data.keyboard);
      }

      if(action == GLFW_RELEASE){
        event.type = Event::KEYUP;
        Application::Machine->getStates().top()->OnKeyUp(event.data.keyboard);
      }
    }
  }
}

void glfwMouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
  if(ImGui::GetIO().WantCaptureMouse && (!Mouse::instance().isAttached() || (Mouse::instance().isAttached() && Mouse::instance().isVisibile()))){
    ImGui_ImplGlfw_MouseButtonCallback(window, button, action, mods);
    return;
  }

  double xpos, ypos;
  glfwGetCursorPos(window, &xpos, &ypos);
    
  Event event; 
  event.data.mouseButton.x = static_cast<int>(xpos);
  event.data.mouseButton.y = static_cast<int>(ypos);
  event.data.mouseButton.button = (button == GLFW_MOUSE_BUTTON_RIGHT) ? Event::MouseButtonEvent::MouseButton::BUTTON_RIGHT : Event::MouseButtonEvent::MouseButton::BUTTON_LEFT;

  if (action == GLFW_PRESS){
      event.type = Event::MOUSEBUTTONDOWN;
      Application::Machine->getStates().top()->OnMouseButtonDown(event.data.mouseButton);
  }

  if(action == GLFW_RELEASE){
    event.type = Event::MOUSEBUTTONUP;
    Application::Machine->getStates().top()->OnMouseButtonUp(event.data.mouseButton);
  }
}

void glfwMouseMoveCallback(GLFWwindow* window, double xpos, double ypos) {
  ImGui_ImplGlfw_CursorPosCallback(window, xpos, ypos);
	Event event;
  event.type = Event::MOUSEMOTION;
  event.data.mouseMove.x = static_cast<int>(xpos);
  event.data.mouseMove.y = static_cast<int>(ypos);
    
  Application::Machine->getStates().top()->OnMouseMotion(event.data.mouseMove);
}

void glfwWindowScroll(GLFWwindow* window, double xoffset, double yoffset) {
  double xpos, ypos;
  glfwGetCursorPos(window, &xpos, &ypos);
  
  Event event;
  event.type = Event::MOUSEWHEEL;
  event.data.mouseWheel.x = static_cast<int>(xpos);
  event.data.mouseWheel.y = static_cast<int>(ypos);
  event.data.mouseWheel.delta = static_cast<float>(yoffset);
  event.data.mouseWheel.direction = event.data.mouseWheel.delta > 0 ? Event::MouseWheelEvent::WheelDirection::UP : Event::MouseWheelEvent::WheelDirection::DOWN;
	Application::ScrollDelta = event.data.mouseWheel.delta;
  Application::Machine->getStates().top()->OnScroll(event.data.mouseWheel);
}

void glfwWindowResizeCallback(GLFWwindow* window, int width, int height){

}

void glfwFramebufferResizeCallback(GLFWwindow* window, int width , int height) {
	glfwSetWindowSize(window, width, height);
 
  int deltaW =  Application::Width;
  int deltaH =  Application::Height;
  Application::Width = static_cast<int>(width);
  Application::Height = static_cast<int>(height);
  deltaW = Application::Width - deltaW;
  deltaH = Application::Height - deltaH;
  Application::Resize(Application::Width, Application::Height, deltaW, deltaH);
}