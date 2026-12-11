#include <imgui.h>
#include <raylib.h>
#include <rlImGui.h>

int main() {
  InitWindow(800, 600, "Simulation Program");
  rlImGuiSetup(true);
  SetTargetFPS(60);

#pragma region ImGui Setup
  ImGuiIO &io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  io.FontGlobalScale = 1.4f; // Größere Schrift
#pragma endregion

  ImGui::StyleColorsDark();

#pragma region Style Settings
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
#pragma endregion

#pragma region Colors and Accents
  const ImVec4 accent = ImVec4(0.24f, 0.50f, 0.95f, 1.0f);
  style.Colors[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.09f, 0.12f, 1.0f);
  style.Colors[ImGuiCol_Header] = ImVec4(0.18f, 0.32f, 0.53f, 1.0f);
  style.Colors[ImGuiCol_HeaderHovered] = accent;
  style.Colors[ImGuiCol_Button] = ImVec4(0.18f, 0.32f, 0.53f, 1.0f);
  style.Colors[ImGuiCol_ButtonHovered] = accent;
  style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.15f, 0.40f, 0.80f, 1.0f);
  style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.06f, 0.07f, 0.09f, 1.0f);
  style.Colors[ImGuiCol_PopupBg] = ImVec4(0.10f, 0.11f, 0.15f, 1.0f);
#pragma endregion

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