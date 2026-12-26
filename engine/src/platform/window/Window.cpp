#include "novacore/platform/Window.hpp"

#include "novacore/core/Log.hpp"

#if NOVACORE_HAS_SDL3
#include <SDL3/SDL.h>
#endif

#include <algorithm>
#include <cstdint>
#include <limits>

namespace novacore::platform {

#if NOVACORE_HAS_SDL3
namespace {

[[nodiscard]] std::uint16_t keyCodeFromSdl(SDL_Keycode key) {
    switch (key) {
    case SDLK_RETURN:
        return 13;
    case SDLK_ESCAPE:
        return 27;
    case SDLK_SPACE:
        return 32;
    case SDLK_F1:
        return 112;
    case SDLK_F2:
        return 113;
    case SDLK_UP:
        return 1000;
    case SDLK_DOWN:
        return 1001;
    case SDLK_LEFT:
        return 1002;
    case SDLK_RIGHT:
        return 1003;
    case SDLK_LSHIFT:
        return 160;
    case SDLK_LALT:
        return 164;
    case SDLK_RSHIFT:
        return 161;
    case SDLK_RALT:
        return 165;
    default:
        break;
    }

    if (key >= SDLK_A && key <= SDLK_Z) {
        return static_cast<std::uint16_t>('A' + (key - SDLK_A));
    }
    if (key <= static_cast<SDL_Keycode>(std::numeric_limits<std::uint16_t>::max())) {
        return static_cast<std::uint16_t>(key);
    }
    return 0;
}

[[nodiscard]] float normalizedGamepadAxis(Sint16 value) {
    const float divisor = value < 0 ? 32768.0F : 32767.0F;
    return std::clamp(static_cast<float>(value) / divisor, -1.0F, 1.0F);
}

} // namespace
#endif

Window::~Window() {
    shutdown();
}

bool Window::create(const WindowDesc& desc) {
    width_ = desc.width;
    height_ = desc.height;
    shouldClose_ = false;
    inputSnapshot_.clear();

#if NOVACORE_HAS_SDL3
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_EVENTS)) {
        core::logError("platform", SDL_GetError());
        headless_ = true;
        return false;
    }

    SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;
#if NOVACORE_HAS_VULKAN
    if (desc.preferVulkan) {
        flags = static_cast<SDL_WindowFlags>(flags | SDL_WINDOW_VULKAN);
    }
#else
    (void)desc.preferVulkan;
#endif

    SDL_Window* window = SDL_CreateWindow(desc.title.c_str(), desc.width, desc.height, flags);
    if (window == nullptr) {
        core::logError("platform", SDL_GetError());
        headless_ = true;
        return false;
    }

    handle_ = window;
    headless_ = false;
    core::logInfo("platform", "SDL3 window created");
    return true;
#else
    (void)desc;
    headless_ = true;
    core::logWarning("platform", "SDL3 unavailable; using headless window fallback");
    return false;
#endif
}

bool Window::setTextEntry(bool enabled) {
    if (textEntry_ == enabled) return true;
#if NOVACORE_HAS_SDL3
    auto* window = static_cast<SDL_Window*>(handle_);
    if (window && (enabled ? SDL_StartTextInput(window) : SDL_StopTextInput(window))) {
        textEntry_ = enabled;
        return true;
    }
#endif
    return false;
}

std::string Window::clipboardText(std::size_t byteLimit) const {
#if NOVACORE_HAS_SDL3
    if (!handle_ || SDL_GetKeyboardFocus() != handle_ || !byteLimit) return {};
    char* value = SDL_GetClipboardText();
    if (!value) return {};
    std::string text;
    if (std::char_traits<char>::length(value) <= byteLimit) text = value;
    SDL_free(value);
    return text;
#else
    (void)byteLimit;
    return {};
#endif
}

