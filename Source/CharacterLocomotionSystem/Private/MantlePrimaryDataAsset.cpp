// Copyright (c) 2026 Shankharaj Datta. All Rights Reserved. Licensed under the MIT License.

#include "MantlePrimaryDataAsset.h"

UMantlePrimaryDataAsset::UMantlePrimaryDataAsset()
{
	WarpTargetLocationOffsets = { FVector(0.0f, 0.0f, 0.0f), FVector(0.0f, 0.0f, 0.0f), FVector(0.0f, 0.0f, 0.0f) };
	WarpTargetNames = { FName(TEXT("1")),FName(TEXT("2")),FName(TEXT("3")) };
}
