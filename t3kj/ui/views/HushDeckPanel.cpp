#include "HushDeckPanel.h"

#include "core/Paint.h"
#include "core/Theme.h"

namespace t3k::ui {

namespace {

float sensitivityDefault() { return static_cast<float>(scales::hushSensitivityDb().fromDisplay(6)); }
float releaseDefault() { return static_cast<float>(scales::hushReleaseMs().fromDisplay(120)); }

// The gate deck's padding and column geometry (see GateDeckPanel.cpp): two
// knob columns, then the LEARN button in the third.
constexpr int kPadTop = 14, kPadSide = 16, kPadBottom = 8;
constexpr int kSectionWidth = 64;
constexpr int kSectionGap = 18;
constexpr int kLearnHeight = 24;

Knob::Options deckKnob(const char* label, const KnobScale& scale, float def, help::Key help) {
  Knob::Options o;
  o.label = label;
  o.size = theme::kKnobSizeSecondary;
  o.thumb = Knob::Thumb::secondary;
  o.scale = &scale;
  o.defaultValue = def;
  o.help = help;
  return o;
}

}  // namespace

float HushDeckPanel::strengthDefault() { return static_cast<float>(scales::hushStrength().fromDisplay(60)); }

HushDeckPanel::HushDeckPanel(Services& services)
    : backend_(services.backend),
      sensitivity_(services.backend, "hushSensitivity",
                   deckKnob("Sensitivity", scales::hushSensitivityDb(), sensitivityDefault(),
                            help::Key::hushSensitivity)),
      release_(services.backend, "hushRelease",
               deckKnob("Release", scales::hushReleaseMs(), releaseDefault(), help::Key::hushRelease)),
      learn_("LEARN", help::Key::hushLearn) {
  addAndMakeVisible(sensitivity_);
  addAndMakeVisible(release_);
  addAndMakeVisible(learn_);
  learn_.onClick = [this] {
    backend_.hushLearn();
    wasLearning_ = true;
    learn_.setArmed(true);
    startTimerHz(15);
  };
  primaryOnly = true;
  dismissOnAnchorPress = true;
  setSize(kWidth, kHeight);
}

HushDeckPanel::~HushDeckPanel() { stopTimer(); }

void HushDeckPanel::resetDeck(Backend& backend) {
  ParamBinding(backend, "hushStrength").set(strengthDefault());
  ParamBinding(backend, "hushSensitivity").set(sensitivityDefault());
  ParamBinding(backend, "hushRelease").set(releaseDefault());
}

void HushDeckPanel::visibilityChanged() {
  Popover::visibilityChanged();
  if (isVisible() && backend_.hushLearnProgress() >= 0.0f) {
    wasLearning_ = true;
    learn_.setArmed(true);
    startTimerHz(15);
  }
}

void HushDeckPanel::timerCallback() {
  const float p = backend_.hushLearnProgress();
  if (p >= 0.0f) {
    learn_.setLabel(juce::String(juce::roundToInt(p * 100.0f)) + "%");
    return;
  }
  // Done (or never started): back to the plain button.
  stopTimer();
  learn_.setArmed(false);
  learn_.setLabel("LEARN");
  wasLearning_ = false;
}

void HushDeckPanel::paint(juce::Graphics& g) {
  const auto box = getLocalBounds().toFloat();
  paint::fill(g, box, theme::kPanelCorner, theme::kPanelBg);
  paint::border(g, box, theme::kPanelCorner, theme::kBorder);
}

void HushDeckPanel::resized() {
  auto content = contentBounds();
  content.removeFromTop(kPadTop);
  content.removeFromBottom(kPadBottom);
  content.reduce(kPadSide, 0);

  const int height = Knob::heightFor(theme::kKnobSizeSecondary);
  int i = 0;
  for (auto* k : {&sensitivity_, &release_}) {
    k->setBounds(content.getX() + i * (kSectionWidth + kSectionGap),
                 content.getBottom() - height + Knob::kEditorOverflow, kSectionWidth, height);
    ++i;
  }
  const int x = content.getX() + 2 * (kSectionWidth + kSectionGap);
  learn_.setBounds(x, content.getCentreY() - kLearnHeight / 2, content.getRight() - x, kLearnHeight);
}

}  // namespace t3k::ui
