# Character Locomotion System

> Network-replicated **Unreal Engine 5.8+** C++ extension of `UCharacterMovementComponent` delivering vaulting, mantling, climbing, wall running, sliding, prone, and directional dashing with Epic's **Motion Warping** and `PrimaryDataAsset` configs.

[![UE 5.8+](https://img.shields.io/badge/Unreal%20Engine-5.8%2B-black.svg?logo=unrealengine)](https://www.unrealengine.com)
[![Tests](https://img.shields.io/badge/Tests-6%2F6%20Passing-brightgreen.svg)](docs/USER_GUIDE.md#verified-automation-tests)
[![License: MIT](https://img.shields.io/badge/License-MIT-gold.svg)](LICENSE)
[![Multiplayer](https://img.shields.io/badge/Network-Replicated-brightgreen.svg)](docs/ARCHITECTURE.md)

![CharacterLocomotionSystem Banner](Resources/social-preview.png)

## Highlights
- **Parkour & Traversal**: Automated 3-point traces for Vault, Mantle, Climb Up, Wall Run, Slide, Prone, and Directional Dash.
- **Measured Low Bandwidth**: Only **+5 bits** over stock UE5 CMC during idle/walking via `SerializeOptionalValue` ([benchmark](docs/ARCHITECTURE.md#network-profile-ue-584)).
- **Data-Driven Configs**: Tune offsets, warp target names, montages, and timing via `PrimaryDataAsset` assets.
- **Pre-Compiled Win64**: Drop-in UE 5.8 `.dll` + `.modules` included at repository root.

## How It Works

```mermaid
flowchart LR
    Input["Player Input (Sprint / Jump / Crouch / Dash)"] --> CMC["UNewCharacterMovementComponent"]
    CMC --> Mode["Vault / Mantle / Climb / WallRun / Slide / Prone / Dash"]
    Data["PrimaryDataAssets (Offsets & Montages)"] -.-> Mode
    Mode --> Warp["UMotionWarpingComponent"]
    Warp --> Net["FSavedMove_New / FNewNetworkMoveData (183 bits idle)"]
```

## Quick Install
1. Download `CharacterLocomotionSystem-UE5.8-v1.0.0.zip` from [Releases](https://github.com/1SHAMAY1/Plugin-CharacterLocomotionSystem/releases/tag/v1.0.0) (or clone into `Plugins/CharacterLocomotionSystem/`).
2. Enable **CharacterLocomotionSystem** and Epic's **Motion Warping** plugin under **Edit > Plugins**.

## Documentation
| Guide | Description |
| :--- | :--- |
| [docs/USER_GUIDE.md](docs/USER_GUIDE.md) | Setup, overview BP, data assets, debugging, and tests |
| [docs/API_REFERENCE.md](docs/API_REFERENCE.md) | Full C++ & Blueprint API reference (signatures, access & purpose) |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | Movement component, network profile, and UE 5.8 fixes |
| [CHANGELOG.md](CHANGELOG.md) | Version history and release notes |
| [CONTRIBUTING.md](CONTRIBUTING.md) | How to contribute, code style, and PR checklist |
| [SECURITY.md](SECURITY.md) | Private vulnerability reporting |

---
Part of the [**Unreal Essential Suite**](https://github.com/1SHAMAY1/Unreal-Essential-Suite) · [MIT License](LICENSE) · [Shankharaj Datta](https://www.linkedin.com/in/shankharaj-datta-45921a28a/)
