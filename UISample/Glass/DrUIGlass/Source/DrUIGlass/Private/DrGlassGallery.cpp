#include "DrGlassGallery.h"
#include "Blueprint/WidgetTree.h"
#include "CommonAnimatedSwitcher.h"
#include "Groups/CommonButtonGroupBase.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/SizeBox.h"
#include "Components/SizeBoxSlot.h"
#include "Components/Spacer.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/WrapBox.h"
#include "Components/WrapBoxSlot.h"
#include "Components/WidgetSwitcher.h"
#include "Core/DrUIStagger.h"
#include "DrGlassBackdrop.h"
#include "DrGlassDemoMenu.h"
#include "Flow/DrUIFlowSubsystem.h"
#include "Flow/DrUIRootLayout.h"
#include "Widgets/DrConfirmDialog.h"
#include "Engine/World.h"
#include "HAL/PlatformMisc.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "Theme/DrUIStyle.h"
#include "Theme/DrUIThemeSubsystem.h"
#include "TimerManager.h"
#include "UnrealClient.h"
#include "Widgets/DrToggle.h"
#include "Widgets/DrAnimatedSwitcher.h"
#include "Widgets/DrButtonPrompt.h"
#include "Widgets/DrCooldown.h"
#include "Widgets/DrChip.h"
#include "Widgets/DrCountUp.h"
#include "Widgets/DrMorphButton.h"
#include "Widgets/DrNavigation.h"
#include "Widgets/DrOverlays.h"
#include "Widgets/DrQuantityStepper.h"
#include "Widgets/DrData.h"
#include "Widgets/DrExpandableArea.h"
#include "Widgets/DrFeedback.h"
#include "Widgets/DrScrollBox.h"
#include "Widgets/DrGlyph.h"
#include "Widgets/DrHoldButton.h"
#include "Widgets/DrIcon.h"
#include "Widgets/DrInput.h"
#include "Widgets/DrListRow.h"
#include "Widgets/DrNotice.h"
#include "Widgets/DrPageIndicator.h"
#include "Widgets/DrRadialMenu.h"
#include "Widgets/DrSlider.h"
#include "Widgets/DrStatus.h"
#include "Widgets/DrSurface.h"
#include "Widgets/DrTabList.h"
#include "Widgets/DrText.h"
#include "Widgets/DrTextReveal.h"
#include "Widgets/DrTooltip.h"

#include "Core/DrUIInput.h"
#include "DrGlassConsoleMenu.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/DrActionBar.h"
#include "Widgets/DrOptionRow.h"
#include "Widgets/DrPressAnyKey.h"
#include "Widgets/DrItemGrid.h"
#include "Widgets/DrItemSlot.h"
#include "Widgets/DrStatCompare.h"
#include "Widgets/DrKeyGlyph.h"

#define LOCTEXT_NAMESPACE "DrGlassGallery"

TArray<UClass*> UDrGlassGallery::CoveredClasses() {
  return {UDrText::StaticClass(), UDrIcon::StaticClass(), UDrSurface::StaticClass(), UDrButton::StaticClass(),
    UDrGlyph::StaticClass(), UDrCheckBox::StaticClass(), UDrRadio::StaticClass(), UDrSwitch::StaticClass(),
    UDrTabButton::StaticClass(), UDrTabList::StaticClass(), UDrSegmentedControl::StaticClass(), UDrSlider::StaticClass(),
    UDrBadge::StaticClass(), UDrProgressBar::StaticClass(), UDrProgressRing::StaticClass(), UDrSkeleton::StaticClass(), UDrSpinner::StaticClass(),
    UDrToast::StaticClass(), UDrToastStack::StaticClass(), UDrSnackbar::StaticClass(),
    UDrTextField::StaticClass(), UDrDropdown::StaticClass(), UDrDropdownMenu::StaticClass(), UDrDropdownItem::StaticClass(), UDrHorizontalSelector::StaticClass(),
    UDrHoldButton::StaticClass(), UDrRadialMenu::StaticClass(),
    UDrTooltip::StaticClass(), UDrListRow::StaticClass(), UDrPageIndicator::StaticClass(), UDrButtonPrompt::StaticClass(),
    UDrScrollBox::StaticClass(), UDrCountUp::StaticClass(), UDrAnimatedSwitcher::StaticClass(), UDrExpandableArea::StaticClass(), UDrExpanderHeader::StaticClass(), UDrTextArea::StaticClass(),
    UDrCooldown::StaticClass(), UDrFeed::StaticClass(), UDrFeedEntry::StaticClass(),
    UDrMorphButton::StaticClass(), UDrIconButton::StaticClass(), UDrQuantityStepper::StaticClass(), UDrChip::StaticClass(),
    UDrSidebar::StaticClass(), UDrSidebarItem::StaticClass(), UDrDock::StaticClass(), UDrDockItem::StaticClass(), UDrBottomTabBar::StaticClass(), UDrBottomTabButton::StaticClass(),
    UDrBanner::StaticClass(), UDrBottomSheet::StaticClass(), UDrCoachMark::StaticClass(), UDrCoachScrim::StaticClass(), UDrPopover::StaticClass(), UDrPopoverPanel::StaticClass(),
    UDrStepIndicator::StaticClass(), UDrCompletion::StaticClass(), UDrEmptyState::StaticClass(),
    UDrTextReveal::StaticClass(), UDrSparkline::StaticClass(), UDrDonut::StaticClass(), UDrStatCard::StaticClass(),
    UDrUIRootLayout::StaticClass(), UDrConfirmDialog::StaticClass(),
    UDrKeyGlyph::StaticClass(), UDrActionBar::StaticClass(), UDrPressAnyKey::StaticClass(), UDrItemSlot::StaticClass(), UDrItemGrid::StaticClass(), UDrStatCompare::StaticClass(), UDrOptionRow::StaticClass()};
}

UDrText* UDrGlassGallery::MakeText(const FText& Text, FName Style, FName Color) {
  UDrText* Widget = WidgetTree->ConstructWidget<UDrText>();
  Widget->TextStyle = Style;
  Widget->ColorToken = Color;
  Widget->SetText(Text);
  return Widget;
}

UDrButton* UDrGlassGallery::MakeButton(const FText& Label, EDrButtonVariant Variant) {
  UDrButton* Button = WidgetTree->ConstructWidget<UDrButton>();
  Button->Label = Label;
  Button->Variant = Variant;
  return Button;
}

UWidget* UDrGlassGallery::Section(const FText& Title, UWidget* Body) {
  UDrSurface* Card = WidgetTree->ConstructWidget<UDrSurface>();
  Card->FillToken = TEXT("glass-strong");
  Card->RadiusToken = TEXT("radius-xl");
  Card->PaddingToken = TEXT("space-6");
  Card->BackdropToken = NAME_None;  // 조밀한 내용은 흐림 없이(디자인 시스템 원칙 2)
  Card->SetElevation(TEXT("shadow-glass"));  // 유리 패널: 넓고 옅은 그림자 + 윗면 반사광
  UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>();
  Card->SetContent(Column);
  if (UVerticalBoxSlot* TitleSlot = Column->AddChildToVerticalBox(MakeText(Title, TEXT("title")))) TitleSlot->SetPadding(FMargin(0, 0, 0, 12));
  Column->AddChildToVerticalBox(Body);
  return Card;
}

UWidget* UDrGlassGallery::BuildFoundationPage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };

  UVerticalBox* Type = WidgetTree->ConstructWidget<UVerticalBox>();
  for (const TCHAR* Style : {TEXT("display"), TEXT("title"), TEXT("heading"), TEXT("body"), TEXT("label"), TEXT("caption"), TEXT("overline"), TEXT("metric"), TEXT("code")})
    if (UVerticalBoxSlot* S = Type->AddChildToVerticalBox(MakeText(FText::Format(LOCTEXT("TypeSample", "{0} · 다시 오셨네요 ₩1,172만"), FText::FromString(Style)), Style)))
      S->SetPadding(FMargin(0, 2));
  Add(Section(LOCTEXT("TypeTitle", "글자 스타일(UDrText)"), Type));

  UWrapBox* Swatches = WidgetTree->ConstructWidget<UWrapBox>();
  Swatches->SetInnerSlotPadding(FVector2D(12, 12));
  for (const TCHAR* Token : {TEXT("ground"), TEXT("glass"), TEXT("glass-strong"), TEXT("ink"), TEXT("ink-muted"), TEXT("accent"), TEXT("accent-soft"), TEXT("chip"), TEXT("ember"), TEXT("success"), TEXT("warning"), TEXT("danger")}) {
    UVerticalBox* Cell = WidgetTree->ConstructWidget<UVerticalBox>();
    UDrSurface* Chip = WidgetTree->ConstructWidget<UDrSurface>();
    Chip->FillToken = Token; Chip->FillStrongToken = NAME_None; Chip->BackdropToken = NAME_None;
    Chip->RadiusToken = TEXT("radius-md"); Chip->PaddingToken = NAME_None;
    Chip->SetContent(WidgetTree->ConstructWidget<USpacer>());
    USizeBox* ChipSize = WidgetTree->ConstructWidget<USizeBox>();
    ChipSize->SetWidthOverride(96.f);
    ChipSize->SetHeightOverride(48.f);
    ChipSize->AddChild(Chip);
    Cell->AddChildToVerticalBox(ChipSize);
    Cell->AddChildToVerticalBox(MakeText(FText::FromString(Token), TEXT("caption"), TEXT("ink-muted")));
    Swatches->AddChild(Cell);
  }
  Add(Section(LOCTEXT("ColorTitle", "색 토큰(UDrSurface 채움)"), Swatches));

  UHorizontalBox* Surfaces = WidgetTree->ConstructWidget<UHorizontalBox>();
  for (const auto& [Fill, Caption] : TArray<TPair<FName, FText>>{{TEXT("glass"), LOCTEXT("Glass", "glass + 흐림(유리 패널)")}, {TEXT("glass-strong"), LOCTEXT("Strong", "glass-strong(글이 많은 곳)")}}) {
    UDrSurface* Panel = WidgetTree->ConstructWidget<UDrSurface>();
    Panel->FillToken = Fill;
    Panel->RadiusToken = TEXT("radius-xl");
    Panel->PaddingToken = TEXT("space-5");
    if (Fill != TEXT("glass")) Panel->BackdropToken = NAME_None;
    Panel->SetElevation(TEXT("shadow-glass"));
    UVerticalBox* Inner = WidgetTree->ConstructWidget<UVerticalBox>();
    Inner->AddChildToVerticalBox(MakeText(Caption, TEXT("heading")));
    Inner->AddChildToVerticalBox(MakeText(LOCTEXT("SurfaceBody", "표면 품질을 낮음으로 바꾸면 흐림이 꺼지고 불투명해진다."), TEXT("body"), TEXT("ink-muted")));
    Panel->SetContent(Inner);
    if (UHorizontalBoxSlot* S = Surfaces->AddChildToHorizontalBox(Panel)) { S->SetSize(FSlateChildSize(ESlateSizeRule::Fill)); S->SetPadding(FMargin(0, 0, 16, 0)); }
  }
  // 이 카드만 흐림 위에 직접 놓는다(표면이 바탕 원을 흐리게 보여야 하므로 Section 없이).
  if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(Surfaces)) S->SetPadding(FMargin(0, 0, 0, 16));

  UHorizontalBox* Icons = WidgetTree->ConstructWidget<UHorizontalBox>();
  for (const TCHAR* Token : {TEXT("ink"), TEXT("ink-muted"), TEXT("accent"), TEXT("danger")}) {
    UDrIcon* Icon = WidgetTree->ConstructWidget<UDrIcon>();
    Icon->ColorToken = Token;
    if (UHorizontalBoxSlot* S = Icons->AddChildToHorizontalBox(Icon)) S->SetPadding(FMargin(0, 0, 12, 0));
  }
  Icons->AddChildToHorizontalBox(MakeText(LOCTEXT("IconNote", "아이콘 모양(텍스처)은 게임이 지정한다. 여기서는 색 토큰만 확인."), TEXT("caption"), TEXT("ink-muted")));
  Add(Section(LOCTEXT("IconTitle", "아이콘(UDrIcon)"), Icons));
  return Page;
}

UWidget* UDrGlassGallery::BuildButtonPage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  const TArray<TPair<EDrButtonVariant, FText>> Variants = {
    {EDrButtonVariant::Primary, LOCTEXT("Primary", "Primary")}, {EDrButtonVariant::Secondary, LOCTEXT("Secondary", "Secondary")},
    {EDrButtonVariant::Ghost, LOCTEXT("Ghost", "Ghost")}, {EDrButtonVariant::Destructive, LOCTEXT("Destructive", "Destructive")}};
  for (const auto& [Variant, Name] : Variants) {
    UWrapBox* Row = WidgetTree->ConstructWidget<UWrapBox>();
    Row->SetInnerSlotPadding(FVector2D(12, 12));
    // 1) 직접 눌러 보는 버튼: 누르면 로딩 1초 → 성공.
    UDrButton* Live = MakeButton(Variant == EDrButtonVariant::Destructive ? LOCTEXT("Delete", "삭제") : LOCTEXT("Save", "저장"), Variant);
    Live->OnClicked().AddWeakLambda(this, [this, Live] {
      Live->SetLoading(true);
      FTimerHandle Handle;
      if (UWorld* World = GetWorld()) World->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateWeakLambda(Live, [Live] { Live->ShowSuccess(LOCTEXT("Saved", "✓ 저장했어요")); }), 1.f, false);
    });
    Row->AddChild(Live);
    // 2) 상태 고정 견본(호버·눌림·포커스는 마우스·키보드로 직접 확인).
    UDrButton* Disabled = MakeButton(LOCTEXT("DisabledLabel", "비활성"), Variant); Disabled->SetIsEnabled(false); Row->AddChild(Disabled);
    UDrButton* Loading = MakeButton(LOCTEXT("LoadingLabel", "저장 중"), Variant); Row->AddChild(Loading);
    UDrButton* Error = MakeButton(LOCTEXT("ErrorLabel", "오류"), Variant); Row->AddChild(Error);
    UDrButton* Selected = MakeButton(LOCTEXT("SelectedLabel", "✓ 선택됨"), Variant); Selected->SetIsSelectable(true); Row->AddChild(Selected);
    Loading->SetLoading(true);
    Error->SetError(true, LOCTEXT("Retry", "다시 시도"));
    Selected->SetIsSelected(true, false);
    if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(Section(FText::Format(LOCTEXT("VariantTitle", "버튼 · {0}"), Name), Row))) S->SetPadding(FMargin(0, 0, 0, 16));
  }
  Page->AddChildToVerticalBox(MakeText(LOCTEXT("ButtonNote", "호버·눌림·포커스는 마우스와 Tab 키로 직접 확인. 첫 버튼은 누르면 로딩 → 성공(1.5초 뒤 기본)."), TEXT("caption"), TEXT("ink-muted")));
  return Page;
}

UWidget* UDrGlassGallery::BuildSelectionPage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };
  auto MakeRow = [this] { UWrapBox* Row = WidgetTree->ConstructWidget<UWrapBox>(); Row->SetInnerSlotPadding(FVector2D(24, 12)); return Row; };

  // 체크박스: 직접 눌러 보기 + 고정 견본(켜짐·비활성).
  UWrapBox* Checks = MakeRow();
  for (const auto& [Label, bOn, bEnabled] : TArray<TTuple<FText, bool, bool>>{
         {LOCTEXT("CheckLive", "알림 받기"), false, true}, {LOCTEXT("CheckOn", "자동 저장"), true, true},
         {LOCTEXT("CheckOffDisabled", "비활성"), false, false}, {LOCTEXT("CheckOnDisabled", "비활성 켜짐"), true, false}}) {
    UDrCheckBox* Check = WidgetTree->ConstructWidget<UDrCheckBox>();
    Check->Label = Label;
    Check->SetOn(bOn);
    Check->SetIsEnabled(bEnabled);
    Checks->AddChild(Check);
  }
  Add(Section(LOCTEXT("CheckTitle", "체크박스(UDrCheckBox) · 켜면 체크를 그린다"), Checks));

  // 라디오: CommonUI 버튼 묶음이 하나만 선택을 맡는다.
  UWrapBox* Radios = MakeRow();
  UCommonButtonGroupBase* Group = NewObject<UCommonButtonGroupBase>(this);
  Group->SetSelectionRequired(true);
  RadioGroups.Add(Group);
  for (const FText& Label : {LOCTEXT("RadioEasy", "쉬움"), LOCTEXT("RadioNormal", "보통"), LOCTEXT("RadioHard", "어려움")}) {
    UDrRadio* Radio = WidgetTree->ConstructWidget<UDrRadio>();
    Radio->Label = Label;
    Group->AddWidget(Radio);
    Radios->AddChild(Radio);
  }
  Group->SelectButtonAtIndex(1, false);
  UDrRadio* RadioDisabled = WidgetTree->ConstructWidget<UDrRadio>();
  RadioDisabled->Label = LOCTEXT("RadioDisabled", "비활성");
  RadioDisabled->SetIsEnabled(false);
  Radios->AddChild(RadioDisabled);
  Add(Section(LOCTEXT("RadioTitle", "라디오(UDrRadio + UCommonButtonGroupBase) · 하나만 선택"), Radios));

  // 스위치.
  UWrapBox* Switches = MakeRow();
  for (const auto& [Label, bOn, bEnabled] : TArray<TTuple<FText, bool, bool>>{
         {LOCTEXT("SwitchLive", "진동"), false, true}, {LOCTEXT("SwitchOn", "자막"), true, true}, {LOCTEXT("SwitchDisabled", "비활성"), true, false}}) {
    UDrSwitch* Switch = WidgetTree->ConstructWidget<UDrSwitch>();
    Switch->Label = Label;
    Switch->SetOn(bOn);
    Switch->SetIsEnabled(bEnabled);
    Switches->AddChild(Switch);
  }
  Add(Section(LOCTEXT("SwitchTitle", "스위치(UDrSwitch) · 손잡이가 스프링으로 미끄러진다"), Switches));

  // 슬라이더: 값 글자, 4단계 눈금(StepSize .25), 비활성.
  UWrapBox* Sliders = MakeRow();
  for (const auto& [Value, Step, bEnabled, MaxValue] : TArray<TTuple<float, float, bool, float>>{{.35f, .05f, true, 1.f}, {.5f, .25f, true, 1.f}, {60.f, 10.f, true, 100.f}, {.7f, .05f, false, 1.f}}) {
    UHorizontalBox* Line = WidgetTree->ConstructWidget<UHorizontalBox>();
    UDrSlider* Slider = WidgetTree->ConstructWidget<UDrSlider>();
    Slider->SetMaxValue(MaxValue);
    Slider->SetValue(Value);
    Slider->SetStepSize(Step);
    Slider->SetIsEnabled(bEnabled);
    USizeBox* Width = WidgetTree->ConstructWidget<USizeBox>();
    Width->SetWidthOverride(220.f);
    Width->AddChild(Slider);
    if (UHorizontalBoxSlot* S = Line->AddChildToHorizontalBox(Width)) S->SetVerticalAlignment(VAlign_Center);
    UDrText* ValueText = MakeText(Slider->GetBubbleText(), TEXT("label"), TEXT("ink-muted"));
    if (UHorizontalBoxSlot* S = Line->AddChildToHorizontalBox(ValueText)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(12, 0, 0, 0)); }
    Slider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleSliderDemo);
    SliderDemoValues.Add(Slider, ValueText);
    Sliders->AddChild(Line);
  }
  Add(Section(LOCTEXT("SliderTitle", "슬라이더(UDrSlider) · 엔진 USlider + 채움 트랙. 끄는 동안 값 말풍선. 두 번째는 4단계·세 번째는 0~100 10단계(눈금), 네 번째는 비활성"), Sliders));

  // 세그먼트: 고른 값을 옆 글자로 보여 준다.
  UHorizontalBox* SegmentRow = WidgetTree->ConstructWidget<UHorizontalBox>();
  UDrSegmentedControl* Segmented = WidgetTree->ConstructWidget<UDrSegmentedControl>();
  const TArray<FText> Ranges = {LOCTEXT("Day", "일"), LOCTEXT("Week", "주"), LOCTEXT("Month", "월"), LOCTEXT("Year", "년")};
  Segmented->SetOptions(Ranges);
  USizeBox* SegmentSize = WidgetTree->ConstructWidget<USizeBox>();
  SegmentSize->SetWidthOverride(320.f);
  SegmentSize->AddChild(Segmented);
  if (UHorizontalBoxSlot* S = SegmentRow->AddChildToHorizontalBox(SegmentSize)) S->SetVerticalAlignment(VAlign_Center);
  UDrText* SegmentValue = MakeText(FText::GetEmpty(), TEXT("body"), TEXT("ink-muted"));
  if (UHorizontalBoxSlot* S = SegmentRow->AddChildToHorizontalBox(SegmentValue)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(16, 0, 0, 0)); }
  Segmented->OnSelectionChanged.AddUniqueDynamic(this, &ThisClass::HandleSegmentDemo);
  SegmentDemoValue = SegmentValue;
  SegmentDemoOptions = Ranges;
  Segmented->SetSelectedIndex(1);
  Add(Section(LOCTEXT("SegmentTitle", "세그먼트(UDrSegmentedControl) · 값 하나 고르기"), SegmentRow));

  // 탭(밑줄형): 위 페이지 탭은 알약형. 밑줄형은 작은 스위처에 붙여 확인한다.
  UVerticalBox* TabDemo = WidgetTree->ConstructWidget<UVerticalBox>();
  UDrTabList* Underline = WidgetTree->ConstructWidget<UDrTabList>();
  Underline->Style = EDrTabStyle::Underline;
  UCommonAnimatedSwitcher* TabPages = WidgetTree->ConstructWidget<UCommonAnimatedSwitcher>();
  Underline->SetLinkedSwitcher(TabPages);
  for (const auto& [Id, Label, Body] : TArray<TTuple<FName, FText, FText>>{
         {TEXT("Graphics"), LOCTEXT("TabGraphics", "그래픽"), LOCTEXT("TabGraphicsBody", "그래픽 설정 내용")},
         {TEXT("Sound"), LOCTEXT("TabSound", "소리"), LOCTEXT("TabSoundBody", "소리 설정 내용")},
         {TEXT("Controls"), LOCTEXT("TabControls", "조작"), LOCTEXT("TabControlsBody", "조작 설정 내용(패드는 탭 목록의 이전·다음 입력으로 넘긴다)")}}) {
    UDrText* Content = MakeText(Body, TEXT("body"), TEXT("ink-muted"));
    TabPages->AddChild(Content);
    Underline->AddTab(Id, Label, Content);
  }
  if (UVerticalBoxSlot* S = TabDemo->AddChildToVerticalBox(Underline)) { S->SetHorizontalAlignment(HAlign_Left); S->SetPadding(FMargin(0, 0, 0, 12)); }
  TabDemo->AddChildToVerticalBox(TabPages);
  Add(Section(LOCTEXT("TabTitle", "탭(UDrTabList, UDrTabButton) · 밑줄형. 위 페이지 탭이 알약형"), TabDemo));

  // 표시(UDrGlyph): 모든 모양.
  UWrapBox* Glyphs = MakeRow();
  for (const EDrGlyphShape Shape : {EDrGlyphShape::Check, EDrGlyphShape::Dot, EDrGlyphShape::Minus, EDrGlyphShape::Plus, EDrGlyphShape::Close,
         EDrGlyphShape::ChevronLeft, EDrGlyphShape::ChevronRight, EDrGlyphShape::ChevronDown, EDrGlyphShape::Alert}) {
    UDrGlyph* Glyph = WidgetTree->ConstructWidget<UDrGlyph>();
    Glyph->Shape = Shape;
    Glyph->GlyphSize = 24.f;
    Glyphs->AddChild(Glyph);
  }
  Add(Section(LOCTEXT("GlyphTitle", "표시(UDrGlyph) · 에셋 없이 선으로 그림"), Glyphs));
  return Page;
}

