# NovaCore Physics subsystem sources
target_sources(novacore_engine PRIVATE
    engine/src/physics/CharacterController.cpp
    engine/src/physics/authoring/AuthoredCollision.cpp
    engine/src/physics/character/CharacterContacts.cpp
    engine/src/physics/character/CharacterSweepFootprint.cpp
    engine/src/physics/character/CharacterSweepHits.cpp
    engine/src/physics/character/CharacterSweeps.cpp
    engine/src/physics/character/CharacterProbes.cpp
    engine/src/physics/replay/CharacterMotorReplay.cpp
    engine/src/physics/replay/SandboxMovementScript.cpp
    engine/src/physics/PhysicsSystem.cpp
    engine/src/physics/RigidBodyWorld.cpp
)
