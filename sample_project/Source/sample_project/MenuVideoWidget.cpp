// Copyright 2026 Esri
// Licensed under the Apache License, Version 2.0
// https://www.apache.org/licenses/LICENSE-2.0

#include "MenuVideoWidget.h"

#include "Components/Image.h"
#include "Kismet/KismetSystemLibrary.h"
#include "MediaPlayer.h"
#include "MediaTexture.h"
#include "Misc/Paths.h"

#if WITH_SAMPLE_BINK
#include "BinkMediaPlayer.h"
#include "BinkMediaTexture.h"
#include "HAL/PlatformProcess.h"
#include "Interfaces/IPluginManager.h"
#include "Modules/ModuleManager.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogMenuVideo, Log, All);

void UMenuVideoWidget::NativeConstruct()
{
	Super::NativeConstruct();

#if WITH_SAMPLE_BINK
	if (!FModuleManager::Get().IsModuleLoaded(TEXT("BinkMediaPlayer")))
	{
#if !IS_MONOLITHIC
		const auto Plugin = IPluginManager::Get().FindPlugin(TEXT("BinkMedia"));
		checkf(Plugin.IsValid(), TEXT("The Bink Media plugin is required by this target."));
		// Build-only plugins do not register their modular binaries automatically.
		FModuleManager::Get().AddBinariesDirectory(*FPaths::Combine(Plugin->GetBaseDir(),
			TEXT("Binaries"), FPlatformProcess::GetBinariesSubdirectory()), false);
#endif
		FModuleManager::LoadModuleChecked<IModuleInterface>(TEXT("BinkMediaPlayer"));
	}
	auto* Player = NewObject<UBinkMediaPlayer>(this);
	BinkPlayer = Player;
	Player->Looping = true;
	if (!Player->OpenUrl(TEXT("./Movies/MenuVideo.bk2")))
	{
		HandleMediaOpenFailed(TEXT("Movies/MenuVideo.bk2"));
	}

	auto* Texture = NewObject<UBinkMediaTexture>(this);
	Texture->SetMediaPlayer(Player);
	VideoTexture = Texture;
#else
	MP4Player = NewObject<UMediaPlayer>(this);
	MP4Player->PlayOnOpen = true;
	MP4Player->SetLooping(true);
	MP4Player->OnMediaOpenFailed.AddDynamic(this, &UMenuVideoWidget::HandleMediaOpenFailed);

	auto* Texture = NewObject<UMediaTexture>(this);
	Texture->NewStyleOutput = true;
	Texture->SetMediaPlayer(MP4Player);
	Texture->UpdateResource();
	VideoTexture = Texture;

	if (!MP4Player->OpenFile(FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Movies/MenuVideo.mp4"))))
	{
		HandleMediaOpenFailed(TEXT("Movies/MenuVideo.mp4"));
	}
#endif

	FSlateBrush Brush = VideoImage->GetBrush();
	Brush.SetResourceObject(VideoTexture);
	VideoImage->SetBrush(Brush);
}

void UMenuVideoWidget::NativeDestruct()
{
	if (MP4Player)
	{
		MP4Player->OnMediaOpenFailed.RemoveDynamic(this, &UMenuVideoWidget::HandleMediaOpenFailed);
		MP4Player->Close();
		MP4Player = nullptr;
	}
#if WITH_SAMPLE_BINK
	if (BinkPlayer)
	{
		CastChecked<UBinkMediaPlayer>(BinkPlayer)->Stop();
		BinkPlayer = nullptr;
	}
#endif
	FSlateBrush Brush = VideoImage->GetBrush();
	Brush.SetResourceObject(nullptr);
	VideoImage->SetBrush(Brush);
	VideoTexture = nullptr;

	Super::NativeDestruct();
}

void UMenuVideoWidget::HandleMediaOpenFailed(FString Url)
{
	const FString Message = FString::Printf(TEXT("Unable to play the menu video: %s"), *Url);
	UE_LOG(LogMenuVideo, Error, TEXT("%s"), *Message);
	UKismetSystemLibrary::PrintString(this, Message, true, false);
}
