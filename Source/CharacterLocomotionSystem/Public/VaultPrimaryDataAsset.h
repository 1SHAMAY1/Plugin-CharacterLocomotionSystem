// Copyright (c) 2026 Shankharaj Datta. All Rights Reserved. Licensed under the MIT License.

#pragma once

#include "CoreMinimal.h"
#include "AdvancedMovementPrimaryDataAsset.h"
#include "VaultPrimaryDataAsset.generated.h"

/**
 * UVaultPrimaryDataAsset
 *
 * This class is responsible for storing vault-related movement data
 * for the new character movement component. It derives from
 * UAdvancedMovementPrimaryDataAsset and provides access to the
 * necessary parameters and configurations for vaulting mechanics.
 */
UCLASS()
class CHARACTERLOCOMOTIONSYSTEM_API UVaultPrimaryDataAsset : public UAdvancedMovementPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UVaultPrimaryDataAsset();
};
