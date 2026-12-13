# NovaCore Engine · Studio und Authoring

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

4 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md) · [NovaCore Studio](../../studio/tasks/STU.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](#eng-ed2e9def) | P1 · Offen | 6 | 3 |
| [STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](#eng-aab411d4) | P1 · Offen | 7 | 3 |
| [STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](#eng-04ea9a16) | P1 · Offen | 8 | 4 |
| [STU-09 · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](#eng-112c2eae) | P2 · Offen | 13 | 5 |

<a name="eng-ed2e9def"></a>

## ENG · P1 | STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern

**Offen** · Priorität `mid` · Stufe 6 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · B3 Presentation / Targets: Resize-Lifetime-Gate](BASE.md#eng-b7f1b167) · [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](RND.md#eng-7a184f4b) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](CORE.md#eng-18ba151c)

**Direkte Folgeaufgaben**  [ENG · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](#eng-aab411d4) · [ENG · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](#eng-04ea9a16) · [NEM · STU-P08d · Einen realen Nemisis-Screen über vorhandenen RmlUi-Consumer migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-e9266f5d)

**Bestand / Quellcode:** StudioDrawData erlaubt Font/Thumbnail Texture IDs; UiDrawData 1 Mio vertices/3 Mio indices/10.000 commands, Textures 4096²; Vulkan UI descriptor pool 256. Texture ownership über shared_ptr bis Frame-Slot-Fence.

**Technische Umsetzung:**

- [ ] Premultiplied RGBA8, painter order, clip/scissor und VtxOffset-Validation unverändert absichern <!-- 6dddfd70-96fc-5877-8590-60c3286d199a -->
- [ ] Backendneutrale stabile Texture-/RenderTarget-Referenzen mit Generation und gültiger Frame-Lease definieren <!-- 77299a5f-4b84-5540-9b57-68d199b9f1ff -->
- [ ] Descriptor-/Texture-/Vertex-/Index-Bytebudget und overflow/rejected draw Diagnostics bereitstellen <!-- 5f1d8c11-e99c-5073-979f-5b08bc07fd3f -->
- [ ] Validierungs- und Buffer-Reserve-Kosten messen, Frame-slot Lifetime und Swapchain recreate prüfen <!-- 6926db3b-cd20-5603-ac0c-b908e816ce63 -->
- [ ] ImGui und RmlUi Geometry Consumers gegen invalid range, NaN, stale texture und fractional scissors testen <!-- ecc0addb-9f8b-5858-a55c-926436047622 -->

**Abnahme:** STU-T20–21, T24, T32: gemeinsame UI API ohne Vulkan-Typen in Studio/Game.

**Abhängigkeiten:** ENG · P1 · B3 Presentation / Targets: Resize-Lifetime-Gate · ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen · ENG · P1 · CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren

**Quellen (Audit-Stand):** [`engine/include/novacore/render/UiDrawData.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/UiDrawData.hpp) · [`engine/src/render/UiDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/UiDrawData.cpp) · [`engine/src/render/VulkanUiRenderer.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanUiRenderer.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`game/src/ui/RmlRenderBridge.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/ui/RmlRenderBridge.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`ed2e9def-c653-598c-9ad4-64a6e2bcc7cc` · `Novacore` · `studio` · `STU-03` · `aaa-plan`
<!-- Nexus 3c17f9bd-44d3-5938-a374-fb32a9a37271 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-aab411d4"></a>

## ENG · P1 | STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden

**Offen** · Priorität `mid` · Stufe 7 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](#eng-ed2e9def) · [ENG · Mesh- und Textur-Uploads asynchron batchen](RND.md#eng-484037e2) · [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](RND.md#eng-7a184f4b)

**Direkte Folgeaufgaben**  [ENG · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](#eng-04ea9a16) · [NEM · STU-P08d · Einen realen Nemisis-Screen über vorhandenen RmlUi-Consumer migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-e9266f5d)

**Bestand / Quellcode:** VulkanUiRenderer::upload erstellt temporäre Staging/CommandBuffer und ruft vkQueueWaitIdle(queue). Per-slot Vertex/Index Buffers, 256 Descriptor Sets und retained Sources vorhanden.

**Technische Umsetzung:**

- [ ] Cold-/Warm-Upload und wait time separat instrumentieren <!-- a283abcc-a53a-5492-b7cf-93a532899053 -->
- [ ] Vorhandenen RND-02 Upload Scheduler für Font/Thumbnail/Preview textures verwenden <!-- c11ff619-8399-5a2c-b0ab-235af7157909 -->
- [ ] Pending/Ready/Failed und last-known-good Placeholder mit gültigen Leases anbieten <!-- 56f34667-4a16-54d9-96fa-8d48190cd73d -->
- [ ] Descriptor publication und Retirement erst nach Completion, Resize/Device Loss absichern <!-- d8ed2bc9-9195-50c5-abb6-ff1bf0ffb7d1 -->
- [ ] Schnelle Preview-Wechsel, viele Textures, Font Rebuild und RmlUi Atlas Upload gegen GPU-/CPU-Trace prüfen <!-- ca64415b-8ccb-552e-b64c-463c33f5e0cc -->

**Abnahme:** STU-T21, T24: kein ungeplanter QueueWaitIdle im vereinbarten Warm Path; RND bleibt GPU-Owner.

**Abhängigkeiten:** ENG · P1 · STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern · ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen · ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen

**Quellen (Audit-Stand):** [`engine/src/render/VulkanUiRenderer.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanUiRenderer.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/assets/CatalogThumbnails.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`aab411d4-1444-5588-a9e7-b0ad5a2c3464` · `Novacore` · `studio` · `STU-03` · `aaa-plan`
<!-- Nexus 43bf3b95-61c9-5a85-937a-715830e2ae3c | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-04ea9a16"></a>

## ENG · P1 | STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen

**Offen** · Priorität `mid` · Stufe 8 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](#eng-ed2e9def) · [ENG · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](#eng-aab411d4) · [ENG · B3 Presentation / Targets: Resize-Lifetime-Gate](BASE.md#eng-b7f1b167) · [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](RND.md#eng-7a184f4b)

**Direkte Folgeaufgaben**  [STU · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](../../studio/tasks/STU.md#stu-c35f0efd) · [STU · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](../../studio/tasks/STU.md#stu-ecd7e21b)

**Bestand / Quellcode:** Heute ein zentraler RenderFrameInfo-Viewport; AssetPreview passt Camera an Dockregion im gesamten Fenster an. B3 Target/Resize-Lifetime-Gate existiert; kein allgemeiner Offscreen Preview Contract nachgewiesen.

**Technische Umsetzung:**

- [ ] RenderTargetHandle, format/extent, sampled view, ownership und revision über Renderer API definieren <!-- 3764fb47-6fe8-5c68-8833-0df5c89978d3 -->
- [ ] Erstes einzelnes Asset-Preview-Target mit eigener Kamera und korrektem UI Sampling bereitstellen <!-- 753f473d-a486-5a90-850c-962ea29a9a3e -->
- [ ] Color/Depth, Synchronisation, Frame-slot Leases, resize/minimize und device loss testen <!-- 5562de8a-803b-55d5-b2db-581cf558816c -->
- [ ] RenderTarget-/Descriptor-/VRAM-Budget und dirty publication an RND-01/02 anbinden <!-- 91406203-8224-59c1-9f02-9b44e5330db6 -->
- [ ] Bild- und Input-Parität mit bestehendem zentralen Viewport auf realem Vulkan prüfen <!-- d2fc5a79-81f2-5753-83ba-cf0f31311880 -->

**Abnahme:** STU-T20–24, T32: ein echter unabhängiger Preview Target ohne eigenen Vulkan-Renderer.

**Abhängigkeiten:** ENG · P1 · STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern · ENG · P1 · STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden · ENG · P1 · B3 Presentation / Targets: Resize-Lifetime-Gate · ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen

**Quellen (Audit-Stand):** [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp) · [`engine/src/render/VulkanUiRenderer.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanUiRenderer.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`04ea9a16-6d8f-5a36-b99d-8d9293ea8778` · `Novacore` · `studio` · `STU-04` · `aaa-plan`
<!-- Nexus 2ab2503e-8294-59c8-8019-ab87135448d5 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-112c2eae"></a>

## ENG · P2 | STU-09 · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren

**Offen** · Priorität `low` · Stufe 13 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](AST.md#eng-89dd22b8) · [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](RND.md#eng-751ff853) · [ENG · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](AST.md#eng-f0e79a9a) · [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](RND.md#eng-7a184f4b) · [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](AST.md#eng-b3510e93)

**Direkte Folgeaufgaben**  [STU · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](../../studio/tasks/STU.md#stu-965926c3)

**Bestand / Quellcode:** Heute StudioShading Preview, kein allgemeiner Shader Graph. RND/AST Material-/Shader-Cook und gemeinsame Vulkan Pipeline-Verträge sind geplant.

**Technische Umsetzung:**

- [ ] Kleinen typisierten Shader-/Materialparameter-Compile-Input und reproduzierbare GLSL/SPIR-V Outputs definieren <!-- adf26422-02f3-5c59-9951-fe90fd49f27f -->
- [ ] Reflection für Bindings/Types/Layouts und Fehler an Source/Node position melden <!-- 81739ae8-25bc-5c26-8157-20673eae7641 -->
- [ ] Compile außerhalb UI hot path, begrenzte Varianten und DDC keys aus AST übernehmen <!-- 00072aec-5638-5112-b9a2-a7be9b425ee3 -->
- [ ] Neue Pipeline erst nach vollständiger Validation und GPU-safe publication; alte gültige Pipeline bei Fehler halten <!-- 4c93a93e-bf1e-5dc2-987a-659cee69d1e8 -->
- [ ] Falscher Typ/Binding, compile failure, variant budget, hot reload und actual material draw testen <!-- 8d32e771-3d5d-5a1b-99c1-579330cdf840 -->

**Abnahme:** STU-T29–30: begrenzter fachlicher Shader-Pilot; universeller Shader Graph erst nach Freigabe.

**Abhängigkeiten:** ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren · ENG · P1 · RND-04 · Lineares HDR und gemeinsame PBR-Materialverträge schaffen · ENG · P0 · AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln · ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen · ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln

**Quellen (Audit-Stand):** [`cmake/Shaders.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Shaders.cmake) · [`engine/src/render/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/CMakeLists.txt) · [`tools/world_editor/ui/studio/StudioShading.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioShading.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`112c2eae-a6d7-5cf1-8c43-837c19dbcbc8` · `Novacore` · `studio` · `STU-09` · `aaa-plan`
<!-- Nexus 3c4ef550-6c2d-5297-a246-8a2fb8cafe1c | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->
