# NovaCore Assets subsystem sources
include("${CMAKE_CURRENT_LIST_DIR}/import/gltf/CMakeLists.txt")

target_sources(novacore_engine PRIVATE
    engine/src/assets/import/image/ImageDecoder.cpp
    engine/src/assets/catalog/AssetManifest.cpp
    engine/src/assets/catalog/AssetRegistry.cpp
    engine/src/assets/streaming/AssetStreamer.cpp
    engine/src/assets/catalog/AssetTypes.cpp
    engine/src/assets/world/StaticWorldMesh.cpp
    engine/src/assets/world/WorldSurface.cpp
)
