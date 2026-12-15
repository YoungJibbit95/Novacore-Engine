#pragma once

#include <optional>
#include <utility>

namespace novacore::render::detail {

// For serial recording. Every directional depth pass invalidates before and after recording.
template <typename CommandBuffer, typename Pipeline>
class ShadowCasterBindings final {
  public:
    void reset() { bound_.reset(); }

    template <typename RecordBind>
    void bind(CommandBuffer command, Pipeline pipeline, RecordBind&& recordBind) {
        const auto next = std::pair{command, pipeline};
        if (bound_ == next) return;
        recordBind(command, pipeline);
        bound_ = next;
    }

  private:
    std::optional<std::pair<CommandBuffer, Pipeline>> bound_;
};

} // namespace novacore::render::detail
