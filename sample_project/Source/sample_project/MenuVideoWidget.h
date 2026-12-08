// Copyright 2026 Esri
// Licensed under the Apache License, Version 2.0
// https://www.apache.org/licenses/LICENSE-2.0

#pragma once

#include "Blueprint/UserWidget.h"
#include "MenuVideoWidget.generated.h"

class UImage;
class UMediaPlayer;
class UTexture;

UCLASS(Abstract)
class SAMPLE_PROJECT_API UMenuVideoWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void HandleMediaOpenFailed(FString Url);

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> VideoImage;

	UPROPERTY(Transient)
	TObjectPtr<UTexture> VideoTexture;

	UPROPERTY(Transient)
	TObjectPtr<UMediaPlayer> MP4Player;

	// Bink types must not appear in reflection data for Windows UE 5.6.
	UPROPERTY(Transient)
	TObjectPtr<UObject> BinkPlayer;
};
