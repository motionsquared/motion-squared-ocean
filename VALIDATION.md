# Validation

## v2026-legacy.1

The Windows x64 Release binaries were built and linked with the R25.009, 2023.0.1, 2024.0.2, 2025.0.0 and 2026.0.0 SDKs. The Project Tool builds used Visual Studio 2022 with toolset v143. The 2026 SDK build used ClangCL. A source test checks that the historical saved parameter IDs are preserved.

The exact binary in the 2026/2027 ZIP loaded in a Cinema 4D 2027.1.0 Trial session on Windows x64. A saved deformer opened and its Ocean Simulation settings and responsive banner displayed. Runtime checks for the current binaries in R25, S26, and 2023–2026 are pending. The command-line trial host stopped before the test script started, so the full host suite is also pending for this prerelease.

Maxon documents that the R25 ABI also covers S26 and the 2026 ABI also covers 2027. [Maxon ABI documentation](https://developers.maxon.net/docs/cpp/2027_0_0/page_requirements.html)

## 15 October 2026 build

The earlier Windows x64 build passed 49 host checks in Cinema 4D 2026.3.4, including banner placement and display-only behavior on the current and legacy objects.

## 25 September 2026 baseline

Built with Clang 19.1.5 and the Cinema 4D 2026 SDK on Windows x64. Cinema 4D 2026.3.4 (2026304) ran all 37 checks in the baseline host smoke suite.

- New, Valkaari S24 and Kent deformer registrations, nonzero finite waves, clone settings and animatable descriptions.
- Save/reload preserves each original type, wave height, seed and animation track.
- All three deformer types produce identical geometry with identical settings.
- Zero vertex-map weights preserve the original mesh; zero loop and speed values stay finite.
- The foam button creates and links two vertex-colour tags and reuses them on repeat.
- New and both legacy MoGraph effectors produce finite waves on an actual Cloner, with identical output across types.

The historical parameter-schema regression also passed. Pixel-level comparisons with the older engines and equivalence checks for field falloff and foam playback are pending.

## Legacy project status

A legacy project with Valkaari deformer ID 1051458 opened successfully in the Cinema 4D 2026 GUI with an earlier build. Visual equivalence, animation playback, and a save/reopen round trip of that project remain unverified. Private scenes and diagnostic inventories stay local.

## Build environment

Parallel compiler attempts crashed inside SDK compilation. A single-worker Clang build completed successfully. scripts/run_build.py normalizes the Windows environment, disables persistent compiler workers, and prevents child crash dialogs. The default build uses one worker.
