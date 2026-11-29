# Tools

Build `novacore_asset_inspect` explicitly from a standalone engine build. Pass a cooked glTF or GLB to exercise the public runtime mesh importer and print geometry counts, material texture bindings, skin sizes and clip channels. Import diagnostics go to stderr and an unsuccessful import returns a nonzero status. This is a CPU import check. Use a Vulkan consumer for device and visual acceptance.

```powershell
cmake --build build/windows-vs2022-no-deps-ci --config Debug --target novacore_asset_inspect
& ./build/windows-vs2022-no-deps-ci/Debug/novacore_asset_inspect.exe $assetPath
```







