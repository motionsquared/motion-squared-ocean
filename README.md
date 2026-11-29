# Hot4D 2026 Legacy by M2

An open-source ocean deformer and MoGraph effector for **Cinema 4D on Windows and macOS**. It loads Valkaari S24 and Kent HOT4D objects in existing scenes.

![Hot4D ocean animation and settings in Cinema 4D](docs/hot4d-preview.gif)

*Viewport preview recorded in Cinema 4D 2027.1.0.*

## Download

[**Download all Windows and macOS builds (ZIP)**](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.3/Hot4D-2026-Legacy-R21-to-2027-Win-Mac.zip) · [Bundle release notes](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/tag/v2026-legacy.3)

The bundle contains all seven version ZIPs from R21/S22 through 2027. Extract it, then extract the ZIP for your Cinema 4D version and open the folder for your operating system. You can also download your version individually below.

| Cinema 4D version | Platform builds | Download |
| --- | --- | --- |
| 2026 and 2027 | Windows x64, macOS Intel and Universal | [Hot4D-C4D-2026-2027.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2026-2027.zip) |
| 2025 | Windows x64, macOS Intel and Universal | [Hot4D-C4D-2025.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2025.zip) |
| 2024 (2024.0.2+) | Windows x64, macOS Intel and Universal | [Hot4D-C4D-2024.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2024.zip) |
| 2023 (2023.0.1+) | Windows x64, macOS Intel and Universal | [Hot4D-C4D-2023.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-2023.zip) |
| R25.009+ and S26 | Windows x64, macOS Intel and Universal | [Hot4D-C4D-R25-S26.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.1/Hot4D-C4D-R25-S26.zip) |
| R23.110 Service Pack 1 and S24.037+ | Windows x64, macOS Intel and Universal | [Hot4D-C4D-R23-S24.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.2/Hot4D-C4D-R23-S24.zip) |
| R21.022+ and S22.014+ | Windows x64, macOS Intel | [Hot4D-C4D-R21-S22.zip](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/download/v2026-legacy.2/Hot4D-C4D-R21-S22.zip) |

**macOS Universal** supports Apple silicon and Intel. R21/S22 includes an Intel Mac build.

These are preview builds. The Windows binaries are unsigned. The macOS binaries are ad hoc signed and unnotarized. In-app testing of the rebuilt packages is pending. New Hot4D objects use temporary plugin IDs. [Validation](docs/VALIDATION.md)