UWidget* UDrGlassGallery::BuildStatusPage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };
  auto MakeRow = [this] { UWrapBox* Row = WidgetTree->ConstructWidget<UWrapBox>(); Row->SetInnerSlotPadding(FVector2D(20, 12)); return Row; };
  // 높이 40 줄 가운데에 놓는다(크기가 다른 배지·링·스피너를 한 줄에 맞추기).
  auto Center = [this](UWidget* W) {
    USizeBox* Box = WidgetTree->ConstructWidget<USizeBox>();
    Box->SetHeightOverride(40.f);
    if (USizeBoxSlot* S = Cast<USizeBoxSlot>(Box->AddChild(W))) { S->SetVerticalAlignment(VAlign_Center); S->SetHorizontalAlignment(HAlign_Center); }
    return Box;
  };

  // 배지: 숫자·넘침·점·색 + 버튼 위에 붙인 배지(눌러서 +1).
  UWrapBox* Badges = MakeRow();
  for (const auto& [Count, bDot, Tone] : TArray<TTuple<int32, bool, EDrBadgeTone>>{
         {3, false, EDrBadgeTone::Alert}, {12, false, EDrBadgeTone::Accent}, {120, false, EDrBadgeTone::Danger},
         {5, false, EDrBadgeTone::Success}, {8, false, EDrBadgeTone::Warning}, {42, false, EDrBadgeTone::Neutral}, {0, true, EDrBadgeTone::Alert}}) {
    UDrBadge* Badge = WidgetTree->ConstructWidget<UDrBadge>();
    Badge->Count = Count;
    Badge->bDot = bDot;
    Badge->Tone = Tone;
    Badges->AddChild(Center(Badge));
  }
  UOverlay* Inbox = WidgetTree->ConstructWidget<UOverlay>();
  UDrButton* InboxButton = MakeButton(LOCTEXT("Inbox", "받은 편지함 +1"));
  if (UOverlaySlot* S = Inbox->AddChildToOverlay(InboxButton)) S->SetPadding(FMargin(0, 6, 8, 0));
  UDrBadge* InboxBadge = WidgetTree->ConstructWidget<UDrBadge>();
  InboxBadge->Count = 1;
  if (UOverlaySlot* S = Inbox->AddChildToOverlay(InboxBadge)) { S->SetHorizontalAlignment(HAlign_Right); S->SetVerticalAlignment(VAlign_Top); }
  InboxButton->OnClicked().AddWeakLambda(InboxBadge, [InboxBadge] { InboxBadge->SetCount(InboxBadge->Count + 1); });
  Badges->AddChild(Inbox);
  Add(Section(LOCTEXT("BadgeTitle", "배지(UDrBadge) · 숫자·99+·점, 색 6종. 오른쪽 버튼을 누르면 +1"), Badges));

  // 진행 막대 + 진행 링: 한 버튼으로 같이 25%씩 채운다.
  UVerticalBox* Progress = WidgetTree->ConstructWidget<UVerticalBox>();
  auto BarLine = [&](float Percent, FName Fill, bool bMarquee, const FText& Caption) {
    UHorizontalBox* Line = WidgetTree->ConstructWidget<UHorizontalBox>();
    UDrProgressBar* Bar = WidgetTree->ConstructWidget<UDrProgressBar>();
    Bar->FillToken = Fill;
    Bar->SetPercent(Percent);
    Bar->SetIsMarquee(bMarquee);
    USizeBox* Width = WidgetTree->ConstructWidget<USizeBox>();
    Width->SetWidthOverride(360.f);
    Width->AddChild(Bar);
    if (UHorizontalBoxSlot* S = Line->AddChildToHorizontalBox(Width)) S->SetVerticalAlignment(VAlign_Center);
    if (UHorizontalBoxSlot* S = Line->AddChildToHorizontalBox(MakeText(Caption, TEXT("caption"), TEXT("ink-muted")))) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(12, 0, 0, 0)); }
    if (UVerticalBoxSlot* S = Progress->AddChildToVerticalBox(Line)) S->SetPadding(FMargin(0, 0, 0, 10));
    return Bar;
  };
  UDrProgressBar* LiveBar = BarLine(.25f, TEXT("accent"), false, LOCTEXT("BarLive", "아래 버튼으로 채움"));
  BarLine(1.f, TEXT("success"), false, LOCTEXT("BarDone", "완료(success)"));
  BarLine(.7f, TEXT("danger"), false, LOCTEXT("BarDanger", "위험(danger)"));
  BarLine(0.f, TEXT("accent"), true, LOCTEXT("BarMarquee", "끝없는 진행(SetIsMarquee)"));
  UWrapBox* RingRow = MakeRow();
  UDrProgressRing* LiveRing = WidgetTree->ConstructWidget<UDrProgressRing>();
  LiveRing->Percent = .25f;
  RingRow->AddChild(LiveRing);
  for (const auto& [Percent, Size, Fill] : TArray<TTuple<float, float, FName>>{{.75f, 40.f, TEXT("success")}, {.4f, 24.f, TEXT("warning")}, {.9f, 56.f, TEXT("accent")}}) {
    UDrProgressRing* Ring = WidgetTree->ConstructWidget<UDrProgressRing>();
    Ring->Percent = Percent;
    Ring->RingSize = Size;
    Ring->FillToken = Fill;
    RingRow->AddChild(Center(Ring));
  }
  UDrProgressRing* Spin = WidgetTree->ConstructWidget<UDrProgressRing>();
  Spin->bIndeterminate = true;
  RingRow->AddChild(Spin);
  UDrButton* Advance = MakeButton(LOCTEXT("Advance", "진행 +25%"));
  Advance->OnClicked().AddWeakLambda(this, [LiveBar, LiveRing] {
    const float Next = LiveRing->Percent >= .999f ? 0.f : LiveRing->Percent + .25f;
    LiveBar->SetPercent(Next);
    LiveRing->SetPercent(Next);
  });
  RingRow->AddChild(Center(Advance));
  if (UVerticalBoxSlot* S = Progress->AddChildToVerticalBox(RingRow)) S->SetPadding(FMargin(0, 6, 0, 0));
  Add(Section(LOCTEXT("ProgressTitle", "진행 막대(UDrProgressBar) · 진행 링(UDrProgressRing). 첫 막대와 첫 링은 버튼으로 함께 채움, 마지막 링은 끝없는 진행"), Progress));

  // 스켈레톤: 목록 행 하나를 불러오는 모양.
  UHorizontalBox* Skeleton = WidgetTree->ConstructWidget<UHorizontalBox>();
  UDrSkeleton* Avatar = WidgetTree->ConstructWidget<UDrSkeleton>();
  Avatar->BlockSize = FVector2D(40.f);
  Avatar->RadiusToken = TEXT("radius-pill");
  if (UHorizontalBoxSlot* S = Skeleton->AddChildToHorizontalBox(Avatar)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(0, 0, 12, 0)); }
  UVerticalBox* Lines = WidgetTree->ConstructWidget<UVerticalBox>();
  for (const float Width : {220.f, 140.f}) {
    UDrSkeleton* Line = WidgetTree->ConstructWidget<UDrSkeleton>();
    Line->BlockSize = FVector2D(Width, 12.f);
    if (UVerticalBoxSlot* S = Lines->AddChildToVerticalBox(Line)) S->SetPadding(FMargin(0, 3));
  }
  if (UHorizontalBoxSlot* S = Skeleton->AddChildToHorizontalBox(Lines)) S->SetVerticalAlignment(VAlign_Center);
  Add(Section(LOCTEXT("SkeletonTitle", "스켈레톤(UDrSkeleton) · 천천히 밝아졌다 어두워짐. 움직임 줄이기면 멈춤"), Skeleton));

  // 스피너: 크기·색.
  UWrapBox* Spinners = MakeRow();
  for (const auto& [Radius, Color] : TArray<TPair<float, FName>>{{6.f, TEXT("ink")}, {8.f, TEXT("ink-muted")}, {12.f, TEXT("accent")}}) {
    UDrSpinner* Spinner = WidgetTree->ConstructWidget<UDrSpinner>();
    Spinner->SetRadius(Radius);
    Spinner->ColorToken = Color;
    Spinners->AddChild(Center(Spinner));
  }
  Add(Section(LOCTEXT("SpinnerTitle", "스피너(UDrSpinner) · 엔진 UCircularThrobber를 토큰 색으로. 버튼 로딩도 이것을 쓴다"), Spinners));
  return Page;
}

UWidget* UDrGlassGallery::BuildNoticePage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };
  auto MakeRow = [this] { UWrapBox* Row = WidgetTree->ConstructWidget<UWrapBox>(); Row->SetInnerSlotPadding(FVector2D(12, 12)); return Row; };
  const TArray<TPair<EDrNoticeTone, FText>> Tones = {
    {EDrNoticeTone::Info, LOCTEXT("ToastInfo", "새 버전을 받을 수 있어요")}, {EDrNoticeTone::Success, LOCTEXT("ToastSuccess", "저장했어요")},
    {EDrNoticeTone::Warning, LOCTEXT("ToastWarning", "연결이 불안정해요")}, {EDrNoticeTone::Danger, LOCTEXT("ToastDanger", "보내지 못했어요")}};

  // 토스트 견본(사라지지 않게 0초) + 직접 띄우기(화면 위 가운데 쌓개).
  UVerticalBox* ToastDemo = WidgetTree->ConstructWidget<UVerticalBox>();
  UWrapBox* Samples = MakeRow();
  for (const auto& [Tone, Message] : Tones) {
    UDrToast* Toast = WidgetTree->ConstructWidget<UDrToast>();
    Toast->SetContent(Message, Tone);
    Toast->Enter(0.f);
    Samples->AddChild(Toast);
  }
  if (UVerticalBoxSlot* S = ToastDemo->AddChildToVerticalBox(Samples)) S->SetPadding(FMargin(0, 0, 0, 16));
  UWrapBox* Pushers = MakeRow();
  for (const auto& [Tone, Message] : Tones) {
    UDrButton* Push = MakeButton(Message);
    const EDrNoticeTone PushTone = Tone;
    const FText PushMessage = Message;
    Push->OnClicked().AddWeakLambda(this, [this, PushTone, PushMessage] { if (Toasts) Toasts->Push(PushMessage, PushTone); });
    Pushers->AddChild(Push);
  }
  ToastDemo->AddChildToVerticalBox(Pushers);
  Add(Section(LOCTEXT("ToastTitle", "토스트(UDrToast, UDrToastStack) · 위는 견본, 버튼은 화면 위에 3초 띄움. 3개를 넘으면 오래된 것부터 물러남"), ToastDemo));

  // 스낵바: 견본(누르면 물러났다 다시 뜸) + 직접 띄우기(화면 아래 가운데).
  UVerticalBox* SnackDemo = WidgetTree->ConstructWidget<UVerticalBox>();
  SampleSnackbar = WidgetTree->ConstructWidget<UDrSnackbar>();
  SampleSnackbar->Show(LOCTEXT("SnackSample", "메일 1개를 보관했어요"), LOCTEXT("Undo", "되돌리기"), 0.f);
  SampleSnackbar->OnAction.AddUniqueDynamic(this, &ThisClass::HandleSampleSnackbar);
  if (UVerticalBoxSlot* S = SnackDemo->AddChildToVerticalBox(SampleSnackbar)) { S->SetHorizontalAlignment(HAlign_Left); S->SetPadding(FMargin(0, 0, 0, 16)); }
  UWrapBox* SnackButtons = MakeRow();
  UDrButton* Delete = MakeButton(LOCTEXT("SnackDelete", "삭제하기(되돌리기 4초)"));
  Delete->OnClicked().AddWeakLambda(this, [this] { if (Snackbar) Snackbar->Show(LOCTEXT("SnackDeleted", "메일 1개를 삭제했어요"), LOCTEXT("Undo", "되돌리기")); });
  SnackButtons->AddChild(Delete);
  UDrButton* Burst = MakeButton(LOCTEXT("SnackBurst", "연속 3개(차례대로)"));
  Burst->OnClicked().AddWeakLambda(this, [this] {
    if (!Snackbar) return;
    for (int32 I = 1; I <= 3; ++I) Snackbar->Show(FText::Format(LOCTEXT("SnackQueued", "{0}번째 알림(행동 없음, 2초)"), I), FText::GetEmpty(), 2.f);
  });
  SnackButtons->AddChild(Burst);
  SnackDemo->AddChildToVerticalBox(SnackButtons);
  Add(Section(LOCTEXT("SnackTitle", "스낵바(UDrSnackbar) · 한 번에 하나, 나머지는 차례. 마우스를 올리면 시간이 멈춤"), SnackDemo));

  // 확인 대화상자·UI 흐름: 로컬 플레이어마다 화면 층(게임·메뉴·모달·알림)이 자동으로 생기고, 이 버튼들은 그 층을 쓴다.
  UWrapBox* FlowButtons = MakeRow();
  struct FFlowDemo { FText Label; TFunction<void(UDrUIFlowSubsystem*)> Run; };
  const FFlowDemo FlowDemos[] = {
    {LOCTEXT("FlowConfirm", "확인 대화상자"), [](UDrUIFlowSubsystem* Flow) {
       Flow->ShowConfirm(LOCTEXT("ConfirmSaveTitle", "변경 사항을 저장할까요?"), LOCTEXT("ConfirmSaveBody", "저장하지 않으면 이번 세션에서 바꾼 설정이 사라집니다."), LOCTEXT("ConfirmSave", "저장"), LOCTEXT("ConfirmLater", "나중에"), false,
         [Flow](bool bOk) { Flow->ShowToast(bOk ? LOCTEXT("Saved2", "저장했어요") : LOCTEXT("NotSaved", "저장하지 않았어요"), bOk ? EDrNoticeTone::Success : EDrNoticeTone::Info); });
     }},
    {LOCTEXT("FlowDanger", "삭제 확인(파괴적)"), [](UDrUIFlowSubsystem* Flow) {
       Flow->ShowConfirm(LOCTEXT("ConfirmDelTitle", "슬롯 2를 삭제할까요?"), LOCTEXT("ConfirmDelBody", "삭제한 저장 데이터는 되돌릴 수 없어요. 첫 포커스는 '취소'에 있습니다."), LOCTEXT("ConfirmDel", "삭제"), FText::GetEmpty(), true,
         [Flow](bool bOk) { if (bOk) Flow->ShowToast(LOCTEXT("Deleted2", "슬롯 2를 삭제했어요"), EDrNoticeTone::Danger); });
     }},
    {LOCTEXT("FlowMenu", "메뉴 층 열기"), [](UDrUIFlowSubsystem* Flow) { Flow->OpenMenu(UDrGlassDemoMenu::StaticClass()); }},
    {LOCTEXT("FlowToast", "알림 층 토스트"), [](UDrUIFlowSubsystem* Flow) { Flow->ShowToast(LOCTEXT("FlowToastMsg", "화면 층의 알림 층에서 떴어요"), EDrNoticeTone::Info); }}};
  for (const FFlowDemo& Demo : FlowDemos) {
    UDrButton* Button = MakeButton(Demo.Label);
    const TFunction<void(UDrUIFlowSubsystem*)> Run = Demo.Run;
    Button->OnClicked().AddWeakLambda(this, [this, Run] { if (UDrUIFlowSubsystem* Flow = UDrUIFlowSubsystem::Get(this)) Run(Flow); });
    FlowButtons->AddChild(Button);
  }
  Add(Section(LOCTEXT("FlowTitle", "확인 대화상자(UDrConfirmDialog) · UI 흐름(UDrUIFlowSubsystem)과 화면 층(UDrUIRootLayout: 게임·메뉴·모달·알림)"), FlowButtons));
  Page->AddChildToVerticalBox(MakeText(LOCTEXT("NoticeNote", "대화상자는 모달 층에 뜨고 뒤로(Esc·패드 B)는 취소. 파괴적 확인은 첫 포커스가 취소. 움직임 줄이기를 켜면 바로 나타나고 바로 사라진다."), TEXT("caption"), TEXT("ink-muted")));
  return Page;
}

