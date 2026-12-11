#include <cstdio>
#include <imgui.h>
#include <raylib.h>
#include <rlImGui.h>
#include <string>
#include <window.hpp>

namespace Window {
// Dark mode flag and window title for the simulation program.
bool isDarkMode = true;
std::string windowTitle;
std::string darkModeText = "Light Mode";
bool showAboutWindow = false;

// Window and ImGui management for the simulation program.
// A const char* stores the memory address of the first character of a
// string literal. The string itself resides in memory as a constant character
// array; these pointers can change the address, but not the text.
constexpr const char *ProjectName = "Simulation Program";
constexpr const char *ProjectVersion = "1.0.0";
constexpr const char *CopyrightText = "Copyright (c) 2025";
constexpr const char *GitHubUrl = "https://github.com/DomiusTheProgrammer";

// Initialize the window and ImGui context
void Initialize(const char *title, int width, int height) {
  windowTitle = title;
  InitWindow(width, height, title);
  SetTargetFPS(60);
  SetupImGui();
}

// Setup ImGui style and configuration
void SetupImGui() {
  rlImGuiSetup(true);
  ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  ImGui::GetIO().FontGlobalScale = 1.4f;
  ImGui::StyleColorsDark();

  // Style settings
  ImGuiStyle &style = ImGui::GetStyle();
  style.WindowRounding = 10.0f;
  style.FrameRounding = 6.0f;
  style.PopupRounding = 7.0f;
  style.WindowPadding = ImVec2(14.0f, 14.0f);
  style.FramePadding = ImVec2(10.0f, 6.0f);
  style.ItemSpacing = ImVec2(10.0f, 7.0f);

  // Colors for the ImGui style
  style.Colors[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.09f, 0.12f, 1.0f);
  style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.06f, 0.07f, 0.09f, 1.0f);
}

// Begin a new frame with a cleared, empty black screen
void BeginFrame() {
  BeginDrawing();
  ClearBackground(WHITE);
  rlImGuiBegin();
}

// Draw the ImGui interface and physic information
void Draw(const Physic &physic) {
  // Create the application's main menu bar.
  if (ImGui::BeginMainMenuBar()) {
    // File operations such as creating, loading, and saving simulations.
    if (ImGui::BeginMenu("File")) {
      if (ImGui::MenuItem("New")) {
        ImGui::CloseCurrentPopup();
        ClearBackground(BLACK);
      }
      if (ImGui::MenuItem("Open", "Ctrl + O")) {
        // TODO: Load simulation data.
      }
      if (ImGui::MenuItem("Save", "Ctrl + S")) {
        // TODO: Save simulation data.
      }
      if (ImGui::MenuItem("Exit")) {
        CloseWindow();
      }
      ImGui::EndMenu();
    }

    // Application configuration.
    if (ImGui::BeginMenu("Edit")) {
      if (ImGui::MenuItem("Settings")) {
        // TODO: Open the settings window.
      }
      ImGui::EndMenu();
    }

    // Appearance and application information.
    if (ImGui::BeginMenu("Help")) {
      if (ImGui::MenuItem(darkModeText.c_str(), nullptr)) {
        ToggleDarkMode();
      }
      if (ImGui::MenuItem("About")) {
        showAboutWindow = true;
      }
      ImGui::EndMenu();
    }

    ImGui::EndMainMenuBar();
  }

  // About window.
  if (showAboutWindow) {
    const ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(420.0f, 0.0f), ImGuiCond_Appearing);

    if (ImGui::Begin("About", &showAboutWindow,
                     ImGuiWindowFlags_NoCollapse |
                         ImGuiWindowFlags_AlwaysAutoResize)) {
      // Display project information.
      ImGui::Text("%s", ProjectName);
      ImGui::Separator();
      ImGui::Text("Version: %s", ProjectVersion);
      ImGui::TextUnformatted(CopyrightText);
      ImGui::Spacing();

      // Center the GitHub button horizontally.
      constexpr ImVec2 githubButtonSize = ImVec2(180.0f, 42.0f);
      ImGui::SetCursorPosX(
          ImGui::GetCursorPosX() +
          (ImGui::GetContentRegionAvail().x - githubButtonSize.x) * 0.5f);

      if (ImGui::Button("To my GitHub-Page", githubButtonSize)) {
        OpenURL(GitHubUrl);
      }

      ImGui::Spacing();

      // Center the close button horizontally.
      constexpr ImVec2 exitButtonSize = ImVec2(180.0f, 42.0f);
      ImGui::SetCursorPosX(
          ImGui::GetCursorPosX() +
          (ImGui::GetContentRegionAvail().x - exitButtonSize.x) * 0.5f);

      if (ImGui::Button("Close", exitButtonSize)) {
        showAboutWindow = false;
      }
    }
    ImGui::End();
  }

  // Display live physics values in a status bar at the bottom.
  const ImVec2 size = ImGui::GetIO().DisplaySize;
  ImGui::SetNextWindowPos(ImVec2(0.0f, size.y), ImGuiCond_Always,
                          ImVec2(0.0f, 1.0f));
  ImGui::SetNextWindowSize(ImVec2(size.x, 0.0f), ImGuiCond_Always);

  if (ImGui::Begin("Status bar", nullptr,
                   ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                       ImGuiWindowFlags_NoSavedSettings)) {
    const Vec2 position = physic.GetPosition();
    const Vec2 velocity = physic.GetVelocity();

    // Display the position and velocity of the physics object.
    ImGui::Text("Position: %.2f, %.2f", position.x, position.y);

    // Format the velocity text for display.
    char velocityText[64];
    // Format the velocity text into the buffer.
    snprintf(velocityText, sizeof(velocityText), "Velocity: %.2f, %.2f",
             velocity.x, velocity.y);
    // Display the velocity text on the same line, aligned to the right.
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetWindowContentRegionMax().x -
                         ImGui::CalcTextSize(velocityText).x);

    ImGui::TextUnformatted(velocityText);
  }
  ImGui::End();
}

void ToggleDarkMode() {
  if (Window::isDarkMode) {
    ImGui::StyleColorsLight();
    Window::isDarkMode = false;
    Window::darkModeText = "Dark Mode";
  } else {
    ImGui::StyleColorsDark();
    Window::isDarkMode = true;
    Window::darkModeText = "Light Mode";
  }
}

// End the frame and render the ImGui interface
void EndFrame() {
  rlImGuiEnd();
  EndDrawing();
}

// Shutdown the ImGui context and close the window
void Shutdown() {
  rlImGuiShutdown();
  CloseWindow();
}

// Check if the window should close
bool ShouldClose() { return WindowShouldClose(); }
} // namespace Window