void Window::pollEvents(InputSystem& input) {
    input.beginFrame();
    inputSnapshot_.beginFrame();
    edits_.clear();

#if NOVACORE_HAS_SDL3
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_EVENT_QUIT:
            shouldClose_ = true;
            break;
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            if (handle_ && event.window.windowID==SDL_GetWindowID(static_cast<SDL_Window*>(handle_)))
                shouldClose_ = true;
            break;
        case SDL_EVENT_TEXT_INPUT:
            if (textEntry_ && event.text.text && handle_ &&
                event.text.windowID == SDL_GetWindowID(static_cast<SDL_Window*>(handle_)))
                edits_.push_back({TextEdit::Kind::Insert, event.text.text});
            break;
        case SDL_EVENT_KEY_DOWN:
            if (textEntry_ && handle_ && event.key.windowID == SDL_GetWindowID(static_cast<SDL_Window*>(handle_))) {
                if (event.key.key == SDLK_BACKSPACE) edits_.push_back({TextEdit::Kind::Backspace});
                if (!event.key.repeat && (event.key.mod & (SDL_KMOD_CTRL | SDL_KMOD_GUI))) {
                    if (event.key.key == SDLK_V) edits_.push_back({TextEdit::Kind::Paste});
                    if (event.key.key == SDLK_A) edits_.push_back({TextEdit::Kind::SelectAll});
                }
            }
            input.noteKeyboardMouseActivity();
            inputSnapshot_.setButton(
                InputControl{InputControlKind::KeyboardKey, keyCodeFromSdl(event.key.key)},
                true,
                InputDeviceKind::KeyboardMouse);
            break;
        case SDL_EVENT_KEY_UP:
            input.noteKeyboardMouseActivity();
            inputSnapshot_.setButton(
                InputControl{InputControlKind::KeyboardKey, keyCodeFromSdl(event.key.key)},
                false,
                InputDeviceKind::KeyboardMouse);
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            input.noteKeyboardMouseActivity();
            inputSnapshot_.setPointerPosition(
                {static_cast<float>(event.button.x), static_cast<float>(event.button.y)},
                InputDeviceKind::KeyboardMouse);
            inputSnapshot_.setButton(
                InputControl{InputControlKind::MouseButton, static_cast<std::uint16_t>(event.button.button)},
                true,
                InputDeviceKind::KeyboardMouse);
            break;
        case SDL_EVENT_MOUSE_BUTTON_UP:
            input.noteKeyboardMouseActivity();
            inputSnapshot_.setPointerPosition(
                {static_cast<float>(event.button.x), static_cast<float>(event.button.y)},
                InputDeviceKind::KeyboardMouse);
            inputSnapshot_.setButton(
                InputControl{InputControlKind::MouseButton, static_cast<std::uint16_t>(event.button.button)},
                false,
                InputDeviceKind::KeyboardMouse);
            break;
        case SDL_EVENT_MOUSE_MOTION:
            input.noteKeyboardMouseActivity();
            inputSnapshot_.setPointerPosition(
                {static_cast<float>(event.motion.x), static_cast<float>(event.motion.y)},
                InputDeviceKind::KeyboardMouse);
            inputSnapshot_.addAxisDelta(
                InputControl{InputControlKind::MouseAxis, 0},
                static_cast<float>(event.motion.xrel),
                InputDeviceKind::KeyboardMouse);
            inputSnapshot_.addAxisDelta(
                InputControl{InputControlKind::MouseAxis, 1},
                static_cast<float>(event.motion.yrel),
                InputDeviceKind::KeyboardMouse);
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            input.noteKeyboardMouseActivity();
            inputSnapshot_.addAxisDelta({InputControlKind::MouseAxis, 2}, event.wheel.y, InputDeviceKind::KeyboardMouse);
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            input.noteControllerConnected(static_cast<std::int32_t>(event.gdevice.which), "SDL Gamepad");
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            input.noteControllerDisconnected(static_cast<std::int32_t>(event.gdevice.which));
            break;
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
            input.noteControllerActivity();
            inputSnapshot_.setButton(
                InputControl{InputControlKind::GamepadButton, static_cast<std::uint16_t>(event.gbutton.button)},
                true,
                InputDeviceKind::Controller);
            break;
        case SDL_EVENT_GAMEPAD_BUTTON_UP:
            input.noteControllerActivity();
            inputSnapshot_.setButton(
                InputControl{InputControlKind::GamepadButton, static_cast<std::uint16_t>(event.gbutton.button)},
                false,
                InputDeviceKind::Controller);
            break;
        case SDL_EVENT_GAMEPAD_AXIS_MOTION:
            input.noteControllerActivity();
            inputSnapshot_.setAxis(
                InputControl{InputControlKind::GamepadAxis, static_cast<std::uint16_t>(event.gaxis.axis)},
                normalizedGamepadAxis(event.gaxis.value),
                InputDeviceKind::Controller);
            break;
        case SDL_EVENT_WINDOW_RESIZED:
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            width_ = std::max(1, event.window.data1);
            height_ = std::max(1, event.window.data2);
            ++drawableRevision_;
            break;
        case SDL_EVENT_WINDOW_DISPLAY_CHANGED:
        case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
        case SDL_EVENT_WINDOW_MAXIMIZED:
        case SDL_EVENT_WINDOW_MINIMIZED:
        case SDL_EVENT_WINDOW_RESTORED:
            ++drawableRevision_;
            break;
        default:
            break;
        }
    }
#else
    (void)input;
#endif
}

void Window::setTitle(const std::string& title) {
#if NOVACORE_HAS_SDL3
    if (handle_ != nullptr) {
        SDL_SetWindowTitle(static_cast<SDL_Window*>(handle_), title.c_str());
    }
#else
    (void)title;
#endif
}

bool Window::setRelativeMouseMode(bool enabled) {
#if NOVACORE_HAS_SDL3
    if (handle_ == nullptr) {
        relativeMouseMode_ = false;
        return false;
    }

    if (!SDL_SetWindowRelativeMouseMode(static_cast<SDL_Window*>(handle_), enabled)) {
        core::logWarning("platform", "Relative mouse mode failed: " + std::string(SDL_GetError()));
        relativeMouseMode_ = SDL_GetWindowRelativeMouseMode(static_cast<SDL_Window*>(handle_));
        return false;
    }

    relativeMouseMode_ = SDL_GetWindowRelativeMouseMode(static_cast<SDL_Window*>(handle_));
    return relativeMouseMode_ == enabled;
#else
    (void)enabled;
    relativeMouseMode_ = false;
    return false;
#endif
}

void Window::shutdown() {
    textEntry_ = false;
    edits_.clear();
    relativeMouseMode_ = false;
#if NOVACORE_HAS_SDL3
    if (handle_ != nullptr) {
        SDL_DestroyWindow(static_cast<SDL_Window*>(handle_));
        handle_ = nullptr;
        SDL_Quit();
    }
#else
    handle_ = nullptr;
#endif
    headless_ = true;
}

bool Window::shouldClose() const {
    return shouldClose_;
}

bool Window::isHeadless() const {
    return headless_;
}

bool Window::relativeMouseMode() const {
    return relativeMouseMode_;
}

void* Window::nativeHandle() const {
    return handle_;
}

const InputSnapshot& Window::inputSnapshot() const {
    return inputSnapshot_;
}

std::int32_t Window::width() const {
    return width_;
}

std::int32_t Window::height() const {
    return height_;
}

} // namespace novacore::platform







