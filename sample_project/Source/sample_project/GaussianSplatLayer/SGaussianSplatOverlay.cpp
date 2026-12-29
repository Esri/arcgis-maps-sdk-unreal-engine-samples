// Copyright 2026 Esri
// Licensed under the Apache License, Version 2.0.

#include "SGaussianSplatOverlay.h"

#include "Engine/TextureRenderTarget2D.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Images/SThrobber.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Input/SSlider.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SConstraintCanvas.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

namespace
{
const FLinearColor PanelColor(0.023f, 0.03f, 0.055f, 0.94f);
const FLinearColor Purple(0.38f, 0.11f, 0.84f);

TSharedRef<SBorder> Panel()
{
	return SNew(SBorder)
		.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
		.BorderBackgroundColor(PanelColor)
		.ForegroundColor(FLinearColor::White)
		.Padding(14);
}
}

void SGaussianSplatOverlay::Construct(const FArguments& args)
{
	Budget = args._InitialBudget;
	OnApplyBudget = args._OnApplyBudget;
	Image.DrawAs = ESlateBrushDrawType::Image;
	Banner.AddCurve(0, 0.25f, ECurveEaseFunction::QuadOut);

	const auto comparisonVisibility = [this]() { return bComparing ? EVisibility::SelfHitTestInvisible : EVisibility::Collapsed; };
	auto instructions = Panel();
	instructions->SetContent(
		SNew(SHorizontalBox)
		+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 12, 0)
		[
			SNew(STextBlock).WrapTextAt(245)
			.Text(INVTEXT("Drag the purple divider to compare layers. Open Settings to change the scene, adjust the splat budget or view splats alone."))
		]
		+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Top)
		[
			SNew(SButton).Text(INVTEXT("X")).OnClicked(this, &SGaussianSplatOverlay::ToggleInfo)
		]);

	ChildSlot
	[
		SNew(SConstraintCanvas).Visibility(EVisibility::SelfHitTestInvisible)
		+ SConstraintCanvas::Slot()
		.Anchors_Lambda([this]() { return FAnchors(0, 0, Split, 1); }).Offset(FMargin(0))
		[
			SNew(SImage).Image(&Image)
			.Visibility_Lambda([this]() { return bComparing ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })
		]
		+ SConstraintCanvas::Slot().Anchors(FAnchors(0.25f, 0.84f)).AutoSize(true)
		[ MakeCaption(true) ]
		+ SConstraintCanvas::Slot().Anchors(FAnchors(0.75f, 0.84f)).AutoSize(true)
		[ MakeCaption(false) ]
		+ SConstraintCanvas::Slot()
		.Anchors_Lambda([this]() { return FAnchors(bComparing ? (1 + Split) / 2 : 0.5f, 0.5f); }).AutoSize(true)
		[
			SNew(SCircularThrobber).Radius(18)
			.Visibility_Lambda([this]() { return bDrawing ? EVisibility::HitTestInvisible : EVisibility::Collapsed; })
		]
		+ SConstraintCanvas::Slot().Anchors_Lambda([this]() { return FAnchors(Split, 0, Split, 1); })
		.Offset(FMargin(0, 0, 40, 0))
		[
			SNew(SOverlay).Visibility_Lambda(comparisonVisibility)
			+ SOverlay::Slot().HAlign(HAlign_Center)
			[
				SNew(SBox).WidthOverride(4).Visibility(EVisibility::HitTestInvisible)
				[ SNew(SImage).Image(FCoreStyle::Get().GetBrush("WhiteBrush")).ColorAndOpacity(Purple) ]
			]
			+ SOverlay::Slot().VAlign(VAlign_Center)
			[
				SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
				.BorderBackgroundColor(Purple).Padding(FMargin(0, 12)).HAlign(HAlign_Center)
				[ SNew(STextBlock).Text(INVTEXT("< >")).ColorAndOpacity(FLinearColor::White) ]
			]
			+ SOverlay::Slot()
			[
				SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("NoBrush")).Cursor(EMouseCursor::ResizeLeftRight)
				.OnMouseButtonDown(this, &SGaussianSplatOverlay::StartDrag)
			]
		]
		+ SConstraintCanvas::Slot().Anchors(FAnchors(0, 0)).Alignment(FVector2D::ZeroVector).Offset(FMargin(16, 16, 0, 0)).AutoSize(true)
		[
			SNew(SButton).Text(INVTEXT("Sample Viewer")).OnClicked(args._OnOpenViewer)
			.Visibility(args._Standalone ? EVisibility::Visible : EVisibility::Collapsed)
		]
		+ SConstraintCanvas::Slot().Anchors(FAnchors(1, 0)).Alignment(FVector2D(1, 0)).AutoSize(true)
		.Offset_Lambda([this]() { return FMargin(350 * (1 - Banner.GetLerp()) - 16, 62, 0, 0); })
		[ instructions ]
		+ SConstraintCanvas::Slot().Anchors(FAnchors(1, 0)).Alignment(FVector2D(1, 0)).Offset(FMargin(-16, 16, 0, 0)).AutoSize(true)
		[
			SNew(SVerticalBox).Visibility(EVisibility::SelfHitTestInvisible)
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right)
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 6, 0)
				[ SNew(SButton).Text(INVTEXT("Info")).ContentPadding(FMargin(12, 8)).OnClicked(this, &SGaussianSplatOverlay::ToggleInfo) ]
				+ SHorizontalBox::Slot().AutoWidth()
				[
					SNew(SButton).Text(INVTEXT("Settings")).ContentPadding(FMargin(12, 8))
					.OnClicked_Lambda([this]()
					{

						if (bShowInfo)
						{
							ToggleInfo();
						}
						bShowSettings = !bShowSettings;
						bShowSites = false;
						return FReply::Handled();
					})
				]
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(0, 8, 0, 0)
			[ MakeSettings(args) ]
		]
	];
	SetVisibility(EVisibility::SelfHitTestInvisible);
	Banner.Play(AsShared());
}

