# NovaCore Core subsystem sources
target_sources(novacore_engine PRIVATE
    engine/src/core/runtime/Application.cpp
    engine/src/core/config/Config.cpp
    engine/src/core/config/ConfigDocument.cpp
    engine/src/core/config/ConfigRegistry.cpp
    engine/src/core/runtime/FixedStep.cpp
    engine/src/core/diagnostics/Log.cpp
)
