# Build Hot4D from source

| Cinema 4D versions | SDK |
| --- | --- |
| R21.022+ and S22.014+ | [R21.022](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_21_022.zip) |
| R23.110 Service Pack 1 and S24.037+ | [R23.107](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_23_107.zip) |
| R25.009 and later R25 releases, plus S26 | [R25.009](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_25_009.zip) |
| 2023.0.1 and later 2023 releases | [2023.0.1](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_2023_0_1.zip) |
| 2024.0.2 and later 2024 releases | [2024.0.2](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_2024_0_2.zip) |
| 2025 | [2025.0.0](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_2025_0_0.zip) |
| 2026 and 2027 | [2026.0.0](https://developers.maxon.net/downloads/Cinema_4D_CPP_SDK_2026_0_0.zip) |

The build targets follow Maxon's plugin ABI rules for minimum versions and paired releases. [Maxon SDK compatibility](https://developers.maxon.net/docs/cpp/2027_0_0/page_requirements.html)

For R23, use the R23 service pack (R23.110) with the ABI 23004 build. The earlier R23 SDK uses a different ABI.

## Build with the Maxon Project Tool

For R21, R23, R25, 2023, 2024 and 2025, extract the selected extended SDK into `build/<target>/sdk`. Run PowerShell from the repository and pass the matching `-Target` from a Visual Studio developer shell. The script generates and builds the solution in the extracted SDK copy.

```powershell
pwsh -File scripts/Build-Windows-ProjectTool.ps1 -Target R25
```

The project's Release binary is written to `build/<target>/sdk/plugins/motion-squared-ocean`. R21 defaults to the Visual Studio 2017 toolset (`v141`). Other Project Tool targets default to the Visual Studio 2019 toolset (`v142`). Specify `-Toolset v143` to build with Visual Studio 2022. For R21 and R23, this option applies a compiler compatibility fix in the extracted SDK copy. Use `-MSBuild` or `-WindowsSdkVersion` to select a specific local installation.

## Build for 2026 and 2027

You need the Cinema 4D 2026 SDK, Visual Studio 2022 Build Tools with ClangCL and CMake, Windows SDK 10.0.20348.0, and Python 3. Extract the separately downloaded Maxon SDK into `build/2026/sdk` inside the repository.

```powershell
python scripts/run_build.py
```

Pass `-SdkRoot` if you extracted the SDK elsewhere. Use a separate `-BuildDirectory` when switching SDKs to avoid reusing a CMake cache. CMake and Python can be on PATH, or you can specify them with `-CMake` and `-Python`. If Cinema 4D 2026 is installed in the standard Program Files location, the script sets it as the Visual Studio debugger executable. Use `-CinemaExecutable` to point the debugger at another copy. The build uses one compiler worker by default and writes the plugin to `build/ClangCL/bin/Release/plugins/motion-squared-ocean`.

## Build on macOS

Use Xcode and Python 3 with the matching Cinema 4D SDK. Run the project generator in the extracted SDK copy for R21 through 2025. R21 builds for Intel. The later targets build for Intel and Apple silicon.

```sh
bash scripts/Build-macOS-ProjectTool.sh R25 build/R25/sdk
bash scripts/Build-macOS.sh build/2026/sdk build/2026/macos
```

The macOS workflows under `.github/workflows` list the SDK archives, toolchain and packaging commands used for the published builds.

## Tests

```powershell
python -m unittest discover -s tests -p "test_*.py"
python scripts/run_host_tests.py --modules build/ClangCL/bin/Release/plugins
```

The host test command needs a licensed Cinema 4D `c4dpy`. It checks the standard Cinema 4D 2026 installation first, then PATH. Pass `--host` to use a different installation. GitHub Actions checks the saved parameter schema and Python syntax. Private scene fixtures and generated test results stay local.
