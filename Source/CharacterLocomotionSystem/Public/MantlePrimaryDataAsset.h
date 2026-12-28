// Copyright (c) 2026 Shankharaj Datta. All Rights Reserved. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "AdvancedMovementPrimaryDataAsset.h"
#include "MantlePrimaryDataAsset.generated.h"

/**
 * UMantlePrimaryDataAsset
 *
 * This class is responsible for storing data related to the
 * mantle movement mechanics within the new character movement component.
 * It extends UAdvancedMovementPrimaryDataAsset to provide
 * configuration options and parameters specifically for
 * mantling actions.
 */
UCLASS()
class CHARACTERLOCOMOTIONSYSTEM_API UMantlePrimaryDataAsset : public UAdvancedMovementPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UMantlePrimaryDataAsset();
	
};
