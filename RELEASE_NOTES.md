**CharacterLocomotionSystem** is a network-replicated C++ extension of `UCharacterMovementComponent` for **Unreal Engine 5.8+** delivering vaulting, mantling, climbing, wall running, sliding, prone, and directional dashing with Epic's **Motion Warping** and `PrimaryDataAsset` configs.

### Key Features
- **Replicated Parkour & Traversal**: Vault, Mantle, Climb Up, Wall Run, Slide, Prone, and Directional Dash via `FSavedMove_New` and `FNewNetworkMoveData`.
- **Motion Warping Integration**: Syncs traversal montages dynamically via replicated `UMotionWarpingComponent`.
- **Measured Network Efficiency (UE 5.8.4, 10,000 round-trips)**:
  - Standard UE5 CMC: `178 bits` (`22.25 B`) | `16.71 ms`
  - CLS Idle / Walk: `183 bits` (`22.88 B`, **+5 bits**) | `17.98 ms`
  - CLS Active + Dash `FVector`: `407 bits` (`50.88 B`, `+229 bits`) | `17.74 ms`
- **Unified UE 5.8+ Root Layout**: Legacy `5.3/`, `5.4/`, and `5.5/` folders removed; `"EngineVersion": "5.8.0"`, `"IsExperimentalVersion": false`.

### Bug Fixes (v1.0.0 UE 5.8)
- Fixed `ESpecialMovementFlag` bit overlap: moved `CFLAG_WantsToVerticleWallRun` from `1 << 3` to `1 << 4` so it no longer collides with `CFLAG_WantsToCustomSpecialMovement`.
- `ANewCharacter::StartCustomExtendedMovement_Implementation()` now returns `true` when movement starts.
- Initialized `VaultEyeHeight = 128.0f` and updated `RecalculateBaseEyeHeight()` to use `VaultEyeHeight`.
- Deduplicated `CanMantleInCurrentState()` check in `ANewCharacter::Mantle()`.
- Added `override` specifier to `ANewCharacter::OnEndCrouch()`.
- Fixed unreachable editor debug log in `UNewCharacterMovementComponent::PhysWallRun` (`error C4702`).
- Preserved `ANewCharacter::StopPronning()` for backwards compatibility.

### Technical Specs
- **Engine Version**: Unreal Engine 5.8+ (root plugin layout)
- **Platform**: Win64 Pre-Compiled (`.dll` + `.modules` included; zero `.pdb` bloat)
- **Verified Tests**: `6/6` headless automation tests passing on UE 5.8.4 (`0` warnings, `0` errors)
- **License**: MIT

### Quick Installation
1. Download `CharacterLocomotionSystem-UE5.8-v1.0.0.zip` below.
2. Extract the `CharacterLocomotionSystem` folder into `<YourProject>/Plugins/`.
3. Enable **CharacterLocomotionSystem** and Epic's **Motion Warping** plugin under **Edit > Plugins**.

---

Part of the [**Unreal Essential Suite**](https://github.com/1SHAMAY1/Unreal-Essential-Suite) — [Live Web Portal & Docs](https://1shamay1.github.io/Unreal-Essential-Suite/)
