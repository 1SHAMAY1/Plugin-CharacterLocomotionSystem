# Character Locomotion System — Architecture

**Module Type:** `Runtime` (`CHARACTERLOCOMOTIONSYSTEM_API` exported)  
**Target Engine:** Unreal Engine 5.8+ (unified root plugin layout)

## Core Classes
- **`ANewCharacter`**: Character base wired to `UNewCharacterMovementComponent` and replicated `UMotionWarpingComponent`.
- **`UNewCharacterMovementComponent`**: Extends `UCharacterMovementComponent` with replicated traversal states (`FSavedMove_New`, `FNewNetworkMoveData`, `FNewCharacterNetworkMoveDataContainer`, `FNetworkPredictionData_Client_New`).
- **Traversal Data Assets**: `UVaultPrimaryDataAsset`, `UMantlePrimaryDataAsset`, `UClimbUpPrimaryDataAsset`, `UAdvancedMovementPrimaryDataAsset`.

## Network Profile (UE 5.8.4)
Measured across **10,000** `FNetBitWriter` / `FNetBitReader` round-trips (`CharacterLocomotion.Profile.NetworkStressVsStandardCMC`):

| Move Payload | Bits | Bytes | Delta vs Stock CMC | 10,000 Round-Trips |
| :--- | ---: | ---: | :---: | ---: |
| **Standard UE5 CMC** | 178 | 22.25 B | Baseline | 16.71 ms |
| **CLS Idle / Walk** | 183 | 22.88 B | **+5 bits** (0.63 B) | 17.98 ms |
| **CLS Active + Dash `FVector`** | 407 | 50.88 B | +229 bits (28.63 B) | 17.74 ms |

*Note: `SafeDashLocation` currently serializes as an uncompressed `FVector` (192 bits) when non-zero; idle/normal movement pays only the 5 optional-value bits.*

## Verified UE 5.8 Fixes
- Separated `ESpecialMovementFlag::CFLAG_WantsToVerticleWallRun` from `1 << 3` to `1 << 4` (fixes bit overlap with `CFLAG_WantsToCustomSpecialMovement`).
- Initialized `VaultEyeHeight = 128.0f` and wired `RecalculateBaseEyeHeight()` to use `VaultEyeHeight` during vaulting.
- Fixed `StartCustomExtendedMovement_Implementation()` to return `true` when `CanCustomExtendedMovement()` succeeds.
- Deduplicated `CanMantleInCurrentState()` condition in `ANewCharacter::Mantle()`.
- Added `override` specifier to `ANewCharacter::OnEndCrouch()`.
- Moved editor debug log before `return;` in `PhysWallRun` (fixes UE 5.8 MSVC `C4702`).
- Preserved `ANewCharacter::StopPronning()` for Blueprint backwards compatibility.
