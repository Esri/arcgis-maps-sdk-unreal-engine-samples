// Copyright 2026 Esri
// Licensed under the Apache License, Version 2.0.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "GaussianSplatComparison.generated.h"

class AArcGISMapActor;
class AArcGISPawn;
class USceneCaptureComponent2D;
class UTextureRenderTarget2D;

UCLASS()
class SAMPLE_PROJECT_API AGaussianSplatComparison : public AActor
{
	GENERATED_BODY()

public:
	AGaussianSplatComparison();

	UFUNCTION(BlueprintCallable, Category = "Comparison")
	float ApplyBudget(float factor);

	UFUNCTION(BlueprintPure, Category = "Comparison")
	FText GetComparisonLayerName() const;

	UFUNCTION(BlueprintPure, Category = "Comparison")
	UTextureRenderTarget2D* GetComparisonTexture() const;

	UFUNCTION(BlueprintCallable, Category = "Comparison")
	void SelectSite(int32 index);

	UFUNCTION(BlueprintCallable, Category = "Comparison")
	void SetComparison(bool bEnabled);

	UPROPERTY(EditInstanceOnly, Category = "Comparison")
	TObjectPtr<AArcGISMapActor> MapActor;

	UPROPERTY(EditInstanceOnly, Category = "Comparison")
	TObjectPtr<AArcGISPawn> Pawn;

protected:
	void BeginPlay() override;
	void Tick(float deltaSeconds) override;
	void EndPlay(const EEndPlayReason::Type endPlayReason) override;

private:
	bool bInitialized = false;

	UPROPERTY(VisibleAnywhere, Category = "Comparison")
	TObjectPtr<USceneCaptureComponent2D> Capture;

	float PreviousBudget = 1.0f;
	int32 SelectedSite = 0;
};
