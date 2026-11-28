# Hot4D 2026 Legacy by M2 changelog

## v2026-legacy.2

- Added Windows x64 Project Tool targets for R21/S22 and R23/S24.
- Adapted the effector's time lookup for the R21 SDK.

## v2026-legacy.1

- Added five Windows x64 builds covering R25 and S26, 2023–2025, and 2026–2027.
- Added Motion Squared icons and a fixed-height settings banner that follows the Attributes Manager width.
- Named the Extensions submenu and commands for each build.
- Adapted deformer and MoGraph callbacks and field sampling for Cinema 4D 2026,
  incorporating Aitidi's API integration while retaining Kent's resource schema.
- Added compatibility handlers for Valkaari S24 and Kent object IDs.
- Assigned separate resource names to legacy handlers so their parameters remain animatable.
- Preserved legacy parameter values, tag links, animation tracks and object IDs when saving scenes.
- Added separate development-only Motion Squared creation IDs.
- Preserved all-zero weight masks and restored foam-tag undo recording.
- Moved point-selection writes out of the parallel evaluation loop.
- Guarded degenerate normalization ranges and zero loop/time-scale values.
- Updated CMake registration and isolated the simulation's module identity.

See [validation](VALIDATION.md) for SDK and host checks and [compatibility](COMPATIBILITY.md) for the legacy scene schemas.
