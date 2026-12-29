// Copyright 2026 Esri
// Licensed under the Apache License, Version 2.0.

#include "GaussianSplatComparison.h"

#include "Components/MeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/GameViewportClient.h"
#include "Engine/TextureRenderTarget2D.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/Material.h"
#include "UnrealClient.h"

#include "ArcGISMapsSDK/API/GameEngine/Layers/ArcGISGaussianSplatLayer.h"
#include "ArcGISMapsSDK/API/Unreal/ArcGISException.h"
#include "ArcGISMapsSDK/Actors/ArcGISMapActor.h"
#include "ArcGISMapsSDK/BlueprintNodes/GameEngine/Geometry/ArcGISPoint.h"
#include "ArcGISMapsSDK/BlueprintNodes/GameEngine/Geometry/ArcGISSpatialReference.h"
#include "ArcGISMapsSDK/BlueprintNodes/GameEngine/Location/ArcGISRotation.h"
#include "ArcGISMapsSDK/BlueprintNodes/GameEngine/View/ArcGISView.h"
#include "ArcGISMapsSDK/Components/ArcGISLocationComponent.h"
#include "ArcGISPawn.h"

#include "SGaussianSplatOverlay.h"

namespace
{
using Esri::GameEngine::Layers::ArcGISGaussianSplatLayer;

struct FComparisonSite
{
	double Altitude;
	double Heading;
	double Latitude;
	const TCHAR* LayerSource;
	EArcGISLayerType::Type LayerType;
	double Longitude;
	const TCHAR* Name;
	double Pitch;
	const TCHAR* SplatSource;

	const TCHAR* GetCaption() const
	{
		switch (LayerType)
		{
			case EArcGISLayerType::ArcGISPointCloudLayer:
				return TEXT("Point Cloud Scene Layer");
			case EArcGISLayerType::ArcGISIntegratedMeshLayer:
				return TEXT("Integrated Mesh Layer");
			default:
				return TEXT("3D Tiles Layer");
		}
	}
};

const FComparisonSite Sites[] = {
	{660,
	 25,
	 42.3486,
	 TEXT("https://tiles.arcgis.com/tiles/z2tnIkrLQ2BRzr6P/arcgis/rest/services/Boston__Integrated_Mesh_3D_Tiles_WGS84/3DTilesServer/tileset.json"),
	 EArcGISLayerType::ArcGISOGC3DTilesLayer,
	 -71.0673,
	 TEXT("Downtown Boston"),
	 65,
	 TEXT("https://tiles.arcgis.com/tiles/uujCiiEZAflDbdxE/arcgis/rest/services/Boston_Aerial_3D_Gaussian_Splat/3DTilesServer/tileset.json")},
	{443.36,
	 110.36,
	 34.0590203,
	 TEXT("https://tiles.arcgis.com/tiles/tgUWep3BZhLoHKNh/arcgis/rest/services/20190919_Phantom_Point_Cloud/SceneServer/layers/0"),
	 EArcGISLayerType::ArcGISPointCloudLayer,
	 -117.1981711,
	 TEXT("Building Construction Site"),
	 60.52,
	 TEXT("https://tiles.arcgis.com/tiles/uujCiiEZAflDbdxE/arcgis/rest/services/Building_E_20190919_Gaussian_Splat/3DTilesServer/tileset.json")},
	{423.15,
	 11.43,
	 48.7735042,
	 TEXT("https://tiles-eu1.arcgis.com/7cCya5lpv5CmFJHv/arcgis/rest/services/Stuttgart_4cm/SceneServer/layers/0"),
	 EArcGISLayerType::ArcGISIntegratedMeshLayer,
	 9.1777181,
	 TEXT("Stuttgart"),
	 65.04,
	 TEXT("https://tiles-eu1.arcgis.com/7cCya5lpv5CmFJHv/arcgis/rest/services/Stuttgart_Reality_Twin/3DTilesServer/tileset.json")},
	{1778.09,
	 338.61,
	 39.7411219,
	 TEXT("https://tiles.arcgis.com/tiles/uujCiiEZAflDbdxE/arcgis/rest/services/MileHigh_USGS_3DEP_DRCOG_2020_Lidar/SceneServer/layers/0"),
	 EArcGISLayerType::ArcGISPointCloudLayer,
	 -105.0187802,
	 TEXT("Denver Stadium"),
	 58.26,
	 TEXT("https://tiles.arcgis.com/tiles/uujCiiEZAflDbdxE/arcgis/rest/services/Denver_Mile_High_Stadium_Drone_3D_Gaussian_Splat/3DTilesServer/tileset.json")},
	{171.73,
	 9.23,
	 15.38191,
	 TEXT("https://tiles.arcgis.com/tiles/oQnbmhWcCuy4gMUa/arcgis/rest/services/Portcoast_IndustrialZone_Reality_3DMesh/SceneServer/layers/0"),
	 EArcGISLayerType::ArcGISIntegratedMeshLayer,
	 108.7979206,
	 TEXT("Industrial Facility"),
	 63.81,
	 TEXT("https://tiles.arcgis.com/tiles/uujCiiEZAflDbdxE/arcgis/rest/services/Portcoast_3DGS_IndustrialFacility/3DTilesServer/tileset.json")}
};

// The SDK creates new mesh components as tiles stream in. Leave terrain visible in both views.
bool IsComparisonMesh(UMeshComponent* mesh)
{
	static const FName billboard(TEXT("Billboard"));
	static const FName sceneNode(TEXT("SceneNode"));
	static const FName unlitSceneNode(TEXT("UnlitSceneNode"));
	auto* material = mesh->GetMaterial(0);

	if (!material)
	{
		return false;
	}
	const FName name = material->GetMaterial()->GetFName();
	return name == sceneNode || name == unlitSceneNode || name == billboard;
}
}