UWidget* UDrGlassGallery::BuildInputPage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };
  auto MakeRow = [this] { UWrapBox* Row = WidgetTree->ConstructWidget<UWrapBox>(); Row->SetInnerSlotPadding(FVector2D(24, 16)); return Row; };
  auto Sized = [this](UWidget* W, float Width) { USizeBox* Box = WidgetTree->ConstructWidget<USizeBox>(); Box->SetWidthOverride(Width); Box->AddChild(W); return Box; };

  // 텍스트 필드: 안내·비밀번호·글자 수·오류·비활성. 닉네임은 Enter로 확정하면 2자 미만일 때 오류.
  UWrapBox* Fields = MakeRow();
  auto Field = [&](const FText& Label, const FText& Hint, const FText& Helper) {
    UDrTextField* F = WidgetTree->ConstructWidget<UDrTextField>();
    F->Label = Label; F->Hint = Hint; F->Helper = Helper;
    Fields->AddChild(Sized(F, 260.f));
    return F;
  };
  NicknameField = Field(LOCTEXT("Nickname", "닉네임"), LOCTEXT("NicknameHint", "2~12자"), LOCTEXT("NicknameHelper", "Enter로 확정(2자 미만이면 오류)"));
  NicknameField->MaxLength = 12;
  NicknameField->OnTextCommitted.AddUniqueDynamic(this, &ThisClass::HandleNicknameCommitted);
  Field(LOCTEXT("Password", "비밀번호"), LOCTEXT("PasswordHint", "8자 이상"), FText::GetEmpty())->bPassword = true;
  UDrTextField* Errored = Field(LOCTEXT("Email", "이메일"), FText::GetEmpty(), FText::GetEmpty());
  Errored->SetText(LOCTEXT("EmailValue", "player@"));
  Errored->SetError(LOCTEXT("EmailError", "이메일 형식이 아니에요"));
  Field(LOCTEXT("ServerName", "서버"), LOCTEXT("ServerHint", "자동 선택됨"), LOCTEXT("ServerHelper", "비활성"))->SetIsEnabled(false);
  Add(Section(LOCTEXT("FieldTitle", "텍스트 필드(UDrTextField) · 엔진 UEditableText + 라벨·안내·글자 수·오류"), Fields));

  // 드롭다운: 직접 열기(자리표시·고른 값) + 비활성 + 목록 견본(UDrDropdownMenu를 그대로 놓음).
  const TArray<FText> Regions = {LOCTEXT("Seoul", "서울"), LOCTEXT("Tokyo", "도쿄"), LOCTEXT("Singapore", "싱가포르"), LOCTEXT("Frankfurt", "프랑크푸르트")};
  UWrapBox* Dropdowns = MakeRow();
  for (const auto& [Selected, bEnabled] : TArray<TPair<int32, bool>>{{INDEX_NONE, true}, {1, true}, {2, false}}) {
    UDrDropdown* Dropdown = WidgetTree->ConstructWidget<UDrDropdown>();
    Dropdown->Placeholder = LOCTEXT("RegionPlaceholder", "지역 선택");
    Dropdown->SetOptions(Regions);
    Dropdown->SetSelectedIndex(Selected);
    Dropdown->SetIsEnabled(bEnabled);
    Dropdowns->AddChild(Sized(Dropdown, 200.f));
  }
  // 목록 견본은 아래 줄에 따로(같은 줄이면 드롭다운이 목록 높이만큼 늘어난다).
  UVerticalBox* DropdownDemo = WidgetTree->ConstructWidget<UVerticalBox>();
  if (UVerticalBoxSlot* S = DropdownDemo->AddChildToVerticalBox(Dropdowns)) S->SetPadding(FMargin(0, 0, 0, 16));
  UDrDropdownMenu* MenuSample = WidgetTree->ConstructWidget<UDrDropdownMenu>();
  MenuSample->SetOptions(Regions, 1, 200.f);
  if (UVerticalBoxSlot* S = DropdownDemo->AddChildToVerticalBox(MenuSample)) S->SetHorizontalAlignment(HAlign_Left);
  Add(Section(LOCTEXT("DropdownTitle", "드롭다운(UDrDropdown, UDrDropdownMenu, UDrDropdownItem) · 누르면 아래에 목록. 아래는 열린 목록 견본"), DropdownDemo));

  // 수평 선택기: 감쌈(끝에서 처음으로) / 멈춤(끝 화살표 흐림) / 비활성.
  UWrapBox* Selectors = MakeRow();
  struct FSelectorDemo { TArray<FText> Options; int32 Selected; bool bWrapAround, bEnabled; };
  const FSelectorDemo SelectorList[] = {
    {{LOCTEXT("Easy", "쉬움"), LOCTEXT("Normal", "보통"), LOCTEXT("Hard", "어려움"), LOCTEXT("Nightmare", "악몽")}, 1, true, true},
    {{LOCTEXT("QLow", "낮음"), LOCTEXT("QMid", "중간"), LOCTEXT("QHigh", "높음"), LOCTEXT("QEpic", "최고")}, 3, false, true},
    {{LOCTEXT("Off", "끔"), LOCTEXT("On", "켬")}, 0, true, false}};
  for (const FSelectorDemo& Demo : SelectorList) {
    UDrHorizontalSelector* Selector = WidgetTree->ConstructWidget<UDrHorizontalSelector>();
    Selector->bWrap = Demo.bWrapAround;
    Selector->SetOptions(Demo.Options);
    Selector->SetSelectedIndex(Demo.Selected);
    Selector->SetIsEnabled(Demo.bEnabled);
    Selectors->AddChild(Selector);
  }
  Add(Section(LOCTEXT("SelectorTitle", "수평 선택기(UDrHorizontalSelector) · 패드·키보드 좌우, 마우스는 왼쪽 절반 이전·오른쪽 절반 다음. 두 번째는 끝에서 멈춤"), Selectors));
  return Page;
}

void UDrGlassGallery::HandleNicknameCommitted(const FText& Text) {
  if (NicknameField && Text.ToString().TrimStartAndEnd().Len() < 2) NicknameField->SetError(LOCTEXT("NicknameError", "2자 이상 입력하세요"));
}

UWidget* UDrGlassGallery::BuildGamePage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };

  // 홀드 버튼: 변형·시간별. 다 차면 성공 표시.
  UWrapBox* Holds = WidgetTree->ConstructWidget<UWrapBox>();
  Holds->SetInnerSlotPadding(FVector2D(12, 12));
  struct FHoldDemo { FText Label; EDrButtonVariant Variant; float Seconds; FText Done; bool bEnabled; };
  const FHoldDemo HoldList[] = {
    {LOCTEXT("HoldDelete", "길게 눌러 삭제(1초)"), EDrButtonVariant::Destructive, 1.f, LOCTEXT("HoldDeleted", "✓ 삭제했어요"), true},
    {LOCTEXT("HoldBuy", "길게 눌러 구매(0.6초)"), EDrButtonVariant::Primary, .6f, LOCTEXT("HoldBought", "✓ 구매했어요"), true},
    {LOCTEXT("HoldSkip", "길게 눌러 건너뛰기(2초)"), EDrButtonVariant::Secondary, 2.f, LOCTEXT("HoldSkipped", "✓ 건너뛰었어요"), true},
    {LOCTEXT("HoldDisabled", "비활성"), EDrButtonVariant::Secondary, 1.f, FText::GetEmpty(), false}};
  for (const FHoldDemo& Demo : HoldList) {
    UDrHoldButton* Hold = WidgetTree->ConstructWidget<UDrHoldButton>();
    Hold->Label = Demo.Label;
    Hold->Variant = Demo.Variant;
    Hold->SetHoldSeconds(Demo.Seconds);
    Hold->SetIsEnabled(Demo.bEnabled);
    const FText Done = Demo.Done;
    Hold->OnClicked().AddWeakLambda(Hold, [Hold, Done] { Hold->ShowSuccess(Done); });
    Holds->AddChild(Hold);
  }
  Add(Section(LOCTEXT("HoldTitle", "홀드 버튼(UDrHoldButton) · 누르고 있으면 차오르고 다 차면 실행. 중간에 떼면 되감김(CommonUI 길게 누르기)"), Holds));

  // 파이 메뉴: 고르면 토스트, Esc·B는 취소 토스트.
  UHorizontalBox* RadialRow = WidgetTree->ConstructWidget<UHorizontalBox>();
  RadialDemo = WidgetTree->ConstructWidget<UDrRadialMenu>();
  RadialDemo->Hint = LOCTEXT("RadialHint", "방향을 고르세요");
  RadialDemo->SetItems({LOCTEXT("RAttack", "공격"), LOCTEXT("RDefend", "방어"), LOCTEXT("RPotion", "물약"), LOCTEXT("RMap", "지도"), LOCTEXT("RPing", "핑"), LOCTEXT("REmote", "감정")});
  RadialDemo->SetHighlighted(1);
  RadialDemo->OnItemSelected.AddUniqueDynamic(this, &ThisClass::HandleRadialSelected);
  RadialDemo->OnCancelled.AddUniqueDynamic(this, &ThisClass::HandleRadialCancelled);
  RadialRow->AddChildToHorizontalBox(RadialDemo);
  if (UHorizontalBoxSlot* S = RadialRow->AddChildToHorizontalBox(MakeText(LOCTEXT("RadialNote", "마우스: 가운데에서 본 방향으로 가리키고 왼쪽 버튼을 떼면 확정.\n패드: 스틱으로 가리키고 A로 확정, B로 취소.\n키보드: 메뉴를 한 번 누른 뒤 화살표로 옮기고 Enter, Esc로 취소."), TEXT("body"), TEXT("ink-muted"))))
  { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(32, 0, 0, 0)); }
  Add(Section(LOCTEXT("RadialTitle", "파이 메뉴(UDrRadialMenu) · 방향으로 빨리 고르기. 강조가 칸 사이를 미끄러진다"), RadialRow));

  // 쿨다운: 아이콘 칩 위에 겹침. 첫 칸은 버튼으로 3초, 나머지는 긴 견본(진행 중).
  UHorizontalBox* Cooldowns = WidgetTree->ConstructWidget<UHorizontalBox>();
  auto SkillTile = [this](EDrGlyphShape Shape) {
    UOverlay* Tile = WidgetTree->ConstructWidget<UOverlay>();
    UDrSurface* Chip = WidgetTree->ConstructWidget<UDrSurface>();
    Chip->FillToken = TEXT("accent"); Chip->FillStrongToken = NAME_None; Chip->BackdropToken = NAME_None; Chip->StrokeToken = NAME_None;
    Chip->RadiusToken = TEXT("radius-md"); Chip->PaddingToken = NAME_None;
    Chip->SetHorizontalAlignment(HAlign_Center); Chip->SetVerticalAlignment(VAlign_Center);
    UDrGlyph* Glyph = WidgetTree->ConstructWidget<UDrGlyph>();
    Glyph->Shape = Shape; Glyph->GlyphSize = 28.f; Glyph->ColorToken = TEXT("on-accent");
    Chip->SetContent(Glyph);
    USizeBox* Size = WidgetTree->ConstructWidget<USizeBox>();
    Size->SetWidthOverride(56.f); Size->SetHeightOverride(56.f);
    Size->AddChild(Chip);
    Tile->AddChildToOverlay(Size);
    UDrCooldown* Cooldown = WidgetTree->ConstructWidget<UDrCooldown>();
    if (UOverlaySlot* S = Tile->AddChildToOverlay(Cooldown)) { S->SetHorizontalAlignment(HAlign_Fill); S->SetVerticalAlignment(VAlign_Fill); }
    return TPair<UWidget*, UDrCooldown*>(Tile, Cooldown);
  };
  const auto [LiveTile, LiveCooldown] = SkillTile(EDrGlyphShape::Plus);
  if (UHorizontalBoxSlot* S = Cooldowns->AddChildToHorizontalBox(LiveTile)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(0, 0, 16, 0)); }
  for (const auto& [Shape, Remaining, Total] : TArray<TTuple<EDrGlyphShape, float, float>>{{EDrGlyphShape::Check, 45.f, 60.f}, {EDrGlyphShape::Close, 30.f, 60.f}, {EDrGlyphShape::Alert, 8.f, 60.f}}) {
    const auto [Tile, Cooldown] = SkillTile(Shape);
    Cooldown->SetRemaining(Remaining, Total);
    if (UHorizontalBoxSlot* S = Cooldowns->AddChildToHorizontalBox(Tile)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(0, 0, 16, 0)); }
  }
  UDrButton* UseSkill = MakeButton(LOCTEXT("UseSkill", "스킬 사용(3초)"));
  UDrCooldown* LiveCooldownPtr = LiveCooldown;
  UseSkill->OnClicked().AddWeakLambda(LiveCooldownPtr, [LiveCooldownPtr] { if (!LiveCooldownPtr->IsCoolingDown()) LiveCooldownPtr->StartCooldown(3.f); });
  if (UHorizontalBoxSlot* S = Cooldowns->AddChildToHorizontalBox(UseSkill)) S->SetVerticalAlignment(VAlign_Center);
  Add(Section(LOCTEXT("CooldownTitle", "쿨다운 표시(UDrCooldown) · 어두운 막이 12시부터 시계 방향으로 걷히고 남은 시간 표시, 끝나면 테두리 반짝임"), Cooldowns));

  // 알림 피드: 견본 줄(사라지지 않음) + 버튼으로 추가. 같은 글이 연달아 오면 ×N으로 합침.
  UHorizontalBox* FeedDemo = WidgetTree->ConstructWidget<UHorizontalBox>();
  UDrFeed* Feed = WidgetTree->ConstructWidget<UDrFeed>();
  Feed->Push(LOCTEXT("FeedGold", "골드 +120"), EDrNoticeTone::Success, 0.f);
  for (int32 I = 0; I < 3; ++I) Feed->Push(LOCTEXT("FeedOre", "철광석 획득"), EDrNoticeTone::Info, 0.f);
  Feed->Push(LOCTEXT("FeedFull", "가방이 거의 찼어요"), EDrNoticeTone::Warning, 0.f);
  USizeBox* FeedSize = WidgetTree->ConstructWidget<USizeBox>();
  FeedSize->SetWidthOverride(280.f);
  FeedSize->SetMinDesiredHeight(170.f);
  FeedSize->AddChild(Feed);
  FeedDemo->AddChildToHorizontalBox(FeedSize);
  UVerticalBox* FeedButtons = WidgetTree->ConstructWidget<UVerticalBox>();
  for (const auto& [Message, Tone] : TArray<TPair<FText, EDrNoticeTone>>{{LOCTEXT("FeedOre", "철광석 획득"), EDrNoticeTone::Info}, {LOCTEXT("FeedLevel", "레벨 업!"), EDrNoticeTone::Success}, {LOCTEXT("FeedHit", "방어구 내구도 낮음"), EDrNoticeTone::Danger}}) {
    UDrButton* PushButton = MakeButton(Message, EDrButtonVariant::Ghost);
    const FText PushMessage = Message;
    const EDrNoticeTone PushTone = Tone;
    PushButton->OnClicked().AddWeakLambda(Feed, [Feed, PushMessage, PushTone] { Feed->Push(PushMessage, PushTone); });
    if (UVerticalBoxSlot* S = FeedButtons->AddChildToVerticalBox(PushButton)) { S->SetHorizontalAlignment(HAlign_Left); S->SetPadding(FMargin(0, 0, 0, 6)); }
  }
  if (UHorizontalBoxSlot* S = FeedDemo->AddChildToHorizontalBox(FeedButtons)) { S->SetVerticalAlignment(VAlign_Top); S->SetPadding(FMargin(32, 0, 0, 0)); }
  Add(Section(LOCTEXT("FeedTitle", "알림 피드(UDrFeed, UDrFeedEntry) · 줄이 아래에 쌓였다 사라짐. 같은 글이 연달아 오면 ×N으로 합침(첫 버튼 연타)"), FeedDemo));
  return Page;
}

void UDrGlassGallery::HandleRadialSelected(int32 Index) {
  if (Toasts && RadialDemo && RadialDemo->Items.IsValidIndex(Index))
    Toasts->Push(FText::Format(LOCTEXT("RadialPicked", "고름: {0}"), RadialDemo->Items[Index]), EDrNoticeTone::Success, 1.5f);
}

void UDrGlassGallery::ShowCarouselPage(int32 Page) {
  if (CarouselPages) CarouselPages->SetActiveWidgetIndex(Page);
  if (CarouselDots) CarouselDots->SetCurrent(Page);
}

void UDrGlassGallery::HandlePageTabSelected(FName TabId) {
  // 페이지를 고르면 카드들이 차례로 올라오며 나타난다(DrUIMotion::PlayStagger).
  for (int32 I = 0; I < PageBodies.Num(); ++I)
    if (PageId(I) == TabId && PageBodies[I]) DrUIMotion::PlayStagger(PageBodies[I]);
}

void UDrGlassGallery::HandleChipRemoved(UDrChip* Chip) {
  if (Chip) Chip->RemoveFromParent();  // 입력 칩 지우기는 쓰는 쪽이 한다
}

void UDrGlassGallery::HandleRadialCancelled() {
  if (Toasts) Toasts->Push(LOCTEXT("RadialCancelled", "파이 메뉴 취소"), EDrNoticeTone::Info, 1.5f);
}

