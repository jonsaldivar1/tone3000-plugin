// T3KJ: Hush's advanced panel (right-click the Hush group; touch-and-hold
// the knob). Sensitivity and Release knobs, and LEARN: with the strings
// muted it listens for two seconds and sets each band's noise floor. The
// button reads the progress while it listens. Same family as the gate deck.
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "services/Services.h"
#include "widgets/ChromeTextButton.h"
#include "widgets/ParamControls.h"
#include "widgets/Popover.h"

namespace t3k::ui {

class HushDeckPanel : public Popover, private juce::Timer {
public:
  static constexpr int kWidth = 262;
  static constexpr int kHeight = 85;
  static constexpr int kGap = 6;

  explicit HushDeckPanel(Services& services);
  ~HushDeckPanel() override;

  // Normalised defaults (60 %, 6 dB, 120 ms).
  static float strengthDefault();
  static void resetDeck(Backend& backend);

  void paint(juce::Graphics& g) override;
  void resized() override;
  void visibilityChanged() override;

private:
  void timerCallback() override;

  Backend& backend_;
  ParamKnob sensitivity_, release_;
  ChromeTextButton learn_;
  bool wasLearning_ = false;
};

}  // namespace t3k::ui
