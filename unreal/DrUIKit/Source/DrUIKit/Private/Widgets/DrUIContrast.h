#pragma once

#include "Theme/DrUITheme.h"

namespace DrUIContrast {
inline float Ratio(const FLinearColor& Foreground, const FLinearColor& Background) {
  const auto Luminance = [](const FLinearColor& Color) {
    return .2126f * FMath::Clamp(Color.R, 0.f, 1.f)
      + .7152f * FMath::Clamp(Color.G, 0.f, 1.f) + .0722f * FMath::Clamp(Color.B, 0.f, 1.f);
  };
  const float Back = Luminance(Background);
  const float Front = FMath::Lerp(Back, Luminance(Foreground), Foreground.A);
  return (FMath::Max(Front, Back) + .05f) / (FMath::Min(Front, Back) + .05f);
}

inline constexpr float HoverTint = 1.08f;
inline constexpr float PressedTint = .92f;

inline FName OnSolidFill(const UDrUITheme& Theme, const FLinearColor& Fill, bool bHasInteractionTint) {
  const auto MinimumRatio = [&](FName Token) {
    const FLinearColor Color = Theme.GetColor(Token);
    if (!bHasInteractionTint) return Ratio(Color, Fill);
    return FMath::Min3(Ratio(Color, Fill), Ratio(Color, Fill * HoverTint), Ratio(Color, Fill * PressedTint));
  };
  FName Best = DrUITokens::OnAccent;
  float BestRatio = MinimumRatio(Best);
  if (BestRatio >= 4.5f) return Best;
  for (FName Candidate : {DrUITokens::Ink, DrUITokens::Ground, DrUITokens::OnChip}) {
    if (!Theme.Colors.Contains(Candidate)) continue;
    const float CandidateRatio = MinimumRatio(Candidate);
    if (CandidateRatio > BestRatio) {
      Best = Candidate;
      BestRatio = CandidateRatio;
    }
  }
  return Best;
}
}