UWidget* UDrGlassGallery::BuildNavigationPage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };

  // 툴팁: 버튼에 마우스를 올리면 뜬다(엔진 툴팁 창). 아래는 같은 툴팁을 그대로 놓은 견본.
  UVerticalBox* TooltipDemo = WidgetTree->ConstructWidget<UVerticalBox>();
  UWrapBox* Hovers = WidgetTree->ConstructWidget<UWrapBox>();
  Hovers->SetInnerSlotPadding(FVector2D(12, 12));
  struct FTipDemo { FText Label, Title, Body; };
  const FTipDemo Tips[] = {
    {LOCTEXT("TipSave", "저장"), LOCTEXT("TipSaveTitle", "저장 (Ctrl+S)"), LOCTEXT("TipSaveBody", "지금 진행을 슬롯 1에 저장합니다.")},
    {LOCTEXT("TipShort", "설명만"), FText::GetEmpty(), LOCTEXT("TipShortBody", "제목 없이 한 줄 설명")},
    {LOCTEXT("TipLong", "긴 설명"), LOCTEXT("TipLongTitle", "표면 품질"), LOCTEXT("TipLongBody", "낮음으로 바꾸면 뒤 흐림을 끄고 불투명하게 칠합니다. 저사양 기기나 글이 많은 화면에서 글자 대비를 지키려고 씁니다.")}};
  UWrapBox* Samples = WidgetTree->ConstructWidget<UWrapBox>();
  Samples->SetInnerSlotPadding(FVector2D(16, 12));
  for (const FTipDemo& Tip : Tips) {
    UDrButton* Button = MakeButton(Tip.Label);
    UDrTooltip::Attach(this, Button, Tip.Title, Tip.Body);
    Hovers->AddChild(Button);
    UDrTooltip* Sample = WidgetTree->ConstructWidget<UDrTooltip>();
    Sample->SetContent(Tip.Title, Tip.Body);
    if (UWrapBoxSlot* S = Cast<UWrapBoxSlot>(Samples->AddChild(Sample))) S->SetVerticalAlignment(VAlign_Top);  // 줄 높이만큼 늘어나지 않게
  }
  if (UVerticalBoxSlot* S = TooltipDemo->AddChildToVerticalBox(Hovers)) S->SetPadding(FMargin(0, 0, 0, 16));
  TooltipDemo->AddChildToVerticalBox(Samples);
  Add(Section(LOCTEXT("TooltipTitle", "툴팁(UDrTooltip) · 버튼에 마우스를 올려 보기. 아래는 견본(제목+설명, 설명만, 긴 글 줄바꿈)"), TooltipDemo));

  // 목록 행: 스크롤 상자 + 버튼 묶음(하나만 선택) + 목록 밖 단독 행(비활성).
  UHorizontalBox* ListDemo = WidgetTree->ConstructWidget<UHorizontalBox>();
  UScrollBox* ListScroll = WidgetTree->ConstructWidget<UScrollBox>();
  UCommonButtonGroupBase* RowGroup = NewObject<UCommonButtonGroupBase>(this);
  RowGroup->SetSelectionRequired(true);
  RadioGroups.Add(RowGroup);  // 위젯이 아니라 따로 붙잡아 둔다
  struct FRowDemo { FText Title, Subtitle, Trailing; };
  const FRowDemo Rows[] = {
    {LOCTEXT("Slot1", "슬롯 1 · 북쪽 숲"), LOCTEXT("Slot1Sub", "레벨 12 · 플레이 3시간 20분"), LOCTEXT("Slot1Time", "방금")},
    {LOCTEXT("Slot2", "슬롯 2 · 폐광"), LOCTEXT("Slot2Sub", "레벨 9 · 플레이 2시간 5분"), LOCTEXT("Slot2Time", "어제")},
    {LOCTEXT("Slot3", "슬롯 3 · 성채"), LOCTEXT("Slot3Sub", "레벨 21 · 플레이 11시간"), LOCTEXT("Slot3Time", "3일 전")},
    {LOCTEXT("Slot4", "새 게임"), FText::GetEmpty(), FText::GetEmpty()}};
  for (const FRowDemo& Row : Rows) {
    UDrListRow* ListRow = WidgetTree->ConstructWidget<UDrListRow>();
    ListRow->SetContent(Row.Title, Row.Subtitle, Row.Trailing);
    ListRow->SetIsSelectable(true);
    RowGroup->AddWidget(ListRow);
    if (UScrollBoxSlot* S = Cast<UScrollBoxSlot>(ListScroll->AddChild(ListRow))) S->SetPadding(FMargin(0, 0, 0, 2));
  }
  RowGroup->SelectButtonAtIndex(0, false);
  USizeBox* ListSize = WidgetTree->ConstructWidget<USizeBox>();
  ListSize->SetWidthOverride(420.f);
  ListSize->AddChild(ListScroll);
  ListDemo->AddChildToHorizontalBox(ListSize);
  UDrListRow* Lone = WidgetTree->ConstructWidget<UDrListRow>();
  Lone->SetContent(LOCTEXT("LoneRow", "클라우드 저장"), LOCTEXT("LoneRowSub", "로그인 후 사용 가능(비활성)"), FText::GetEmpty());
  Lone->SetIsEnabled(false);
  USizeBox* LoneSize = WidgetTree->ConstructWidget<USizeBox>();
  LoneSize->SetWidthOverride(320.f);
  LoneSize->AddChild(Lone);
  if (UHorizontalBoxSlot* S = ListDemo->AddChildToHorizontalBox(LoneSize)) { S->SetVerticalAlignment(VAlign_Top); S->SetPadding(FMargin(32, 0, 0, 0)); }
  Add(Section(LOCTEXT("ListTitle", "목록 행(UDrListRow) · 호버 렌즈, 선택(accent-soft), 패드·화살표로 이동. 긴 목록은 UCommonListView 항목(위젯 블루프린트 부모)으로. 오른쪽은 비활성"), ListDemo));

  // 페이지 인디케이터: 넘기는 카드 + 이전·다음 버튼, 점을 눌러도 이동.
  UVerticalBox* Carousel = WidgetTree->ConstructWidget<UVerticalBox>();
  CarouselPages = WidgetTree->ConstructWidget<UWidgetSwitcher>();
  for (const FText& Body : {LOCTEXT("Card1", "1 · 환영합니다"), LOCTEXT("Card2", "2 · 조작법"), LOCTEXT("Card3", "3 · 저장과 불러오기"), LOCTEXT("Card4", "4 · 설정"), LOCTEXT("Card5", "5 · 시작하기")}) {
    UDrSurface* Card = WidgetTree->ConstructWidget<UDrSurface>();
    Card->FillToken = TEXT("hairline"); Card->FillStrongToken = NAME_None; Card->BackdropToken = NAME_None; Card->StrokeToken = NAME_None;
    Card->RadiusToken = TEXT("radius-lg"); Card->PaddingToken = TEXT("space-6");
    Card->SetContent(MakeText(Body, TEXT("title")));
    CarouselPages->AddChild(Card);
  }
  USizeBox* CardSize = WidgetTree->ConstructWidget<USizeBox>();
  CardSize->SetWidthOverride(420.f);
  CardSize->SetHeightOverride(96.f);
  CardSize->AddChild(CarouselPages);
  if (UVerticalBoxSlot* S = Carousel->AddChildToVerticalBox(CardSize)) { S->SetHorizontalAlignment(HAlign_Left); S->SetPadding(FMargin(0, 0, 0, 12)); }
  UHorizontalBox* Controls = WidgetTree->ConstructWidget<UHorizontalBox>();
  UDrButton* Prev = MakeButton(LOCTEXT("PrevPage", "이전"), EDrButtonVariant::Ghost);
  CarouselDots = WidgetTree->ConstructWidget<UDrPageIndicator>();
  CarouselDots->PageCount = 5;
  CarouselDots->OnPageClicked.AddUniqueDynamic(this, &ThisClass::ShowCarouselPage);
  UDrButton* NextButton = MakeButton(LOCTEXT("NextPage", "다음"), EDrButtonVariant::Ghost);
  Prev->OnClicked().AddWeakLambda(this, [this] { if (CarouselDots) ShowCarouselPage(FMath::Max(0, CarouselDots->Current - 1)); });
  NextButton->OnClicked().AddWeakLambda(this, [this] { if (CarouselDots) ShowCarouselPage(FMath::Min(CarouselDots->PageCount - 1, CarouselDots->Current + 1)); });
  Controls->AddChildToHorizontalBox(Prev);
  if (UHorizontalBoxSlot* S = Controls->AddChildToHorizontalBox(CarouselDots)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(16, 0)); }
  Controls->AddChildToHorizontalBox(NextButton);
  Carousel->AddChildToVerticalBox(Controls);
  ShowCarouselPage(2);
  Add(Section(LOCTEXT("PageDotsTitle", "페이지 인디케이터(UDrPageIndicator) · 지금 점이 알약으로 늘어나 옆으로 미끄러짐. 점을 눌러도 이동"), Carousel));

  // 버튼 프롬프트: 키보드 줄·패드 줄(고정), 자동 줄(마지막 입력 장치를 따름). 상호작용은 길게 누르기 진행 60%.
  UVerticalBox* Prompts = WidgetTree->ConstructWidget<UVerticalBox>();
  struct FPromptDemo { FKey Keyboard, Gamepad; FText Label; float Hold; };
  const FPromptDemo PromptList[] = {
    {EKeys::Enter, EKeys::Gamepad_FaceButton_Bottom, LOCTEXT("PromptConfirm", "확인"), 0.f},
    {EKeys::Escape, EKeys::Gamepad_FaceButton_Right, LOCTEXT("PromptBack", "뒤로"), 0.f},
    {EKeys::E, EKeys::Gamepad_FaceButton_Left, LOCTEXT("PromptInteract", "길게 눌러 열기"), .6f},
    {EKeys::Tab, EKeys::Gamepad_RightShoulder, LOCTEXT("PromptNextTab", "다음 탭"), 0.f},
    {EKeys::SpaceBar, EKeys::Gamepad_LeftTrigger, LOCTEXT("PromptAim", "조준"), 0.f}};
  for (const auto& [DeviceMode, Caption] : TArray<TPair<EDrPromptDevice, FText>>{
         {EDrPromptDevice::Keyboard, LOCTEXT("PromptRowKeyboard", "키보드")}, {EDrPromptDevice::Gamepad, LOCTEXT("PromptRowGamepad", "패드")},
         {EDrPromptDevice::Auto, LOCTEXT("PromptRowAuto", "자동(마지막 입력)")}}) {
    UHorizontalBox* Line = WidgetTree->ConstructWidget<UHorizontalBox>();
    USizeBox* CaptionBox = WidgetTree->ConstructWidget<USizeBox>();
    CaptionBox->SetWidthOverride(120.f);
    CaptionBox->AddChild(MakeText(Caption, TEXT("caption"), TEXT("ink-muted")));
    if (UHorizontalBoxSlot* S = Line->AddChildToHorizontalBox(CaptionBox)) S->SetVerticalAlignment(VAlign_Center);
    for (const FPromptDemo& Demo : PromptList) {
      UDrButtonPrompt* Prompt = WidgetTree->ConstructWidget<UDrButtonPrompt>();
      Prompt->SetKeys(Demo.Keyboard, Demo.Gamepad, Demo.Label);
      Prompt->SetDevice(DeviceMode);
      Prompt->SetHoldProgress(Demo.Hold);
      if (UHorizontalBoxSlot* S = Line->AddChildToHorizontalBox(Prompt)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(0, 0, 24, 0)); }
    }
    if (UVerticalBoxSlot* S = Prompts->AddChildToVerticalBox(Line)) S->SetPadding(FMargin(0, 0, 0, 10));
  }
  Add(Section(LOCTEXT("PromptTitle", "버튼 프롬프트(UDrButtonPrompt) · 키캡 칩(패드 얼굴 버튼은 원) + 행동 이름. 자동 줄은 키보드·패드를 쓰면 바뀜"), Prompts));

  // 순차 등장: 칩 8개 + 다시 재생. 페이지 탭을 바꿀 때도 카드들이 이렇게 나타난다.
  UVerticalBox* StaggerDemo = WidgetTree->ConstructWidget<UVerticalBox>();
  UWrapBox* Chips = WidgetTree->ConstructWidget<UWrapBox>();
  Chips->SetInnerSlotPadding(FVector2D(10, 10));
  for (int32 I = 1; I <= 8; ++I) {
    UDrSurface* Chip = WidgetTree->ConstructWidget<UDrSurface>();
    Chip->FillToken = TEXT("accent-soft"); Chip->FillStrongToken = NAME_None; Chip->BackdropToken = NAME_None; Chip->StrokeToken = NAME_None;
    Chip->RadiusToken = TEXT("radius-md"); Chip->PaddingToken = TEXT("space-4");
    Chip->SetContent(MakeText(FText::Format(LOCTEXT("StaggerChip", "항목 {0}"), I), TEXT("label")));
    Chips->AddChild(Chip);
  }
  if (UVerticalBoxSlot* S = StaggerDemo->AddChildToVerticalBox(Chips)) S->SetPadding(FMargin(0, 0, 0, 12));
  UDrButton* Replay = MakeButton(LOCTEXT("StaggerReplay", "다시 재생"));
  Replay->OnClicked().AddWeakLambda(this, [Chips] { DrUIMotion::PlayStagger(Chips); });
  if (UVerticalBoxSlot* S = StaggerDemo->AddChildToVerticalBox(Replay)) S->SetHorizontalAlignment(HAlign_Left);
  Add(Section(LOCTEXT("StaggerTitle", "순차 등장(DrUIMotion::PlayStagger) · 아무 패널의 자식이 차례로 올라오며 나타남. 페이지 탭을 바꿀 때도 적용"), StaggerDemo));
  return Page;
}

UWidget* UDrGlassGallery::BuildExtendedPage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };

  // 스크롤 영역: 짧은 상자 안 긴 목록(얇은 막대, 위·아래 그늘). 이 갤러리 페이지들도 같은 스크롤.
  UDrScrollBox* Scroll = WidgetTree->ConstructWidget<UDrScrollBox>();
  for (int32 I = 1; I <= 16; ++I)
    if (UScrollBoxSlot* S = Cast<UScrollBoxSlot>(Scroll->AddChild(MakeText(FText::Format(LOCTEXT("ScrollLine", "{0}번째 줄 · 굴리면 위아래 가장자리에 그늘이 생긴다"), I), TEXT("body"))))) S->SetPadding(FMargin(4, 4));
  USizeBox* ScrollSize = WidgetTree->ConstructWidget<USizeBox>();
  ScrollSize->SetWidthOverride(420.f);
  ScrollSize->SetHeightOverride(150.f);
  ScrollSize->AddChild(Scroll);
  Add(Section(LOCTEXT("ScrollTitle", "스크롤 영역(UDrScrollBox) · 얇은 알약 막대, 더 볼 내용이 있는 쪽 가장자리 그늘"), ScrollSize));

  // 카운트 업: 버튼을 누르면 새 값까지 세어 올라감.
  UHorizontalBox* Counts = WidgetTree->ConstructWidget<UHorizontalBox>();
  TArray<UDrCountUp*> CountWidgets;
  for (const auto& [Value, Type] : TArray<TPair<float, ECommonNumericType>>{{1172.f, ECommonNumericType::Number}, {.42f, ECommonNumericType::Percentage}, {95.f, ECommonNumericType::Seconds}}) {
    UDrCountUp* Count = WidgetTree->ConstructWidget<UDrCountUp>();
    Count->SetNumericType(Type);
    Count->SetCurrentValue(Value);
    CountWidgets.Add(Count);
    if (UHorizontalBoxSlot* S = Counts->AddChildToHorizontalBox(Count)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(0, 0, 40, 0)); }
  }
  UDrButton* Recount = MakeButton(LOCTEXT("Recount", "새 값"));
  const TArray<float> BaseValues = {1172.f, .42f, 95.f};
  Recount->OnClicked().AddWeakLambda(this, [CountWidgets, BaseValues] {
    for (int32 I = 0; I < CountWidgets.Num(); ++I) if (CountWidgets[I]) CountWidgets[I]->CountTo(BaseValues[I] * FMath::FRandRange(.5f, 1.8f));
  });
  if (UHorizontalBoxSlot* S = Counts->AddChildToHorizontalBox(Recount)) S->SetVerticalAlignment(VAlign_Center);
  Add(Section(LOCTEXT("CountTitle", "카운트 업 숫자(UDrCountUp) · 정수·백분율·초. '새 값'을 누르면 세어 올라감(움직임 줄이기면 바로)"), Counts));

  // 화면 전환: 전환 방식별 작은 전환기. 페이지 탭 전환도 같은 부품(밀기).
  UWrapBox* Switchers = WidgetTree->ConstructWidget<UWrapBox>();
  Switchers->SetInnerSlotPadding(FVector2D(16, 16));
  for (const auto& [Mode, Name] : TArray<TPair<EDrTransition, FText>>{{EDrTransition::Fade, LOCTEXT("TFade", "페이드")}, {EDrTransition::SlideHorizontal, LOCTEXT("TSlideH", "가로 밀기")}, {EDrTransition::SlideVertical, LOCTEXT("TSlideV", "세로 밀기")}, {EDrTransition::Zoom, LOCTEXT("TZoom", "확대")}}) {
    UVerticalBox* Cell = WidgetTree->ConstructWidget<UVerticalBox>();
    UDrAnimatedSwitcher* Switcher = WidgetTree->ConstructWidget<UDrAnimatedSwitcher>();
    Switcher->Transition = Mode;
    for (int32 I = 0; I < 3; ++I) {
      UDrSurface* Card = WidgetTree->ConstructWidget<UDrSurface>();
      Card->FillToken = I == 0 ? TEXT("accent-soft") : I == 1 ? TEXT("hairline") : TEXT("glass-strong");
      Card->FillStrongToken = NAME_None; Card->BackdropToken = NAME_None; Card->StrokeToken = NAME_None;
      Card->RadiusToken = TEXT("radius-lg"); Card->PaddingToken = TEXT("space-4");
      Card->SetContent(MakeText(FText::Format(LOCTEXT("SwitchCard", "{0} · {1}"), Name, I + 1), TEXT("heading")));
      Switcher->AddChild(Card);
    }
    USizeBox* SwitchSize = WidgetTree->ConstructWidget<USizeBox>();
    SwitchSize->SetWidthOverride(200.f);
    SwitchSize->SetHeightOverride(70.f);
    SwitchSize->AddChild(Switcher);
    if (UVerticalBoxSlot* S = Cell->AddChildToVerticalBox(SwitchSize)) S->SetPadding(FMargin(0, 0, 0, 8));
    UDrButton* NextCard = MakeButton(LOCTEXT("NextCard", "다음"), EDrButtonVariant::Ghost);
    NextCard->OnClicked().AddWeakLambda(Switcher, [Switcher] { Switcher->SetActiveWidgetIndex((Switcher->GetActiveWidgetIndex() + 1) % Switcher->GetNumWidgets()); });
    if (UVerticalBoxSlot* S = Cell->AddChildToVerticalBox(NextCard)) S->SetHorizontalAlignment(HAlign_Left);
    Switchers->AddChild(Cell);
  }
  Add(Section(LOCTEXT("SwitcherTitle", "화면 전환(UDrAnimatedSwitcher) · 페이드·밀기·확대, 이즈 아웃 0.24초. 위 페이지 탭 전환도 이것"), Switchers));

  // 접히는 영역: 자주 묻는 질문 세 칸(첫 칸은 열림).
  UVerticalBox* Faq = WidgetTree->ConstructWidget<UVerticalBox>();
  struct FFaq { FText Q, A; };
  const FFaq Items[] = {
    {LOCTEXT("FaqSave", "저장은 언제 되나요?"), LOCTEXT("FaqSaveA", "체크포인트를 지날 때와 메뉴로 나갈 때 자동으로 저장합니다. 수동 저장은 슬롯 1~3에 할 수 있어요.")},
    {LOCTEXT("FaqPad", "패드를 쓸 수 있나요?"), LOCTEXT("FaqPadA", "Xbox·PlayStation 패드를 지원합니다. 마지막으로 쓴 입력 장치에 맞춰 버튼 표시가 바뀝니다.")},
    {LOCTEXT("FaqLang", "언어를 바꾸려면?"), LOCTEXT("FaqLangA", "설정 › 일반 › 언어에서 바꿉니다. 다시 시작할 필요는 없습니다.")}};
  for (int32 I = 0; I < UE_ARRAY_COUNT(Items); ++I) {
    UDrExpandableArea* Area = WidgetTree->ConstructWidget<UDrExpandableArea>();
    Area->Title = Items[I].Q;
    Area->bExpanded = I == 0;
    UDrText* Answer = MakeText(Items[I].A, TEXT("body"), TEXT("ink-muted"));
    Answer->SetAutoWrapText(true);
    Area->SetBody(Answer);
    Faq->AddChildToVerticalBox(Area);
  }
  USizeBox* FaqSize = WidgetTree->ConstructWidget<USizeBox>();
  FaqSize->SetWidthOverride(520.f);
  FaqSize->AddChild(Faq);
  Add(Section(LOCTEXT("FaqTitle", "접히는 영역(UDrExpandableArea, UDrExpanderHeader) · 머리줄을 누르면 높이가 스프링으로 열림"), FaqSize));

  // 여러 줄 입력.
  UDrTextArea* Memo = WidgetTree->ConstructWidget<UDrTextArea>();
  Memo->Label = LOCTEXT("MemoLabel", "메모");
  Memo->Hint = LOCTEXT("MemoHint", "여러 줄로 적을 수 있어요");
  Memo->Helper = LOCTEXT("MemoHelper", "Enter는 줄바꿈");
  Memo->MaxLength = 200;
  USizeBox* MemoSize = WidgetTree->ConstructWidget<USizeBox>();
  MemoSize->SetWidthOverride(420.f);
  MemoSize->AddChild(Memo);
  Add(Section(LOCTEXT("MemoTitle", "여러 줄 입력(UDrTextArea) · 텍스트 필드와 같은 상태·라벨·글자 수"), MemoSize));

  // 버튼 모핑: 누르면 원으로 줄며 로딩 → 체크 → 펴지며 성공. 마지막은 실패(오류로 펴짐).
  UWrapBox* Morphs = WidgetTree->ConstructWidget<UWrapBox>();
  Morphs->SetInnerSlotPadding(FVector2D(16, 12));
  for (const auto& [Label, Variant, bFail] : TArray<TTuple<FText, EDrButtonVariant, bool>>{
         {LOCTEXT("MorphPay", "결제하기"), EDrButtonVariant::Primary, false}, {LOCTEXT("MorphSend", "보내기"), EDrButtonVariant::Secondary, false}, {LOCTEXT("MorphFail", "실패해 보기"), EDrButtonVariant::Primary, true}}) {
    UDrMorphButton* Morph = WidgetTree->ConstructWidget<UDrMorphButton>();
    Morph->Label = Label;
    Morph->Variant = Variant;
    const bool bWillFail = bFail;
    Morph->OnClicked().AddWeakLambda(this, [this, Morph, bWillFail] {
      Morph->SetLoading(true);
      FTimerHandle Handle;
      if (UWorld* World = GetWorld())
        World->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateWeakLambda(Morph, [Morph, bWillFail] {
          if (bWillFail) { Morph->SetLoading(false); Morph->SetError(true, LOCTEXT("MorphError", "다시 시도")); }
          else Morph->ShowSuccess(LOCTEXT("MorphDone", "완료"));
        }), 1.2f, false);
    });
    Morphs->AddChild(Morph);
  }
  Add(Section(LOCTEXT("MorphTitle", "버튼 모핑(UDrMorphButton) · 누르면 원으로 줄며 로딩 → 체크를 그리고 → 펴지며 성공. 셋째는 오류"), Morphs));

  // 수량 스테퍼 + 아이콘 버튼.
  UWrapBox* Steppers = WidgetTree->ConstructWidget<UWrapBox>();
  Steppers->SetInnerSlotPadding(FVector2D(24, 12));
  for (const auto& [Value, Max] : TArray<TPair<int32, int32>>{{1, 99}, {10, 10}}) {
    UDrQuantityStepper* Stepper = WidgetTree->ConstructWidget<UDrQuantityStepper>();
    Stepper->MaxValue = Max;
    Stepper->Value = Value;
    Steppers->AddChild(Stepper);
  }
  for (const EDrGlyphShape Shape : {EDrGlyphShape::Minus, EDrGlyphShape::Plus, EDrGlyphShape::Close, EDrGlyphShape::ChevronLeft, EDrGlyphShape::ChevronRight}) {
    UDrIconButton* Icon = WidgetTree->ConstructWidget<UDrIconButton>();
    Icon->Shape = Shape;
    Steppers->AddChild(Icon);
  }
  Add(Section(LOCTEXT("StepperTitle", "수량 스테퍼(UDrQuantityStepper) · 누르고 있으면 점점 빠르게 반복, 끝에서 버튼 비활성(둘째는 최대) · 아이콘 버튼(UDrIconButton)"), Steppers));

  // 칩: 필터(여러 개 켜기), 선택(하나만), 입력(× 지우기).
  UVerticalBox* Chips = WidgetTree->ConstructWidget<UVerticalBox>();
  auto ChipRow = [&](EDrChipKind Kind, const TArray<FText>& Labels, int32 OnIndex) {
    UWrapBox* Row = WidgetTree->ConstructWidget<UWrapBox>();
    Row->SetInnerSlotPadding(FVector2D(8, 8));
    UCommonButtonGroupBase* Group = nullptr;
    if (Kind == EDrChipKind::Choice) { Group = NewObject<UCommonButtonGroupBase>(this); Group->SetSelectionRequired(true); RadioGroups.Add(Group); }
    for (int32 I = 0; I < Labels.Num(); ++I) {
      UDrChip* Chip = WidgetTree->ConstructWidget<UDrChip>();
      Chip->Label = Labels[I];
      Chip->SetKind(Kind);
      if (Group) Group->AddWidget(Chip);
      else if (I == OnIndex && Kind == EDrChipKind::Filter) Chip->SetIsSelected(true, false);
      if (Kind == EDrChipKind::Input) Chip->OnRemoved.AddUniqueDynamic(this, &ThisClass::HandleChipRemoved);
      Row->AddChild(Chip);
    }
    if (Group) Group->SelectButtonAtIndex(OnIndex, false);
    if (UVerticalBoxSlot* S = Chips->AddChildToVerticalBox(Row)) S->SetPadding(FMargin(0, 0, 0, 10));
  };
  ChipRow(EDrChipKind::Filter, {LOCTEXT("ChipAll", "전체"), LOCTEXT("ChipWeapon", "무기"), LOCTEXT("ChipArmor", "방어구"), LOCTEXT("ChipPotion", "물약")}, 1);
  ChipRow(EDrChipKind::Choice, {LOCTEXT("ChipNew", "최신순"), LOCTEXT("ChipPrice", "가격순"), LOCTEXT("ChipRare", "희귀도순")}, 0);
  ChipRow(EDrChipKind::Input, {LOCTEXT("ChipTag1", "#협동"), LOCTEXT("ChipTag2", "#초보 환영"), LOCTEXT("ChipTag3", "#보이스")}, -1);
  Add(Section(LOCTEXT("ChipTitle", "칩(UDrChip) · 필터(여러 개, 켜지면 체크) · 선택(하나만) · 입력(× 누르면 지움)"), Chips));
  return Page;
}

