#include <novacore/platform/Window.hpp>
#include <novacore/render/Renderer.hpp>

int main() {
    novacore::platform::Window window;
    novacore::render::Renderer renderer;
    if (!renderer.create(window, {.preferVulkan = false}) || !renderer.isReady()) return 1;
    novacore::render::RenderFrameInfo frame;
    renderer.beginFrame(frame);
    renderer.endFrame();
    renderer.shutdown();
    return renderer.isReady() ? 2 : 0;
}
