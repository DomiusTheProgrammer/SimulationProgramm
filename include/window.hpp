#pragma once

#include <physic.hpp>

namespace Window {

void Initialize(const char *title, int width, int height);
void SetupImGui();
void BeginFrame();
void Draw(const Physic &physic);
void EndFrame();
void Shutdown();

bool ShouldClose();
void ToggleDarkMode();

} // namespace Window