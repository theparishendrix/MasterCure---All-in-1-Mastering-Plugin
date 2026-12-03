#pragma once
#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class MasterCureLookAndFeel : public juce::LookAndFeel_V4
{
public:
    MasterCureLookAndFeel();

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider& slider) override;
};

class PresetCardButton : public juce::Button
{
public:
    PresetCardButton (const juce::String& titleText, const juce::String& subtitleText, bool rockMetalStyle);
    void paintButton (juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;

    void setActive (bool isActive) { active = isActive; repaint(); }

private:
    juce::String title;
    juce::String subtitle;
    bool isRockMetal = false;
    bool active = false;
};

class MasterCureAudioProcessorEditor : public juce::AudioProcessorEditor,
                                       private juce::Timer
{
public:
    explicit MasterCureAudioProcessorEditor (MasterCureAudioProcessor&);
    ~MasterCureAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void refreshPresetSelection();
    void updateKnobDoubleClickDefaults();
    void drawMeterBar (juce::Graphics& g, juce::Rectangle<int> area,
                       const juce::String& title, float normValue,
                       const juce::String& readout, juce::Colour fillColour);

    struct KnobControl
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    };

    void setupKnob (KnobControl& k, const juce::String& paramId,
                    const juce::String& title, const juce::String& suffix,
                    juce::Colour accentColour);

    MasterCureAudioProcessor& processor;
    MasterCureLookAndFeel lookAndFeel;
    juce::TooltipWindow tooltipWindow { this, 350 };

    juce::ToggleButton monoButton   { "MONO CHECK" };
    juce::ToggleButton bypassButton { "A/B BYPASS" };
    juce::TextButton resetPresetButton { "RESET PRESET" };
    juce::TextButton prevPresetButton  { "<" };
    juce::TextButton nextPresetButton  { ">" };
    juce::TextButton resetPeaksButton  { "RESET" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> monoAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> bypassAttachment;

    std::array<std::unique_ptr<PresetCardButton>, kMasterCurePresets.size()> presetButtons;

    KnobControl warmthKnob;
    KnobControl mudCutKnob;
    KnobControl presenceKnob;
    KnobControl airKnob;

    KnobControl glueKnob;
    KnobControl widthKnob;
    KnobControl analogKnob;
    KnobControl driveKnob;
    KnobControl ceilingKnob;

    int lastDisplayedPreset = -1;
    bool lastModifiedState = false;

    float smoothInDb   = -60.0f;
    float smoothOutDb  = -60.0f;
    float holdInDb     = -60.0f;
    float holdOutDb    = -60.0f;
    float smoothCompGr = 0.0f;
    float smoothLimGr  = 0.0f;
    float smoothLufs   = -60.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MasterCureAudioProcessorEditor)
};
