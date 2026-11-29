# Hot4D 2026 Legacy by M2

An open-source ocean deformer and MoGraph effector for **Cinema 4D on Windows x64**. It loads Valkaari S24 and Kent HOT4D objects in existing scenes.

![Hot4D ocean animation and settings in Cinema 4D](docs/hot4d-preview.gif)

*Viewport preview recorded in Cinema 4D 2027.1.0.*

## Download

Choose one ZIP for your Cinema 4D version.

| Cinema 4D version | Windows x64 download |
| --- | --- |
| 2026 and 2027 | [Hot4D-C4D-2026-2027-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2026-2027-Windows-x64.zip) |
| 2025 | [Hot4D-C4D-2025-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2025-Windows-x64.zip) |
| 2024 (2024.0.2+) | [Hot4D-C4D-2024-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2024-Windows-x64.zip) |
| 2023 (2023.0.1+) | [Hot4D-C4D-2023-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2023-Windows-x64.zip) |
| R25.009+ and S26 | [Hot4D-C4D-R25-S26-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-R25-S26-Windows-x64.zip) |
| R23.110 Service Pack 1 and S24.037+ | [Hot4D-C4D-R23-S24-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.2/Hot4D-C4D-R23-S24-Windows-x64.zip) |
| R21.022+ and S22.014+ | [Hot4D-C4D-R21-S22-Windows-x64.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.2/Hot4D-C4D-R21-S22-Windows-x64.zip) |

[R25–2027 bundle (five ZIPs)](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-R25-to-2027-Windows-x64.zip) · [R21–S24 release notes](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/tag/v2026-legacy.2) · [R25–2027 release notes](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/tag/v2026-legacy.1)

These builds are previews. Host testing for R21, S22, R23, and S24 is pending. New Hot4D objects use temporary plugin IDs. [Validation](docs/VALIDATION.md)

### Verify your download

Microsoft Defender Antivirus reported **no threats detected** on **28 November 2026** for all seven Windows ZIPs and their seven extracted `.xdl64` plug-ins. The scan used engine `1.1.26100.4` and security intelligence `1.463.509.0`.

Each ZIP includes its corresponding GPL source. The preview plug-ins are unsigned.

To check your download, run `Get-FileHash -Algorithm SHA256 .\Hot4D-C4D-2026-2027-Windows-x64.zip` in PowerShell from your download folder. Use the filename you downloaded and compare the **Hash** with the ZIP checksum below or under **Assets** on its release page.

<details>
<summary>SHA-256 checksums and Defender results</summary>

| Cinema 4D | SHA-256 | Defender result (28 November 2026) |
| --- | --- | --- |
| 2026 and 2027 | ZIP `9a616ac275d4cb8e1d213c4e01d5515445cf10e1b39ac19f22e02d31877ed588`<br>Plug-in `494555bc9a23fba02b92bbf059823b51faca1c86b63281016ca14e1b4b7840fb` | No threats detected in either file |
| 2025 | ZIP `15fee7ff9d7c7c864f644ba5ab3ff1c3f4f2cbfa450d15a3e4343588360424ff`<br>Plug-in `52e254d8919038e1af216ea668055c9a05daeb924dfc1355dee4224b057afdee` | No threats detected in either file |
| 2024 (2024.0.2+) | ZIP `01d4e9a0627d0bc000ba8268cfaf07c89e562e5ed6f1a05b921117b40329c090`<br>Plug-in `f8ddeb6a673adf69718ae63b186a3c9e9d98f4281d9a2d7dfb7ca3655a342520` | No threats detected in either file |
| 2023 (2023.0.1+) | ZIP `ee89d62ba982cec34d328e9a4077d8fd03fd324bc22c68d80bb0bc29a3722e06`<br>Plug-in `622f13b43445656c401f0a533b6798544c2df2a17d5173f26784432d2010cfa6` | No threats detected in either file |
| R25.009+ and S26 | ZIP `b21e2f1debeb5c5e3e368eb24c7c6cd0f2b365af97130a439bfddfce5910af42`<br>Plug-in `5291485a4078ca012d84791c93ded8eba0bd3a728f5fb994289e800849aec38b` | No threats detected in either file |
| R23.110 Service Pack 1 and S24.037+ | ZIP `42c19eab61424f86713108094a54d87d090cde859eca05c0b300f5c0cecb904f`<br>Plug-in `980e61af0e96bbe7c01edd48f4ce38715d43b2a5619381330666573e3cb0f855` | No threats detected in either file |
| R21.022+ and S22.014+ | ZIP `3613744fcf23cbe15c0af7784843bc236b0e3eebdfcea6b432c5ccc4a5b8b0d2`<br>Plug-in `2da877abbd257c1cf06ca111048dbe243ffceb9d901618f4fd4efa8afe692182` | No threats detected in either file |

</details>

## Install

Quit Cinema 4D, extract the ZIP, and copy the entire plugin folder into the **plugins** directory in that Cinema 4D version’s preferences. Restart Cinema 4D and search for **Hot4D**. Use one HOT4D implementation per Cinema 4D process because the legacy IDs overlap. [Installation guide](docs/INSTALL.md)

## Documentation

[Build from source](docs/BUILD.md) · [Legacy scene compatibility](docs/COMPATIBILITY.md) · [Changelog](docs/CHANGELOG.md) · [Contributing](docs/CONTRIBUTING.md)

Hot4D is based on the Houdini Ocean Toolkit, Valkaari’s Cinema 4D port, and Kent Barber’s fork. [Licence (GPL v2)](LICENSE.txt) · [Credits and notices](docs/THIRD-PARTY-NOTICES.md)
