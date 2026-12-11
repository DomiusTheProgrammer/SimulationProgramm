#include <physic.hpp>
#include <raylib.h>
#include <window.hpp>

int main() {
  Window::Initialize("Simulation Program", 800, 600);
  Physic physic;

  while (!Window::ShouldClose()) {
    physic.Update(GetFrameTime());

    Window::BeginFrame();
    Window::Draw(physic);
    Window::DrawMenu();
    Window::EndFrame();
  }

  Window::Shutdown();
  return 0;
}