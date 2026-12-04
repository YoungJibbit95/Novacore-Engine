#include "novacore/physics/MovementSimulation.hpp"

#include <algorithm>

namespace novacore::physics {

std::vector<CharacterMotorCommand> makeSandboxMovementScript(std::uint32_t tickCount) {
    const std::uint32_t totalTicks = std::clamp(tickCount, 1U, 720U);
    const std::uint32_t sprintTicks = std::max(12U, totalTicks / 3U);
    const std::uint32_t jumpTicks = std::max(12U, totalTicks / 8U);
    const std::uint32_t crouchTicks = std::max(12U, totalTicks / 5U);
    const std::uint32_t turnTicks = std::max(12U, totalTicks / 4U);
    std::vector<CharacterMotorCommand> script;
    script.reserve(5U);
    auto remaining = totalTicks;
    const auto appendPhase = [&](const CharacterMotorInput& input, std::uint32_t duration, const char* label) {
        const auto ticks = std::min(remaining, duration);
        if (ticks > 0U) {
            script.push_back({input, ticks, label});
            remaining -= ticks;
        }
    };
    CharacterMotorInput sprint{};
    sprint.forward = {0.0F, 0.0F, 1.0F};
    sprint.move = {0.0F, 0.0F, 1.0F};
    sprint.sprintHeld = true;
    appendPhase(sprint, sprintTicks, "sprint_forward");

    CharacterMotorInput jump = sprint;
    jump.jumpPressed = true;
    appendPhase(jump, jumpTicks, "jump_arc");

    CharacterMotorInput crouch{};
    crouch.forward = {0.0F, 0.0F, 1.0F};
    crouch.move = {0.0F, 0.0F, 1.0F};
    crouch.crouchHeld = true;
    appendPhase(crouch, crouchTicks, "crouch_slide_probe");

    CharacterMotorInput turn{};
    turn.forward = {-1.0F, 0.0F, 0.35F};
    turn.move = {0.0F, 0.0F, 1.0F};
    turn.sprintHeld = true;
    appendPhase(turn, turnTicks, "wall_probe_turn");

    CharacterMotorInput settle{};
    settle.forward = {-1.0F, 0.0F, 0.35F};
    settle.move = {0.0F, 0.0F, 1.0F};
    appendPhase(settle, remaining, "settle");
    return script;
}

} // namespace novacore::physics