TSharedRef<SWidget> SGaussianSplatOverlay::MakeCaption(bool bLeft)
{
	auto label = Panel();
	label->SetVisibility(TAttribute<EVisibility>::CreateLambda([this]()
	{
		return bShowLabels && bComparing && !bShowSettings ? EVisibility::HitTestInvisible : EVisibility::Collapsed;
	}));
	label->SetContent(SNew(STextBlock).Text_Lambda([this, bLeft]() { return bLeft ? LeftCaption : INVTEXT("Gaussian Splat Layer"); }));
	return label;
}

TSharedRef<SWidget> SGaussianSplatOverlay::MakeSettings(const FArguments& args)
{
	auto choices = SNew(SVerticalBox).Visibility_Lambda([this]() { return bShowSites ? EVisibility::Visible : EVisibility::Collapsed; });

	for (int32 index = 0; index < args._SceneNames.Num(); ++index)
	{
		choices->AddSlot().AutoHeight()
		[
			SNew(SButton).Text(FText::FromString(args._SceneNames[index])).ContentPadding(FMargin(8, 5))
			.ButtonColorAndOpacity_Lambda([this, index]() { return index == SelectedSite ? Purple : FLinearColor::White; })
			.OnClicked_Lambda([index, select = args._OnSelectSite]()
			{
				select.ExecuteIfBound(index);
				return FReply::Handled();
			})
		];
	}
	auto settings = Panel();
	settings->SetContent(
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 0, 0, 6)
		[ SNew(STextBlock).Text(INVTEXT("Scene")) ]
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(SButton).ContentPadding(FMargin(8, 7))
			.Text_Lambda([this, names = args._SceneNames]() { return FText::FromString(names[SelectedSite] + (bShowSites ? TEXT("   ^") : TEXT("   v"))); })
			.OnClicked_Lambda([this]() { bShowSites = !bShowSites; return FReply::Handled(); })
		]
		+ SVerticalBox::Slot().AutoHeight()
		[ choices ]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 18, 0, 8)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			[ SNew(STextBlock).Text(INVTEXT("Splat Budget Factor")) ]
			+ SHorizontalBox::Slot().AutoWidth()
			[ SNew(STextBlock).Text_Lambda([this]() { return FText::FromString(FString::Printf(TEXT("%.1f"), Budget)); }) ]
		]
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(SSlider).MinValue(1).MaxValue(20).StepSize(1).MouseUsesStep(true).RequiresControllerLock(false)
			.SliderHandleColor(Purple).Value_Lambda([this]() { return Budget * 10; })
			.OnMouseCaptureBegin_Lambda([this]() { bPreviewing = true; })
			.OnMouseCaptureEnd_Lambda([this]() { bPreviewing = false; CommitBudget(); })
			.OnValueChanged_Lambda([this](float step)
			{
				Budget = FMath::RoundToFloat(step) / 10;

				if (!bPreviewing)
				{
					CommitBudget();
				}
			})
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(0, 16, 0, 2)
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]() { return bComparing ? ECheckBoxState::Checked : ECheckBoxState::Unchecked; })
			.OnCheckStateChanged_Lambda([change = args._OnComparisonChanged](ECheckBoxState state)
			{
				change.ExecuteIfBound(state == ECheckBoxState::Checked);
			})
			[ SNew(STextBlock).Text(INVTEXT("  Enable Comparison Slider")).ColorAndOpacity(FLinearColor::White) ]
		]);
	return SNew(SBox).WidthOverride(300)
		.Visibility_Lambda([this]() { return bShowSettings ? EVisibility::Visible : EVisibility::Collapsed; })
		[ settings ];
}

