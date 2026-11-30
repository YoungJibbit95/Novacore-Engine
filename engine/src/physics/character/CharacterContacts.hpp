#pragma once

#include "novacore/physics/CharacterController.hpp"

namespace novacore::physics::detail::character {

// Preserve contact identity, normalization, replacement and stable order.
// The caller owns result storage and simulation ordering.
void appendContact(CharacterResolveResult& result, CharacterContact contact);
void finalizeContacts(CharacterResolveResult& result);
} // namespace novacore::physics::detail::character
