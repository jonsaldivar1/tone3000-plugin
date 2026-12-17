// T3KJ: the faceplate's Hush group, the zero-latency DI de-noiser shared
// with dJONt, Parabola and Hush (shared/Hush.h). The Strength knob and its
// power switch, plus the advanced deck (HushDeckPanel: Sensitivity, Release
// and LEARN). Same gestures as the Gate group it sits beside: right-click
// anywhere on the group (touch-and-hold on the knob) opens the deck;
// Alt/Option-click on the knob resets the knob and the deck together.
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "HushDeckPanel.h"
#include "services/Services.h"
#include "widgets/AccessibleGroup.h"
#include "widgets/DimGroup.h"
#include "widgets/ParamControls.h"
#include "widgets/SecondaryPress.h"

namespace t3k::ui {

class HushGroup : public juce::Component, public SecondaryPressTarget {
public:
  std::unique_ptr<juce::AccessibilityHandler> createAccessibilityHandler() override { return a11y::groupHandler(*this); }
  // Knob + the plate's knob-to-companion gap + the power box (as GateGroup).
  static constexpr int kWidth = theme::kKnobSizeSecondary + 10 + theme::kIconBoxSize;
  static int height() { return Knob::heightFor(theme::kKnobSizeSecondary); }

  explicit HushGroup(Services& services);
  ~HushGroup() override;

  void resized() override;
  void visibilityChanged() override;
  void mouseDown(const juce::MouseEvent& e) override;
  void secondaryPress(const juce::MouseEvent&) override { toggleDeck(); }
  void keyboardContextMenu() override { toggleDeck(); }

private:
  void toggleDeck();

  Services& services_;
  DimGroup dim_;
  ParamKnob strength_;
  ParamPowerButton power_;
  HushDeckPanel deck_;
};

}  // namespace t3k::ui