void SGaussianSplatOverlay::ShowSite(int32 index, const FString& caption)
{
	SelectedSite = index;
	LeftCaption = FText::FromString(caption);
	bShowLabels = true;
	bShowSettings = false;
	bShowSites = false;
	SetSplit(0.4875f);
}

void SGaussianSplatOverlay::SetComparisonTarget(UTextureRenderTarget2D* target)
{
	bComparing = target != nullptr;
	Image.SetResourceObject(target);
}

void SGaussianSplatOverlay::CommitBudget()
{

	if (OnApplyBudget.IsBound())
	{
		Budget = OnApplyBudget.Execute(Budget);
	}
}

FReply SGaussianSplatOverlay::ToggleInfo()
{
	bShowSettings = false;
	bShowInfo = !bShowInfo;

	if (Banner.IsPlaying())
	{
		Banner.Reverse();
	}
	else if (bShowInfo)
	{
		Banner.Play(AsShared());
	}
	else
	{
		Banner.PlayReverse(AsShared());
	}
	return FReply::Handled();
}

FReply SGaussianSplatOverlay::StartDrag(const FGeometry& geometry, const FPointerEvent& event)
{

	if (event.GetEffectingButton() != EKeys::LeftMouseButton)
	{
		return FReply::Unhandled();
	}
	bShowLabels = false;
	return FReply::Handled().CaptureMouse(AsShared()).PreventThrottling();
}

FReply SGaussianSplatOverlay::OnMouseMove(const FGeometry& geometry, const FPointerEvent& event)
{

	if (!HasMouseCapture())
	{
		return FReply::Unhandled();
	}
	SetSplit(FMath::Clamp(geometry.AbsoluteToLocal(event.GetScreenSpacePosition()).X / geometry.GetLocalSize().X, 0.0, 1.0));
	return FReply::Handled();
}

FReply SGaussianSplatOverlay::OnMouseButtonUp(const FGeometry& geometry, const FPointerEvent& event)
{
	return HasMouseCapture() && event.GetEffectingButton() == EKeys::LeftMouseButton ? FReply::Handled().ReleaseMouseCapture() : FReply::Unhandled();
}

void SGaussianSplatOverlay::SetSplit(float fraction)
{
	// Crop the original projection instead of stretching the full image into the left pane.
	Split = fraction;
	Image.SetUVRegion(FBox2f(FVector2f::ZeroVector, FVector2f(Split, 1)));
	Invalidate(EInvalidateWidgetReason::Layout);
}
