# Character Locomotion System

> Network-replicated **Unreal Engine 5.3 – 5.5** C++ extension of `UCharacterMovementComponent` delivering vaulting, mantling, climbing, wall running, sliding, prone, and directional dashing with Epic's **Motion Warping** and `PrimaryDataAsset` configs.

[![UE 5.3 – 5.5](https://img.shields.io/badge/Unreal%20Engine-5.3%20%7C%205.4%20%7C%205.5-black.svg?logo=unrealengine)](https://www.unrealengine.com)
[![License: MIT](https://img.shields.io/badge/License-MIT-gold.svg)](LICENSE)
[![Multiplayer](https://img.shields.io/badge/Network-Replicated-brightgreen.svg)](docs/ARCHITECTURE.md)

## Highlights
- **Parkour & Traversal**: Automated 3-point traces for Vault, Mantle, Climb Up, Wall Run, Slide, Prone, and Directional Dash.
- **Data-Driven Configs**: Tune offsets, warp target names, montages, and timing via `PrimaryDataAsset` assets.
- **Motion Warping Sync**: Integrates natively with `UMotionWarpingComponent`.
- **Pre-Compiled Win64**: Version-foldered binaries for UE 5.3, 5.4, and 5.5.

## Quick Install
1. Copy `<5.3|5.4|5.5>/CharacterLocomotionSystem` into your project's `Plugins/` folder.
2. Enable **CharacterLocomotionSystem** and Epic's **Motion Warping** plugin under **Edit > Plugins**.

## Documentation
| Guide | Description |
| :--- | :--- |
| [docs/USER_GUIDE.md](docs/USER_GUIDE.md) | Setup, screenshots, overview BP, data assets, and sample project |
| [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) | Movement component, traversal states, and Motion Warping flow |
| [CHANGELOG.md](CHANGELOG.md) | Version history |
| [CONTRIBUTING.md](CONTRIBUTING.md) | How to contribute, code style, and PR checklist |
| [SECURITY.md](SECURITY.md) | Private vulnerability reporting |

---
Part of the [**Unreal Essential Suite**](https://github.com/1SHAMAY1/Unreal-Essential-Suite) · [MIT License](LICENSE) · [Shankharaj Datta](https://www.linkedin.com/in/shankharaj-datta-45921a28a/)
