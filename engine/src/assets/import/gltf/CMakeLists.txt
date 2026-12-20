# Shared glTF document, accessor and animation import
target_sources(novacore_engine PRIVATE
    engine/src/assets/import/gltf/GltfAnimationBridge.cpp
    engine/src/assets/import/gltf/GltfDocument.cpp
    engine/src/assets/import/gltf/GltfAccessors.cpp
    engine/src/assets/import/gltf/GltfSource.cpp
    engine/src/assets/import/gltf/GltfMetadata.cpp
)
