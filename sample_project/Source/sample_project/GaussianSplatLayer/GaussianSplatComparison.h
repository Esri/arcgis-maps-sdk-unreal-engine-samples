// Copyright 2026 Esri
// Licensed under the Apache License, Version 2.0.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Input/Reply.h"

#include "GaussianSplatComparison.generated.h"

class AArcGISMapActor;
class AArcGISPawn;
class SGaussianSplatOverlay;
class USceneCaptureComponent2D;

UCLASS()
class SAMPLE_PROJECT_API AGaussianSplatComparison : public AActor
{
	GENERATED_BODY()

public:
	AGaussianSplatComparison();

	UPROPERTY(EditInstanceOnly, Category = "Comparison")
	TObjectPtr<AArcGISMapActor> MapActor;

	UPROPERTY(EditInstanceOnly, Category = "Comparison")
	TObjectPtr<AArcGISPawn> Pawn;

protected:
	void BeginPlay() override;
	void Tick(float deltaSeconds) override;
	void EndPlay(const EEndPlayReason::Type endPlayReason) override;

private:
	void SelectSite(int32 index);
	void SetComparison(bool bEnabled);
	float ApplyBudget(float factor);
	FReply OpenViewer();

	UPROPERTY(VisibleAnywhere, Category = "Comparison")
	TObjectPtr<USceneCaptureComponent2D> Capture;

	TSharedPtr<SGaussianSplatOverlay> Overlay;
	float PreviousBudget = 1.0f;
	int32 SelectedSite = 0;
};
