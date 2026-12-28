# Character Locomotion System — User Guide & Developer Manual

> **Plugin Version:** 1.0.0  
> **Target Engine:** Unreal Engine 5.8+ (root plugin layout)  
> **Module Type:** Runtime (`CharacterLocomotionSystem`)  
> **Core Dependency:** Motion Warping  
> **Verified Tests:** `6/6` headless automation tests passing on UE 5.8.4 (`0` warnings, `0` errors)  
> **Author:** Shankharaj Datta · **License:** MIT

---

## Table of Contents
1. [Installation](#1-installation)
2. [Directory Structure](#2-directory-structure)
3. [Architecture & Movement Modes](#3-architecture--movement-modes)
4. [Character Setup & Showcase Blueprint](#4-character-setup--showcase-blueprint)
5. [Data-Driven Configuration (`PrimaryDataAsset`)](#5-data-driven-configuration-primarydataasset)
6. [In-Viewport Debugging](#6-in-viewport-debugging)
7. [Automated Verification & Network Profile](#7-automated-verification--network-profile)
8. [Complete C++ & Blueprint API Reference](API_REFERENCE.md)

---

## 1. Installation
1. Download `CharacterLocomotionSystem-UE5.8-v1.0.0.zip` or clone into `<YourProject>/Plugins/CharacterLocomotionSystem/`.
2. Open your project in Unreal Editor.
3. Enable **CharacterLocomotionSystem** under **Edit → Plugins → Gameplay**.
4. Ensure Epic's **Motion Warping** plugin is enabled (**Edit → Plugins → Motion Warping**).
5. Pre-compiled Win64 Editor binaries (`.dll` + `.modules`, zero `.pdb`) are included so Blueprint projects launch immediately.

---

## 2. Directory Structure

```text
Plugin-CharacterLocomotionSystem/
├── Content/
│   ├── __ExternalActors__/       # World Partition actors (ThirdPersonMap)
│   ├── __ExternalObjects__/      # World Partition objects (ThirdPersonMap / OverviewMap)
│   └── Overview/
│       └── Blueprint/
│           └── BP_NC_Overview.uasset
├── docs/
│   ├── ARCHITECTURE.md
│   └── USER_GUIDE.md
├── Resources/
│   ├── Icon128.png
│   ├── social-preview.png
│   └── social-preview.svg
├── Source/
│   └── CharacterLocomotionSystem/
│       ├── Private/
│       │   ├── Tests/
│       │   │   └── CharacterLocomotionTests.cpp
│       │   ├── AdvancedMovementPrimaryDataAsset.cpp
│       │   ├── CharacterLocomotionSystem.cpp
│       │   ├── ClimbUpPrimaryDataAsset.cpp
│       │   ├── MantlePrimaryDataAsset.cpp
│       │   ├── NewCharacter.cpp
│       │   ├── NewCharacterMovementComponent.cpp
│       │   ├── NewPlayerCameraManager.cpp
│       │   └── VaultPrimaryDataAsset.cpp
│       ├── Public/
│       │   ├── AdvancedMovementPrimaryDataAsset.h
│       │   ├── CharacterLocomotionSystem.h
│       │   ├── ClimbUpPrimaryDataAsset.h
│       │   ├── MantlePrimaryDataAsset.h
│       │   ├── NewCharacter.h
│       │   ├── NewCharacterMovementComponent.h
│       │   ├── NewPlayerCameraManager.h
│       │   └── VaultPrimaryDataAsset.h
│       └── CharacterLocomotionSystem.Build.cs
├── .gitattributes
├── .gitignore
├── CHANGELOG.md
├── CharacterLocomotionSystem.uplugin
├── CODE_OF_CONDUCT.md
├── CONTRIBUTING.md
├── LICENSE
├── README.md
├── RELEASE_NOTES.md
└── SECURITY.md
```

---

## 3. Architecture & Movement Modes

```mermaid
flowchart TD
    A[Input Action: Sprint / Jump / Interact] --> B[UNewCharacterMovementComponent]
    B --> C{Traversal State Resolution}
    C -->|Obstacle < 1.2m| D1[Vault Mode]
    C -->|Ledge > 1.2m| D2[Mantle Mode]
    C -->|Vertical Surface| D3[Climb Up Mode]
    C -->|Velocity + Context| D4[Wall Run / Dash / Slide / Prone]
    E1[UVaultPrimaryDataAsset] -.-> D1
    E2[UMantlePrimaryDataAsset] -.-> D2
    E3[UClimbUpPrimaryDataAsset] -.-> D3
    D1 --> F[UMotionWarpingComponent]
    D2 --> F
    D3 --> F
    F --> G[Dynamic Warp Targets]
    D4 --> H[Capsule Adjustment & Camera Smoothing]
```

| Traversal Feature | Stock UE CMC | Character Locomotion System |
| :--- | :--- | :--- |
| **Vault & Mantle** | Manual Blueprint line traces | Automated 3-point trace + Motion Warping sync |
| **Freeform Climbing** | None | Native vertical surface detection & Climb-Up transitions |
| **Wall Run** | None | Surface normal calculation for horizontal & vertical wall runs |
| **Slide & Prone** | Basic crouch only | Momentum-conserving slide with smooth camera eye-height |
| **Directional Dash** | Manual `AddImpulse` | Direction-aware dashes with root-motion blending |
| **Configuration** | Hardcoded in Blueprint | `PrimaryDataAsset` configs |
| **Network Replication** | Custom RPC plumbing | `FSavedMove_New` & `FNewNetworkMoveData` predictive replay |

---

## 4. Character Setup & Showcase Blueprint

### Integration Options
- **Option A — Child Blueprint Class:** Right-click in the Content Browser → **Blueprint Class** → search for `NewCharacter` and create a child Blueprint.
- **Option B — Reparent Existing Character:** Open your existing Character Blueprint → **Class Settings** → set **Parent Class** to `NewCharacter`.

### Reference Blueprint
Inspect `All > Plugins > CharacterLocomotionSystem Content > Overview > Blueprint > BP_NC_Overview` for working hooks and setup examples.

---

## 5. Data-Driven Configuration (`PrimaryDataAsset`)

CLS separates traversal tuning from C++ using `UVaultPrimaryDataAsset`, `UMantlePrimaryDataAsset`, and `UClimbUpPrimaryDataAsset` (all inheriting from `UAdvancedMovementPrimaryDataAsset`):

| Configuration Property | Technical Purpose |
| :--- | :--- |
| **Warp Target Offsets** | Fine-tune landing, hand-placement, and transition points relative to the character root. |
| **Warp Target Names** | Identifier strings (`WarpPoint_Vault`, `LedgePoint`) matched to Animation Montage notify tracks. |
| **Movement Montage** | Root-motion animation montage played during traversal. |
| **Timing Controls** | Start duration, play rate, and blend-out time. |

---

## 6. In-Viewport Debugging
- Toggle built-in visual debuggers to inspect trace spheres, ledge hit points, and capsule clearance bounds live while testing level geometry.

---

## 7. Automated Verification & Network Profile

Run all **6/6** headless automation tests in UE 5.8+:
```powershell
UnrealEditor-Cmd.exe "<YourProject>.uproject" `
  -ExecCmds="Automation RunTests CharacterLocomotion; Quit" `
  -unattended -nopause -nullrhi -nosplash -NoSound
```

Test suite location: `Source/CharacterLocomotionSystem/Private/Tests/CharacterLocomotionTests.cpp`.
Passing tests (`0` warnings, `0` errors on UE 5.8.4):
- `CharacterLocomotion.Network.BitmaskUniqueness`
- `CharacterLocomotion.Network.MoveDataSerializationRoundTrip`
- `CharacterLocomotion.Network.SavedMoveCombineAndRollback`
- `CharacterLocomotion.Profile.NetworkStressVsStandardCMC`
- `CharacterLocomotion.Regressions.ComponentsEyeHeightAndGuards`
- `CharacterLocomotion.Physics.BlockingWallSweepSafety`

### Measured Network Profile (10,000 Round-Trips)
| Move Payload | Bits | Bytes | Delta vs Stock CMC | 10,000 Round-Trips |
| :--- | ---: | ---: | :---: | ---: |
| **Standard UE5 CMC** | 178 | 22.25 B | Baseline | 16.71 ms |
| **CLS Idle / Walk** | 183 | 22.88 B | **+5 bits** (0.63 B) | 17.98 ms |
| **CLS Active + Dash `FVector`** | 407 | 50.88 B | +229 bits (28.63 B) | 17.74 ms |

---

## Documentation Navigation

| Document | Contents |
| :--- | :--- |
| [USER_GUIDE.md](USER_GUIDE.md) | Setup, directory tree, configuration & workflows |
| [ARCHITECTURE.md](ARCHITECTURE.md) | Module design, subsystems & data flow |
| [API_REFERENCE.md](API_REFERENCE.md) | Complete C++ & Blueprint API signatures, access flags & descriptions |
| [../README.md](../README.md) | Overview, quick install & badges |