UWidget* UDrGlassGallery::BuildNavigation2Page() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };

  // 사이드바: 펼친 것 + 레일(같은 부품, 위 화살표로 오감).
  UHorizontalBox* Sidebars = WidgetTree->ConstructWidget<UHorizontalBox>();
  for (const bool bOpen : {true, false}) {
    UDrSidebar* Sidebar = WidgetTree->ConstructWidget<UDrSidebar>();
    Sidebar->bExpanded = bOpen;
    Sidebar->AddItem(TEXT("Home"), LOCTEXT("SideHome", "홈"), EDrGlyphShape::Dot);
    Sidebar->AddItem(TEXT("Quests"), LOCTEXT("SideQuests", "퀘스트"), EDrGlyphShape::Check, 3);
    Sidebar->AddItem(TEXT("Inventory"), LOCTEXT("SideInventory", "가방"), EDrGlyphShape::Plus);
    Sidebar->AddItem(TEXT("Mail"), LOCTEXT("SideMail", "우편"), EDrGlyphShape::Alert, 12);
    Sidebar->AddItem(TEXT("Settings"), LOCTEXT("SideSettings", "설정"), EDrGlyphShape::ChevronRight);
    Sidebar->SelectItem(TEXT("Quests"));
    if (UHorizontalBoxSlot* S = Sidebars->AddChildToHorizontalBox(Sidebar)) { S->SetVerticalAlignment(VAlign_Top); S->SetPadding(FMargin(0, 0, 32, 0)); }
  }
  Sidebars->AddChildToHorizontalBox(MakeText(LOCTEXT("SideNote", "항목에 마우스를 올리면 유리 렌즈가 따라 미끄러지고,\n떼면 활성 항목(퀘스트)으로 돌아간다. 위 화살표로 레일 ↔ 펼침.\n레일에서는 개수 대신 알림 점, 이름은 툴팁."), TEXT("body"), TEXT("ink-muted")));
  Add(Section(LOCTEXT("SidebarTitle", "사이드바(UDrSidebar, UDrSidebarItem) · 레일 60px ↔ 펼침 250px, 유리 렌즈"), Sidebars));

  // 독: 아이콘 6개, 가리키면 커짐.
  UDrDock* Dock = WidgetTree->ConstructWidget<UDrDock>();
  Dock->AddItem(TEXT("Map"), LOCTEXT("DockMap", "지도"), EDrGlyphShape::Plus, TEXT("accent"), true);
  Dock->AddItem(TEXT("Bag"), LOCTEXT("DockBag", "가방"), EDrGlyphShape::Check, TEXT("success"), true, 2);
  Dock->AddItem(TEXT("Craft"), LOCTEXT("DockCraft", "제작"), EDrGlyphShape::Minus, TEXT("warning"));
  Dock->AddItem(TEXT("Mail"), LOCTEXT("DockMail", "우편"), EDrGlyphShape::Alert, TEXT("ember"), false, 5);
  Dock->AddItem(TEXT("Party"), LOCTEXT("DockParty", "파티"), EDrGlyphShape::Dot, TEXT("chip"), true);
  Dock->AddItem(TEXT("Quit"), LOCTEXT("DockQuit", "나가기"), EDrGlyphShape::Close, TEXT("danger"));
  USizeBox* DockRoom = WidgetTree->ConstructWidget<USizeBox>();  // 커진 아이콘이 위로 나올 자리
  DockRoom->SetMinDesiredHeight(110.f);
  if (USizeBoxSlot* S = Cast<USizeBoxSlot>(DockRoom->AddChild(Dock))) { S->SetHorizontalAlignment(HAlign_Left); S->SetVerticalAlignment(VAlign_Bottom); }
  Add(Section(LOCTEXT("DockTitle", "독(UDrDock, UDrDockItem) · 가리킨 아이콘 1.4배·이웃 1.15배(스프링), 활성 점, 배지. 움직임 줄이기면 확대 없음"), DockRoom));

  // 하단 탭바.
  UVerticalBox* Mobile = WidgetTree->ConstructWidget<UVerticalBox>();
  UDrAnimatedSwitcher* MobilePages = WidgetTree->ConstructWidget<UDrAnimatedSwitcher>();
  UDrBottomTabBar* TabBar = WidgetTree->ConstructWidget<UDrBottomTabBar>();
  TabBar->SetLinkedSwitcher(MobilePages);
  for (const auto& [Id, Label, Shape] : TArray<TTuple<FName, FText, EDrGlyphShape>>{
         {TEXT("Home"), LOCTEXT("BtHome", "홈"), EDrGlyphShape::Dot}, {TEXT("Shop"), LOCTEXT("BtShop", "상점"), EDrGlyphShape::Plus},
         {TEXT("Friends"), LOCTEXT("BtFriends", "친구"), EDrGlyphShape::Check}, {TEXT("Me"), LOCTEXT("BtMe", "나"), EDrGlyphShape::ChevronDown}}) {
    UDrText* Content = MakeText(FText::Format(LOCTEXT("BtPage", "{0} 화면"), Label), TEXT("title"));
    MobilePages->AddChild(Content);
    TabBar->AddIconTab(Id, Label, Shape, Content);
  }
  USizeBox* PagesSize = WidgetTree->ConstructWidget<USizeBox>();
  PagesSize->SetWidthOverride(360.f);
  PagesSize->SetHeightOverride(60.f);
  PagesSize->AddChild(MobilePages);
  if (UVerticalBoxSlot* S = Mobile->AddChildToVerticalBox(PagesSize)) S->SetHorizontalAlignment(HAlign_Left);
  USizeBox* BarSize = WidgetTree->ConstructWidget<USizeBox>();
  BarSize->SetWidthOverride(360.f);
  BarSize->AddChild(TabBar);
  if (UVerticalBoxSlot* S = Mobile->AddChildToVerticalBox(BarSize)) S->SetHorizontalAlignment(HAlign_Left);  // 채우기면 너비 상자가 무시된다
  Add(Section(LOCTEXT("BottomTabTitle", "하단 탭바(UDrBottomTabBar, UDrBottomTabButton) · 표시+이름, 진한 알약이 미끄러짐(탭 목록 상속)"), Mobile));

  // 배너: 색 4종(둘은 행동 버튼). ×로 닫으면 접히며 사라짐.
  UVerticalBox* Banners = WidgetTree->ConstructWidget<UVerticalBox>();
  struct FBannerDemo { EDrNoticeTone Tone; FText Title, Message, Action; };
  const FBannerDemo BannerList[] = {
    {EDrNoticeTone::Info, LOCTEXT("BnUpdate", "업데이트 있음"), LOCTEXT("BnUpdateMsg", "1.2.0 패치를 받을 수 있어요."), LOCTEXT("BnUpdateAct", "받기")},
    {EDrNoticeTone::Success, LOCTEXT("BnSync", "동기화 완료"), LOCTEXT("BnSyncMsg", "클라우드 저장과 맞췄어요."), FText::GetEmpty()},
    {EDrNoticeTone::Warning, LOCTEXT("BnNet", "연결이 불안정해요"), LOCTEXT("BnNetMsg", "재연결을 시도하는 중입니다."), FText::GetEmpty()},
    {EDrNoticeTone::Danger, LOCTEXT("BnLost", "서버 연결 끊김"), LOCTEXT("BnLostMsg", "진행은 로컬에 저장됐어요."), LOCTEXT("BnLostAct", "다시 연결")}};
  for (const FBannerDemo& Demo : BannerList) {
    UDrBanner* Banner = WidgetTree->ConstructWidget<UDrBanner>();
    Banner->SetContent(Demo.Title, Demo.Message, Demo.Tone, Demo.Action);
    if (UVerticalBoxSlot* S = Banners->AddChildToVerticalBox(Banner)) S->SetPadding(FMargin(0, 0, 0, 8));
  }
  USizeBox* BannerSize = WidgetTree->ConstructWidget<USizeBox>();
  BannerSize->SetWidthOverride(640.f);
  BannerSize->AddChild(Banners);
  Add(Section(LOCTEXT("BannerTitle", "배너(UDrBanner) · 왼쪽 색 띠 + 표시 + 제목·설명 + 행동 + 닫기(접히며 사라짐)"), BannerSize));

  // 바텀시트·코치마크·팝오버: 버튼으로 연다(시트·코치마크는 갤러리 맨 위 층에 있다).
  UWrapBox* OverlayButtons = WidgetTree->ConstructWidget<UWrapBox>();
  OverlayButtons->SetInnerSlotPadding(FVector2D(12, 12));
  UDrButton* OpenSheet = MakeButton(LOCTEXT("OpenSheet", "바텀시트 열기"));
  OpenSheet->OnClicked().AddWeakLambda(this, [this] { if (Sheet) Sheet->Open(); });
  OverlayButtons->AddChild(OpenSheet);
  UDrButton* StartTour = MakeButton(LOCTEXT("StartTour", "코치마크 둘러보기"));
  StartTour->OnClicked().AddWeakLambda(this, [this] { if (Coach) Coach->Start(); });
  OverlayButtons->AddChild(StartTour);
  UDrPopover* Popover = PopoverDemo = WidgetTree->ConstructWidget<UDrPopover>();
  UDrButton* PopTrigger = MakeButton(LOCTEXT("PopTrigger", "팝오버(누르면 아래에)"));
  Popover->SetTrigger(PopTrigger);
  UVerticalBox* PopBody = WidgetTree->ConstructWidget<UVerticalBox>();
  PopBody->AddChildToVerticalBox(MakeText(LOCTEXT("PopTitle", "빠른 설정"), TEXT("heading")));
  if (UVerticalBoxSlot* S = PopBody->AddChildToVerticalBox(MakeText(LOCTEXT("PopBody", "바깥을 누르거나 Esc로 닫혀요."), TEXT("caption"), TEXT("ink-muted")))) S->SetPadding(FMargin(0, 2, 0, 10));
  UDrSwitch* PopSwitch = WidgetTree->ConstructWidget<UDrSwitch>();
  PopSwitch->Label = LOCTEXT("PopSwitch", "자막");
  PopBody->AddChildToVerticalBox(PopSwitch);
  Popover->SetBody(PopBody);
  OverlayButtons->AddChild(Popover);
  Add(Section(LOCTEXT("OverlayTitle", "바텀시트(UDrBottomSheet) · 코치마크(UDrCoachMark, UDrCoachScrim) · 팝오버(UDrPopover, UDrPopoverPanel)"), OverlayButtons));

  // 코치마크 단계: 이 페이지의 사이드바 → 독 → 둘러보기 버튼.
  if (Coach) {
    Coach->AddStep(Sidebars, LOCTEXT("CoachSide", "사이드바"), LOCTEXT("CoachSideBody", "주 탐색이에요. 화살표로 접어 아이콘 레일로 쓸 수 있어요."));
    Coach->AddStep(DockRoom, LOCTEXT("CoachDock", "독"), LOCTEXT("CoachDockBody", "자주 쓰는 기능을 빠르게 엽니다. 가리키면 커져요."));
    Coach->AddStep(StartTour, LOCTEXT("CoachAgain", "다시 보기"), LOCTEXT("CoachAgainBody", "언제든 이 버튼으로 다시 둘러볼 수 있어요."));
  }
  return Page;
}

UWidget* UDrGlassGallery::BuildExpressionPage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };

  // 단계 표시: 이전·다음으로 단계를 옮긴다.
  UVerticalBox* StepDemo = WidgetTree->ConstructWidget<UVerticalBox>();
  UDrStepIndicator* StepsWidget = WidgetTree->ConstructWidget<UDrStepIndicator>();
  StepsWidget->SetSteps({LOCTEXT("StepAccount", "계정"), LOCTEXT("StepChar", "캐릭터"), LOCTEXT("StepServer", "서버"), LOCTEXT("StepDone", "완료")});
  StepsWidget->Current = 1;
  USizeBox* StepsSize = WidgetTree->ConstructWidget<USizeBox>();
  StepsSize->SetWidthOverride(520.f);
  StepsSize->AddChild(StepsWidget);
  if (UVerticalBoxSlot* S = StepDemo->AddChildToVerticalBox(StepsSize)) { S->SetHorizontalAlignment(HAlign_Left); S->SetPadding(FMargin(0, 0, 0, 12)); }
  UHorizontalBox* StepButtons = WidgetTree->ConstructWidget<UHorizontalBox>();
  UDrButton* StepPrev = MakeButton(LOCTEXT("StepPrev", "이전"), EDrButtonVariant::Ghost);
  StepPrev->OnClicked().AddWeakLambda(StepsWidget, [StepsWidget] { StepsWidget->SetCurrent(StepsWidget->Current - 1); });
  UDrButton* StepNext = MakeButton(LOCTEXT("StepNext", "다음"));
  StepNext->OnClicked().AddWeakLambda(StepsWidget, [StepsWidget] { StepsWidget->SetCurrent(StepsWidget->Current + 1); });
  StepButtons->AddChildToHorizontalBox(StepPrev);
  if (UHorizontalBoxSlot* S = StepButtons->AddChildToHorizontalBox(StepNext)) S->SetPadding(FMargin(8, 0, 0, 0));
  StepDemo->AddChildToVerticalBox(StepButtons);
  Add(Section(LOCTEXT("StepTitle", "단계 표시(UDrStepIndicator) · 끝난 단계는 체크, 지금 단계는 강조 링, 이음선이 스프링으로 차오름"), StepDemo));

  // 완료 표시: 끝 모습 견본 + 다시 재생.
  UHorizontalBox* Completions = WidgetTree->ConstructWidget<UHorizontalBox>();
  UDrCompletion* LiveMark = WidgetTree->ConstructWidget<UDrCompletion>();
  LiveMark->bStartComplete = true;
  Completions->AddChildToHorizontalBox(LiveMark);
  UDrCompletion* SmallMark = WidgetTree->ConstructWidget<UDrCompletion>();
  SmallMark->MarkSize = 32.f;
  SmallMark->ColorToken = TEXT("accent");
  SmallMark->bStartComplete = true;
  if (UHorizontalBoxSlot* S = Completions->AddChildToHorizontalBox(SmallMark)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(16, 0)); }
  UDrButton* Replay = MakeButton(LOCTEXT("ReplayDone", "다시 재생"));
  Replay->OnClicked().AddWeakLambda(this, [LiveMark, SmallMark] { LiveMark->Play(); SmallMark->Play(); });
  if (UHorizontalBoxSlot* S = Completions->AddChildToHorizontalBox(Replay)) S->SetVerticalAlignment(VAlign_Center);
  Add(Section(LOCTEXT("DoneTitle", "완료 표시(UDrCompletion) · 원이 튀며 커지고 체크가 그려지며 고리가 퍼짐"), Completions));

  // 빈 화면.
  UDrEmptyState* Empty = WidgetTree->ConstructWidget<UDrEmptyState>();
  Empty->SetContent(EDrGlyphShape::Plus, LOCTEXT("EmptyTitle", "아직 친구가 없어요"), LOCTEXT("EmptyBody", "친구를 추가하면 함께 파티를 만들고 진행을 볼 수 있어요. 친구 코드로 바로 찾을 수 있습니다."), LOCTEXT("EmptyAction", "친구 추가"), LOCTEXT("EmptySecondary", "친구 코드 보기"));
  Add(Section(LOCTEXT("EmptyTitleSection", "빈 화면(UDrEmptyState) · 왜 비었나 + 다음 행동"), Empty));

  // 글자 등장: 방식 3가지 + 다시 재생.
  UVerticalBox* Reveals = WidgetTree->ConstructWidget<UVerticalBox>();
  TArray<UDrTextReveal*> RevealWidgets;
  for (const auto& [Mode, Text] : TArray<TPair<EDrRevealMode, FText>>{
         {EDrRevealMode::Typing, LOCTEXT("RevealTyping", "타이핑 · 오래된 성채의 문이 열렸다.")},
         {EDrRevealMode::Scramble, LOCTEXT("RevealScramble", "스크램블 · ACCESS GRANTED 접속 허가")},
         {EDrRevealMode::FadeUp, LOCTEXT("RevealFade", "올라오며 · 퀘스트 완료!")}}) {
    UDrTextReveal* Reveal = WidgetTree->ConstructWidget<UDrTextReveal>();
    Reveal->SetTokens(TEXT("title"), TEXT("ink"));
    Reveal->Mode = Mode;
    Reveal->FullText = Text;
    Reveal->Finish();  // 처음은 다 보인 모습
    RevealWidgets.Add(Reveal);
    if (UVerticalBoxSlot* S = Reveals->AddChildToVerticalBox(Reveal)) S->SetPadding(FMargin(0, 0, 0, 8));
  }
  UDrButton* ReplayReveal = MakeButton(LOCTEXT("ReplayReveal", "다시 재생"));
  ReplayReveal->OnClicked().AddWeakLambda(this, [RevealWidgets] { for (UDrTextReveal* Reveal : RevealWidgets) if (Reveal) Reveal->Play(); });
  if (UVerticalBoxSlot* S = Reveals->AddChildToVerticalBox(ReplayReveal)) S->SetHorizontalAlignment(HAlign_Left);
  Add(Section(LOCTEXT("RevealTitle", "글자 등장(UDrTextReveal) · 타이핑·스크램블·올라오며 밝아짐"), Reveals));

  // 데이터: 통계 카드 3장 + 도넛 + 스파크라인.
  UHorizontalBox* Data = WidgetTree->ConstructWidget<UHorizontalBox>();
  struct FStatDemo { FText Label; float Value, Delta; TArray<float> History; ECommonNumericType Type; };
  const FStatDemo Stats[] = {
    {LOCTEXT("StatPlayers", "동시 접속"), 1172.f, .12f, {820, 900, 870, 980, 1040, 1010, 1172}, ECommonNumericType::Number},
    {LOCTEXT("StatWin", "승률"), .54f, -.035f, {.6f, .58f, .59f, .55f, .56f, .53f, .54f}, ECommonNumericType::Percentage},
    {LOCTEXT("StatTime", "평균 판 시간"), 754.f, 0.f, {740, 760, 750, 755, 748, 756, 754}, ECommonNumericType::Seconds}};
  for (const FStatDemo& Stat : Stats) {
    UDrStatCard* Card = WidgetTree->ConstructWidget<UDrStatCard>();
    Card->SetData(Stat.Label, Stat.Value, Stat.Delta, Stat.History, Stat.Type);
    if (UHorizontalBoxSlot* S = Data->AddChildToHorizontalBox(Card)) { S->SetVerticalAlignment(VAlign_Top); S->SetPadding(FMargin(0, 0, 16, 0)); }
  }
  UDrDonut* Donut = WidgetTree->ConstructWidget<UDrDonut>();
  Donut->SetData({42.f, 28.f, 18.f, 12.f}, LOCTEXT("DonutValue", "42%"), LOCTEXT("DonutCaption", "전사"));
  if (UHorizontalBoxSlot* S = Data->AddChildToHorizontalBox(Donut)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(8, 0)); }
  Add(Section(LOCTEXT("DataTitle", "데이터: 통계 카드(UDrStatCard: 세어 올라가는 숫자·↑↓ 변화·스파크라인 UDrSparkline) · 도넛(UDrDonut: 직업 비율)"), Data));
  return Page;
}

