# Character Locomotion System — User Guide & Developer Manual

> **Plugin Version:** 1.0.0  
> **Target Engine:** Unreal Engine 5.8+ (root plugin layout)  
> **Module Type:** Runtime (`CharacterLocomotionSystem`)  
> **Core Dependency:** Motion Warping  
> **Verified Tests:** `6/6` headless automation tests passing on UE 5.8.4 (`0` warnings, `0` errors)  
> **Author:** Shankharaj Datta · **License:** MIT

---

**Character Locomotion System (CLS)** is a network-replicated C++ movement framework for **Unreal Engine 5.8+** extending `UCharacterMovementComponent` with vaulting, mantling, climbing, wall running, sliding, prone, and directional dashing powered by Epic's **Motion Warping** and `PrimaryDataAsset` configs.

> **Zero Compilation Required for Blueprint Users:** Pre-compiled Win64 editor binaries (`.dll` + `.modules`, zero `.pdb`) for Unreal Engine 5.8 are included at the repository root. Drop the folder into `Plugins/`, enable **Motion Warping** + **CharacterLocomotionSystem**, and hit Play.

---

## Key Highlights & Comparison

| Traversal Feature | Standard UE Character Movement | Character Locomotion System (CLS) |
| :--- | :--- | :--- |
| **Parkour (Vault & Mantle)** | ❌ Manual blueprint line traces | ✅ Automated 3-point trace + **Motion Warping** sync |
| **Freeform Climbing** | ❌ None (or basic Flying/Swimming hack) | ✅ Native vertical surface detection & **Climb-Up** transitions |
| **Dynamic Wall Run** | ❌ None | ✅ Surface normal calculation with horizontal & vertical wall traversal |
| **Slide & Prone** | ⚠️ Basic crouch only | ✅ Momentum-conserving sliding with smooth dynamic camera eye-height |
| **Directional Dash** | ❌ Manual AddImpulse scripting | ✅ Direction-aware evasive dashes with root-motion blending |
| **Configuration** | ❌ Hardcoded in character blueprint | ✅ Modular, designer-first **`PrimaryDataAsset`** configs |
| **Network Replication** | ⚠️ Complex custom RPC handling | ✅ Integrated predictive client simulation & server replay |

---

## 🏗️ Architecture & Execution Flow

```mermaid
flowchart TD
    subgraph PlayerInput["Input & Intent"]
        A[Input Action: Sprint / Jump / Interact]
    end

    subgraph MovementComponent["UNewCharacterMovementComponent"]
        B[Environmental Traces: Wall / Ledge / Obstacle]
        C{Traversal State Resolution}
        D1[Vault Mode]
        D2[Mantle Mode]
        D3[Climb Up Mode]
        D4[Wall Run / Dash / Slide]
    end

    subgraph DataLayer["Data-Driven Configuration"]
        E1[UVaultPrimaryDataAsset]
        E2[UMantlePrimaryDataAsset]
        E3[UClimbUpPrimaryDataAsset]
    end

    subgraph WarpingLayer["Motion Warping Engine"]
        F[UMotionWarpingComponent]
        G[Dynamic Target Calculation: WarpPoint_Vault / LedgeRoot]
    end

    subgraph Output["Runtime Execution"]
        H[Pixel-Perfect Obstacle Cleared]
        I[Dynamic Capsule Adjustment & Camera Lag Smoothing]
    end

    A --> B
    B --> C
    C -->|Obstacle Height < 1.2m| D1
    C -->|Ledge Height > 1.2m| D2
    C -->|Vertical Surface| D3
    C -->|Velocity + Context| D4

    E1 -.-> D1
    E2 -.-> D2
    E3 -.-> D3

    D1 --> F
    D2 --> F
    D3 --> F
    F --> G
    G --> H
    D4 --> I
```

---

## 🎮 Movement Modes Breakdown

- 🛡️ **Prone & Slide**: Seamless transitions between standing, crouching, and prone states. Dynamic sliding automatically inherits sprinting momentum and smoothly interpolates the character camera eye-height.
- 🧗 **Advanced Climbing**: Comprehensive vertical navigation system with automatic ledge recognition and specialized **Climb Up** logic.
- 🏃 **Wall Run**: Real-time normal surface calculation supporting fluid horizontal and vertical wall transitions.
- ⚡ **Directional Dash**: High-speed, directionally-aware bursts engineered for responsive combat maneuvers.
- 🤸 **Parkour (Vault & Mantle)**: Context-aware obstacle clearing that dynamically reads obstacle depth and height, aligning root motion animations with precision.

---

## 📋 Installation & Quickstart

### 1. Adding to Your Project
1. Extract or clone `CharacterLocomotionSystem` directly into your project's `Plugins/` directory:
   ```text
   YourProject/
   └── Plugins/
       └── CharacterLocomotionSystem/
           ├── CharacterLocomotionSystem.uplugin
           ├── Binaries/
           ├── Content/
           ├── Resources/
           └── Source/
   ```
3. Open your project in Unreal Editor. Enable the plugin under **Edit > Plugins > Gameplay > CharacterLocomotionSystem**.
4. Ensure Epic's **Motion Warping** plugin is enabled (**Edit > Plugins > Motion Warping**).

### 2. Character Setup (2 Integration Options)

- **Option A — Child Class**: Right-click in the Content Browser > **Blueprint Class** > Search for `NewCharacter` and create a child.
- **Option B — Reparent Existing Character**: Open your existing Character Blueprint > Go to **Class Settings** in the toolbar > Set **Parent Class** to `NewCharacter`.

| Class Settings Setup | Reparenting Existing BP |
| :---: | :---: |
| <img width="553" height="229" alt="Select NewCharacter Parent" src="https://github.com/user-attachments/assets/89f928cb-8809-49da-9a71-a7ceeb9e3577" /> | <img width="521" height="227" alt="Class Settings Details" src="https://github.com/user-attachments/assets/73d01547-9c18-46d4-be35-25022e0433fa" /> |

