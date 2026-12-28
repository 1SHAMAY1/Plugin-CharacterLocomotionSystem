// Copyright (c) 2026 Shankharaj Datta. All Rights Reserved. Licensed under the MIT License.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "HAL/PlatformTime.h"
#include "MotionWarpingComponent.h"
#include "NewCharacter.h"
#include "NewCharacterMovementComponent.h"
#include "Serialization/BitReader.h"
#include "Serialization/BitWriter.h"

namespace
{
	struct FCLSTestWorld
	{
		UWorld* World = nullptr;
		ANewCharacter* Character = nullptr;
		UNewCharacterMovementComponent* CMC = nullptr;

		FCLSTestWorld()
		{
			const FName UniqueName = MakeUniqueObjectName(GetTransientPackage(), UWorld::StaticClass(), TEXT("CLSTestWorld"));
			World = UWorld::CreateWorld(EWorldType::Game, false, UniqueName);
			if (World)
			{
				FActorSpawnParameters Params;
				Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
				Character = World->SpawnActor<ANewCharacter>(ANewCharacter::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, Params);
				if (Character)
				{
					CMC = Character->GetNewCharacterMovementComponent();
				}
			}
		}

		~FCLSTestWorld()
		{
			if (World)
			{
				World->DestroyWorld(false);
				World = nullptr;
			}
		}
	};

	struct FFlagEntry
	{
		const TCHAR* Name;
		uint8 Bit;
	};

