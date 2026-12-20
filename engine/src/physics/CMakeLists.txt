# NovaCore Physics subsystem sources
include("${CMAKE_CURRENT_LIST_DIR}/character/CMakeLists.txt")

target_sources(novacore_engine PRIVATE
    engine/src/physics/authoring/AuthoredCollision.cpp
    engine/src/physics/replay/CharacterMotorReplay.cpp
    engine/src/physics/replay/SandboxMovementScript.cpp
    engine/src/physics/simulation/PhysicsSystem.cpp
    engine/src/physics/rigidbody/RigidBodyWorld.cpp
)
