# Hot4D 2026 Legacy by M2

An open-source ocean deformer and MoGraph effector for **Cinema 4D on Windows x64**. This HOT4D fork loads saved Valkaari S24 and Kent HOT4D objects using their original IDs.

![Hot4D ocean animation and settings in Cinema 4D](docs/hot4d-preview.gif)

*Development preview recorded in Cinema 4D 2027.1.0.*

## Download

Choose one ZIP for your Cinema 4D version.

| Cinema 4D version | Windows x64 download |
| --- | --- |
| R25.009 and later R25 releases, plus S26 | [Hot4D-C4D-R25-S26-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-R25-S26-Windows-x64.zip) |
| 2023.0.1 and later 2023 releases | [Hot4D-C4D-2023-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2023-Windows-x64.zip) |
| 2024.0.2 and later 2024 releases | [Hot4D-C4D-2024-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2024-Windows-x64.zip) |
| 2025.0.0 and later 2025 releases | [Hot4D-C4D-2025-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2025-Windows-x64.zip) |
| 2026.0.0 and later 2026 releases, plus 2027 | [Hot4D-C4D-2026-2027-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2026-2027-Windows-x64.zip) |

[Release notes](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/tag/v2026-legacy.1) · [All five builds in one ZIP](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-R25-to-2027-Windows-x64.zip)

Extract the ZIP and copy the entire plugin folder into the **plugins** folder in that version's Cinema 4D preferences. Restart Cinema 4D and search for **Hot4D**. See the [installation guide](INSTALL.md) for folder and command names.

All five builds compiled and linked. The 2026/2027 package was checked in Cinema 4D 2027.1.0 Trial on Windows x64, including loading a saved deformer and displaying its banner. Runtime checks for the other targets and the full host suite for this prerelease are pending. New Hot4D objects use temporary plugin IDs. [Validation details](VALIDATION.md)

## Legacy scenes

The compatibility handlers preserve existing ocean settings, animation tracks, and object links when loading these HOT4D types.

| Origin | Deformer ID | Effector ID |
| --- | --- | --- |
| Valkaari S24 | 1051458 | 1051489 |
| Kent HOT4D | 1057479 | 1057480 |

The deformer supports vertex-map masks and vertex-colour foam and Jacobian tags. Load one HOT4D implementation per Cinema 4D process to avoid overlapping plugin IDs. [Scene compatibility](COMPATIBILITY.md)

## Build from source

| Cinema 4D versions | SDK |
| --- | --- |
| R25.009 and later R25 releases, plus S26 | [R25.009](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_25_009.zip) |
| 2023.0.1 and later 2023 releases | [2023.0.1](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_2023_0_1.zip) |
| 2024.0.2 and later 2024 releases | [2024.0.2](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_2024_0_2.zip) |
| 2025 | [2025.0.0](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_2025_0_0.zip) |
| 2026 and 2027 | [2026.0.0](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_2026_0_0.zip) |

The build targets follow Maxon's plugin ABI rules for minimum versions and paired releases. [Maxon SDK compatibility](https://developers.maxon.net/docs/cpp/2027_0_0/page_requirements.html)

### Build with the Maxon Project Tool

For R25, 2023, 2024 and 2025, extract the selected extended SDK into `build/<target>/sdk`. Run PowerShell from the repository and pass the matching `-Target` from a Visual Studio developer shell. The script generates and builds the solution in the extracted SDK copy.

```powershell
pwsh -File scripts/Build-Windows-ProjectTool.ps1 -Target R25
```

The project's Release binary is written to `build/<target>/sdk/plugins/motion-squared-ocean`. Specify `-MSBuild`, `-Toolset` and `-WindowsSdkVersion` when using a different build environment.

### Build for 2026 and 2027

You need the Cinema 4D 2026 SDK, Visual Studio 2022 Build Tools with ClangCL and CMake, Windows SDK 10.0.20348.0, and Python 3. The proprietary Maxon SDK is a separate dependency and is not included.

```powershell
python scripts/run_build.py -SdkRoot 'C:/path/to/c4d-sdk-2026'
```

CMake and Python must be on PATH, or pass `-CMake` and `-Python` with their executable paths. Use `-CinemaExecutable` for a non-default Cinema 4D location. The build defaults to one compiler worker and writes the plugin to `build/ClangCL/bin/Release/plugins/motion-squared-ocean`.

## Tests

```powershell
python -m unittest discover -s tests -p "test_*.py"
python scripts/run_host_tests.py --modules build/ClangCL/bin/Release/plugins
```

The host test command needs licensed Cinema 4D c4dpy. GitHub Actions checks the saved parameter schema and Python syntax. Private scene fixtures and generated test results stay local.

## Credits and licence

Distributed under [GNU GPL v2](LICENSE.txt). The ocean simulation is based on the Houdini Ocean Toolkit and the earlier HOT4D ports.

- [Drew Whitehouse](https://github.com/eloop/hot): Houdini Ocean Toolkit.
- [Manuel Magalhaes / Valkaari](https://github.com/Valkaari/HOT4D): original Cinema 4D port.
- [Kent Barber / GameLogicDesign](https://github.com/kentbarber/HOT4D): the baseline used by this fork.
- [Aitidi and contributors](https://github.com/Aitidi/HOT4D-C4D2026Plus): selected Cinema 4D 2026 API adaptations.
- Motion Squared: modern build integration, compatibility handlers and fixes documented in [the changelog](CHANGELOG.md).

See [third-party notices](THIRD-PARTY-NOTICES.md) and [contributing](CONTRIBUTING.md).
