#include <window.hpp>

#include <imgui.h>
#include <raylib.h>
#include <rlImGui.h>

namespace Window {

void Initialize(const char *title, int width, int height) {
  InitWindow(width, height, title);
  SetTargetFPS(60);
  SetupImGui();
}

void SetupImGui() {
  rlImGuiSetup(true);
  ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  ImGui::GetIO().FontGlobalScale = 1.4f;
  ImGui::StyleColorsDark();

  ImGuiStyle &style = ImGui::GetStyle();
  style.WindowRounding = 10.0f;
  style.FrameRounding = 6.0f;
  style.PopupRounding = 7.0f;
  style.WindowPadding = ImVec2(14.0f, 14.0f);
  style.FramePadding = ImVec2(10.0f, 6.0f);
  style.ItemSpacing = ImVec2(10.0f, 7.0f);

  style.Colors[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.09f, 0.12f, 1.0f);
  style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.06f, 0.07f, 0.09f, 1.0f);
}

void BeginFrame() {
  BeginDrawing();
  ClearBackground(WHITE);
  rlImGuiBegin();
}

void Draw(const Physic &physic) {
  if (ImGui::BeginMainMenuBar()) {
    // Hier bleiben die Menüs
    ImGui::EndMainMenuBar();
  }

  const ImVec2 size = ImGui::GetIO().DisplaySize;

  ImGui::SetNextWindowPos(ImVec2(0.0f, size.y), ImGuiCond_Always,
                          ImVec2(0.0f, 1.0f));
  ImGui::SetNextWindowSize(ImVec2(size.x, 0.0f), ImGuiCond_Always);

  if (ImGui::Begin("Statusleiste", nullptr,
                   ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                       ImGuiWindowFlags_NoSavedSettings)) {
    const Vec2 position = physic.GetPosition();
    const Vec2 velocity = physic.GetVelocity();

    ImGui::Text("Position: %.2f, %.2f", position.x, position.y);
    ImGui::SameLine();
    ImGui::Text("Velocity: %.2f, %.2f", velocity.x, velocity.y);
  }
  ImGui::End();
}

void EndFrame() {
  rlImGuiEnd();
  EndDrawing();
}

void Shutdown() {
  rlImGuiShutdown();
  CloseWindow();
}

bool ShouldClose() { return WindowShouldClose(); }

} // namespace Window