#pragma once

#include "novacore/platform/InputAction.hpp"
#include "novacore/platform/Input.hpp"

#include <cstdint>
#include <string>
#include <span>
#include <vector>

namespace novacore::platform {

struct TextEdit {
    enum class Kind { Insert, Backspace, SelectAll, Paste };
    Kind kind;
    std::string text{};
};

struct WindowDesc final {
    std::string title = "NovaCore";
    std::int32_t width = 1280;
    std::int32_t height = 720;
    bool preferVulkan = true;
};

class Window final {
public:
    Window() = default;
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool create(const WindowDesc& desc);
    void pollEvents(InputSystem& input);
    // Opt in while a field has focus. Committed UTF-8 edits live until the next poll.
    bool setTextEntry(bool enabled);
    [[nodiscard]] std::span<const TextEdit> textEdits() const { return edits_; }
    // Call only in response to a paste gesture. Oversized values are rejected whole.
    [[nodiscard]] std::string clipboardText(std::size_t byteLimit) const;
    void setTitle(const std::string& title);
    [[nodiscard]] bool setRelativeMouseMode(bool enabled);
    void shutdown();

    [[nodiscard]] bool shouldClose() const;
    // A document-owning tool may cancel a user-requested close after confirmation.
    void cancelCloseRequest() { shouldClose_=false; }
    [[nodiscard]] bool isHeadless() const;
    [[nodiscard]] bool relativeMouseMode() const;
    [[nodiscard]] void* nativeHandle() const;
    [[nodiscard]] const InputSnapshot& inputSnapshot() const;
    [[nodiscard]] std::int32_t width() const;
    [[nodiscard]] std::int32_t height() const;
    [[nodiscard]] std::uint64_t drawableRevision() const { return drawableRevision_; }

private:
    void* handle_ = nullptr;
    bool shouldClose_ = false;
    bool headless_ = true;
    bool relativeMouseMode_ = false;
    std::int32_t width_ = 0;
    std::int32_t height_ = 0;
    std::uint64_t drawableRevision_ = 0;
    InputSnapshot inputSnapshot_;
    bool textEntry_ = false;
    std::vector<TextEdit> edits_;
};

} // namespace novacore::platform







