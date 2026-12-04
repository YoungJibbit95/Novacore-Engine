# NovaCore Assets subsystem sources
target_sources(novacore_engine PRIVATE
    engine/src/assets/GltfAnimationBridge.cpp
    engine/src/assets/GltfDocument.cpp
    engine/src/assets/import/gltf/GltfAccessors.cpp
    engine/src/assets/import/gltf/GltfSource.cpp
    engine/src/assets/GltfMetadata.cpp
    engine/src/assets/ImageDecoder.cpp
    engine/src/assets/AssetManifest.cpp
    engine/src/assets/AssetRegistry.cpp
    engine/src/assets/AssetStreamer.cpp
    engine/src/assets/AssetTypes.cpp
    engine/src/assets/StaticWorldMesh.cpp
    engine/src/assets/WorldSurface.cpp
)
