# NovaCore Studio · Dedicated Server

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

1 Aufgabe · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/SRV.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](#stu-56530bf8) | P1 · Offen | 24 | 6 |

<a name="stu-56530bf8"></a>

## STU · P1 | SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren

**Offen** · Priorität `mid` · Stufe 24 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../../engine/tasks/SRV.md#eng-a324c1a7) · [ENG · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../../engine/tasks/SRV.md#eng-41304189) · [NEM · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d) · [ENG · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../../engine/tasks/SRV.md#eng-4d679af2) · [STU · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](NET.md#stu-7a762ebb) · [STU · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](MOV.md#stu-cbbad4f3)

**Direkte Folgeaufgaben**  [NEM · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f) · [STU · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](STU.md#stu-a2d46810) · [NEM · STU-P09c · Mehrprozess-Playtest mit isolierten Profiles und echten Match-Identitäten bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9e4fa61b)

**Bestand / Quellcode:** Vorhandene fünf Studio Views bleiben unverändert. NET Network Diagnostics und MOV Replay Timeline weiterverwenden. Ziel ist read-only Tick/Health/World/Resource/Lifecycle-Inspection und kontrollierter lokaler Hoststart, nicht ein neuer Editor oder eigener Transport.

**Technische Umsetzung:**

- [ ] Diagnostics-Unteransicht mit validierter Package-/Profile-Auswahl und kontrolliertem Local Host Launcher. <!-- f52af401-7e07-5f60-a5d9-526b2089d845 -->
- [ ] Tick Work, Start Lateness, Deadline Miss, P99, Systemkosten, CPU/RSS und Match/Process Health visualisieren. <!-- fc7568a2-0a64-553e-8e0c-6a8487e5684e -->
- [ ] NET Packet/Command Timeline und PHY Debug Draw anhand gleicher Match/Tick IDs verknüpfen. <!-- 7ca3eb50-ad1c-5bb5-932f-71101e79bae3 -->
- [ ] Bot Workload/Replay Inspector mit Pause/Step nur im Development-Fake- oder Replay-Pfad; Live World read-only. <!-- 14ab7b58-9183-59e7-a8d5-b632279e71b5 -->
- [ ] Start/Stop/Drain, invalide Profile, nicht erreichbaren Host, Export und Owner-/HiDPI-Abnahme prüfen. <!-- 160ac069-b456-5dd0-9522-1e813f2a1b0a -->

**Abnahme:** SRV-T06/T15/T19/T27: echte Hostdaten und Fehlerzustände, kein vorgetäuschter Status oder ungeschützte Runtime-Mutation.

**Abhängigkeiten:** ENG · P0 · SRV-08 · Server Health, Readiness und Simulation Liveness definieren; ENG · P1 · SRV-08 · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden; NEM · P1 · SRV-11 · Bestehende Headless Probes zu Server Load Harness erweitern; ENG · P1 · SRV-11 · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln; STU · P1 | NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio; STU · P1 | MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Server Inspector nutzt Core Job/Memory/System Graph trace mit SRV Health/Deadline/Lifecycle- und NET Timeline; keine neue View oder erfundene Livewerte.

**STU-Integration · 07.12.2026:** Local Host Launcher als Studio PlaytestSession mit kontrollierter ProcessGroup, Build/World/Manifest, isolate user profiles/ports und Exit Reason.
Gemeinsame STU-Aufgabe: NEM · P1 · STU-11 · STU-P09c · Mehrprozess-Playtest mit isolierten Profiles und echten Match-Identitäten bereitstellen (native ID `9e4fa61b-3498-5364-b57c-13fa457e3f44`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Server Inspector nutzt Core Job/Memory/System Graph trace mit SRV Health/Deadline/Lifecycle- und NET Timeline; keine neue View oder erfundene Livewerte. <!-- 02f47a19-36c6-5c27-83d5-90259637984c -->
- [ ] Local Host Launcher als Studio PlaytestSession mit kontrollierter ProcessGroup, Build/World/Manifest, isolate user profiles/ports und Exit Reason. <!-- 69a571e0-4085-54fd-8c83-283932a575e6 -->

`56530bf8-2b6f-569c-a395-e14ab3d1662f` · `Novacore Studio` · `dedicated-server` · `SRV-11` · `aaa-plan`
<!-- Nexus 5590770b-68c7-5a96-8ae2-bb085cd4c617 | 2026-12-06T06:48:59.410Z | 2026-12-07T09:36:04.950Z -->