	bool SerializeNewMoveRoundTrip(
		UNewCharacterMovementComponent& CMC,
		const UNewCharacterMovementComponent::FNewNetworkMoveData& Src,
		UNewCharacterMovementComponent::FNewNetworkMoveData& OutDst,
		int64& OutNumBits)
	{
		FNetBitWriter Writer(nullptr, 4096);
		UNewCharacterMovementComponent::FNewNetworkMoveData& MutableSrc =
			const_cast<UNewCharacterMovementComponent::FNewNetworkMoveData&>(Src);
		if (!MutableSrc.Serialize(CMC, Writer, nullptr, FCharacterNetworkMoveData::ENetworkMoveType::NewMove))
		{
			return false;
		}
		OutNumBits = Writer.GetNumBits();

		FNetBitReader Reader(nullptr, Writer.GetData(), Writer.GetNumBits());
		return OutDst.Serialize(CMC, Reader, nullptr, FCharacterNetworkMoveData::ENetworkMoveType::NewMove);
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCLSBitmaskUniquenessTest,
	"CharacterLocomotion.Network.BitmaskUniqueness",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCLSBitmaskUniquenessTest::RunTest(const FString& Parameters)
{
	auto CheckUnique = [this](const TCHAR* EnumName, const TArray<FFlagEntry>& Entries)
	{
		uint8 UsedMask = 0;
		for (const FFlagEntry& Entry : Entries)
		{
			TestTrue(FString::Printf(TEXT("%s::%s is non-zero"), EnumName, Entry.Name), Entry.Bit != 0);
			TestTrue(
				FString::Printf(TEXT("%s::%s does not overlap another flag (bit 0x%02X)"), EnumName, Entry.Name, Entry.Bit),
				(UsedMask & Entry.Bit) == 0);
			UsedMask |= Entry.Bit;
		}
	};

	CheckUnique(TEXT("EFastMovementFlag"), {
		{ TEXT("CFLAG_WantsToSprint"), (uint8)EFastMovementFlag::CFLAG_WantsToSprint },
		{ TEXT("CFLAG_WantsToDash"), (uint8)EFastMovementFlag::CFLAG_WantsToDash },
		{ TEXT("CFLAG_WantsToFastFly"), (uint8)EFastMovementFlag::CFLAG_WantsToFastFly },
		{ TEXT("CFLAG_WantsToFastSwim"), (uint8)EFastMovementFlag::CFLAG_WantsToFastSwim },
		{ TEXT("CFLAG_WantsToCrouchSprint"), (uint8)EFastMovementFlag::CFLAG_WantsToCrouchSprint },
	});

	CheckUnique(TEXT("EExtendedMovementFlag"), {
		{ TEXT("CFLAG_WantsToFly"), (uint8)EExtendedMovementFlag::CFLAG_WantsToFly },
		{ TEXT("CFLAG_WantsToSlide"), (uint8)EExtendedMovementFlag::CFLAG_WantsToSlide },
		{ TEXT("CFLAG_WantsToProne"), (uint8)EExtendedMovementFlag::CFLAG_WantsToProne },
		{ TEXT("CFLAG_WantsToExtendedCustomMove_01"), (uint8)EExtendedMovementFlag::CFLAG_WantsToExtendedCustomMove_01 },
	});

	CheckUnique(TEXT("EAdvancedMovementFlag"), {
		{ TEXT("CFLAG_WantsToVault"), (uint8)EAdvancedMovementFlag::CFLAG_WantsToVault },
		{ TEXT("CFLAG_WantsToMantle"), (uint8)EAdvancedMovementFlag::CFLAG_WantsToMantle },
		{ TEXT("CFLAG_WantsToClimbUp"), (uint8)EAdvancedMovementFlag::CFLAG_WantsToClimbUp },
		{ TEXT("CFLAG_WantsToCustomAdvancedMovement"), (uint8)EAdvancedMovementFlag::CFLAG_WantsToCustomAdvancedMovement },
	});

	CheckUnique(TEXT("ESpecialMovementFlag"), {
		{ TEXT("CFLAG_WantsToWallRun"), (uint8)ESpecialMovementFlag::CFLAG_WantsToWallRun },
		{ TEXT("CFLAG_RightWall"), (uint8)ESpecialMovementFlag::CFLAG_RightWall },
		{ TEXT("CFLAG_WantsToClimb"), (uint8)ESpecialMovementFlag::CFLAG_WantsToClimb },
		{ TEXT("CFLAG_WantsToCustomSpecialMovement"), (uint8)ESpecialMovementFlag::CFLAG_WantsToCustomSpecialMovement },
		{ TEXT("CFLAG_WantsToVerticleWallRun"), (uint8)ESpecialMovementFlag::CFLAG_WantsToVerticleWallRun },
	});

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCLSNetworkMoveDataRoundTripTest,
	"CharacterLocomotion.Network.MoveDataSerializationRoundTrip",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCLSNetworkMoveDataRoundTripTest::RunTest(const FString& Parameters)
{
	FCLSTestWorld Env;
	if (!TestNotNull(TEXT("Character spawned"), Env.Character) || !TestNotNull(TEXT("CMC created"), Env.CMC))
	{
		return false;
	}

	// Verify idle (all zero) and active traversal + dash vector round-trips cleanly.
	struct FMoveCase
	{
		const TCHAR* Label;
		uint8 Fast, Ext, Adv, Spec;
		FVector Dash;
	};

	const FMoveCase Cases[] = {
		{ TEXT("IdleDefault"), 0, 0, 0, 0, FVector::ZeroVector },
		{ TEXT("SprintAndWallRunRight"),
			(uint8)EFastMovementFlag::CFLAG_WantsToSprint, 0, 0,
			(uint8)ESpecialMovementFlag::CFLAG_WantsToWallRun | (uint8)ESpecialMovementFlag::CFLAG_RightWall,
			FVector::ZeroVector },
		{ TEXT("VerticalWallRunDistinctFromCustom"),
			0, 0, 0, (uint8)ESpecialMovementFlag::CFLAG_WantsToVerticleWallRun, FVector::ZeroVector },
		{ TEXT("DashWithTargetVector"),
			(uint8)EFastMovementFlag::CFLAG_WantsToDash, 0, 0, 0, FVector(450.0, -120.5, 32.25) },
		{ TEXT("AllMaxFlags"),
			0x1F, 0x0F, 0x0F, 0x1F, FVector(-1200.0, 987.5, 250.0) },
	};

	for (const FMoveCase& Case : Cases)
	{
		UNewCharacterMovementComponent::FNewNetworkMoveData Src;
		Src.TimeStamp = 1.25f;
		Src.Acceleration = FVector_NetQuantize10(100.f, 0.f, 0.f);
		Src.Location = FVector_NetQuantize100(10.f, 20.f, 30.f);
		Src.ControlRotation = FRotator(0.f, 90.f, 0.f);
		Src.CompressedMoveFlags = 0x03;
		Src.Safe_FastMovementFlag = Case.Fast;
		Src.Safe_ExtendedMovementFlag = Case.Ext;
		Src.Safe_AdvancedMovementFlag = Case.Adv;
		Src.Safe_SpecialMovementFlag = Case.Spec;
		Src.SafeDashLocation = Case.Dash;

		UNewCharacterMovementComponent::FNewNetworkMoveData Dst;
		int64 NumBits = 0;
		TestTrue(FString::Printf(TEXT("%s serialize round-trip succeeds"), Case.Label),
			SerializeNewMoveRoundTrip(*Env.CMC, Src, Dst, NumBits));

		TestEqual(FString::Printf(TEXT("%s Fast flag"), Case.Label), Dst.Safe_FastMovementFlag, Case.Fast);
		TestEqual(FString::Printf(TEXT("%s Extended flag"), Case.Label), Dst.Safe_ExtendedMovementFlag, Case.Ext);
		TestEqual(FString::Printf(TEXT("%s Advanced flag"), Case.Label), Dst.Safe_AdvancedMovementFlag, Case.Adv);
		TestEqual(FString::Printf(TEXT("%s Special flag"), Case.Label), Dst.Safe_SpecialMovementFlag, Case.Spec);
		TestEqual(FString::Printf(TEXT("%s DashLocation"), Case.Label), Dst.SafeDashLocation, Case.Dash);

		AddInfo(FString::Printf(TEXT("[CLS NetSize] %s: %lld bits (%.2f bytes)"),
			Case.Label, NumBits, static_cast<double>(NumBits) / 8.0));
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCLSSavedMoveCombineAndRollbackTest,
	"CharacterLocomotion.Network.SavedMoveCombineAndRollback",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCLSSavedMoveCombineAndRollbackTest::RunTest(const FString& Parameters)
{
	FCLSTestWorld Env;
	if (!TestNotNull(TEXT("Character spawned"), Env.Character) || !TestNotNull(TEXT("CMC created"), Env.CMC))
	{
		return false;
	}

	using FSavedMove = UNewCharacterMovementComponent::FSavedMove_New;
	FSavedMovePtr MoveAPtr(new FSavedMove());
	FSavedMovePtr MoveBPtr(new FSavedMove());
	FSavedMove* MoveA = static_cast<FSavedMove*>(MoveAPtr.Get());
	FSavedMove* MoveB = static_cast<FSavedMove*>(MoveBPtr.Get());

	// Identical moves should be eligible to combine.
	MoveA->Saved_FastMovementFlag = (uint8)EFastMovementFlag::CFLAG_WantsToSprint;
	MoveB->Saved_FastMovementFlag = (uint8)EFastMovementFlag::CFLAG_WantsToSprint;
	TestTrue(TEXT("Identical saved moves can combine"), MoveA->CanCombineWith(MoveBPtr, Env.Character, 0.5f));

	// Differing any single flag or DashLocation must block combining.
	MoveB->Saved_FastMovementFlag = (uint8)EFastMovementFlag::CFLAG_WantsToDash;
	TestFalse(TEXT("Differing Fast flag blocks combine"), MoveA->CanCombineWith(MoveBPtr, Env.Character, 0.5f));
	MoveB->Saved_FastMovementFlag = MoveA->Saved_FastMovementFlag;

	MoveB->Saved_ExtendedMovementFlag = (uint8)EExtendedMovementFlag::CFLAG_WantsToSlide;
	TestFalse(TEXT("Differing Extended flag blocks combine"), MoveA->CanCombineWith(MoveBPtr, Env.Character, 0.5f));
	MoveB->Saved_ExtendedMovementFlag = 0;

	MoveB->Saved_AdvancedMovementFlag = (uint8)EAdvancedMovementFlag::CFLAG_WantsToVault;
	TestFalse(TEXT("Differing Advanced flag blocks combine"), MoveA->CanCombineWith(MoveBPtr, Env.Character, 0.5f));
	MoveB->Saved_AdvancedMovementFlag = 0;

	MoveB->Saved_SpecialMovementFlag = (uint8)ESpecialMovementFlag::CFLAG_WantsToVerticleWallRun;
	TestFalse(TEXT("Differing Special flag blocks combine"), MoveA->CanCombineWith(MoveBPtr, Env.Character, 0.5f));
	MoveB->Saved_SpecialMovementFlag = 0;

	MoveB->SavedDashLocation = FVector(100.0, 0.0, 0.0);
	TestFalse(TEXT("Differing DashLocation blocks combine"), MoveA->CanCombineWith(MoveBPtr, Env.Character, 0.5f));

	// Verify Clear() wipes all custom fields.
	MoveB->Clear();
	TestEqual(TEXT("Clear resets Fast flag"), MoveB->Saved_FastMovementFlag, (uint8)0);
	TestEqual(TEXT("Clear resets Extended flag"), MoveB->Saved_ExtendedMovementFlag, (uint8)0);
	TestEqual(TEXT("Clear resets Advanced flag"), MoveB->Saved_AdvancedMovementFlag, (uint8)0);
	TestEqual(TEXT("Clear resets Special flag"), MoveB->Saved_SpecialMovementFlag, (uint8)0);
	TestEqual(TEXT("Clear resets DashLocation"), MoveB->SavedDashLocation, FVector::ZeroVector);

	// Verify SetMoveFor -> mutate -> PrepMoveFor rollback restores saved flags & dash.
	FNetworkPredictionData_Client_Character PredData(*Env.CMC);
	MoveA->Saved_FastMovementFlag = (uint8)EFastMovementFlag::CFLAG_WantsToSprint;
	MoveA->Saved_ExtendedMovementFlag = (uint8)EExtendedMovementFlag::CFLAG_WantsToProne;
	MoveA->Saved_AdvancedMovementFlag = (uint8)EAdvancedMovementFlag::CFLAG_WantsToMantle;
	MoveA->Saved_SpecialMovementFlag = (uint8)ESpecialMovementFlag::CFLAG_WantsToWallRun | (uint8)ESpecialMovementFlag::CFLAG_WantsToVerticleWallRun;
	MoveA->SavedDashLocation = FVector(321.0, 654.0, 12.0);
	MoveA->PrepMoveFor(Env.Character);

	FSavedMovePtr MoveCPtr(new FSavedMove());
	FSavedMove* MoveC = static_cast<FSavedMove*>(MoveCPtr.Get());
	MoveC->SetMoveFor(Env.Character, 1.0f / 60.0f, FVector::ForwardVector * 100.0, PredData);

	TestEqual(TEXT("Rollback captured Fast flag"), MoveC->Saved_FastMovementFlag, MoveA->Saved_FastMovementFlag);
	TestEqual(TEXT("Rollback captured Extended flag"), MoveC->Saved_ExtendedMovementFlag, MoveA->Saved_ExtendedMovementFlag);
	TestEqual(TEXT("Rollback captured Advanced flag"), MoveC->Saved_AdvancedMovementFlag, MoveA->Saved_AdvancedMovementFlag);
	TestEqual(TEXT("Rollback captured Special flag"), MoveC->Saved_SpecialMovementFlag, MoveA->Saved_SpecialMovementFlag);
	TestEqual(TEXT("Rollback captured DashLocation"), MoveC->SavedDashLocation, MoveA->SavedDashLocation);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCLSNetworkStressProfileTest,
	"CharacterLocomotion.Profile.NetworkStressVsStandardCMC",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCLSNetworkStressProfileTest::RunTest(const FString& Parameters)
{
	FCLSTestWorld Env;
	if (!TestNotNull(TEXT("Character spawned"), Env.Character) || !TestNotNull(TEXT("CMC created"), Env.CMC))
	{
		return false;
	}

	constexpr int32 Iterations = 10000;

	// Baseline standard UE5 FCharacterNetworkMoveData
	FCharacterNetworkMoveData BaseSrc;
	BaseSrc.TimeStamp = 42.5f;
	BaseSrc.Acceleration = FVector_NetQuantize10(250.f, 0.f, 0.f);
	BaseSrc.Location = FVector_NetQuantize100(1000.f, -500.f, 92.f);
	BaseSrc.ControlRotation = FRotator(0.f, 135.f, 0.f);
	BaseSrc.CompressedMoveFlags = 0x05;

	int64 BaseBits = 0;
	const double BaseStart = FPlatformTime::Seconds();
	for (int32 i = 0; i < Iterations; ++i)
	{
		FNetBitWriter Writer(nullptr, 2048);
		BaseSrc.Serialize(*Env.CMC, Writer, nullptr, FCharacterNetworkMoveData::ENetworkMoveType::NewMove);
		BaseBits = Writer.GetNumBits();
		FNetBitReader Reader(nullptr, Writer.GetData(), Writer.GetNumBits());
		FCharacterNetworkMoveData BaseDst;
		BaseDst.Serialize(*Env.CMC, Reader, nullptr, FCharacterNetworkMoveData::ENetworkMoveType::NewMove);
	}
	const double BaseMs = (FPlatformTime::Seconds() - BaseStart) * 1000.0;

	// CLS idle/walking FNewNetworkMoveData (SerializeOptionalValue fast path)
	UNewCharacterMovementComponent::FNewNetworkMoveData ClsIdleSrc;
	ClsIdleSrc.TimeStamp = BaseSrc.TimeStamp;
	ClsIdleSrc.Acceleration = BaseSrc.Acceleration;
	ClsIdleSrc.Location = BaseSrc.Location;
	ClsIdleSrc.ControlRotation = BaseSrc.ControlRotation;
	ClsIdleSrc.CompressedMoveFlags = BaseSrc.CompressedMoveFlags;

	int64 ClsIdleBits = 0;
	const double IdleStart = FPlatformTime::Seconds();
	for (int32 i = 0; i < Iterations; ++i)
	{
		UNewCharacterMovementComponent::FNewNetworkMoveData Dst;
		if (!SerializeNewMoveRoundTrip(*Env.CMC, ClsIdleSrc, Dst, ClsIdleBits))
		{
			AddError(TEXT("CLS idle stress serialize failed"));
			return false;
		}
	}
	const double ClsIdleMs = (FPlatformTime::Seconds() - IdleStart) * 1000.0;

	// CLS worst-case active flags + non-zero DashLocation
	UNewCharacterMovementComponent::FNewNetworkMoveData ClsActiveSrc = ClsIdleSrc;
	ClsActiveSrc.Safe_FastMovementFlag = (uint8)EFastMovementFlag::CFLAG_WantsToDash;
	ClsActiveSrc.Safe_ExtendedMovementFlag = (uint8)EExtendedMovementFlag::CFLAG_WantsToSlide;
	ClsActiveSrc.Safe_AdvancedMovementFlag = (uint8)EAdvancedMovementFlag::CFLAG_WantsToVault;
	ClsActiveSrc.Safe_SpecialMovementFlag = (uint8)ESpecialMovementFlag::CFLAG_WantsToVerticleWallRun;
	ClsActiveSrc.SafeDashLocation = FVector(450.0, -120.5, 32.25);

	int64 ClsActiveBits = 0;
	const double ActiveStart = FPlatformTime::Seconds();
	for (int32 i = 0; i < Iterations; ++i)
	{
		UNewCharacterMovementComponent::FNewNetworkMoveData Dst;
		if (!SerializeNewMoveRoundTrip(*Env.CMC, ClsActiveSrc, Dst, ClsActiveBits))
		{
			AddError(TEXT("CLS active stress serialize failed"));
			return false;
		}
	}
	const double ClsActiveMs = (FPlatformTime::Seconds() - ActiveStart) * 1000.0;

	AddInfo(FString::Printf(
		TEXT("[CLS Network Profile @ %d round-trips]\n  Standard CMC: %lld bits (%.2f B) | %.2f ms\n  CLS Idle/Walk: %lld bits (%.2f B, +%lld bits) | %.2f ms\n  CLS Active+Dash: %lld bits (%.2f B, +%lld bits) | %.2f ms"),
		Iterations,
		BaseBits, BaseBits / 8.0, BaseMs,
		ClsIdleBits, ClsIdleBits / 8.0, ClsIdleBits - BaseBits, ClsIdleMs,
		ClsActiveBits, ClsActiveBits / 8.0, ClsActiveBits - BaseBits, ClsActiveMs));

	// Guard against runaway overhead (idle must add <= 8 bits / 1 byte over stock CMC).
	TestTrue(TEXT("CLS idle overhead <= 8 bits over standard CMC"), (ClsIdleBits - BaseBits) <= 8);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCLSDefaultsAndRegressionsTest,
	"CharacterLocomotion.Regressions.ComponentsEyeHeightAndGuards",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCLSDefaultsAndRegressionsTest::RunTest(const FString& Parameters)
{
	FCLSTestWorld Env;
	if (!TestNotNull(TEXT("Character spawned"), Env.Character) || !TestNotNull(TEXT("CMC created"), Env.CMC))
	{
		return false;
	}

	TestEqual(TEXT("GetCharacterMovement matches custom CMC"),
		Cast<UNewCharacterMovementComponent>(Env.Character->GetCharacterMovement()), Env.CMC);

	UMotionWarpingComponent* MW = Env.Character->GetMotionWarpingComponent();
	TestNotNull(TEXT("MotionWarping component created"), MW);
	if (MW)
	{
		TestTrue(TEXT("MotionWarping component is replicated"), MW->GetIsReplicated());
	}

	TestEqual(TEXT("Default ProneEyeHeight"), Env.Character->ProneEyeHeight, 30.0f);
	TestEqual(TEXT("Default SlideEyeHeight"), Env.Character->SlideEyeHeight, 40.0f);
	TestEqual(TEXT("Default VaultEyeHeight"), Env.Character->VaultEyeHeight, 128.0f);

	TestFalse(TEXT("CanCustomExtendedMovement defaults to false"), Env.Character->CanCustomExtendedMovement());
	TestFalse(TEXT("StartCustomExtendedMovement returns false when disallowed"), Env.Character->StartCustomExtendedMovement());
	TestFalse(TEXT("Mantle safely returns false without data/ledge"), Env.Character->Mantle());
	TestFalse(TEXT("Vault safely returns false without data/obstacle"), Env.Character->Vault());

	// Verify PhysWallRun handles sub-MIN_TICK_TIME safely via TickComponent (regression for C4702 fix).
	Env.CMC->SetMovementMode(MOVE_Custom, CMOVE_WallRun);
	Env.CMC->TickComponent(0.0f, LEVELTICK_All, nullptr);
	TestFalse(TEXT("Character location remains finite after WallRun TickComponent(0)"), Env.Character->GetActorLocation().ContainsNaN());

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FCLSPhysicsWallClippingTest,
	"CharacterLocomotion.Physics.BlockingWallSweepSafety",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FCLSPhysicsWallClippingTest::RunTest(const FString& Parameters)
{
	FCLSTestWorld Env;
	if (!TestNotNull(TEXT("World created"), Env.World) || !TestNotNull(TEXT("Character spawned"), Env.Character))
	{
		return false;
	}

	// Spawn a solid blocking wall at X=150 with half-extent X=20 (front face at X=130).
	AActor* Wall = Env.World->SpawnActor<AActor>(AActor::StaticClass(), FVector(150.0, 0.0, 0.0), FRotator::ZeroRotator);
	UBoxComponent* Box = NewObject<UBoxComponent>(Wall, TEXT("WallBox"));
	Box->SetBoxExtent(FVector(20.0, 400.0, 400.0));
	Box->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	Box->SetCollisionResponseToAllChannels(ECR_Block);
	Wall->SetRootComponent(Box);
	Box->RegisterComponent();
	Wall->SetActorLocation(FVector(150.0, 0.0, 0.0));

	// Attempt to move the character directly through the wall with sweeping enabled.
	FHitResult Hit;
	Env.Character->SetActorLocation(FVector(400.0, 0.0, 0.0), true, &Hit);
	TestTrue(TEXT("Sweep hit blocking wall"), Hit.bBlockingHit);
	TestTrue(TEXT("Character stopped before wall face (no clipping)"), Env.Character->GetActorLocation().X < 130.0);
	TestFalse(TEXT("Swept location has no NaN"), Env.Character->GetActorLocation().ContainsNaN());

	return true;
}

#endif