UWidget* UDrGlassGallery::BuildGamepadPage() {
  UVerticalBox* Page = WidgetTree->ConstructWidget<UVerticalBox>();
  auto Add = [Page](UWidget* W) { if (UVerticalBoxSlot* S = Page->AddChildToVerticalBox(W)) S->SetPadding(FMargin(0, 0, 0, 16)); };
  auto Row = [this]() { return WidgetTree->ConstructWidget<UHorizontalBox>(); };
  auto Put = [](UHorizontalBox* Box, UWidget* W, float Gap = 10.f) { if (UHorizontalBoxSlot* S = Box->AddChildToHorizontalBox(W)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(0, 0, Gap, 0)); } };

  // 콘솔 게임 메뉴(갤러리 위를 덮는 화면). 버튼은 View·M 단축키로도 열린다.
  UHorizontalBox* Launch = Row();
  UDrButton* Open = MakeButton(LOCTEXT("OpenConsole", "콘솔 게임 메뉴 열기"), EDrButtonVariant::Primary);
  Open->SetShortcut(EKeys::M, EKeys::Gamepad_Special_Left);
  Open->OnClicked().AddWeakLambda(this, [this] { if (ConsoleMenu) ConsoleMenu->Open(); });
  Put(Launch, Open, 16.f);
  Put(Launch, MakeText(LOCTEXT("ConsoleNote", "메인 탭(LB·RB) / 서브 탭(LT·RT) / 1뎁스 · 2뎁스 목록 / 선택된 정보 / 상태 표시줄. A 들어가기·장착, X 버리기, B 뒤로·닫기."), TEXT("body"), TEXT("ink-muted")));
  Add(Section(LOCTEXT("ConsoleTitle", "콘솔 게임 메뉴(샘플 UDrGlassConsoleMenu) · 전형적인 패드 메뉴 배치"), Launch));

  // 키 모양: 패드 세 종류 + 키보드·마우스.
  UVerticalBox* Glyphs = WidgetTree->ConstructWidget<UVerticalBox>();
  const TArray<FKey> PadKeys = {EKeys::Gamepad_FaceButton_Bottom, EKeys::Gamepad_FaceButton_Right, EKeys::Gamepad_FaceButton_Left, EKeys::Gamepad_FaceButton_Top,
    EKeys::Gamepad_LeftShoulder, EKeys::Gamepad_RightShoulder, EKeys::Gamepad_LeftTrigger, EKeys::Gamepad_RightTrigger, EKeys::Gamepad_LeftThumbstick, EKeys::Gamepad_RightThumbstick,
    EKeys::Gamepad_Left2D, EKeys::Gamepad_RightY, EKeys::Gamepad_DPad_Up, EKeys::Gamepad_DPad_Right, EKeys::Gamepad_DPad_Down, EKeys::Gamepad_DPad_Left,
    EKeys::Gamepad_Special_Left, EKeys::Gamepad_Special_Right};
  for (const auto& [Family, Name, bBrand] : TArray<TTuple<EDrUIGamepadGlyphs, FText, bool>>{
         {EDrUIGamepadGlyphs::Xbox, LOCTEXT("GlyphXbox", "Xbox"), false}, {EDrUIGamepadGlyphs::Xbox, LOCTEXT("GlyphXboxColor", "Xbox(고유색)"), true},
         {EDrUIGamepadGlyphs::PlayStation, LOCTEXT("GlyphPS", "PlayStation"), false}, {EDrUIGamepadGlyphs::PlayStation, LOCTEXT("GlyphPSColor", "PlayStation(고유색)"), true},
         {EDrUIGamepadGlyphs::Nintendo, LOCTEXT("GlyphSwitch", "Nintendo Switch"), false}}) {
    UHorizontalBox* Line = Row();
    USizeBox* Caption = WidgetTree->ConstructWidget<USizeBox>();
    Caption->SetWidthOverride(150.f);
    Caption->AddChild(MakeText(Name, TEXT("label"), TEXT("ink-muted")));
    Put(Line, Caption);
    for (const FKey& Key : PadKeys) {
      if (bBrand && DrKeyGlyph::ShapeFor(Key) != EDrKeyShape::Face) continue;
      UDrKeyGlyph* Glyph = WidgetTree->ConstructWidget<UDrKeyGlyph>();
      Glyph->Key = Key;
      Glyph->Glyphs = Family;
      Glyph->bBrandColors = bBrand;
      Put(Line, Glyph, 8.f);
    }
    if (UVerticalBoxSlot* S = Glyphs->AddChildToVerticalBox(Line)) S->SetPadding(FMargin(0, 0, 0, 10));
  }
  UHorizontalBox* KeyLine = Row();
  USizeBox* KeyCaption = WidgetTree->ConstructWidget<USizeBox>();
  KeyCaption->SetWidthOverride(150.f);
  KeyCaption->AddChild(MakeText(LOCTEXT("GlyphKeyboard", "키보드·마우스"), TEXT("label"), TEXT("ink-muted")));
  Put(KeyLine, KeyCaption);
  for (const FKey& Key : {EKeys::Escape, EKeys::Enter, EKeys::SpaceBar, EKeys::Tab, EKeys::LeftShift, EKeys::W, EKeys::A, EKeys::S, EKeys::D, EKeys::F1, EKeys::Up, EKeys::Down, EKeys::Left, EKeys::Right, EKeys::LeftMouseButton, EKeys::RightMouseButton, EKeys::MiddleMouseButton}) {
    UDrKeyGlyph* Glyph = WidgetTree->ConstructWidget<UDrKeyGlyph>();
    Glyph->Key = Key;
    Put(KeyLine, Glyph, 8.f);
  }
  Glyphs->AddChildToVerticalBox(KeyLine);
  Add(Section(LOCTEXT("GlyphTitle", "키 모양(UDrKeyGlyph) · 얼굴 버튼·숄더·트리거·스틱·D패드·보기/메뉴, 키캡·마우스 — 에셋 없이 그림"), Glyphs));

  // 버튼 프롬프트: 자동·패드+키보드 함께, 패드 표기 고르기, 버튼 안 단축키(인라인 프롬프트).
  UVerticalBox* Prompts = WidgetTree->ConstructWidget<UVerticalBox>();
  UHorizontalBox* GlyphRow = Row();
  Put(GlyphRow, MakeText(LOCTEXT("GlyphPick", "패드 표기"), TEXT("label"), TEXT("ink-muted")));
  GlyphChoice = WidgetTree->ConstructWidget<UDrSegmentedControl>();
  GlyphChoice->SetOptions({LOCTEXT("GlyphAuto", "자동"), LOCTEXT("GlyphPickXbox", "Xbox"), LOCTEXT("GlyphPickPS", "PlayStation"), LOCTEXT("GlyphPickSwitch", "Switch")});
  GlyphChoice->OnSelectionChanged.AddUniqueDynamic(this, &ThisClass::HandleGlyphChoice);
  Put(GlyphRow, GlyphChoice, 16.f);
  // 버튼 이미지 세트(Glyphs/glyphs.json 플러그인)가 있으면 이미지, 끄면 벡터.
  UDrSwitch* ImageSwitch = WidgetTree->ConstructWidget<UDrSwitch>();
  ImageSwitch->Label = LOCTEXT("GlyphImages", "이미지 세트");
  ImageSwitch->SetOn(!UDrUIThemeSubsystem::Get() || UDrUIThemeSubsystem::Get()->IsUseGlyphImages());
  ImageSwitch->OnClicked().AddWeakLambda(this, [ImageSwitch] { if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) S->SetUseGlyphImages(ImageSwitch->IsOn()); });
  Put(GlyphRow, ImageSwitch, 24.f);
  for (const auto& [Keyboard, Pad, Label] : TArray<TTuple<FKey, FKey, FText>>{
         {EKeys::Enter, EKeys::Gamepad_FaceButton_Bottom, LOCTEXT("PBothOk", "확인")}, {EKeys::Escape, EKeys::Gamepad_FaceButton_Right, LOCTEXT("PBothBack", "뒤로")},
         {EKeys::Tab, EKeys::Gamepad_Special_Right, LOCTEXT("PBothMenu", "메뉴")}}) {
    UDrButtonPrompt* Prompt = WidgetTree->ConstructWidget<UDrButtonPrompt>();
    Prompt->Device = EDrPromptDevice::Both;
    Prompt->SetKeys(Keyboard, Pad, Label);
    Put(GlyphRow, Prompt, 20.f);
  }
  if (UVerticalBoxSlot* S = Prompts->AddChildToVerticalBox(GlyphRow)) S->SetPadding(FMargin(0, 0, 0, 14));
  UHorizontalBox* Inline = Row();
  for (const auto& [Keyboard, Pad, Label] : TArray<TTuple<FKey, FKey, FText>>{
         {EKeys::R, EKeys::Gamepad_FaceButton_Left, LOCTEXT("InlineDrop", "버리기")}, {EKeys::F, EKeys::Gamepad_FaceButton_Top, LOCTEXT("InlineInfo", "자세히")},
         {EKeys::G, EKeys::Gamepad_RightThumbstick, LOCTEXT("InlineSort", "정렬")}}) {
    UDrButton* Button = MakeButton(Label, EDrButtonVariant::Secondary);
    Button->SetShortcut(Keyboard, Pad);
    Button->OnClicked().AddWeakLambda(this, [this, Label] { if (Toasts) Toasts->Push(FText::Format(LOCTEXT("InlinePressed", "{0} — 단축키로 눌림"), Label), EDrNoticeTone::Info); });
    Put(Inline, Button, 12.f);
  }
  Put(Inline, MakeText(LOCTEXT("InlineNote", "버튼 안 키 모양 = 단축키(포커스가 어디 있든 그 키로 눌림, 덮개가 열려 있으면 덮개 안만)."), TEXT("caption"), TEXT("ink-muted")));
  Prompts->AddChildToVerticalBox(Inline);
  Add(Section(LOCTEXT("PadPromptTitle", "버튼 프롬프트 · 패드+키보드 함께(Both), 패드 표기, 인라인 버튼 프롬프트(UDrButton 단축키)"), Prompts));

  // 인벤토리 칸 격자 + 능력치 비교.
  UHorizontalBox* Inventory = Row();
  ItemGrid = WidgetTree->ConstructWidget<UDrItemGrid>();
  ItemGrid->Columns = 6;
  ItemGrid->SlotHints = {{TEXT("Use"), EKeys::Gamepad_FaceButton_Bottom, EKeys::Enter, LOCTEXT("SlotUse", "장착")},
                         {TEXT("Drop"), EKeys::Gamepad_FaceButton_Left, EKeys::R, LOCTEXT("SlotDrop", "버리기")},
                         {TEXT("Info"), EKeys::Gamepad_FaceButton_Top, EKeys::F, LOCTEXT("SlotInfo", "자세히")}};
  TArray<FDrItemData> Items;
  const EDrGlyphShape Shapes[] = {EDrGlyphShape::Close, EDrGlyphShape::Plus, EDrGlyphShape::Dot, EDrGlyphShape::Check, EDrGlyphShape::Alert, EDrGlyphShape::Minus};
  const TCHAR* Names[] = {TEXT("롱소드"), TEXT("회복약"), TEXT("마나 결정"), TEXT("가죽 갑옷"), TEXT("폭탄"), TEXT("밧줄")};
  for (int32 I = 0; I < 18; ++I) {
    FDrItemData Item;
    Item.bEmpty = I >= 15;
    Item.Name = FText::FromString(Names[I % 6]);
    Item.Glyph = Shapes[I % 6];
    Item.Rarity = EDrItemRarity(I % 5);
    Item.Count = I % 6 == 1 || I % 6 == 2 ? 3 + I : 1;
    Item.bEquipped = I == 0 || I == 3;
    Item.bNew = I == 7 || I == 11;
    Items.Add(Item);
  }
  ItemGrid->SetItems(Items);
  ItemGrid->OnSlotFocused.AddUniqueDynamic(this, &ThisClass::HandleSlotFocused);
  ItemGrid->OnSlotHint.AddUniqueDynamic(this, &ThisClass::HandleSlotHint);
  Put(Inventory, ItemGrid, 28.f);
  UVerticalBox* Detail = WidgetTree->ConstructWidget<UVerticalBox>();
  ItemName = MakeText(LOCTEXT("ItemPick", "칸을 고르면 비교가 바뀐다"), TEXT("heading"));
  if (UVerticalBoxSlot* S = Detail->AddChildToVerticalBox(ItemName)) S->SetPadding(FMargin(0, 0, 0, 8));
  ItemCompare = WidgetTree->ConstructWidget<UDrStatCompare>();
  USizeBox* CompareBox = WidgetTree->ConstructWidget<USizeBox>();
  CompareBox->SetWidthOverride(260.f);
  CompareBox->AddChild(ItemCompare);
  Detail->AddChildToVerticalBox(CompareBox);
  if (UHorizontalBoxSlot* S = Inventory->AddChildToHorizontalBox(Detail)) S->SetVerticalAlignment(VAlign_Top);
  Add(Section(LOCTEXT("InventoryTitle", "인벤토리 칸(UDrItemSlot·UDrItemGrid) + 능력치 비교(UDrStatCompare) · 십자키로 칸 이동(줄 끝은 이웃 줄로), 희귀도·장착 E·NEW(보면 사라짐)·수량"), Inventory));

  // 옵션 줄: 좌우는 줄 안 조작 부품 몫, 위아래는 이웃 줄(목록으로 이음).
  UVerticalBox* Options = WidgetTree->ConstructWidget<UVerticalBox>();
  TArray<UWidget*> OptionChain;
  auto Option = [&](const FText& Label, UWidget* Control) {
    UDrOptionRow* Row = WidgetTree->ConstructWidget<UDrOptionRow>();
    Row->Label = Label;
    Row->SetControl(Control);
    if (UVerticalBoxSlot* S = Options->AddChildToVerticalBox(Row)) S->SetPadding(FMargin(0, 2));
    OptionChain.Add(Row);
  };
  UDrHorizontalSelector* Difficulty = WidgetTree->ConstructWidget<UDrHorizontalSelector>();
  Difficulty->SetOptions({LOCTEXT("OptEasy", "쉬움"), LOCTEXT("OptNormal", "보통"), LOCTEXT("OptHard", "어려움")});
  Difficulty->SetSelectedIndex(1);
  Option(LOCTEXT("OptDifficulty", "난이도"), Difficulty);
  UDrSlider* Brightness = WidgetTree->ConstructWidget<UDrSlider>();
  Brightness->SetValue(.6f);
  Option(LOCTEXT("OptBrightness", "밝기"), Brightness);
  UDrSwitch* Subtitles = WidgetTree->ConstructWidget<UDrSwitch>();
  Subtitles->SetOn(true);
  Option(LOCTEXT("OptSubtitles", "자막"), Subtitles);
  DrUIInput::ChainVertical(OptionChain, false);
  USizeBox* OptionsBox = WidgetTree->ConstructWidget<USizeBox>();
  OptionsBox->SetWidthOverride(620.f);
  OptionsBox->AddChild(Options);
  Add(Section(LOCTEXT("OptionTitle", "옵션 줄(UDrOptionRow) · 좌우는 줄 안 조작 부품(선택기·슬라이더·스위치)이 쓰고, 위아래는 이웃 줄로"), OptionsBox));

  // 아무 버튼이나 누르세요 + 접근성·피드백.
  UHorizontalBox* Bottom = Row();
  UVerticalBox* AnyKey = WidgetTree->ConstructWidget<UVerticalBox>();
  AnyKeyDemo = WidgetTree->ConstructWidget<UDrPressAnyKey>();
  AnyKeyDemo->Text = LOCTEXT("PressAnyKey", "아무 버튼이나 누르세요");
  AnyKeyDemo->bConsumeInput = false;  // 갤러리 조작은 계속 되게
  AnyKeyDemo->OnPressed.AddUniqueDynamic(this, &ThisClass::HandleAnyKey);
  if (UVerticalBoxSlot* S = AnyKey->AddChildToVerticalBox(AnyKeyDemo)) S->SetPadding(FMargin(0, 6, 0, 10));
  AnyKeyResult = MakeText(LOCTEXT("AnyKeyWaiting", "기다리는 중…"), TEXT("caption"), TEXT("ink-muted"));
  AnyKey->AddChildToVerticalBox(AnyKeyResult);
  UDrButton* Again = MakeButton(LOCTEXT("AnyKeyAgain", "다시 기다리기"), EDrButtonVariant::Ghost);
  Again->OnClicked().AddWeakLambda(this, [this] { if (AnyKeyDemo) AnyKeyDemo->ResetListening(); if (AnyKeyResult) AnyKeyResult->SetText(LOCTEXT("AnyKeyWaiting", "기다리는 중…")); });
  if (UVerticalBoxSlot* S = AnyKey->AddChildToVerticalBox(Again)) { S->SetHorizontalAlignment(HAlign_Left); S->SetPadding(FMargin(0, 8, 0, 0)); }
  if (UHorizontalBoxSlot* S = Bottom->AddChildToHorizontalBox(Section(LOCTEXT("AnyKeyTitle", "아무 버튼이나 누르세요(UDrPressAnyKey)"), AnyKey))) { S->SetSize(FSlateChildSize(ESlateSizeRule::Fill)); S->SetPadding(FMargin(0, 0, 16, 0)); }
  UVerticalBox* Access = WidgetTree->ConstructWidget<UVerticalBox>();
  UHorizontalBox* ScaleRow = Row();
  Put(ScaleRow, MakeText(LOCTEXT("TextScale", "글자 크기"), TEXT("label"), TEXT("ink-muted")));
  UDrSlider* Scale = WidgetTree->ConstructWidget<UDrSlider>();
  Scale->SetMinValue(.8f);
  Scale->SetMaxValue(1.6f);
  Scale->SetStepSize(.1f);
  Scale->SetValue(UDrUIThemeSubsystem::Get() ? UDrUIThemeSubsystem::Get()->GetTextScale() : 1.f);
  Scale->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleTextScale);
  USizeBox* ScaleBox = WidgetTree->ConstructWidget<USizeBox>();
  ScaleBox->SetWidthOverride(220.f);
  ScaleBox->AddChild(Scale);
  Put(ScaleRow, ScaleBox);
  if (UVerticalBoxSlot* S = Access->AddChildToVerticalBox(ScaleRow)) S->SetPadding(FMargin(0, 0, 0, 10));
  for (const bool bSound : {true, false}) {
    UDrSwitch* Switch = WidgetTree->ConstructWidget<UDrSwitch>();
    Switch->Label = bSound ? LOCTEXT("UISound", "UI 소리(포커스·확인·뒤로·오류)") : LOCTEXT("UIHaptic", "패드 진동(패드로 조작 중일 때)");
    const UDrUIThemeSubsystem* Subsystem = UDrUIThemeSubsystem::Get();
    Switch->SetOn(!Subsystem || (bSound ? Subsystem->IsUISounds() : Subsystem->IsUIHaptics()));
    Switch->OnClicked().AddWeakLambda(this, [Switch, bSound] {
      if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) { if (bSound) S->SetUISounds(Switch->IsOn()); else S->SetUIHaptics(Switch->IsOn()); }
    });
    if (UVerticalBoxSlot* S = Access->AddChildToVerticalBox(Switch)) { S->SetHorizontalAlignment(HAlign_Left); S->SetPadding(FMargin(0, 0, 0, 6)); }
  }
  if (UHorizontalBoxSlot* S = Bottom->AddChildToHorizontalBox(Section(LOCTEXT("AccessTitle", "접근성·피드백 · 글자 크기 배율, UI 소리·진동"), Access))) S->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
  Add(Bottom);
  return Page;
}

