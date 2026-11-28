# Install Hot4D 2026 Legacy by M2 on Windows x64

1. Choose one ZIP for your version from the [README download table](../README.md#download).
2. Quit Cinema 4D and extract the ZIP.
3. Copy the complete plugin folder from the archive to the **plugins** directory in that version's Cinema 4D preferences. You can also add the folder through **Preferences → Plugins**. Keep the `.xdl64` binary and `res` folder together.
4. Restart Cinema 4D. Open the named submenu under **Extensions**, or search for **Hot4D** in the command search.

| Cinema 4D version | Plugin folder and submenu |
| --- | --- |
| R21.022+ and S22.014+ | Hot4D Legacy |
| R23.110 Service Pack 1 and S24.037+ | Hot4D Legacy |
| R25.009 and later R25 releases, plus S26 | Hot4D R25 Legacy |
| 2023.0.1 and later 2023 releases, 2024.0.2 and later 2024 releases, and 2025 | Hot4D Legacy |
| 2026 and 2027 | Hot4D 2026 Legacy |

The effector adds **Effector** to the corresponding command name. To use the deformer, place it under a subdivided editable polygon surface. Use **Create Foam Tags** for vertex-colour output.

Load one HOT4D implementation per Cinema 4D process because the legacy IDs overlap. Test the prerelease on copies of your scenes. Newly created Hot4D objects use temporary plugin IDs.

See [validation](VALIDATION.md) and [scene compatibility](COMPATIBILITY.md) for testing and supported scene types. Each ZIP includes its corresponding GPL source under `corresponding-source`. Rebuilding requires the separate Maxon SDK and toolchain.
