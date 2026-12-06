#include "Widgets/DrButton.h"
#include "DrUIContrast.h"
#include "Blueprint/WidgetTree.h"
#include "Core/DrUIFeedback.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Theme/DrUIThemeSubsystem.h"
#include "Widgets/DrButtonPrompt.h"
#include "Widgets/DrGlyph.h"
#include "Widgets/DrStatus.h"
#include "Widgets/DrSurface.h"
#include "Widgets/DrText.h"

void UDrButton::BuildDefaultTree() {
  Surface = WidgetTree->ConstructWidget<UDrSurface>(UDrSurface::StaticClass(), TEXT("Surface"));
  Surface->RadiusToken = TEXT("radius-sm");
  Surface->PaddingToken = NAME_None;
  Surface->SetPadding(FMargin(16.f, 10.f));
  Surface->BackdropToken = NAME_None;
  Surface->SetHorizontalAlignment(HAlign_Center);
  Surface->SetVerticalAlignment(VAlign_Center);
  WidgetTree->RootWidget = Surface;
  UHorizontalBox* Row = WidgetTree->ConstructWidget<UHorizontalBox>();
  Surface->SetContent(Row);
  Spinner = WidgetTree->ConstructWidget<UDrSpinner>(UDrSpinner::StaticClass(), TEXT("Spinner"));
  Spinner->SetRadius(7.f);
  Spinner->SetVisibility(ESlateVisibility::Collapsed);
  if (UHorizontalBoxSlot* SpinnerSlot = Row->AddChildToHorizontalBox(Spinner)) { SpinnerSlot->SetPadding(FMargin(0, 0, 6, 0)); SpinnerSlot->SetVerticalAlignment(VAlign_Center); }
  ShortcutPrompt = WidgetTree->ConstructWidget<UDrButtonPrompt>(UDrButtonPrompt::StaticClass(), TEXT("ShortcutPrompt"));
  ShortcutPrompt->KeyHeight = 18.f;
  if (UHorizontalBoxSlot* PromptSlot = Row->AddChildToHorizontalBox(ShortcutPrompt)) { PromptSlot->SetPadding(FMargin(0, 0, 8, 0)); PromptSlot->SetVerticalAlignment(VAlign_Center); }
  ErrorGlyph = WidgetTree->ConstructWidget<UDrGlyph>(UDrGlyph::StaticClass(), TEXT("ErrorGlyph"));
  ErrorGlyph->SetVisibility(ESlateVisibility::Collapsed);
  if (UHorizontalBoxSlot* GlyphSlot = Row->AddChildToHorizontalBox(ErrorGlyph)) GlyphSlot->SetVerticalAlignment(VAlign_Center);
  LabelText = WidgetTree->ConstructWidget<UDrText>(UDrText::StaticClass(), TEXT("LabelText"));
  LabelText->TextStyle = TEXT("label");
  if (UHorizontalBoxSlot* LabelSlot = Row->AddChildToHorizontalBox(LabelText)) LabelSlot->SetVerticalAlignment(VAlign_Center);
}

void UDrButton::NativeOnInitialized() {
  ShownLabel = Label;
  Super::NativeOnInitialized();
  OnShortcutChanged();
}

