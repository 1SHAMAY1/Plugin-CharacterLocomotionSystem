// Copyright (c) 2026 Shankharaj Datta. All Rights Reserved. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "NewPlayerCameraManager.generated.h"

/**
 * Player Camera Manager with support for smooth transitions during crouch, slide, prone and vault  states.
 */
UCLASS()
class CHARACTERLOCOMOTIONSYSTEM_API ANewPlayerCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()

public:
	ANewPlayerCameraManager();
	/*
	 * Duration for smooth transitions of the camera when the character changes
	 * between crouching, proning, and sliding states. This value determines how
	 * long it takes for the camera to smoothly blend to the new position, enhancing
	 * the player's visual experience by avoiding abrupt changes in view.
	 * Measured in seconds.
	 */
	UPROPERTY(EditDefaultsOnly,BlueprintReadWrite, Category = "Blend Durations")
	float SmoothBlendDuration;


protected:
	float SmoothBlendTime;

	virtual void UpdateViewTarget(FTViewTarget& OutVT, float DeltaTime) override;
};