[R25–2027 release notes](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/tag/v2026-legacy.1) · [R21–S24 release notes](https://github.com/motionsquared/hot4d-2026-legacy-by-m2/releases/tag/v2026-legacy.2)

### Verify your download

Microsoft Defender Antivirus reported **no threats detected** on **29 November 2026** for all nine GitHub release ZIPs and 21 distinct extracted plug-ins. The scan used engine `1.1.26100.4` and security intelligence `1.463.520.0`. The combined bundle and per-version ZIPs include their corresponding GPL source.

From your download folder, run `Get-FileHash -Algorithm SHA256 .\Hot4D-C4D-2026-2027.zip` in Windows PowerShell or `shasum -a 256 Hot4D-C4D-2026-2027.zip` in macOS Terminal. Use the filename you downloaded and compare the result with its SHA-256 checksum below.

**Combined Win-Mac ZIP** `93851c59281dcd4bbbbb61c3c168d4ae8b6ec578fb2f3880c8aafbdfa9f3f0da` · No threats detected · [VirusTotal report for the outer ZIP](https://www.virustotal.com/gui/file/93851c59281dcd4bbbbb61c3c168d4ae8b6ec578fb2f3880c8aafbdfa9f3f0da/detection)

**VirusTotal (29 November 2026)** flagged 5 of 20 individual plug-ins. Each flagged file had one vendor detection.

<details>
<summary>SHA-256 checksums and Defender results</summary>

Each VirusTotal link opens the report for the individual plug-in identified by the SHA-256 checksum beside it.

| Download | SHA-256 | Defender result (29 November 2026) |
| --- | --- | --- |
| 2026 and 2027 | ZIP `09768cc7be6e485d7f8e768e9ee5a917d6cb1eed08902ef9bbccb0576170c6b5`<br>Windows plug-in `943784b92d2d9fd50cb96fbadc9bde9d0d6e65ef8fd014e1486bb010a38c4118` · [VirusTotal](https://www.virustotal.com/gui/file/943784b92d2d9fd50cb96fbadc9bde9d0d6e65ef8fd014e1486bb010a38c4118/detection)<br>macOS Intel `15c841d9517b7743c0c7154753794ec749876968918c57c36509e99be55bd239` · [VirusTotal](https://www.virustotal.com/gui/file/15c841d9517b7743c0c7154753794ec749876968918c57c36509e99be55bd239/detection)<br>macOS Universal `2cb2793396b8864c2d569cd49b2912eb943b9b92b5447bdc4912eb2686fc8f74` · [VirusTotal](https://www.virustotal.com/gui/file/2cb2793396b8864c2d569cd49b2912eb943b9b92b5447bdc4912eb2686fc8f74/detection) | No threats detected |
| 2025 | ZIP `bf8b3be99d6f75cf4db8c2e37fe371f7ae4b9d44ec83a4f568915fbce8ba0bf6`<br>Windows plug-in `3f5e164d4ee943619fce432dfa97122ee4707ac97b921791cb5afd2ebd2774d2` · [VirusTotal](https://www.virustotal.com/gui/file/3f5e164d4ee943619fce432dfa97122ee4707ac97b921791cb5afd2ebd2774d2/detection)<br>macOS Intel `30e991f7c8dbf2297297df31378f8d2e8c549e1162ab3fd9d3b4759de88eadbc` · [VirusTotal (1 flag)](https://www.virustotal.com/gui/file/30e991f7c8dbf2297297df31378f8d2e8c549e1162ab3fd9d3b4759de88eadbc/detection)<br>macOS Universal `bc303d353f47b7794b06c552621cb3619a4efec3ffa0fbdb0a85019484d0da07` · [VirusTotal (1 flag)](https://www.virustotal.com/gui/file/bc303d353f47b7794b06c552621cb3619a4efec3ffa0fbdb0a85019484d0da07/detection) | No threats detected |
| 2024 (2024.0.2+) | ZIP `f49f89a1672f9192b4cb50311e346f136778668bc3f34500b57c49f7e0f54a7e`<br>Windows plug-in `695d432193a9adc5ffabcc4aab29a3de6a19bb5dcb7c28316e7ac30a8365de43` · [VirusTotal](https://www.virustotal.com/gui/file/695d432193a9adc5ffabcc4aab29a3de6a19bb5dcb7c28316e7ac30a8365de43/detection)<br>macOS Intel `8d0871e0c1121762b68071de831a445ed1f4262987a23f85a8feb6e39635c941` · [VirusTotal](https://www.virustotal.com/gui/file/8d0871e0c1121762b68071de831a445ed1f4262987a23f85a8feb6e39635c941/detection)<br>macOS Universal `8c0ceb0035e0ea144456126deaa5d16d5663b0891d7f6827c2266b0eaf75630b` · [VirusTotal (1 flag)](https://www.virustotal.com/gui/file/8c0ceb0035e0ea144456126deaa5d16d5663b0891d7f6827c2266b0eaf75630b/detection) | No threats detected |
| 2023 (2023.0.1+) | ZIP `ddebdb9d9d076c2c3c5a803c650646e1b86a2925ea97271a6bc49d173db433f1`<br>Windows plug-in `d88f1f9ce1abaaedfb19330ed1918d14dd2382f3918d5eabafabe80fe30448af` · [VirusTotal](https://www.virustotal.com/gui/file/d88f1f9ce1abaaedfb19330ed1918d14dd2382f3918d5eabafabe80fe30448af/detection)<br>macOS Intel `177d0e388a0a78c3ad867de523298bb34bb740548ca61ba78fe43d296b013ad4` · [VirusTotal](https://www.virustotal.com/gui/file/177d0e388a0a78c3ad867de523298bb34bb740548ca61ba78fe43d296b013ad4/detection)<br>macOS Universal `32adb935b95b3306261757f28840b9cf03aeb571acda71a55e8585ded75102e7` · [VirusTotal](https://www.virustotal.com/gui/file/32adb935b95b3306261757f28840b9cf03aeb571acda71a55e8585ded75102e7/detection) | No threats detected |
| R25.009+ and S26 | ZIP `c6f98a4c348adafe357af2567f0b32e4e33bd0185f03fb71bc6bf109261aa49d`<br>Windows plug-in `3b12fb7cfca539b07a7d61b9a386328c41fc51fccd5896e391b255f4ad17ec53` · [VirusTotal](https://www.virustotal.com/gui/file/3b12fb7cfca539b07a7d61b9a386328c41fc51fccd5896e391b255f4ad17ec53/detection)<br>macOS Intel `19e4a24bd51c66e31e2046b7213ddc921fd4007409d831fecaf1f3e91942001a` · [VirusTotal](https://www.virustotal.com/gui/file/19e4a24bd51c66e31e2046b7213ddc921fd4007409d831fecaf1f3e91942001a/detection)<br>macOS Universal `f593cef7525b008baeedf8d57ffb4e85fbd0aead5c6b4de4216816f615627b11` · [VirusTotal](https://www.virustotal.com/gui/file/f593cef7525b008baeedf8d57ffb4e85fbd0aead5c6b4de4216816f615627b11/detection) | No threats detected |
| R23.110 Service Pack 1 and S24.037+ | ZIP `bcbab056394953d86f389842def91d6389f07fb1c65e8d75399f1a55a5df3c0d`<br>Windows plug-in `add8a0b4bdabd4c7eec0a831516bbcef2f0a56699a1970d00b47e44954d482d4` · [VirusTotal](https://www.virustotal.com/gui/file/add8a0b4bdabd4c7eec0a831516bbcef2f0a56699a1970d00b47e44954d482d4/detection)<br>macOS Intel `d1b1381ea42dd6cc14e2a31ce3888803f26591222aef9e70f654b17284e4ea3d` · [VirusTotal (1 flag)](https://www.virustotal.com/gui/file/d1b1381ea42dd6cc14e2a31ce3888803f26591222aef9e70f654b17284e4ea3d/detection)<br>macOS Universal `cc400d2494dbd62c95e98489c38296d7ae047b780e8d97e47576840e9dec2ed4` · [VirusTotal (1 flag)](https://www.virustotal.com/gui/file/cc400d2494dbd62c95e98489c38296d7ae047b780e8d97e47576840e9dec2ed4/detection) | No threats detected |
| R21.022+ and S22.014+ | ZIP `88afb8e9a9d2caf81aabd727c9b4104c679a29744a7976ed5f36efa57d2d7ba9`<br>Windows plug-in `cde7b8491d6a05762c79c796b139052785f826fe94d1a2bf9863ed7ce20f5905` · [VirusTotal](https://www.virustotal.com/gui/file/cde7b8491d6a05762c79c796b139052785f826fe94d1a2bf9863ed7ce20f5905/detection)<br>macOS Intel `6287e2e8912824da9bc54b3cdb3752440c380b25d305fd8f8b17139042b873b4` · [VirusTotal](https://www.virustotal.com/gui/file/6287e2e8912824da9bc54b3cdb3752440c380b25d305fd8f8b17139042b873b4/detection) | No threats detected |
| Earlier Windows preview | ZIP `760abfbfb18f3ac0aa289336958d24788a0f76c8c6eade229b5e14c5699b31fc`<br>Windows plug-in `be815fa8c39a02e1d966fd9816bc90a1a4993bd01e242c2f3301285ff3a885f7` | No threats detected |

</details>

## Install

Quit Cinema 4D, extract the ZIP, open the folder for your platform, and copy the entire Hot4D folder into the **plugins** directory in that Cinema 4D version’s preferences. Restart Cinema 4D and search for **Hot4D**. Use one HOT4D implementation per Cinema 4D process because the legacy IDs overlap. [Installation guide](docs/INSTALL.md)

## Documentation

[Build from source](docs/BUILD.md) · [Legacy scene compatibility](docs/COMPATIBILITY.md) · [Changelog](docs/CHANGELOG.md) · [Contributing](docs/CONTRIBUTING.md)

Hot4D is based on the Houdini Ocean Toolkit, Valkaari’s Cinema 4D port, and Kent Barber’s fork. [Licence (GPL v2)](LICENSE.txt) · [Credits and notices](docs/THIRD-PARTY-NOTICES.md)