void UDrButton::OnShortcutChanged() {
  if (!ShortcutPrompt) return;
  ShortcutPrompt->SetKeys(ShortcutKeyboardKey, ShortcutGamepadKey, FText::GetEmpty());
  ShortcutPrompt->SetVisibility(HasShortcut() ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}

FDrUIStateInputs UDrButton::GetStateInputs() const {
  FDrUIStateInputs In = Super::GetStateInputs();
  In.bLoading = bLoading;
  In.bSuccess = SuccessUntil >= 0.f;
  In.bError = bError;
  return In;
}

void UDrButton::ApplyVisualState() {
  if (!Surface || !LabelText) return;
  const FDrUIStateInputs Inputs = GetStateInputs();
  FName Fill = TEXT("accent"), Ink = TEXT("on-accent"), Stroke = NAME_None;
  switch (Variant) {
  case EDrButtonVariant::Secondary: Fill = TEXT("glass-strong"); Ink = TEXT("ink"); Stroke = TEXT("glass-stroke"); break;
  case EDrButtonVariant::Ghost: Fill = NAME_None; Ink = TEXT("ink"); break;
  case EDrButtonVariant::Destructive: Fill = TEXT("danger"); Ink = TEXT("on-accent"); break;
  default: break;
  }
  FText Text = ShownLabel.IsEmpty() ? Label : ShownLabel;
  const bool bShowError = VisualState == EDrUIState::Error;
  switch (VisualState) {
  case EDrUIState::Disabled: Fill = TEXT("hairline"); Ink = TEXT("ink-faint"); Stroke = NAME_None; break;
  case EDrUIState::Success: Fill = TEXT("success"); Ink = TEXT("on-accent"); break;
  case EDrUIState::Error: Fill = DrUITokens::Danger; Ink = DrUITokens::OnAccent; Stroke = NAME_None; break;
  case EDrUIState::Selected:
  case EDrUIState::Hover:
  case EDrUIState::Pressed:
    if (Inputs.bSelected) {
      Fill = DrUITokens::GlassStrong;
      Ink = DrUITokens::Ink;
      Stroke = DrUITokens::Ink;
    }
    break;
  default: break;
  }
  Surface->FillToken = Fill;
  Surface->FillStrongToken = NAME_None;
  Surface->StrokeToken = Stroke;
  Surface->StrokeWidth = 1.f;
  Surface->SetStateOutline(DrUIState::IsFocusRingVisible(Inputs), Stroke == DrUITokens::Ink);
  Surface->ApplyTheme();
  // 호버는 살짝 밝게, 눌림은 살짝 어둡게(채움 색은 같은 토큰).
  if (Ink == DrUITokens::OnAccent && !Surface->HasFillImage() && Surface->ResolveFill().A >= 1.f)
    Ink = DrUIContrast::OnSolidFill(UDrUIThemeSubsystem::Current(), Surface->ResolveFill(), !bShowError && Fill != DrUITokens::Success);
  const float Tint = VisualState == EDrUIState::Hover ? DrUIContrast::HoverTint
    : VisualState == EDrUIState::Pressed ? DrUIContrast::PressedTint : 1.f;
  Surface->SetContentColorAndOpacity(FLinearColor::White);
  Surface->SetBrushColor(FLinearColor(Tint, Tint, Tint));
  LabelText->ColorToken = Ink;
  LabelText->ApplyTheme();
  if (ErrorGlyph) {
    ErrorGlyph->SetVisibility(bShowError ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    if (bShowError) {
      ErrorGlyph->SetShape(EDrGlyphShape::Alert);
      ErrorGlyph->SetColorToken(Ink);
    }
  } else if (bShowError) {
    // 기존 블루프린트에 표시 슬롯이 없어도 라벨에 오류 신호를 남긴다.
    Text = FText::Format(NSLOCTEXT("DrUIButton", "ErrorLabelFallback", "! {0}"), Text);
  }
  LabelText->SetText(Text);
  if (Spinner) {
    Spinner->SetVisibility(VisualState == EDrUIState::Loading ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
    Spinner->SetColorToken(Ink);  // 글자색과 같게
  }
}

void UDrButton::NativeTick(const FGeometry& Geometry, float DeltaTime) {
  Super::NativeTick(Geometry, DeltaTime);
  if (SuccessUntil >= 0.f) {
    SuccessUntil -= DeltaTime;
    if (SuccessUntil < 0.f) { SuccessUntil = -1.f; ShownLabel = Label; RefreshState(); }
  }
}

void UDrButton::SetLabel(const FText& InLabel) { Label = InLabel; ShownLabel = InLabel; ApplyVisualState(); }

void UDrButton::SetLoading(bool bInLoading) {
  bLoading = bInLoading;
  SetIsInteractionEnabled(!bInLoading);
  RefreshState();
}

void UDrButton::ShowSuccess(const FText& SuccessLabel) {
  bLoading = false; bError = false;
  SetIsInteractionEnabled(true);
  SuccessUntil = SuccessHoldSeconds;
  ShownLabel = SuccessLabel.IsEmpty() ? Label : SuccessLabel;
  RefreshState();
}

void UDrButton::SetError(bool bInError, const FText& ErrorLabel) {
  if (bInError && !bError) DrUIFeedback::Play(this, EDrUIFeedback::Error);
  bError = bInError;
  ShownLabel = bInError && !ErrorLabel.IsEmpty() ? ErrorLabel : Label;
  RefreshState();
}
