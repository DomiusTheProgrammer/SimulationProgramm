#include <imgui.h>
#include <raylib.h>
#include <rlImGui.h>

int main() {
  InitWindow(800, 600, "Simulation Program");
  rlImGuiSetup(true);
  SetTargetFPS(60);

  ImGuiIO &io = ImGui::GetIO();
  io.ConfigFlags |=
      ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
  io.Fonts->AddFontDefault();
  io.FontGlobalScale = 1.2f;
  ImGui::StyleColorsDark();
  ImGui::GetStyle().ScaleAllSizes(io.FontGlobalScale);

  // Styles
  ImGuiStyle &style = ImGui::GetStyle();
  style.WindowRounding = 10.0f;
  style.FrameRounding = 6.0f;
  style.PopupRounding = 7.0f;
  style.ScrollbarRounding = 7.0f;
  style.WindowPadding = ImVec2(14.0f, 14.0f);
  style.FramePadding = ImVec2(10.0f, 6.0f);
  style.ItemSpacing = ImVec2(10.0f, 7.0f);
  style.WindowBorderSize = 0.0f;
  style.FrameBorderSize = 0.0f;

  // Scale all ImGui sizes according to the global scale
  ImGui::GetStyle().ScaleAllSizes(io.FontGlobalScale);

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(LIGHTGRAY);

    rlImGuiBegin();

    if (ImGui::BeginMainMenuBar()) {
      if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("Save", "Ctrl+S")) {
          // Daten speichern
        }
        if (ImGui::MenuItem("Open", "Ctrl+O")) {
          // Daten laden
        }
        ImGui::Separator();

        if (ImGui::MenuItem("Exit", "Alt+F4")) {
          CloseWindow();
        }
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Edit")) {
        if (ImGui::MenuItem("Undo", "Ctrl+Z")) {
          // Undo action
        }
        if (ImGui::MenuItem("Redo", "Ctrl+Y")) {
          // Redo action
        }
        ImGui::Separator();
        if (ImGui::MenuItem("Settings")) {
          // Settings action
        }
        ImGui::EndMenu();
      }
      if (ImGui::BeginMenu("Simulation")) {
        if (ImGui::MenuItem("Start")) {
          // Start action
        }
        if (ImGui::MenuItem("Pause")) {
          // Pause action
        }
        ImGui::EndMenu();
      }

      if (ImGui::BeginMenu("Help")) {
        ImGui::MenuItem("Guide");
        ImGui::MenuItem("About");
        ImGui::EndMenu();
      }
      ImGui::EndMainMenuBar();
    }
    rlImGuiEnd();
    EndDrawing();
  }

  rlImGuiShutdown();
  CloseWindow();
  return 0;
}