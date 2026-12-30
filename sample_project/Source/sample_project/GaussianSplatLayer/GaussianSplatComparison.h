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

/** Compares a Gaussian splat layer with a second 3D layer at the same viewpoint. */
UCLASS()
class SAMPLE_PROJECT_API AGaussianSplatComparison : public AActor
{
	GENERATED_BODY()

public:
	/** Creates the camera for the comparison layer. */
	AGaussianSplatComparison();

	/** Sets the SDK-wide splat budget factor and returns the value accepted by the SDK. */
	UFUNCTION(BlueprintCallable, Category = "Comparison")
	float ApplyBudget(float factor);

	/** Returns the comparison layer's display name for the selected site. */
	UFUNCTION(BlueprintPure, Category = "Comparison")
	FText GetComparisonLayerName() const;

	/** Returns the full-view render target, or null before initialization and after teardown. */
	UFUNCTION(BlueprintPure, Category = "Comparison")
	UTextureRenderTarget2D* GetComparisonTexture() const;

	/** Moves to the site at the zero-based index and enables both layers. */
	UFUNCTION(BlueprintCallable, Category = "Comparison")
	void SelectSite(int32 index);

	/** Shows or hides the comparison layer and its capture without hiding the splats. */
	UFUNCTION(BlueprintCallable, Category = "Comparison")
	void SetComparison(bool bEnabled);

	/** Map that hosts the layer pairs. */
	UPROPERTY(EditInstanceOnly, Category = "Comparison")
	TObjectPtr<AArcGISMapActor> MapActor;

	/** Pawn positioned at the selected site's viewpoint. */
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
