#pragma once

#include <cstdint>
#include <memory>
#include <span>

namespace novacore::platform {

// Short mono PCM effects. Calls belong to the application thread; submitted samples are copied.
class AudioOutput final {
public:
    static constexpr int sampleRate = 24000;
    static constexpr int voiceCount = 4;

    AudioOutput();
    ~AudioOutput();
    AudioOutput(const AudioOutput&) = delete;
    AudioOutput& operator=(const AudioOutput&) = delete;

    [[nodiscard]] bool open();
    void close();
    [[nodiscard]] bool ready() const;
    // When every voice is busy a higher priority cue can replace a lower priority one.
    [[nodiscard]] bool play(std::span<const std::int16_t> samples, unsigned priority);

private:
    struct Playback;
    std::unique_ptr<Playback> playback_;
};

} // namespace novacore::platform
