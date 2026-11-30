#include "novacore/platform/AudioOutput.hpp"

#if NOVACORE_HAS_SDL3
#include "novacore/core/Log.hpp"
#include <SDL3/SDL.h>
#include <array>
#include <string>
#endif

namespace novacore::platform {

struct AudioOutput::Playback final {
#if NOVACORE_HAS_SDL3
    struct Voice {
        SDL_AudioStream* stream = nullptr;
        unsigned priority = 0;
    };
    SDL_AudioDeviceID device = 0;
    std::array<Voice, voiceCount> voices{};

    ~Playback() {
        for (auto& voice : voices) {
            if (voice.stream) SDL_DestroyAudioStream(voice.stream);
        }
        if (device) SDL_CloseAudioDevice(device);
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
#endif
};

AudioOutput::AudioOutput() = default;
AudioOutput::~AudioOutput() = default;
void AudioOutput::close() { playback_.reset(); }
bool AudioOutput::ready() const { return playback_ != nullptr; }

bool AudioOutput::open() {
    if (ready()) return true;
#if NOVACORE_HAS_SDL3
    auto reportError = [] {
        core::logWarning("audio", std::string("Playback unavailable: ") + SDL_GetError());
        return false;
    };
    if (!SDL_InitSubSystem(SDL_INIT_AUDIO)) return reportError();
    auto playback = std::make_unique<Playback>();
    const SDL_AudioSpec spec{SDL_AUDIO_S16, 1, sampleRate};
    playback->device = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec);
    if (!playback->device) return reportError();
    for (auto& voice : playback->voices) {
        voice.stream = SDL_CreateAudioStream(&spec, &spec);
        if (!voice.stream || !SDL_BindAudioStream(playback->device, voice.stream) ||
            !SDL_SetAudioStreamGain(voice.stream, 0.95F / voiceCount)) return reportError();
    }
    if (!SDL_ResumeAudioDevice(playback->device)) return reportError();
    const char* name = SDL_GetAudioDeviceName(playback->device);
    core::logInfo("audio", std::string("Playback ready: ") + (name ? name : "default device"));
    playback_ = std::move(playback);
    return true;
#else
    return false;
#endif
}

bool AudioOutput::play(std::span<const std::int16_t> samples, unsigned priority) {
#if NOVACORE_HAS_SDL3
    if (!ready() || samples.empty() || samples.size() > sampleRate) return false;
    auto deviceFailure = [this] {
        core::logWarning("audio", std::string("Playback stopped: ") + SDL_GetError());
        close();
        return false;
    };
    Playback::Voice* candidate = nullptr;
    bool replace = false;
    for (auto& voice : playback_->voices) {
        const int queued = SDL_GetAudioStreamQueued(voice.stream);
        if (queued < 0) return deviceFailure();
        if (queued == 0) {
            candidate = &voice;
            replace = false;
            break;
        }
        if (voice.priority < priority && (!candidate || voice.priority < candidate->priority)) {
            candidate = &voice;
            replace = true;
        }
    }
    if (!candidate) return false;
    if ((replace && !SDL_ClearAudioStream(candidate->stream)) ||
        !SDL_PutAudioStreamData(candidate->stream, samples.data(), static_cast<int>(samples.size_bytes())) ||
        !SDL_FlushAudioStream(candidate->stream)) return deviceFailure();
    candidate->priority = priority;
    return true;
#else
    (void)samples;
    (void)priority;
    return false;
#endif
}

} // namespace novacore::platform
