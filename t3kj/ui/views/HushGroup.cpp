#include "HushGroup.h"

#include "core/Theme.h"

namespace t3k::ui {

namespace {

constexpr int kGap = 10;  // the plate's knob-to-companion gap (Faceplate's kGroupGap)
constexpr int kChromeLift = theme::faceplateChromeLift(theme::kKnobSizeSecondary);

Knob::Options strengthKnob() {
  Knob::Options o;
  o.label = "Hush";
  o.size = theme::kKnobSizeSecondary;
  o.thumb = Knob::Thumb::secondary;
  o.scale = &scales::hushStrength();
  o.defaultValue = HushDeckPanel::strengthDefault();
  o.help = help::Key::hush;
  return o;
}

}  // namespace

HushGroup::HushGroup(Services& services)
    : services_(services),
      strength_(services.backend, "hushStrength", strengthKnob()),
      power_(services.backend, "hushOn", help::Key::hushPower),
      deck_(services) {
  a11y::makeGroup(*this, "Hush");
  dim_.addAndMakeVisible(strength_);
  dim_.setOff(!power_.value(), false);
  power_.onValueChange = [this](bool on) { dim_.setOff(!on); };
  addAndMakeVisible(dim_);
  addAndMakeVisible(power_);

  strength_.onReset = [this] { HushDeckPanel::resetDeck(services_.backend); };
  strength_.onLongPress = [this] { toggleDeck(); };

  setSize(kWidth, height());
}

HushGroup::~HushGroup() { deck_.close(); }

void HushGroup::visibilityChanged() {
  if (!isVisible()) deck_.close();
}

void HushGroup::mouseDown(const juce::MouseEvent& e) {
  if (isSecondaryPress(e)) toggleDeck();
}

void HushGroup::toggleDeck() {
  if (deck_.isOpen()) {
    deck_.close();
    return;
  }
  deck_.open(strength_, Popover::Align::left, HushDeckPanel::kGap, 0, Popover::Placement::above);
}

void HushGroup::resized() {
  const int baseline = getHeight() - Knob::kEditorOverflow;
  dim_.setBounds(0, 0, theme::kKnobSizeSecondary, getHeight());
  strength_.setTopLeftPosition(0, 0);
  power_.setTopLeftPosition(theme::kKnobSizeSecondary + kGap, baseline - theme::kIconBoxSize + kChromeLift);
}

}  // namespace t3k::ui