void UDrGlassGallery::HandleGlyphChoice(int32 Index) {
  static const EDrUIGamepadGlyphs Choices[] = {EDrUIGamepadGlyphs::Auto, EDrUIGamepadGlyphs::Xbox, EDrUIGamepadGlyphs::PlayStation, EDrUIGamepadGlyphs::Nintendo};
  if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get(); S && Index >= 0 && Index < UE_ARRAY_COUNT(Choices)) S->SetGamepadGlyphs(Choices[Index]);
}

void UDrGlassGallery::HandleTextScale(float Value) {
  if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) S->SetTextScale(Value);
}

void UDrGlassGallery::HandleSlotFocused(int32 Index) {
  const UDrItemSlot* ItemSlot = ItemGrid ? ItemGrid->GetSlot(Index) : nullptr;
  if (!ItemSlot || !ItemName || !ItemCompare) return;
  if (ItemSlot->Item.bEmpty) { ItemName->SetText(LOCTEXT("EmptySlot", "빈 칸")); ItemCompare->SetRows({}); return; }
  ItemName->SetText(ItemSlot->Item.Name);
  // 칸 번호로 정한 샘플 수치(장착 칸 0번과 비교).
  const float Power = 12.f + Index * 3.f, Guard = 20.f - Index;
  ItemCompare->SetRows({{LOCTEXT("CmpAttack", "공격력"), 12.f, Power, true, 0}, {LOCTEXT("CmpDefense", "방어력"), 20.f, Guard, true, 0},
                        {LOCTEXT("CmpWeight", "무게"), 4.5f, 3.f + (Index % 4) * .8f, false, 1}, {LOCTEXT("CmpSpeed", "공격 속도"), 1.f, 1.f, true, 2}});
}

void UDrGlassGallery::HandleSlotHint(int32 Index, FName HintId) {
  if (Toasts) Toasts->Push(FText::Format(LOCTEXT("SlotHintToast", "칸 {0}: {1}"), Index + 1, FText::FromName(HintId)), EDrNoticeTone::Info);
}

void UDrGlassGallery::HandleAnyKey(FKey Key, bool bGamepad) {
  if (AnyKeyResult) AnyKeyResult->SetText(FText::Format(LOCTEXT("AnyKeyGot", "받음: {0}({1}) — 이 기기를 주 컨트롤러로 삼으면 된다"), Key.GetDisplayName(false), bGamepad ? LOCTEXT("Pad", "패드") : LOCTEXT("KeyMouse", "키보드·마우스")));
}

void UDrGlassGallery::HandleUndo(int32) {
  if (Toasts) Toasts->Push(LOCTEXT("Undone", "되돌렸어요"), EDrNoticeTone::Success);
}

void UDrGlassGallery::HandleSampleSnackbar(int32) {
  // 견본은 물러난 뒤 같은 내용으로 다시 뜬다(차례 줄에 들어가 있다가).
  if (SampleSnackbar) SampleSnackbar->Show(LOCTEXT("SnackSample", "메일 1개를 보관했어요"), LOCTEXT("Undo", "되돌리기"), 0.f);
}

void UDrGlassGallery::HandleSegmentDemo(int32 Index) {
  if (SegmentDemoValue && SegmentDemoOptions.IsValidIndex(Index))
    SegmentDemoValue->SetText(FText::Format(LOCTEXT("SegmentValue", "고른 값: {0}"), SegmentDemoOptions[Index]));
}

void UDrGlassGallery::HandleSliderDemo(float) {
  // 어느 슬라이더가 바뀌었는지 이벤트가 알려 주지 않으므로 전부 다시 쓴다(몇 개뿐).
  for (const auto& [Slider, Text] : SliderDemoValues) if (Slider && Text) Text->SetText(Slider->GetBubbleText());
}

void UDrGlassGallery::HandleTransparency(float Value) {
  if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) S->SetSurfaceTransparency(Value);
}

void UDrGlassGallery::HandleThemeChoice(int32 Index) {
  ModeIndex = Index;
  ApplyGalleryTheme();
}

void UDrGlassGallery::HandleStyleChoice(int32 Index) {
  StyleIndex = Index;
  ApplyGalleryTheme();
}

void UDrGlassGallery::ApplyGalleryTheme() {
  const FName Style = StyleIds.IsValidIndex(StyleIndex) ? StyleIds[StyleIndex] : FName(TEXT("glass"));
  if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) S->SetTheme(*FString::Printf(TEXT("%s-%s"), *Style.ToString(), ModeIndex == 1 ? TEXT("dark") : TEXT("light")));
}

void UDrGlassGallery::SelectTheme(int32 InStyleIndex, int32 InModeIndex) {
  StyleIndex = InStyleIndex;
  ModeIndex = InModeIndex;
  if (StyleChoice) StyleChoice->SetSelectedIndex(StyleIndex);
  if (ThemeChoice) ThemeChoice->SetSelectedIndex(ModeIndex);
  ApplyGalleryTheme();
}

void UDrGlassGallery::HandleQualityChoice(int32 Index) {
  static const EDrUISurfaceQuality Levels[] = {EDrUISurfaceQuality::High, EDrUISurfaceQuality::Medium, EDrUISurfaceQuality::Low};
  if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get(); S && Index >= 0 && Index < UE_ARRAY_COUNT(Levels)) S->SetSurfaceQuality(Levels[Index]);
}

void UDrGlassGallery::Build() {
  UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>();
  WidgetTree->RootWidget = Root;
  // 바텀시트·코치마크: 갤러리 전체를 덮는 층(닫혀 있으면 접힘).
  Sheet = WidgetTree->ConstructWidget<UDrBottomSheet>();
  Sheet->Title = LOCTEXT("SheetTitle", "공유하기");
  UVerticalBox* SheetBody = WidgetTree->ConstructWidget<UVerticalBox>();
  for (const FText& Line : {LOCTEXT("SheetLine1", "친구에게 보내기"), LOCTEXT("SheetLine2", "링크 복사"), LOCTEXT("SheetLine3", "스크린샷 저장")}) {
    UDrListRow* Row = WidgetTree->ConstructWidget<UDrListRow>();
    Row->SetContent(Line, FText::GetEmpty(), FText::GetEmpty());
    Row->OnClicked().AddWeakLambda(this, [this] { if (Sheet) Sheet->Close(); });
    SheetBody->AddChildToVerticalBox(Row);
  }
  Sheet->SetBody(SheetBody);
  Coach = WidgetTree->ConstructWidget<UDrCoachMark>();
  if (UOverlaySlot* S = Root->AddChildToOverlay(CreateWidget<UDrGlassBackdrop>(this, UDrGlassBackdrop::StaticClass()))) { S->SetHorizontalAlignment(HAlign_Fill); S->SetVerticalAlignment(VAlign_Fill); }
  UVerticalBox* Column = WidgetTree->ConstructWidget<UVerticalBox>();
  if (UOverlaySlot* S = Root->AddChildToOverlay(Column)) { S->SetHorizontalAlignment(HAlign_Fill); S->SetVerticalAlignment(VAlign_Fill); S->SetPadding(FMargin(32)); }

  // 위 조작 바(유리, 흐림 있음).
  UDrSurface* Bar = WidgetTree->ConstructWidget<UDrSurface>();
  Bar->RadiusToken = TEXT("radius-pill");
  Bar->PaddingToken = TEXT("space-3");
  Bar->SetElevation(TEXT("shadow-glass"));
  UHorizontalBox* BarRow = WidgetTree->ConstructWidget<UHorizontalBox>();
  Bar->SetContent(BarRow);
  auto BarAdd = [BarRow](UWidget* W, bool bFill = false) {
    if (UHorizontalBoxSlot* S = BarRow->AddChildToHorizontalBox(W)) { S->SetVerticalAlignment(VAlign_Center); S->SetPadding(FMargin(6, 0)); if (bFill) S->SetSize(FSlateChildSize(ESlateSizeRule::Fill)); }
  };
  BarAdd(MakeText(LOCTEXT("GalleryTitle", "DrUIKit 갤러리"), TEXT("heading")));
  BarAdd(WidgetTree->ConstructWidget<USpacer>(), true);
  ThemeChoice = WidgetTree->ConstructWidget<UDrSegmentedControl>();
  ThemeChoice->SetOptions({LOCTEXT("Light", "밝게"), LOCTEXT("Dark", "어둡게")});
  ThemeChoice->OnSelectionChanged.AddUniqueDynamic(this, &ThisClass::HandleThemeChoice);
  BarAdd(ThemeChoice);
  QualityChoice = WidgetTree->ConstructWidget<UDrSegmentedControl>();
  QualityChoice->SetOptions({LOCTEXT("High", "품질 높음"), LOCTEXT("Medium", "보통"), LOCTEXT("Low", "낮음")});
  QualityChoice->OnSelectionChanged.AddUniqueDynamic(this, &ThisClass::HandleQualityChoice);
  BarAdd(QualityChoice);
  // 표면 투명도(0 불투명 ~ .5 테마 그대로 ~ 1 가장 투명). 유리 바·카드가 함께 바뀐다.
  BarAdd(MakeText(LOCTEXT("Transparency", "투명도"), TEXT("label"), TEXT("ink-muted")));
  UDrSlider* Transparency = TransparencySlider = WidgetTree->ConstructWidget<UDrSlider>();
  Transparency->SetValue(UDrUIThemeSubsystem::Get() ? UDrUIThemeSubsystem::Get()->GetSurfaceTransparency() : .5f);
  Transparency->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleTransparency);
  USizeBox* TransparencySize = WidgetTree->ConstructWidget<USizeBox>();
  TransparencySize->SetWidthOverride(140.f);
  TransparencySize->AddChild(Transparency);
  BarAdd(TransparencySize);
  MotionSwitch = WidgetTree->ConstructWidget<UDrSwitch>();
  MotionSwitch->Label = LOCTEXT("ReduceMotion", "움직임 줄이기");
  MotionSwitch->OnClicked().AddWeakLambda(this, [this] { if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) S->SetReduceMotion(MotionSwitch->IsOn()); });
  BarAdd(MotionSwitch);
  if (UVerticalBoxSlot* S = Column->AddChildToVerticalBox(Bar)) S->SetPadding(FMargin(0, 0, 0, 16));

  // 탭(알약형 UDrTabList) + 페이지(UCommonAnimatedSwitcher). 탭 줄 오른쪽에 스타일 전환(불러온 스타일 플러그인들).
  UHorizontalBox* TabRow = WidgetTree->ConstructWidget<UHorizontalBox>();
  if (UVerticalBoxSlot* S = Column->AddChildToVerticalBox(TabRow)) S->SetPadding(FMargin(0, 0, 0, 16));
  PageTabs = WidgetTree->ConstructWidget<UDrTabList>();
  PageTabs->SetPaging(EDrTabPaging::Bumpers);  // LB·RB(Q·E)로 페이지 넘김, 양 끝에 키 모양
  if (UHorizontalBoxSlot* S = TabRow->AddChildToHorizontalBox(PageTabs)) S->SetVerticalAlignment(VAlign_Center);
  if (UHorizontalBoxSlot* S = TabRow->AddChildToHorizontalBox(WidgetTree->ConstructWidget<USpacer>())) S->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
  TArray<FText> StyleNames;
  for (const FDrUIStyleInfo& Info : DrUIStyle::GetLoadedStyles()) { StyleIds.Add(Info.Id); StyleNames.Add(Info.Name); }
  if (StyleIds.Num() > 1) {
    // 스타일이 많아 알약 줄 대신 드롭다운.
    StyleChoice = WidgetTree->ConstructWidget<UDrDropdown>();
    StyleChoice->SetOptions(StyleNames);
    StyleChoice->OnSelectionChanged.AddUniqueDynamic(this, &ThisClass::HandleStyleChoice);
    USizeBox* StyleBox = WidgetTree->ConstructWidget<USizeBox>();
    StyleBox->SetWidthOverride(168.f);
    StyleBox->AddChild(StyleChoice);
    if (UHorizontalBoxSlot* S = TabRow->AddChildToHorizontalBox(StyleBox)) S->SetVerticalAlignment(VAlign_Center);
  }
  Pages = WidgetTree->ConstructWidget<UDrAnimatedSwitcher>();  // 페이지 넘김도 DrUIKit 전환기(움직임 줄이기면 바로)
  if (UVerticalBoxSlot* S = Column->AddChildToVerticalBox(Pages)) S->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
  PageTabs->SetLinkedSwitcher(Pages);
  const TArray<TPair<FText, UWidget*>> PageList = {
    {LOCTEXT("PageFoundation", "기초"), BuildFoundationPage()},
    {LOCTEXT("PageButtons", "버튼"), BuildButtonPage()},
    {LOCTEXT("PageSelection", "선택"), BuildSelectionPage()},
    {LOCTEXT("PageStatus", "상태"), BuildStatusPage()},
    {LOCTEXT("PageNotice", "알림"), BuildNoticePage()},
    {LOCTEXT("PageInput", "입력"), BuildInputPage()},
    {LOCTEXT("PageGame", "게임용"), BuildGamePage()},
    {LOCTEXT("PageNavigation", "탐색·표시"), BuildNavigationPage()},
    {LOCTEXT("PageExtended", "2차·확장"), BuildExtendedPage()},
    {LOCTEXT("PageNavigation2", "2차·탐색"), BuildNavigation2Page()},
    {LOCTEXT("PageExpression", "2차·표현"), BuildExpressionPage()},
    {LOCTEXT("PageGamepad", "게임패드"), BuildGamepadPage()}};
  for (int32 I = 0; I < PageList.Num(); ++I) {
    UDrScrollBox* Scroll = WidgetTree->ConstructWidget<UDrScrollBox>();  // 얇은 막대 + 가장자리 그늘
    // 스크롤 상자는 내용 밖을 자른다. 카드 그림자(shadow-glass)가 잘리지 않게 양옆·아래 여백을 둔다.
    if (UScrollBoxSlot* S = Cast<UScrollBoxSlot>(Scroll->AddChild(PageList[I].Value))) S->SetPadding(FMargin(32.f, 0.f, 32.f, 56.f));
    Pages->AddChild(Scroll);
    PageTabs->AddTab(PageId(I), PageList[I].Key, Scroll);
    PageBodies.Add(Cast<UPanelWidget>(PageList[I].Value));
  }
  PageTabs->OnTabSelected.AddUniqueDynamic(this, &ThisClass::HandlePageTabSelected);
  // 아래 행동 안내 바: 포커스 부품의 행동 + 갤러리 공통(선택, 페이지 넘김).
  UDrActionBar* Hints = WidgetTree->ConstructWidget<UDrActionBar>();
  Hints->SetBaseHints({{TEXT("Select"), EKeys::Gamepad_FaceButton_Bottom, EKeys::Enter, LOCTEXT("HintSelect", "선택")},
                       {TEXT("Page"), EKeys::Gamepad_RightShoulder, EKeys::E, LOCTEXT("HintPage", "다음 페이지")}});
  Hints->SetStatusText(LOCTEXT("HintStatus", "패드·키보드로도 모든 부품을 조작할 수 있다"));
  if (UVerticalBoxSlot* S = Column->AddChildToVerticalBox(Hints)) S->SetPadding(FMargin(0, 12, 0, 0));

  // 떠 있는 층: 토스트는 위 가운데, 스낵바는 아래 가운데(갤러리 전체 위).
  Toasts = WidgetTree->ConstructWidget<UDrToastStack>();
  if (UOverlaySlot* S = Root->AddChildToOverlay(Toasts)) { S->SetHorizontalAlignment(HAlign_Center); S->SetVerticalAlignment(VAlign_Top); S->SetPadding(FMargin(0, 24, 0, 0)); }
  // 바텀시트·코치마크는 맨 위 층(스낵바 뒤에 붙인다). 페이지가 코치마크 단계를 등록하므로 위젯은 먼저 만들어 두었다.
  if (UOverlaySlot* S = Root->AddChildToOverlay(Sheet)) { S->SetHorizontalAlignment(HAlign_Fill); S->SetVerticalAlignment(VAlign_Fill); }
  if (UOverlaySlot* S = Root->AddChildToOverlay(Coach)) { S->SetHorizontalAlignment(HAlign_Fill); S->SetVerticalAlignment(VAlign_Fill); }
  Snackbar = WidgetTree->ConstructWidget<UDrSnackbar>();
  Snackbar->OnAction.AddUniqueDynamic(this, &ThisClass::HandleUndo);
  if (UOverlaySlot* S = Root->AddChildToOverlay(Snackbar)) { S->SetHorizontalAlignment(HAlign_Center); S->SetVerticalAlignment(VAlign_Bottom); S->SetPadding(FMargin(0, 0, 0, 32)); }
  // 콘솔 게임 메뉴: 맨 위를 꽉 덮는 화면(닫혀 있으면 접힘).
  ConsoleMenu = CreateWidget<UDrGlassConsoleMenu>(this, UDrGlassConsoleMenu::StaticClass());
  ConsoleMenu->SetVisibility(ESlateVisibility::Collapsed);
  if (UOverlaySlot* S = Root->AddChildToOverlay(ConsoleMenu)) { S->SetHorizontalAlignment(HAlign_Fill); S->SetVerticalAlignment(VAlign_Fill); }
}

