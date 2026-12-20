# Character contact, sweep and movement mechanics
target_sources(novacore_engine PRIVATE
    engine/src/physics/character/CharacterController.cpp
    engine/src/physics/character/CharacterContacts.cpp
    engine/src/physics/character/CharacterSweepFootprint.cpp
    engine/src/physics/character/CharacterSweepHits.cpp
    engine/src/physics/character/CharacterSweeps.cpp
    engine/src/physics/character/CharacterProbes.cpp
)
