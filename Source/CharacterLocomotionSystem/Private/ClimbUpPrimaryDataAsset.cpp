// Copyright (c) 2026 Shankharaj Datta. All Rights Reserved. Licensed under the MIT License.

#include "ClimbUpPrimaryDataAsset.h"


UClimbUpPrimaryDataAsset::UClimbUpPrimaryDataAsset()
{
	WarpTargetLocationOffsets = { FVector(0.0f, 0.0f, 0.0f), FVector(0.0f, 0.0f, 0.0f), FVector(0.0f, 0.0f, 0.0f) };
	WarpTargetNames = { FName(TEXT("1")),FName(TEXT("2")),FName(TEXT("3")) };

}