AGaussianSplatComparison::AGaussianSplatComparison()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PostUpdateWork;
	Capture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("ComparisonCamera"));
	SetRootComponent(Capture);
	Capture->bMainViewCamera = true;
	Capture->bCaptureOnMovement = false;
	Capture->CaptureSource = SCS_FinalColorLDR;
	// Desktop splats are composited by the SDK's before-DOF post-process pass, not a mesh draw.
	Capture->ShowFlags.SetPostProcessing(false);
}

void AGaussianSplatComparison::BeginPlay()
{
	Super::BeginPlay();
	auto* controller = GetWorld()->GetFirstPlayerController();
	auto* viewport = GetWorld()->GetGameViewport();

	if (!viewport || !viewport->Viewport || !controller || !MapActor || !Pawn || !Pawn->ArcGISLocation)
	{
		UE_LOG(LogTemp, Error, TEXT("Gaussian splat comparison requires a viewport, player, ArcGIS map and ArcGIS pawn."));
		SetActorTickEnabled(false);
		return;
	}

	controller->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
	controller->SetShowMouseCursor(true);

	// Keep each pair attached for the level's lifetime. Removing loaded splat layers can leave
	// SDK 2.5's global budget setter referencing a released layer.
	TArray<FArcGISLayerInstanceData> mapLayers;
	TArray<FString> names;
	mapLayers.SetNum(2 * UE_ARRAY_COUNT(Sites));

	for (int32 index = 0; index < UE_ARRAY_COUNT(Sites); ++index)
	{
		auto& left = mapLayers[2 * index];
		auto& right = mapLayers[2 * index + 1];
		const auto& site = Sites[index];
		names.Add(site.Name);
		left.Name = FString::Printf(TEXT("%s - %s"), site.Name, site.GetCaption());
		left.Source = site.LayerSource;
		left.Type = site.LayerType;
		left.bIsVisible = index == SelectedSite;
		left.bOccludeSurface = false;

		right.Name = FString::Printf(TEXT("%s - Gaussian Splat Layer"), site.Name);
		right.Source = site.SplatSource;
		right.Type = EArcGISLayerType::ArcGISGaussianSplatLayer;
		right.bIsVisible = index == SelectedSite;
	}
	MapActor->GetMapComponent()->SetLayers(MoveTemp(mapLayers));
	PreviousBudget = ArcGISGaussianSplatLayer::GetSplatBudgetFactor();
	SAssignNew(Overlay, SGaussianSplatOverlay)
		.SceneNames(names)
		.InitialBudget(ApplyBudget(1.0f))
		.OnSelectSite_UObject(this, &AGaussianSplatComparison::SelectSite)
		.OnComparisonChanged_UObject(this, &AGaussianSplatComparison::SetComparison)
		.OnApplyBudget_UObject(this, &AGaussianSplatComparison::ApplyBudget)
		.OnOpenViewer_UObject(this, &AGaussianSplatComparison::OpenViewer)
		.Standalone(GetLevel() == GetWorld()->PersistentLevel);
	// -1 means append in SOverlay. Draw below both the SDK attribution and the viewer menu.
	viewport->AddViewportWidgetContent(Overlay.ToSharedRef(), -2);
	SelectSite(0);
}

