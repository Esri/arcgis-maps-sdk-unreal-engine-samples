// Copyright 2026 Esri
// Licensed under the Apache License, Version 2.0.

#pragma once

#include "Animation/CurveSequence.h"
#include "Widgets/SCompoundWidget.h"

class UTextureRenderTarget2D;

class SGaussianSplatOverlay : public SCompoundWidget
{
public:
	DECLARE_DELEGATE_OneParam(FSelectSite, int32);
	DECLARE_DELEGATE_OneParam(FComparisonChanged, bool);
	DECLARE_DELEGATE_RetVal_OneParam(float, FApplyBudget, float);

	SLATE_BEGIN_ARGS(SGaussianSplatOverlay) {}
		SLATE_ARGUMENT(TArray<FString>, SceneNames)
		SLATE_ARGUMENT(float, InitialBudget)
		SLATE_ARGUMENT(bool, Standalone)
		SLATE_EVENT(FSelectSite, OnSelectSite)
		SLATE_EVENT(FComparisonChanged, OnComparisonChanged)
		SLATE_EVENT(FApplyBudget, OnApplyBudget)
		SLATE_EVENT(FOnClicked, OnOpenViewer)
	SLATE_END_ARGS()

	void Construct(const FArguments& args);
	void ShowSite(int32 index, const FString& caption);
	void SetComparisonTarget(UTextureRenderTarget2D* target);
	void SetDrawing(bool bInDrawing) { bDrawing = bInDrawing; }

private:
	TSharedRef<SWidget> MakeSettings(const FArguments& args);
	TSharedRef<SWidget> MakeCaption(bool bLeft);
	FReply ToggleInfo();
	FReply StartDrag(const FGeometry& geometry, const FPointerEvent& event);
	FReply OnMouseMove(const FGeometry& geometry, const FPointerEvent& event) override;
	FReply OnMouseButtonUp(const FGeometry& geometry, const FPointerEvent& event) override;
	void SetSplit(float fraction);
	void CommitBudget();

	FCurveSequence Banner;
	bool bComparing = false;
	bool bDrawing = false;
	bool bPreviewing = false;
	bool bShowInfo = true;
	bool bShowLabels = true;
	bool bShowSettings = false;
	bool bShowSites = false;
	float Budget = 1;
	FSlateBrush Image;
	FText LeftCaption;
	FApplyBudget OnApplyBudget;
	int32 SelectedSite = 0;
	float Split = 0;
};
