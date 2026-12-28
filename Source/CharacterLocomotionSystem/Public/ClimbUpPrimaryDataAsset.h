// Copyright (c) 2026 Shankharaj Datta. All Rights Reserved. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "AdvancedMovementPrimaryDataAsset.h"
#include "ClimbUpPrimaryDataAsset.generated.h"

/**
 * UClimbUpPrimaryDataAsset
 *
 * This class is responsible for storing data related to the
 * climbing up movement mechanics within the new character movement component.
 * It extends UAdvancedMovementPrimaryDataAsset to provide
 * configuration options and parameters specifically for climbing up actions.
 */
UCLASS()
class CHARACTERLOCOMOTIONSYSTEM_API UClimbUpPrimaryDataAsset : public UAdvancedMovementPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UClimbUpPrimaryDataAsset();
	
};
