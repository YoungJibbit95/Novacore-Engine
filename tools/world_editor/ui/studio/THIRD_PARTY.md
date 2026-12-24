# Editor UI dependency

The optional Studio shell uses Dear ImGui **v1.91.9b-docking** at immutable
commit [4806a1924ff6181180bf5e4b8b79ab4394118875](https://github.com/ocornut/imgui/tree/4806a1924ff6181180bf5e4b8b79ab4394118875).
The annotated tag resolves to that exact commit. License: MIT (Omar Cornut,
2014–2025); see the pinned upstream LICENSE.txt. Reviewed the pinned
imgui.h, imgui_internal.h docking entry points and SDL3 backend event/IME/
frame contracts. This is a focused dependency/API/license check, not an
exhaustive third-party security audit. No source modification or vendored
binary. CMake fetch is opt-in; source overrides follow FetchContent's normal
developer mechanism. No dependency enters installed Engine SDK/server/game.
The existing public UiDrawData adapter owns rendering, texture lifetime and
Vulkan synchronization. No imgui_impl_vulkan backend or second Vulkan device.
Only one OS window is supported. DockBuilder is internal upstream API,
isolated in the Studio shell and pinned for this reason. ImGuizmo integration
is a later explicit milestone after viewport and transform acceptance.

## Bundled editor fonts

The unmodified variable TrueType files from Google Fonts ship under the
SIL Open Font License 1.1. The local filenames simplify packaging. The
upstream names, source URLs, byte lengths and Git blob identities are in
[manifest.jsonl](../../studio-fonts/manifest.jsonl). Redistribute the
original licenses with the files.

- [Manrope](../../studio-fonts/Manrope-OFL.txt) supplies the body text.
- [Sora](../../studio-fonts/Sora-OFL.txt) supplies headings.

The pinned ImGui font builder uses the fonts' default outlines. Studio does
not require platform font registration, network access or axis overrides.