### 3. Interactive Overview & Showcase Blueprint
A dedicated reference blueprint is included inside the plugin content directory showcasing all available movement hooks and functions:
`All > Plugins > CharacterLocomotionSystem Content > Overview > Blueprint > BP_NC_Overview`

<p align="center">
  <img width="600" alt="Overview Blueprint" src="https://github.com/user-attachments/assets/ddf75267-5129-405e-b75b-3759b5501de4" />
</p>

---

## 🛠️ Data-Driven Configuration

CLS uses `PrimaryDataAsset` configurations for fine-grained tuning of traversal states (`Vault`, `Mantle`, `Climb Up`, etc.) without touching C++:

| Configuration Property | Technical Purpose |
| :--- | :--- |
| **Warp Target Offsets** | Precisely adjust landing, hand-placement, and transition points relative to the character root. |
| **Warp Target Names** | Identifier strings (`WarpPoint_Vault`, `LedgePoint`) synced with Animation Montage notify tracks. |
| **Movement Montage** | The root-motion animation sequence applied during traversal. |
| **Timing Controls** | Granular parameters for **Start Duration**, **Play Rate**, and **Blend Out Time**. |

| Data Asset Inspection | Montage Timing Parameters |
| :---: | :---: |
| <img width="516" height="178" alt="Data Asset Offsets" src="https://github.com/user-attachments/assets/4739e7ee-40b6-4f1b-b22f-7bf0c44ff9eb" /> | <img width="591" height="220" alt="Timing Parameters" src="https://github.com/user-attachments/assets/b06fc813-eff5-44d9-9756-30a791886ec0" /> |

---

## 🔍 In-Viewport Debugging Utilities

Accelerate level design and obstacle placement with built-in visual debuggers:
- **Real-Time State Monitoring**: Toggle trace spheres, ledge hit points, and capsule clearance bounds live in-game.
- **Level Design Validation**: Instantly confirm whether ledges, walls, and obstacles satisfy vault/climb clearance criteria.

<p align="center">
  <img width="380" alt="Visual Debuggers" src="https://github.com/user-attachments/assets/36cfa422-c266-4895-b9a5-e05aecc2b9ab" />
</p>

---

## 📥 Sample Project Showcase

A complete, fully configured Unreal Engine sample project demonstrating vaulting courses, climbing walls, sliding ramps, and multiplayer movement replication is available for download:

👉 **[Download Sample Project Showcase (Google Drive)](https://drive.google.com/drive/folders/1DdGjiWPIfIX7JbedweNz_dY-VXvpT5hz?usp=sharing)**

---

## Verified Automation Tests

Run locally on Unreal Engine 5.8+:
``bat
UnrealEditor-Cmd.exe "YourProject.uproject" -NullRHI -NoSound -unattended -nopause -ExecCmds="Automation RunTests CharacterLocomotion; Quit" -TestExit="Automation Test Queue Empty"
``

All **6/6** headless automation tests pass on **Unreal Engine 5.8.4** (`0` warnings, `0` errors):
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

## 📄 License & Attribution

Distributed under the **MIT License**. See [LICENSE](../LICENSE) for full details.

Created by **[Shankharaj Datta](https://www.linkedin.com/in/shankharaj-datta-45921a28a/)** — feel free to connect for questions, feedback, or custom Unreal Engine gameplay systems development.

---

> Part of the [**Unreal Essential Suite**](https://github.com/1SHAMAY1/Unreal-Essential-Suite) — [Live Web Portal & Docs](https://1shamay1.github.io/Unreal-Essential-Suite/)

---

## Complete C++ & Blueprint API Reference

> Verified directly from `Source/**/Public/*.h`. Every signature, access flag, and description below matches the actual header declarations.

### `UAdvancedMovementPrimaryDataAsset` (`Source/CharacterLocomotionSystem/Public/AdvancedMovementPrimaryDataAsset.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `FVector AdjustAndUpdateWarpTarget(int32 Index, FVector CurrentWarpLocation, ACharacter* Character, FName& OutWarpTargetName) const` | BP Pure | Adjusts and updates the warp target location based on the specified index. This function returns a modified location for the warp target and also provides the corresponding warp target name via the output parameter. It can be used to fine-tune movement during gameplay, such as adjusting the final landing spot of a dash or vault. @param Index - The index of the warp target to adjust. @param CurrentWarpLocation - The current location to be adjusted. @param Character - The character performing the movement. @param OutWarpTargetName - The output parameter that returns the name of the warp target. @return The modified warp target location. |

### `ANewCharacter` (`Source/CharacterLocomotionSystem/Public/NewCharacter.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `FORCEINLINE UNewCharacterMovementComponent* GetNewCharacterMovementComponent() const` | C++ / UObject | Returns NewCharacterMovementComponent subobject |
| `FORCEINLINE UMotionWarpingComponent* GetMotionWarpingComponent() const` | C++ / UObject | Returns MotionWarping Component subobject |
| `void StartFastMovement()` | BP Callable | Initiates fast movement for the character. When enabled, this function allows for fast movement updates across all movement modes, enabling the character to move quickly while in states like Walking, flying, swimming, etc. |
| `void StopFastMovement()` | BP Callable | Stops the fast movement for the character. |
| `bool StartCustomExtendedMovement()` | BP Native Event | Initiates extended custom movement for the character, specifically for non-root motion montages. This function evaluates necessary conditions and triggers state changes to activate extended movement logic. Serves as an entry point for advanced extended movement, enabling specialized gameplay mechanics for non root motion montage movements only. BlueprintNativeEvent allows this function to be customized in Blueprints. @return True if the custom movement initiation is successful; false otherwise. |
| `void StopCustomExtendedMovement()` | BP Native Event | Terminates the character's extended custom movement state for non-root motion montages. Restores the character's default movement behavior, effectively ending any extended movement logic. Ensures a clean transition back to standard movement. Designed for experimental use as the extended movement system evolves. |
| `void EnterCustomExtendedMovement()` | BP Native Event | Enters the character into an extended custom movement state, specifically for non-root motion montages. Primarily intended for specialized movement sequences that require transitioning into unique movement behaviors. This function sets the necessary parameters to initiate custom extended movement mechanics. BlueprintNativeEvent allows for experimental overrides within Blueprints. |
| `void ExitCustomExtendedMovement()` | BP Native Event | Exits the character from an extended custom movement state for non-root motion montages. Transitions the character out of extended movement and back to standard movement settings. Ensures smooth transitions and proper state cleanup, making it ideal for adding experimental custom exit logic. |
| `void CustomExtendedMovementPhysics(float deltaTime, int32 Iterations)` | BP Native Event | Executes custom physics calculations specific to extended movement. Called every frame to apply physics-based logic required for non-root motion montage extended movement mechanics, allowing fine-tuned adjustments. The deltaTime and Iterations parameters provide detailed control of calculations. BlueprintNativeEvent allows for experimental frame-specific adjustments within Blueprints. @param deltaTime The time elapsed since the previous frame. @param Iterations The number of iterations for physics calculations. |
| `bool CanCustomExtendedMovement()` | BP Native Event | Determines if the character is permitted to initiate extended custom movement. Evaluates gameplay conditions to check if custom extended movement is allowed. Useful for enforcing gameplay rules or restricting movement based on context. BlueprintNativeEvent enables additional conditional checks within Blueprints. @return True if custom extended movement is allowed; false otherwise. |
| `float GetMaxCustomExtendedSpeed()` | BP Native Event | Retrieves the maximum speed permitted during extended custom movement. Supports varying maximum speeds for extended movement states, providing control over movement capabilities based on the current state. BlueprintNativeEvent allows for experimental Blueprint-based overrides to dynamically adjust speed, specifically for non-root motion montages. @return The maximum speed allowed during extended custom movement. |
| `float GetMaxCustomExtendedAcceleration()` | BP Native Event | — |
| `float GetMaxCustomExtendedDeceleration()` | BP Native Event | — |
| `bool Fly()` | BP Callable | Attempts to start flying for the character. Returns true if the action is successful. |
| `bool FastFly()` | BP Callable | Attempts to start fast flying for the character. Returns true if the action is successful. |
| `void StopFlying()` | BP Callable | Stops the flying movement for the character. |
| `void StopFastFlying()` | BP Callable | Stops the fast flying movement for the character. |
| `bool FastSwim()` | BP Callable | Attempts to start fast swimming for the character. Returns true if the action is successful. |
| `void StopFastSwimming()` | BP Callable | Stops the fast swimming movement for the character. |
| `bool Sprint()` | BP Callable | Attempts to start sprinting for the character. Sprinting is interconnected with crouch sprinting, and initiating sprint may impact crouch sprint behavior. @return True if the action is successful. |
| `void StopSprinting()` | BP Callable | Stops the sprinting movement for the character. Stopping sprinting may affect crouch sprint behavior due to the interconnected functionality. |
| `bool CrouchSprint()` | BP Callable | Attempts to start crouch sprinting for the character. This may also affect standard sprint behavior due to interconnected functionality. @return True if the action is successful. |
| `void StopCrouchSprinting()` | BP Callable | Stops the crouch sprinting movement for the character. This may also affect standard sprint behavior due to interconnected functionality. |
| `bool Dash()` | BP Callable | Attempts to start dashing for the character. @return True if the character successfully starts dashing, otherwise false. Indicates that the character can dash based on current conditions. |
| `void StopDashing()` | BP Callable | Stops the dashing movement for the character. This function resets the character's state and speed back to normal after a dash is completed. |
| `bool Prone()` | BP Callable | Attempts to start the proning action for the character. @return True if the character successfully transitions into a prone position, otherwise false. Indicates that the character can transition into a prone position based on current conditions. |
| `void StopPronning()` | BP Callable | Stops the proning movement for the character. This function transitions the character out of the prone position, returning them to a standing or crouched state as appropriate. |
| `bool Slide()` | BP Callable | Attempts to initiate the sliding action for the character. @return True if the character successfully transitions into a sliding state, otherwise false. Indicates that the character can transition into a sliding state based on current movement conditions and environment. |
| `void StopSliding()` | BP Callable | Stops the sliding movement for the character. This function transitions the character out of the sliding state, allowing them to return to regular movement mechanics. |
| `bool Climb()` | BP Callable | Attempts to initiate the climbing action for the character. @return True if the character successfully transitions into a climbing state, otherwise false. Indicates that the character can begin climbing based on current movement conditions and the presence of a valid climbable surface. |
| `void StopClimb()` | BP Callable | Stops the climbing movement for the character. This function transitions the character out of the climbing state, allowing them to return to regular movement mechanics or initiate another action. |
| `bool WallRun()` | BP Callable | Attempts to initiate the wall running action for the character. @return True if the character successfully transitions into a wall running state, otherwise false. This function checks the conditions for wall running, such as the character's orientation and proximity to the wall, returning true if the action is successful. |
| `void StopWallRunning()` | BP Callable | Stops the wall running movement for the character. This function transitions the character out of the wall running state, allowing them to return to regular movement mechanics or initiate another action. Note: This function will not be effective if the auto end wall run feature is active. |
| `UAdvancedMovementPrimaryDataAsset* GetCustomAdvancedMovementData() const` | BP Native Event | Retrieves the custom advanced movement data asset associated with this character. Provides access to configurable parameters that influence advanced movement capabilities, allowing flexibility in custom movement behaviors. This function is a BlueprintNativeEvent, meaning it can be overridden in Blueprints for further customization. @return Pointer to a UAdvancedMovementPrimaryDataAsset instance if available; nullptr otherwise. |
| `bool StartCustomAdvancedMovement()` | BP Native Event | Initiates custom advanced movement for the character using root motion montages. This function assesses conditions and triggers necessary state changes to activate custom movement logic that relies on root motion. Intended as an entry point for root motion-based advanced movement, enabling experimental gameplay mechanics. BlueprintNativeEvent allows this function to be customized in Blueprints. @return True if the custom movement initiation is successful, false otherwise. |
| `void StopCustomAdvancedMovement()` | BP Native Event | Terminates the character's root motion-based custom advanced movement state. This function restores the character's default movement behavior, ending root motion sequences cleanly and ensuring smooth transition back to standard movement. Designed for experimental use as the custom root motion system evolves. |
| `void EnterCustomAdvancedMovement()` | BP Native Event | Enters the character into a custom advanced movement state specifically for root motion montages. Sets the necessary parameters to begin custom movement mechanics based on root motion. BlueprintNativeEvent enables experimental Blueprint-based overrides to expand functionality. |
| `void ExitCustomAdvancedMovement()` | BP Native Event | Exits the character from a root motion-based custom advanced movement state. Used to end advanced movement sequences that rely on root motion and revert back to standard movement. Ensures smooth transitions and proper state cleanup. |
| `void CustomAdvancedMovementPhysics(float deltaTime, int32 Iterations)` | BP Native Event | Executes custom physics calculations specifically tailored to root motion-based advanced movement. Called every frame to apply physics logic required by root motion montages. Parameters deltaTime and Iterations provide granular control over calculations. BlueprintNativeEvent allows for frame-specific adjustments within Blueprints. @param deltaTime The time elapsed since the previous frame. @param Iterations The number of iterations for physics calculations to apply. |
| `bool CanCustomAdvancedMovement()` | BP Native Event | Determines if the character is permitted to initiate root motion-based custom advanced movement. This function checks gameplay-related conditions, enforcing rules or restrictions specific to root motion sequences. BlueprintNativeEvent allows additional condition checks in Blueprints. @return True if custom root motion movement is allowed; false otherwise. |
| `float GetMaxCustomAdvancedSpeed()` | BP Native Event | Retrieves the maximum speed allowed during root motion-based custom advanced movement. Allows setting custom maximum speeds specifically for root motion-based movement states. BlueprintNativeEvent enables dynamic speed adjustments in Blueprints. @return The maximum speed permitted during custom root motion movement. |
| `void AddAndUpdateCustomAdvancedWarpTargets()` | BP Native Event | Updates and adds custom warp targets for advanced movement during root motion. This function allows dynamic updates to custom warp targets used during root motion-based movement states. BlueprintNativeEvent enables the ability to adjust these targets through Blueprints at runtime. @note: This function is intended to handle warp target updates for root motion and should be extended with specific logic in the Implementation. |
| `UVaultPrimaryDataAsset* GetVaultData()` | BP Native Event | Retrieves the vault data asset associated with this character. This function provides access to the vaulting parameters that control the character's vaulting behavior. @return Pointer to the UVaultPrimaryDataAsset instance. |
| `bool Vault()` | BP Callable | Attempts to initiate vaulting for the character. This function evaluates conditions and triggers the necessary state changes to perform a vault. @return True if the vaulting action was successfully initiated; otherwise, false. |
| `void StopVaulting()` | BP Callable | Stops the vaulting movement for the character. This function reverts any changes made during the vaulting action, returning the character to their previous movement state. |
| `UMantlePrimaryDataAsset* GetMantleData()` | BP Native Event | Retrieves the mantle data asset associated with this character. This function provides access to specific parameters and settings related to mantling mechanics. @return Pointer to the UMantlePrimaryDataAsset instance containing mantle data. |
| `bool Mantle()` | BP Callable | Initiates the mantling action for the character. This function checks the conditions and attempts to start the mantling movement based on the current character state and environment. @return True if the mantling action was successfully initiated; otherwise, false. |
| `void StopMantling()` | BP Callable | Stops the mantling action for the character. This function reverts any changes made during the mantling state and transitions the character back to normal movement. |
| `UClimbUpPrimaryDataAsset* GetClimbUpData()` | BP Native Event | Retrieves the climb-up data asset associated with this character. This function provides access to specific parameters and settings related to climbing up mechanics. @return Pointer to the UClimbUpPrimaryDataAsset instance containing climb-up data. |
| `bool ClimbUp()` | BP Callable | Initiates the climbing-up action for the character. This function checks the conditions and attempts to start the climbing-up movement based on the current character state and environment. @return True if the climbing-up action was successfully initiated; otherwise, false. |
| `void StopClimbingUp()` | BP Callable | Stops the climbing-up action for the character. This function reverts any changes made during the climbing-up state and transitions the character back to normal movement. |

### `FNewCharacterNetworkMoveDataContainer` (`Source/CharacterLocomotionSystem/Public/NewCharacterMovementComponent.h`)

| Function Signature | Access | Purpose |
| :--- | :---: | :--- |
| `bool IsCustomMovementMode(ECustomMovementMode InCustomMovementMode) const` | BP Pure | Checks if the character is currently using a specified custom movement mode. @param InCustomMovementMode The custom movement mode to check against the current mode. @return True if the character is using the specified custom movement mode; otherwise, false. |
| `bool IsMovementMode(EMovementMode InMovementMode) const` | BP Pure | Checks if the character is currently in a specified standard movement mode. @param InMovementMode The movement mode to check against the current mode. @return True if the character is in the specified standard movement mode; otherwise, false. |
| `void FlyingPhysics(float DeltaTime, int32 Iterations)` | BP Callable | Handles the physics calculations and movement logic while the character is flying. This function processes the movement physics for flying, utilizing DeltaTime and Iterations to control the smoothness and accuracy of the calculations. Typically used during free-flight movement states. Note:This function does not use the movement modes; it is a physics function that can be utilized to replicate flying movement behavior. @param DeltaTime The time elapsed since the last frame, used to calculate smooth movement. @param Iterations The number of iterations to process, allowing for finer control over the movement calculations. |
| `void SlidingPhysics(float DeltaTime, int32 Iterations)` | BP Callable | Handles the physics calculations and movement logic while the character is sliding. This function considers variables and conditions that might cause the character to exit the sliding state. It ensures that sliding behavior is maintained only when specific conditions are met, like ground slope and player input. It is recommended to use this function to extend sliding movement only when the conditions allow it. Note that this function mirrors the sliding physics calculations, but it is not directly invoked during active sliding physics. Note:This function does not use the movement modes; it is a physics function that can be utilized to replicate sliding movement behavior. @param DeltaTime The time elapsed since the last frame, used to calculate smooth movement. @param Iterations The number of iterations to process, allowing for finer control over the movement calculations. |
| `void ClimbingPhysics(float DeltaTime, int32 Iterations)` | BP Callable | Handles the physics calculations and movement logic while the character is climbing. This function takes into account certain variables to determine whether the character should continue climbing. It is recommended to use this function to extend climbing movement only when the conditions allow it. Note that this function mirrors the climbing physics calculations, but it is not directly invoked during active climbing physics. Note:This function does not use the movement modes; it is a physics function that can be utilized to replicate climbing movement behavior. @param DeltaTime The time elapsed since the last frame, used to calculate smooth movement. @param Iterations The number of iterations to process, allowing for finer control over the movement calculations. |
| `void SetWallInfo(EWallSide NewWallSide, const FHitResult& NewWallHit)` | BP Callable | Sets the current wall information based on the new wall side and hit result. This function updates the wall interaction details, allowing the character to adjust its behavior based on the new wall parameters. Typically used when detecting a change in wall side or hit result, such as transitioning from one side of a wall to another during wall running. @param NewWallSide The side of the wall that the character is currently interacting with (e.g., left or right). @param NewWallHit The hit result data providing information about the wall, such as impact point and normal. |
| `void BP_SafeMoveUpdatedComponent(const FVector& Delta, const FQuat& NewRotation, bool bSweep, FHitResult& OutHit, ETeleportType Teleport)` | BP Callable | Safely moves the updated component using the specified delta and rotation, with optional sweeping and teleportation. This function is callable from Blueprints and allows handling of collisions during movement. @param Delta The translation vector to move the component by. @param NewRotation The new rotation to apply to the component. @param bSweep Whether to sweep (trace) for obstacles during the movement. @param OutHit The hit result populated if the movement is obstructed by a blocking hit. @param Teleport The teleportation type, determining whether physics interactions should occur during the move. |
| `float GetCurrentFloorAngle() const` | BP Pure | Retrieves the current angle of the floor relative to the character's up vector. This function is useful for determining the slope of the terrain the character is currently standing on. @return The angle of the current floor in degrees. |
| `float GetMinTickTime() const` | BP Pure | Retrieves the minimum allowed tick time for the character movement component. This value ensures that the component does not update more frequently than the specified interval, helping to prevent performance issues due to overly frequent updates. @return The minimum tick time, in seconds, as a float. |
| `void BP_RestorePreAdditiveRootMotionVelocity()` | BP Callable | Restores the character's velocity to its state before any additive root motion was applied. This function is useful for cases where you want to reset the velocity after temporary modifications by root motion, ensuring that the character's original movement velocity is preserved. This function can be called from Blueprints. |
| `bool BP_HasOverrideVelocity() const` | BP Pure | Checks if the current root motion has an override velocity. This function is Blueprint-pure, meaning it does not modify the state and can be used as a condition in Blueprints. @return True if there is an override velocity in the current root motion, false otherwise. |
| `bool BP_HasAnimRootMotion()` | BP Pure | Determines if the character currently has animation-based root motion active. This function is Blueprint-pure. @return True if animation root motion is active, false otherwise. |
| `void BP_ApplyRootMotionToVelocity(float DeltaTime)` | BP Callable | Applies the current root motion to the velocity of the character for the given frame. This function is callable from Blueprints. @param DeltaTime The time step for the current frame, used to calculate the applied motion. |
| `void BP_HandleImpact(const FHitResult& Impact, float TimeSlice, const FVector& MoveDelta)` | BP Callable | Handles the impact of the character with a surface or object during movement. This function is callable from Blueprints. @param Impact The hit result containing details of the impact. @param TimeSlice The time slice of the movement step that led to the impact. @param MoveDelta The movement delta attempted before the impact occurred. |
| `void BP_SlideAlongSurface(const FVector& Delta, float Time, const FVector& InNormal, FHitResult& Hit, bool bHandleImpact)` | BP Callable | Slides the character along a surface based on the given movement delta and normal. This function is callable from Blueprints. @param Delta The desired movement vector. @param Time The time slice of the movement. @param InNormal The normal of the surface being slid along. @param Hit The hit result containing details of any collision encountered during sliding. @param bHandleImpact Whether to handle impacts during the slide. |
| `static bool BP_MoveComponent(USceneComponent* Component, const FVector& Delta, const FQuat& NewRotation, bool bSweep, UPARAM(ref) FHitResult& OutHit, EMoveComponentBPFlags MoveFlags, ETeleportType Teleport)` | BP Callable | Moves the specified component by the given delta and applies a new rotation. @param Component The scene component to move. @param Delta The translation vector to apply. @param NewRotation The new rotation to apply to the component. @param bSweep Whether to sweep for collisions during the move. @param OutHit The result of any blocking collision that occurs if bSweep is true. @param MoveFlags Flags controlling the move behavior. @param Teleport The teleportation type (whether to teleport physics bodies or not). @return True if the move was successful, false if a collision occurred. |
| `void StartFastMovement()` | C++ / UObject | Initiates fast movement for the character. This function changes the character's movement parameters to enable a faster movement speed. Note: Ensure that any necessary checks (such as stamina or cooldowns) are handled before calling this function. |
| `void StopFastMovement()` | C++ / UObject | Stops fast movement for the character. This function resets the character's movement parameters back to their normal state, effectively disabling the fast movement mode. Note: Ensure that this function is called when fast movement should no longer be active to avoid unintended behavior or performance issues. |
| `void PhysCustomExtendedMovement(float deltaTime, int32 Iterations)` | C++ / UObject | Executes physics calculations specific to custom extended movement. Called every frame to apply physics logic for custom extended movement mechanics, enabling precise control over the movement. The deltaTime and Iterations parameters provide fine-tuning options for physics calculations. @param deltaTime The time elapsed since the previous frame. @param Iterations The number of iterations for physics calculations. |
| `void StartCustomExtended()` | C++ / UObject | Initiates the custom extended movement state. Activates parameters and behaviors necessary to transition the character into custom extended movement, preparing for any specialized movement actions. |
| `void StopCustomExtended()` | C++ / UObject | Ends the custom extended movement state. Resets character movement to standard conditions, ensuring smooth transitions out of custom extended movement and proper cleanup of any specialized movement behaviors. |
| `bool IsInCustomExtended() const` | BP Pure | Checks if the character is currently in a custom extended movement state. This function can be used to determine if the character is actively engaged in custom extended movement, enabling conditional logic based on movement state. @return True if the character is in custom extended movement; false otherwise. |
| `void StartSprint()` | C++ / UObject | Initiates the sprinting action for the character. This function is called to set the character's state to sprinting, increasing the movement speed according to MaxSprintSpeed and triggering the OnSprintStart event. |
| `void StopSprint()` | C++ / UObject | Stops the sprinting action for the character. This function resets the character's movement speed back to normal and triggers the OnSprintStop event. |
| `bool CanSprint() const` | BP Pure | Checks if the character is currently allowed to sprint. This function returns true if the character is permitted to sprint based on flag and any additional game logic. It is a pure function, meaning it does not alter any state and can be used safely in other calculations. @return True if the character can sprint; otherwise, false. |
| `bool IsSprinting() const` | BP Pure | Determines if the character is currently in a sprinting state. This function checks if the character is actively sprinting, providing a way to track high-speed movement during gameplay. @return True if the character is sprinting; otherwise, false. |
| `void StartCrouchSprint()` | C++ / UObject | Initiates the crouch sprinting action for the character. This function sets the character's state to crouch sprinting, adjusting movement speed to MaxCrouchSprintSpeed and triggering any related events for crouch sprinting. |
| `void StopCrouchSprint()` | C++ / UObject | Stops the crouch sprinting action for the character. This function resets the character's movement speed back to normal and ensures the character returns to a standing or crouched state as appropriate. |
| `bool CanCrouchSprint() const` | BP Pure | Checks if the character is currently allowed to crouch sprint. This function returns true if the character can sprint while crouching based on flags and other relevant gameplay conditions. It is a pure function, meaning it does not modify any state and can be safely used in other calculations or logic. @return True if the character can crouch sprint; otherwise, false. |
| `bool IsCrouchSprinting() const` | BP Pure | Determines if the character is currently in a crouch sprinting state. This function checks if the character is actively sprinting while crouched, providing an easy way to track the character's movement mode. @return True if the character is crouch sprinting; otherwise, false. |
| `void StartProne()` | C++ / UObject | Initiates the prone movement for the character. This function handles all necessary logic to transition the character into a prone state, adjusting movement parameters accordingly. |
| `void StopProne()` | C++ / UObject | Stops the prone movement for the character. This function handles all necessary logic to transition the character out of the prone state, restoring previous movement parameters. |
| `bool WantsToProne()` | C++ / UObject | Stops the prone movement for the character. This function handles all necessary logic to transition the character out of the prone state, restoring previous movement parameters. |
| `float GetProneHalfHeight() const` | BP Pure | Retrieves the half height of the character when in a prone position. This value is used for collision detection and navigation adjustments when the character is prone. @return The current half height of the character in the prone state. |
| `bool IsProning() const` | BP Pure | Checks whether the character is currently in the prone state. This function can be used to determine if prone-specific logic should be applied. @return True if the character is prone, false otherwise. |
| `bool CanProne() const` | BP Pure | Determines if the character is able to enter the prone state. This function can be used to check whether the conditions are suitable for transitioning into prone. @return True if the character can go prone, false otherwise. |
| `void StartSlide()` | C++ / UObject | Initiates the sliding action for the character. This function applies the necessary logic to transition the character into a sliding state, setting up any relevant parameters and triggering any associated events. |
| `void StopSlide()` | C++ / UObject | Stops the sliding action for the character. This function applies the necessary logic to transition the character out of the sliding state, resetting any relevant parameters and triggering any associated events. |
| `float GetSlideHalfHeight() const` | BP Pure | Retrieves the half height of the character's collision capsule during a slide. This value is useful for understanding the character's size during sliding, particularly for collision detection and interactions with the environment. @return The half height of the character's collision capsule while sliding. |
| `bool CanSlide() const` | BP Pure | Checks if the character is allowed to slide. This function returns a boolean indicating whether the sliding capability is enabled based on the current character state and any game-specific rules. @return True if the character can slide; otherwise, false. |
| `bool CanAutoSlide() const` | BP Pure | Determines if the character meets all conditions for automatically initiating a slide. This function evaluates factors such as ground angle, movement mode, and momentum to decide if the character should start sliding without additional player input. @return True if the character can auto-slide based on current conditions; otherwise, false. |
| `bool IsSliding() const` | BP Pure | Determines whether the character is currently in a sliding state. This function returns a boolean indicating if the character is actively sliding, which can be used to trigger animations or control game logic accordingly. @return True if the character is sliding; otherwise, false. |
| `bool CanWallRun()` | BP Pure | Checks if the character is currently able to perform a wall run. This function evaluates the necessary conditions, such as speed and proximity to a wall, to determine if wall running is possible. @return True if the character can initiate a wall run; otherwise, false. |
| `void StartWallRun()` | C++ / UObject | Initiates the wall run for the character. This function sets the necessary parameters to start wall running, applying the appropriate physics and animations to the character. |
| `void StopWallRun()` | C++ / UObject | Stops the wall run for the character. This function resets the parameters related to wall running, transitioning the character back to normal movement physics. |
| `bool IsWallRunning() const` | BP Pure | Checks if the character is currently in a wall running state. This function returns the state of the character to determine if wall running is active, which can be useful for triggering animations or other gameplay mechanics. @return True if the character is currently wall running; otherwise, false. |
| `bool IsWallRunOnRightSide() const` | BP Pure | Determines if the wall run is occurring on the right side of the character. This function checks the orientation of the wall relative to the character, which can affect movement direction and gameplay mechanics. @return True if the wall run is on the right side; otherwise, false. |
| `void StartClimb()` | C++ / UObject | Initiates the climbing action for the character. This function is called to start the climbing process, transitioning the character into a climbing state and applying the necessary movement logic. |
| `void StopClimb()` | C++ / UObject | Stops the climbing action for the character. This function is called to end the climbing process, transitioning the character out of the climbing state and applying any necessary logic for resuming normal movement. |
| `FVector GetUnrotatedClimbVelocity() const` | BP Pure | Retrieves the unrotated climbing velocity of the character. This function provides the character's current climbing speed without any rotations applied. This can be useful for determining the character's movement direction and speed while climbing. @return The unrotated climbing velocity as a FVector. |
| `bool IsClimbing() const` | BP Pure | Checks if the character is currently climbing. This function returns a boolean value indicating whether the character is in the climbing state. It can be used for conditional logic in other parts of the character's movement system. @return True if the character is climbing, false otherwise. |
| `bool CanClimb()` | BP Pure | Determines if the character can initiate climbing. This function checks various conditions to see if climbing is possible, such as environmental factors, character state, and ability flags. @return True if the character can climb, false otherwise. |
| `void StartDash()` | C++ / UObject | Initiates the dash action for the character. This function handles the logic for starting a dash, including applying any necessary speed adjustments and triggering the appropriate events. |
| `void StopDash()` | C++ / UObject | Stops the current dash action for the character. This function handles the logic for ending a dash, including resetting any speed adjustments and triggering the appropriate events. |
| `bool IsDashing() const` | BP Pure | Checks if the character is currently dashing. @return Returns true if the character is in a dashing state, otherwise false. |
| `void GetDashLocation(FVector& OutTargetLocation, bool& bOutSuccess) const` | BP Pure | Calculates the target location the character will reach after performing a dash. @param OutTargetLocation The location to which the character will dash. This is an output parameter. @param bOutSuccess Indicates whether the calculation was successful or not. This is an output parameter. |
| `bool CanDashInCurrentState() const` | C++ / UObject | Checks if the character can dash based on the current movement state. @return True if the character can dash; otherwise, false. |
| `bool CanFly() const` | BP Pure | Checks if the character is currently able to fly. This function evaluates conditions such as character state and environment to determine if flying is permitted. @return True if the character can fly; otherwise, false. |
| `bool CanFastFly() const` | BP Pure | Checks if the character is currently able to perform fast flying. This function evaluates conditions to see if fast flying is enabled for the character. @return True if the character can fast fly; otherwise, false. |
| `bool IsFastFlying() const` | BP Pure | Determines if the character is actively in a fast flying state. This function checks if the character is currently flying at an accelerated speed. @return True if the character is fast flying; otherwise, false. |
| `void StartFly()` | C++ / UObject | Initiates the flying state for the character. This function applies necessary changes to the character movement state and physics to transition into flying. |
| `void StopFly()` | C++ / UObject | Stops the flying state for the character. This function reverts the necessary changes to the character's movement state and physics to return to ground movement. |
| `void StartFastFly()` | C++ / UObject | Initiates the fast flying state for the character. This function applies necessary changes to the character's movement state and physics to transition into fast flying. |
| `void StopFastFly()` | C++ / UObject | Stops the fast flying state for the character. This function reverts the necessary changes to the character's movement state and physics to return to normal flying or ground movement. |
| `void StartFastSwim()` | C++ / UObject | Initiates fast swimming mode for the character. This function activates any logic or animations needed to switch to fast swimming. |
| `void StopFastSwim()` | C++ / UObject | Stops fast swimming mode for the character. This function deactivates any logic or animations related to fast swimming. |
| `bool CanFastSwim() const` | BP Pure | Checks if the character is capable of fast swimming. @return True if the character can swim faster than the standard speed, based on conditions like character state or abilities. |
| `bool IsFastSwimming() const` | BP Pure | Determines if the character is currently in fast swimming mode. @return True if the character is actively swimming faster than the normal swimming speed. |
| `void StartCustomAdvancedMovement()` | C++ / UObject | Initiates advanced custom movement for the character. Activates advanced movement capabilities, setting up the character for specialized motion. This function is used to start custom movement sequences that differ from standard movement. |
| `void StopCustomAdvancedMovement()` | C++ / UObject | Stops the custom advanced movement for the character. This function halts any ongoing advanced movement, transitioning the character back to standard movement states. |
| `void PhysCustomAdvancedMovement(float deltaTime, int32 Iteration)` | C++ / UObject | Performs custom physics calculations specific to advanced movement. Called during each tick to handle physics-based calculations, including applying forces and managing state updates relevant to advanced movement behavior. @param deltaTime The time elapsed since the last tick. @param Iteration The current iteration of the movement update, providing precision in calculations. |
| `void PreInitializeAdvancedMovement()` | C++ / UObject | Prepares the character for advanced movement initialization. Configures any prerequisites or initial settings needed before starting advanced movement, ensuring a seamless transition into advanced movement states. |
| `bool IsInCustomAdvancedMovement() const` | BP Pure | Checks whether the character is currently in a custom advanced movement state. This function evaluates the current movement state to determine if advanced movement mechanics are active. It can be used to conditionally execute logic based on the character's movement state in gameplay. @return True if the character is in a custom advanced movement state; false otherwise. |
| `void StartVault()` | C++ / UObject | Initiates the vault action for the character. Handles the logic required to start vaulting, such as setting animations, adjusting movement, and triggering events. |
| `void StopVault()` | C++ / UObject | Stops the vault action and resets any vault-related states. Used to end the vaulting process, typically when the character completes or cancels the vault. |
| `float GetVaultHalfHeight() const` | BP Pure | Retrieves the half-height of the capsule during a vaulting action. This value reflects the adjusted capsule size while the character is vaulting, which helps in determining collision and clearance requirements. Useful for assessing vault feasibility based on environmental obstacles. Designed for use within Blueprints to provide access to vaulting parameters. @return The capsule's half-height during a vault action. |
| `bool CanVault()` | BP Pure | Checks if the character is capable of initiating a vault. Returns true if the conditions for vaulting are met, such as speed, distance, and surface suitability. |
| `bool IsVaulting() const` | BP Pure | Checks if the character is currently performing a vault action. Returns true if the character is in the middle of a vault, allowing for condition checks in gameplay or animations. |
| `void StartMantle()` | C++ / UObject | Initiates the mantle action for the character. This function should be called when the character begins to mantle onto a surface, triggering the mantle process. |
| `void StopMantle()` | C++ / UObject | Stops the mantle action for the character. This function should be called when the character completes or cancels a mantle action, ending the mantling process. |
| `void FallingStopMantle()` | C++ / UObject | Ends the mantle action when the character starts falling. This function is useful for situations where the character loses footing or slips off during a mantle attempt, requiring the action to be aborted. |
| `bool CanMantle()` | BP Pure | Checks if the character can initiate a mantle action. This function evaluates conditions to determine if mantling is possible, such as speed, surface properties, and angle. @return true if the character can mantle, otherwise false. |
| `bool IsMantling() const` | BP Pure | Determines whether the character is currently performing a mantle action. This function allows other systems to check if the character is mid-mantle. @return true if the character is in the process of mantling, otherwise false. |
| `void StartClimbUp()` | C++ / UObject | Initiates a climb-up action for the character. This function checks if the conditions are met and triggers the climb-up process, moving the character upward. |
| `void StopClimbUp()` | C++ / UObject | Stops the climb-up action for the character. This can be used to interrupt or end the climb-up movement when certain conditions are met or events occur. |
| `bool CanClimbUp()` | BP Pure | Checks if the character is currently able to perform a climb-up action. Returns true if the conditions for climbing up are satisfied, false otherwise. This function is useful for determining if a climb-up can be initiated at the current moment. |
| `bool IsClimbingUp() const` | BP Pure | Checks if the character is currently in the process of climbing up. Returns true if the character is actively performing a climb-up action, false otherwise. |
| `void Server_UpdateHHEnterProne()` | Server RPC | Server RPC to update height and handle entering prone mode. |
| `void Server_UpdateHHEnterSlide()` | Server RPC | Server RPC to update height and handle entering slide mode. |
| `void Multicast_UpdateHHEnterProne()` | Multicast RPC | Multicast RPC to broadcast height updates for entering prone mode to all clients. |
| `void Multicast_UpdateHHEnterVault()` | Multicast RPC | Multicast RPC to broadcast height updates for entering vault mode to all clients. |
| `void Multicast_UpdateHHEnterSlide()` | Multicast RPC | Multicast RPC to broadcast height updates for entering slide mode to all clients. |
| `void Server_UpdateHHExitProne(bool Crouch)` | Server RPC | Server RPC to update height and handle exiting prone mode. |
| `void Server_UpdateHHExitSlide()` | Server RPC | Server RPC to update height and handle exiting slide mode. |
| `void Multicast_UpdateHHExitProne(bool Crouch)` | Multicast RPC | Multicast RPC to broadcast height updates for exiting prone mode to all clients. |
| `void Multicast_UpdateHHExitVault()` | Multicast RPC | Multicast RPC to broadcast height updates for exiting vault mode to all clients. |
| `void Multicast_UpdateHHExitSlide()` | Multicast RPC | Multicast RPC to broadcast height updates for exiting slide mode to all clients. |
| `void Multicast_PlayVault(UAnimMontage* InMontage, float PlayRate, float StartingLocation)` | Multicast RPC | Multicast RPC to play the vault montage across all clients. |
| `void Server_PlayVault(UAnimMontage* InMontage, float PlayRate, float StartingLocation)` | Server RPC | Server RPC to request playing the vault montage. |
| `void Multicast_PlayMantle(UAnimMontage* InMontage, float PlayRate, float StartingLocation)` | Multicast RPC | Multicast RPC to play the mantle montage across all clients. |
| `void Server_PlayMantle(UAnimMontage* InMontage, float PlayRate, float StartingLocation)` | Server RPC | Server RPC to request playing the mantle montage. |
| `void Multicast_PlayClimbUp(UAnimMontage* InMontage, float PlayRate, float StartingLocation)` | Multicast RPC | Multicast RPC to play the climb-up montage across all clients. |
| `void Server_PlayClimbUp(UAnimMontage* InMontage, float PlayRate, float StartingLocation)` | Server RPC | Server RPC to request playing the climb-up montage. |