int32 UDrGlassGallery::GetPageCount() const { return Pages ? Pages->GetNumWidgets() : 0; }

void UDrGlassGallery::ShowPage(int32 Index) {
  if (PageTabs && Index >= 0 && Index < GetPageCount()) PageTabs->SelectTabByID(PageId(Index), true);
}

TSharedRef<SWidget> UDrGlassGallery::RebuildWidget() {
  // 트리는 여기서 만든다(NativeOnInitialized는 이보다 먼저 불려 부품이 아직 없다). 첫 선택·캡처 준비도 만든 직후에.
  if (WidgetTree && !WidgetTree->RootWidget) {
    Build();
    ShowPage(0);
    if (StyleChoice) StyleChoice->SetSelectedIndex(0);
    if (ThemeChoice) ThemeChoice->SetSelectedIndex(0);
    if (QualityChoice) QualityChoice->SetSelectedIndex(0);
    if (FParse::Param(FCommandLine::Get(), TEXT("DrUIGalleryCapture")) && !CaptureTicker.IsValid()) {
      // 캡처는 몇십 프레임만 기다리므로 움직임(인디케이터·페이지 전환)을 끄고 찍는다. 스위치도 켜진 모습으로 맞춘다.
      if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) S->SetReduceMotion(true);
      if (MotionSwitch) MotionSwitch->SetOn(true);
      if (Pages) Pages->SetDisableTransitionAnimation(true);
      CaptureTicker = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this, &ThisClass::CaptureStep));
    }
    if (FParse::Param(FCommandLine::Get(), TEXT("DrUIGamepadTour")) && !TourTicker.IsValid()) {
      if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) S->SetReduceMotion(true);
      if (Pages) Pages->SetDisableTransitionAnimation(true);
      TourTicker = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateUObject(this, &ThisClass::TourStep));
    }
  }
  return Super::RebuildWidget();
}

void UDrGlassGallery::NativeDestruct() {
  FTSTicker::GetCoreTicker().RemoveTicker(CaptureTicker);
  FTSTicker::GetCoreTicker().RemoveTicker(TourTicker);
  Super::NativeDestruct();
}

bool UDrGlassGallery::CaptureStep(float DeltaTime) {
  // 스타일 × 밝게·어둡게 × 페이지마다: 적용 → 30프레임 기다림(레이아웃·글꼴 안정) → 찍기.
  // 페이지가 화면보다 길면 끝까지 내린 화면을 한 장 더(_<페이지>b).
  // 이어서 밝은 테마의 투명도 0·1과 오버레이 5종, 마지막으로 선택한 테마별 콘솔 메뉴를 찍는다.
  // 시간이 아니라 프레임으로 센다: 화면 없이 렌더링(-RenderOffscreen)하면 틱 시간이 실제와 맞지 않았다.
  if (CaptureThemes.IsEmpty()) {
    FString Only;
    FParse::Value(FCommandLine::Get(), TEXT("DrUIGalleryStyles="), Only, false);  // 쉼표에서 멈추지 않게
    TArray<FString> OnlyIds;
    Only.ParseIntoArray(OnlyIds, TEXT(","));
    for (int32 Style = 0; Style < FMath::Max(StyleIds.Num(), 1); ++Style)
      if (OnlyIds.IsEmpty() || !StyleIds.IsValidIndex(Style) || OnlyIds.Contains(StyleIds[Style].ToString())) CaptureThemes.Append({{Style, 0}, {Style, 1}});
  }
  static const float Transparencies[] = {0.f, 1.f};
  const TFunction<void(bool)> ToggleConsole = [this](bool bOn) { if (ConsoleMenu) { if (bOn) ConsoleMenu->Open(); else ConsoleMenu->Close(); } };
  // 기존 오버레이는 밝은 테마에서 한 장씩 찍는다.
  struct FOverlayShot { const TCHAR* Name; TFunction<void(bool)> Toggle; };
  const FOverlayShot Overlays[] = {
    {TEXT("sheet"), [this](bool bOn) { if (Sheet) { if (bOn) Sheet->Open(); else Sheet->Close(); } }},
    {TEXT("coach"), [this](bool bOn) { if (Coach) { if (bOn) Coach->Start(); else Coach->Finish(true); } }},
    {TEXT("popover"), [this](bool bOn) { if (PopoverDemo) { if (bOn) PopoverDemo->Open(); else PopoverDemo->Close(); } }},
    {TEXT("console"), ToggleConsole},
    {TEXT("confirm"), [this](bool bOn) {
       UDrUIFlowSubsystem* Flow = UDrUIFlowSubsystem::Get(this);
       if (!Flow) return;
       if (bOn) {
         CaptureDialog = Flow->ShowConfirm(LOCTEXT("CapConfirm", "슬롯 2를 삭제할까요?"), LOCTEXT("CapConfirmBody", "삭제한 저장 데이터는 되돌릴 수 없어요."), LOCTEXT("CapDel", "삭제"), FText::GetEmpty(), true);
       }
       else if (CaptureDialog) { CaptureDialog->Resolve(false); CaptureDialog = nullptr; }
     }}};
  const int32 ThemeShots = CaptureThemes.Num() * GetPageCount();
  const int32 Total = ThemeShots + UE_ARRAY_COUNT(Transparencies);
  CaptureWait -= 1.f;
  if (CaptureWait > 0.f) return true;
  const auto ThemeName = [this](const TPair<int32, int32>& Theme) {
    return FString::Printf(TEXT("%s-%s"), StyleIds.IsValidIndex(Theme.Key) ? *StyleIds[Theme.Key].ToString() : TEXT("glass"), Theme.Value ? TEXT("dark") : TEXT("light"));
  };
  if (CaptureIndex >= Total) {
    const int32 Extra = CaptureIndex - Total;
    const int32 ConsoleIndex = Extra - UE_ARRAY_COUNT(Overlays);
    const bool bConsoleShot = ConsoleIndex >= 0;
    if (bConsoleShot && !CaptureThemes.IsValidIndex(ConsoleIndex)) { FPlatformMisc::RequestExit(false, TEXT("DrUIGalleryCapture")); return false; }
    const TPair<int32, int32> CaptureTheme = bConsoleShot ? CaptureThemes[ConsoleIndex] : TPair<int32, int32>(0, 0);
    const TFunction<void(bool)>& Toggle = bConsoleShot ? ToggleConsole : Overlays[Extra].Toggle;
    const int32 OverlayPage = 9;  // 2차·탐색(바텀시트·코치마크·팝오버가 있는 페이지)
    if (!bCaptureShotPending) {
      SelectTheme(CaptureTheme.Key, CaptureTheme.Value);
      HandleTransparency(.5f);
      if (TransparencySlider) TransparencySlider->SetValue(.5f);
      ShowPage(OverlayPage);
      // 즉시 끝으로(ScrollToEnd는 다음 틱에 처리되어 코치마크의 '대상 보이게 굴리기'를 덮는다).
      if (UScrollBox* Scroll = Cast<UScrollBox>(Pages->GetWidgetAtIndex(OverlayPage))) Scroll->SetScrollOffset(Scroll->GetScrollOffsetOfEnd());
      Toggle(true);
      if (bConsoleShot) {
        // 메뉴를 연 프레임이 지난 뒤 실제 Slate 버튼에 탐색 포커스를 준다.
        FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateWeakLambda(this, [this, Frames = 3](float) mutable {
          if (--Frames > 0) return true;
          if (ConsoleMenu) DrUIInput::FocusWidget(ConsoleMenu->GetDepth1Row(0));
          return false;
        }));
      }
      bCaptureShotPending = true;
      CaptureWait = 40.f;
      return true;
    }
    const FString ShotName = bConsoleShot ? FString::Printf(TEXT("DrUIGallery_console_%s.png"), *ThemeName(CaptureTheme))
                                         : FString::Printf(TEXT("DrUIGallery_overlay_%s.png"), Overlays[Extra].Name);
    if (bConsoleShot) {
      const UWidget* FirstRow = ConsoleMenu ? ConsoleMenu->GetDepth1Row(0) : nullptr;
      UE_CLOG(!FirstRow || (!FirstRow->HasFocusedDescendants() && !FirstRow->HasKeyboardFocus()), LogTemp, Warning,
        TEXT("콘솔 메뉴 캡처에서 첫 행에 포커스가 없습니다 (%s)."), *ShotName);
    }
    FScreenshotRequest::RequestScreenshot(FPaths::ScreenShotDir() / ShotName, true, false);
    bCaptureShotPending = false;
    ++CaptureIndex;
    // 찍기 요청은 다음 프레임에 처리되므로 닫기는 조금 뒤에.
    FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateWeakLambda(this, [Close = Toggle, Frames = 3](float) mutable { if (--Frames > 0) return true; Close(false); return false; }));
    CaptureWait = 15.f;
    return true;
  }
  const bool bTransparencyShot = CaptureIndex >= ThemeShots;
  const int32 ThemeIndex = bTransparencyShot ? 0 : CaptureIndex / GetPageCount();
  const TPair<int32, int32> CaptureTheme = bTransparencyShot ? TPair<int32, int32>(0, 0) : CaptureThemes[ThemeIndex];
  const FString Theme = ThemeName(CaptureTheme);
  const int32 Page = bTransparencyShot ? 0 : CaptureIndex % GetPageCount();
  UScrollBox* PageScroll = Pages ? Cast<UScrollBox>(Pages->GetWidgetAtIndex(Page)) : nullptr;
  if (!bCaptureShotPending) {
    SelectTheme(CaptureTheme.Key, CaptureTheme.Value);
    if (bTransparencyShot) {
      const float Value = Transparencies[CaptureIndex - ThemeShots];
      if (TransparencySlider) TransparencySlider->SetValue(Value);
      HandleTransparency(Value);
    }
    ShowPage(Page);
    if (PageScroll) PageScroll->ScrollToStart();
    bCaptureShotPending = true;
    bCaptureScrolled = false;
    CaptureWait = 30.f;
    return true;
  }
  const FString ShotName = bTransparencyShot ? FString::Printf(TEXT("DrUIGallery_transparency_%.0f"), Transparencies[CaptureIndex - ThemeShots])
                                             : FString::Printf(TEXT("DrUIGallery_%s_%d%s"), *Theme, Page, bCaptureScrolled ? TEXT("b") : TEXT(""));
  FScreenshotRequest::RequestScreenshot(FPaths::ScreenShotDir() / (ShotName + TEXT(".png")), true, false);
  CaptureWait = 10.f;
  if (!bTransparencyShot && !bCaptureScrolled && PageScroll && PageScroll->GetScrollOffsetOfEnd() > 40.f) {
    // 아래가 더 있으면 끝까지 내려 한 장 더.
    bCaptureScrolled = true;
    PageScroll->ScrollToEnd();
    CaptureWait = 30.f;
    return true;
  }
  bCaptureShotPending = false;
  ++CaptureIndex;
  return true;
}

namespace {
// 합성 마우스 입력(둘러보기용): 위젯 가운데로 옮기고 누른다.
FVector2D GTourCursor(10.f, 10.f);
FVector2D CenterOf(const UWidget* Widget) {
  if (!Widget) return GTourCursor;
  const FGeometry& G = Widget->GetCachedGeometry();
  return FVector2D(G.LocalToAbsolute(G.GetLocalSize() * .5f));
}
void TourMouseMove(FVector2D To) {
  FSlateApplication& App = FSlateApplication::Get();
  // 몇 번에 나눠 옮긴다(입력 종류가 마우스로 바뀌는 문턱을 넘게).
  for (int32 I = 1; I <= 4; ++I) {
    const FVector2D Next = FMath::Lerp(GTourCursor, To, I / 4.f), Last = FMath::Lerp(GTourCursor, To, (I - 1) / 4.f);
    App.ProcessMouseMoveEvent(FPointerEvent(0, Next, Last, TSet<FKey>(), EKeys::Invalid, 0.f, FModifierKeysState()));
  }
  GTourCursor = To;
}
void TourClick(FVector2D At, FKey Button) {
  TourMouseMove(At);
  FSlateApplication& App = FSlateApplication::Get();
  App.ProcessMouseButtonDownEvent(nullptr, FPointerEvent(0, At, At, TSet<FKey>{Button}, Button, 0.f, FModifierKeysState()));
  App.ProcessMouseButtonUpEvent(FPointerEvent(0, At, At, TSet<FKey>(), Button, 0.f, FModifierKeysState()));
}
}

bool UDrGlassGallery::TourStep(float DeltaTime) {
  // 합성 입력(슬레이트에 키·마우스를 넣는다 — CommonInput도 그 장치로 본다)으로 둘러보며 찍는다. 프레임으로 센다.
  struct FStep { FKey Key; TFunction<void()> Action; const TCHAR* Shot; };
  auto Click = [](TFunction<UWidget*()> Target, FKey Button = EKeys::LeftMouseButton) { return [Target, Button] { TourClick(CenterOf(Target()), Button); }; };
  auto Hover = [](TFunction<UWidget*()> Target) { return [Target] { TourMouseMove(CenterOf(Target())); }; };
  auto D1 = [this](int32 I) { return TFunction<UWidget*()>([this, I] { return ConsoleMenu ? ConsoleMenu->GetDepth1Row(I) : nullptr; }); };
  auto D2 = [this](int32 I) { return TFunction<UWidget*()>([this, I] { return ConsoleMenu ? ConsoleMenu->GetDepth2Item(I) : nullptr; }); };
  const FKey Up = EKeys::Gamepad_DPad_Up, Down = EKeys::Gamepad_DPad_Down, Left = EKeys::Gamepad_DPad_Left, Right = EKeys::Gamepad_DPad_Right, A = EKeys::Gamepad_FaceButton_Bottom, B = EKeys::Gamepad_FaceButton_Right;
  const TArray<FStep> Steps = {
    {EKeys::Invalid, nullptr, nullptr},
    {EKeys::Gamepad_LeftShoulder, nullptr, TEXT("01_lb_wraps_to_gamepad_page")},
    {Down, nullptr, TEXT("02_down")},
    {Down, nullptr, TEXT("03_down")},
    {Down, nullptr, TEXT("04_down")},
    {Down, nullptr, TEXT("05_down")},
    {Right, nullptr, TEXT("06_right")},
    {EKeys::Invalid, [] { if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) S->SetGamepadGlyphs(EDrUIGamepadGlyphs::PlayStation); }, TEXT("07_playstation_glyphs")},
    {EKeys::Invalid, [] { if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) S->SetGamepadGlyphs(EDrUIGamepadGlyphs::Nintendo); }, TEXT("08_switch_glyphs")},
    {EKeys::Invalid, [] { if (UDrUIThemeSubsystem* S = UDrUIThemeSubsystem::Get()) S->SetGamepadGlyphs(EDrUIGamepadGlyphs::Xbox); }, nullptr},
    // 콘솔 게임 메뉴: 뎁스 안에서만 움직이는지.
    {EKeys::Gamepad_Special_Left, nullptr, TEXT("09_view_opens_console_menu")},
    {Up, nullptr, TEXT("10_up_wraps_in_depth1")},
    {Left, nullptr, TEXT("11_left_stays_in_depth1")},
    {Right, nullptr, TEXT("12_right_enters_depth2")},
    {Down, nullptr, nullptr},
    {Down, nullptr, TEXT("13_depth2_down_info")},
    {Left, nullptr, TEXT("14_left_back_to_depth1")},
    {Right, nullptr, TEXT("15_right_returns_to_same_row")},
    {A, nullptr, TEXT("16_a_equips")},
    {EKeys::Gamepad_RightShoulder, nullptr, nullptr},
    {EKeys::Gamepad_RightShoulder, nullptr, nullptr},
    {EKeys::Gamepad_RightShoulder, nullptr, TEXT("17_rb_settings_focus_depth1")},
    // 설정 2뎁스: 좌우는 줄 안 조작 부품, 위아래는 이웃 줄.
    {Right, nullptr, TEXT("18_right_into_options")},
    {Right, nullptr, TEXT("19_right_changes_selector")},
    {Down, nullptr, nullptr},
    {Right, nullptr, nullptr},
    {Right, nullptr, TEXT("20_slider_adjusted")},
    {Down, nullptr, nullptr},
    {Right, nullptr, TEXT("21_segment_right_within_row")},
    {Down, nullptr, nullptr},
    {Down, nullptr, nullptr},
    {Down, nullptr, nullptr},
    {Right, nullptr, TEXT("22_radio_right_within_row")},
    {Down, nullptr, nullptr},
    {Right, nullptr, nullptr},
    {Right, nullptr, TEXT("23_stepper_right_stays_in_row")},
    {Down, nullptr, nullptr},
    {A, nullptr, TEXT("24_a_opens_dropdown")},
    {Down, nullptr, TEXT("24b_down_in_list")},
    {B, nullptr, TEXT("25_b_closes_dropdown_focus_back")},
    {Down, nullptr, nullptr},
    {Down, nullptr, nullptr},
    {Down, nullptr, TEXT("26_scrolled_to_dialog_button")},
    {A, nullptr, TEXT("27_a_opens_confirm_over_menu")},
    {Up, nullptr, TEXT("28_up_stays_in_dialog")},
    {B, nullptr, TEXT("29_b_closes_dialog_focus_back")},
    {B, nullptr, TEXT("30_b_back_to_depth1")},
    // 키보드·마우스 ↔ 패드 전환.
    {EKeys::Invalid, Click(D1(1)), TEXT("31_mouse_click_depth1_no_ring")},
    {EKeys::Invalid, Hover(D2(2)), TEXT("32_mouse_hover_depth2_info")},
    {EKeys::Invalid, Click(D2(1)), TEXT("33_mouse_clicks_depth2_directly")},
    {Down, nullptr, TEXT("34_pad_after_mouse_ring_back")},
    {EKeys::Up, nullptr, TEXT("35_keyboard_up_keys_shown")},
    {EKeys::Invalid, Click([this] { return ConsoleMenu ? ConsoleMenu->GetInfoText() : nullptr; }), TEXT("36_mouse_click_empty_area")},
    {Down, nullptr, TEXT("37_pad_restores_focus")},
    {EKeys::Invalid, Click(D1(0), EKeys::RightMouseButton), TEXT("38_right_click_closes")}};
  TourWait -= 1.f;
  if (TourWait > 0.f) return true;
  if (TourIndex >= Steps.Num()) { FPlatformMisc::RequestExit(false, TEXT("DrUIGamepadTour")); return false; }
  const FStep& Step = Steps[TourIndex++];
  if (Step.Key.IsValid()) {
    FSlateApplication& App = FSlateApplication::Get();
    const FKeyEvent Press(Step.Key, FModifierKeysState(), 0, false, 0, 0);
    App.ProcessKeyDownEvent(Press);
    App.ProcessKeyUpEvent(Press);
  }
  if (Step.Action) Step.Action();
  if (Step.Shot) {
    // 다음 단계 전에 찍는다(누름의 결과가 그려진 뒤).
    const FString Name = FString::Printf(TEXT("DrUITour_%s.png"), Step.Shot);
    FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateWeakLambda(this, [Name, Frames = 20](float) mutable {
      if (--Frames > 0) return true;
      FScreenshotRequest::RequestScreenshot(FPaths::ScreenShotDir() / Name, true, false);
      return false;
    }));
  }
  TourWait = TourIndex == 1 ? 60.f : 30.f;
  return true;
}

#undef LOCTEXT_NAMESPACE
