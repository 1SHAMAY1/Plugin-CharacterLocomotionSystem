# Changelog

## [1.0.0] - 2026-12-28

### Added
- Promoted plugin to repository root for **Unreal Engine 5.8+** (`"EngineVersion": "5.8.0"`, `"IsExperimentalVersion": false`).
- Added **6/6** headless automation tests passing on UE 5.8.4 (`0` warnings, `0` errors):
  - `CharacterLocomotion.Network.BitmaskUniqueness`
  - `CharacterLocomotion.Network.MoveDataSerializationRoundTrip`
  - `CharacterLocomotion.Network.SavedMoveCombineAndRollback`
  - `CharacterLocomotion.Profile.NetworkStressVsStandardCMC`
  - `CharacterLocomotion.Regressions.ComponentsEyeHeightAndGuards`
  - `CharacterLocomotion.Physics.BlockingWallSweepSafety`
- Added pure-vector `Resources/social-preview.png` banner and CI release workflow (`CharacterLocomotionSystem-UE5.8-v1.0.0.zip`).

### Fixed
- Separated `ESpecialMovementFlag::CFLAG_WantsToVerticleWallRun` from `1 << 3` to `1 << 4` (fixes bit collision with `CFLAG_WantsToCustomSpecialMovement`).
- `ANewCharacter::StartCustomExtendedMovement_Implementation()` now returns `true` when `CanCustomExtendedMovement()` succeeds.
- Initialized `VaultEyeHeight = 128.0f` and wired `RecalculateBaseEyeHeight()` to use it while vaulting.
- Deduplicated `CanMantleInCurrentState()` check in `ANewCharacter::Mantle()`.
- Added `override` specifier to `ANewCharacter::OnEndCrouch()`.
- Moved editor debug trace before `return;` in `UNewCharacterMovementComponent::PhysWallRun` (fixes UE 5.8 MSVC `C4702`).
- Preserved `ANewCharacter::StopPronning()` for backwards compatibility.

### Removed
- Removed legacy `5.3/`, `5.4/`, and `5.5/` version folders and `.pdb` symbols.