void AGaussianSplatComparison::SelectSite(int32 index)
{
	auto* location = Pawn->ArcGISLocation;
	auto* map = MapActor->GetMapComponent().Get();
	const auto& site = Sites[index];
	auto* wgs84 = UArcGISSpatialReference::WGS84();
	map->SetOriginPosition(UArcGISPoint::CreateArcGISPointWithXYZSpatialReference(site.Longitude, site.Latitude, 0, wgs84));
	Pawn->GetMovementComponent()->StopMovementImmediately();
	location->SetPosition(UArcGISPoint::CreateArcGISPointWithXYZSpatialReference(site.Longitude, site.Latitude, site.Altitude, wgs84));
	location->SetRotation(UArcGISRotation::CreateArcGISRotation(site.Pitch, 0, site.Heading));

	SelectedSite = index;
	Capture->bCameraCutThisFrame = true;
	SetComparison(true);
	Overlay->ShowSite(index, site.GetCaption());
}

void AGaussianSplatComparison::SetComparison(bool bEnabled)
{
	auto* map = MapActor->GetMapComponent().Get();
	auto mapLayers = map->GetLayers();

	if (mapLayers.Num() != 2 * UE_ARRAY_COUNT(Sites))
	{
		UE_LOG(LogTemp, Error, TEXT("The Gaussian splat comparison layer pairs are missing."));
		return;
	}

	for (int32 index = 0; index < UE_ARRAY_COUNT(Sites); ++index)
	{
		mapLayers[2 * index].bIsVisible = index == SelectedSite && bEnabled;
		mapLayers[2 * index + 1].bIsVisible = index == SelectedSite;
	}
	map->SetLayers(MoveTemp(mapLayers));

	if (bEnabled && !Capture->TextureTarget)
	{
		const auto size = GetWorld()->GetGameViewport()->Viewport->GetSizeXY();
		auto* target = NewObject<UTextureRenderTarget2D>(this);
		target->InitCustomFormat(FMath::Max(1, size.X), FMath::Max(1, size.Y), PF_B8G8R8A8, false);
		Capture->TextureTarget = target;
	}
	else if (!bEnabled)
	{
		Capture->TextureTarget = nullptr;
	}
	Capture->SetVisibility(bEnabled);
	Overlay->SetComparisonTarget(Capture->TextureTarget);
}

void AGaussianSplatComparison::Tick(float deltaSeconds)
{
	Super::Tick(deltaSeconds);
	auto* map = MapActor->GetMapComponent().Get();
	Overlay->SetDrawing(map->GetView()->GetDrawStatus() == EArcGISDrawStatus::InProgress);

	for (USceneComponent* child : map->GetAttachChildren())
	{

		if (auto* mesh = Cast<UMeshComponent>(child); mesh && !mesh->bVisibleInSceneCaptureOnly && IsComparisonMesh(mesh))
		{
			mesh->SetVisibleInSceneCaptureOnly(true);
		}
	}
}

float AGaussianSplatComparison::ApplyBudget(float factor)
{
	try
	{

		if (ArcGISGaussianSplatLayer::GetSplatBudgetFactor() != factor)
		{
			ArcGISGaussianSplatLayer::SetSplatBudgetFactor(factor);
		}
	}
	catch (const Esri::Unreal::ArcGISException& error)
	{
		UE_LOG(LogTemp, Warning, TEXT("Could not set splat budget to %.1f: %s"), factor, *error.GetMessage());
	}
	return ArcGISGaussianSplatLayer::GetSplatBudgetFactor();
}

FReply AGaussianSplatComparison::OpenViewer()
{
	UGameplayStatics::OpenLevel(this, TEXT("/Game/SampleViewer/SampleViewerLevel"));
	return FReply::Handled();
}

void AGaussianSplatComparison::EndPlay(const EEndPlayReason::Type endPlayReason)
{

	if (Overlay)
	{

		if (auto* viewport = GetWorld()->GetGameViewport())
		{
			viewport->RemoveViewportWidgetContent(Overlay.ToSharedRef());
		}
		Overlay.Reset();
		Capture->TextureTarget = nullptr;
		ApplyBudget(PreviousBudget);
	}
	Super::EndPlay(endPlayReason);
}
