# Postprocessing and scene-color resource ownership
target_sources(novacore_engine PRIVATE
    engine/src/render/postprocessing/PostProcessPass.cpp
    engine/src/render/postprocessing/gtao/GtaoPass.cpp
    engine/src/render/postprocessing/history/WorldHistoryPass.cpp
    engine/src/render/postprocessing/resolve/HdrResolvePass.cpp
    engine/src/render/postprocessing/resolve/AdaptiveHdrPass.cpp
    engine/src/render/postprocessing/scene_color/SceneColorCopy.cpp
)
