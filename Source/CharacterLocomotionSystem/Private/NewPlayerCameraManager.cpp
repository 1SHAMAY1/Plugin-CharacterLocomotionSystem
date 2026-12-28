// Copyright (c) 2026 Shankharaj Datta. All Rights Reserved. Licensed under the MIT License.

#include "NewPlayerCameraManager.h"
#include "NewCharacter.h"
#include "NewCharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

ANewPlayerCameraManager::ANewPlayerCameraManager()
{
    SmoothBlendDuration = 0.2f;
    SmoothBlendTime = 0.0f;

}

void ANewPlayerCameraManager::UpdateViewTarget(FTViewTarget& OutVT, float DeltaTime)
{
    Super::UpdateViewTarget(OutVT, DeltaTime);

    if (ANewCharacter* NewCharacter = Cast<ANewCharacter>(GetOwningPlayerController()->GetPawn()))
    {
        UNewCharacterMovementComponent* NMC = NewCharacter->GetNewCharacterMovementComponent();
        float DefaultCapsuleHalfHeight = NewCharacter->GetClass()->GetDefaultObject<ACharacter>()->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();

        // Determine the current target offset based on the character's state
        float TargetHalfHeight = DefaultCapsuleHalfHeight;

        if (NMC->IsCrouching())
        {
            TargetHalfHeight = NMC->GetCrouchedHalfHeight();
        }
        else if (NMC->IsProning())
        {
            TargetHalfHeight = NMC->GetProneHalfHeight();
        }
        else if (NMC->IsSliding())
        {
            TargetHalfHeight = NMC->GetSlideHalfHeight();
        }
        else if (NMC->IsVaulting())
        {
            TargetHalfHeight = NMC->GetVaultHalfHeight();
        }
        else
        {
            TargetHalfHeight = (NMC->GetCrouchedHalfHeight() + NMC->GetProneHalfHeight() + NMC->GetSlideHalfHeight() + NMC->GetVaultHalfHeight()) / 4;
        }

        // Calculate the target offset based on the difference from the default half-height
        FVector CurrentTargetOffset = FVector(0, 0, TargetHalfHeight - DefaultCapsuleHalfHeight);

        // Calculate the final offset and apply it
        FVector Offset = FMath::Lerp(FVector::ZeroVector, CurrentTargetOffset, FMath::Clamp(SmoothBlendTime / SmoothBlendDuration, 0.f, 1.f));

        // Smoothly blend the offset
        if (NMC->IsCrouching() || NMC->IsProning() || NMC->IsSliding() || NMC->IsVaulting())
        {
            SmoothBlendTime = FMath::Clamp(SmoothBlendTime + DeltaTime, 0.f, SmoothBlendDuration);
            Offset -= CurrentTargetOffset;
        }
        else
        {
            SmoothBlendTime = FMath::Clamp(SmoothBlendTime - DeltaTime, 0.f, SmoothBlendDuration);
        }
        OutVT.POV.Location += Offset;
    }
}






