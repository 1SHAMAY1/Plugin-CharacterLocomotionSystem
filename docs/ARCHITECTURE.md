# Character Locomotion System — Architecture

**Module Type:** `Runtime`  
**Target Engine:** Unreal Engine 5.3, 5.4, 5.5 (version-foldered)

## Core Classes
- **`ANewCharacter`**: Character base wired to `UNewCharacterMovementComponent` and `UMotionWarpingComponent`.
- **`UNewCharacterMovementComponent`**: Extends `UCharacterMovementComponent` with replicated traversal states: Vault, Mantle, Climb Up, Wall Run, Slide, Prone, and Directional Dash.
- **Traversal Data Assets**: `UVaultPrimaryDataAsset`, `UMantlePrimaryDataAsset`, `UClimbUpPrimaryDataAsset` decouple warp offsets, target names, montages, and timing from character code.

## Execution Flow
1. Player input triggers environmental traces (wall, ledge, obstacle).
2. Traversal state resolves based on obstacle height, surface normal, velocity, and context.
3. Motion Warping updates warp targets from the active `PrimaryDataAsset` and plays root-motion traversal montages.
