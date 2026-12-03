#include "PluginEditor.h"
#include <algorithm>

MasterCureLookAndFeel::MasterCureLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xFFE2E8F0));
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xFF121620));
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xFF283142));
}

void MasterCureLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                              float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                              juce::Slider& slider)
{
    const float radius = static_cast<float> (juce::jmin (width / 2, height / 2)) - 5.0f;
    if (radius <= 8.0f)
        return;

    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + static_cast<float> (height) * 0.5f;
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    const auto accent = slider.findColour (juce::Slider::rotarySliderFillColourId);

    juce::Path bgArc;
    bgArc.addCentredArc (cx, cy, radius, radius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (juce::Colour (0xFF252D3D));
    g.strokePath (bgArc, juce::PathStrokeType (4.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path valArc;
    valArc.addCentredArc (cx, cy, radius, radius, 0.0f, rotaryStartAngle, angle, true);
    g.setColour (accent);
    g.strokePath (valArc, juce::PathStrokeType (4.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float capRadius = radius - 6.0f;
    juce::ColourGradient grad (juce::Colour (0xFF2B3447), cx, cy - capRadius,
                               juce::Colour (0xFF161B26), cx, cy + capRadius, false);
    g.setGradientFill (grad);
    g.fillEllipse (cx - capRadius, cy - capRadius, capRadius * 2.0f, capRadius * 2.0f);

    g.setColour (juce::Colour (0xFF3E4B63));
    g.drawEllipse (cx - capRadius, cy - capRadius, capRadius * 2.0f, capRadius * 2.0f, 1.2f);

    juce::Path pointer;
    const float pLen = capRadius * 0.68f;
    pointer.addRoundedRectangle (-1.6f, -capRadius + 3.0f, 3.2f, pLen, 1.5f);
    g.setColour (accent.brighter (0.35f));
    g.fillPath (pointer, juce::AffineTransform::rotation (angle).translated (cx, cy));
}

PresetCardButton::PresetCardButton (const juce::String& titleText, const juce::String& subtitleText)
    : juce::Button (titleText), title (titleText), subtitle (subtitleText)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void PresetCardButton::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    auto bounds = getLocalBounds().toFloat().reduced (1.0f);

    juce::Colour bg = active ? juce::Colour (0xFF1D3B6E)
                    : down   ? juce::Colour (0xFF242C3D)
                    : highlighted ? juce::Colour (0xFF1F2636)
                                  : juce::Colour (0xFF171C28);

    juce::Colour border = active ? juce::Colour (0xFF3B82F6)
                        : highlighted ? juce::Colour (0xFF475569)
                                      : juce::Colour (0xFF273042);

    g.setColour (bg);
    g.fillRoundedRectangle (bounds, 7.0f);
    g.setColour (border);
    g.drawRoundedRectangle (bounds, 7.0f, active ? 1.8f : 1.0f);

    if (active)
    {
        g.setColour (juce::Colour (0xFF38BDF8));
        g.fillRoundedRectangle (bounds.getX() + 8.0f, bounds.getY() + 7.0f, 3.5f, bounds.getHeight() - 14.0f, 2.0f);
    }

    const int textLeft = active ? 18 : 12;
    g.setColour (active ? juce::Colours::white : juce::Colour (0xFFE2E8F0));
    g.setFont (juce::Font (juce::FontOptions (13.5f, juce::Font::bold)));
    g.drawText (title, textLeft, 6, getWidth() - textLeft - 8, 18, juce::Justification::centredLeft, true);

    g.setColour (active ? juce::Colour (0xFF93C5FD) : juce::Colour (0xFF94A3B8));
    g.setFont (juce::Font (juce::FontOptions (11.2f)));
    g.drawText (subtitle, textLeft, 24, getWidth() - textLeft - 8, 16, juce::Justification::centredLeft, true);
}

MasterCureAudioProcessorEditor::MasterCureAudioProcessorEditor (MasterCureAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setLookAndFeel (&lookAndFeel);

    bypassButton.setColour (juce::ToggleButton::textColourId, juce::Colour (0xFFF8FAFC));
    bypassButton.setColour (juce::ToggleButton::tickColourId, juce::Colour (0xFFEF4444));
    addAndMakeVisible (bypassButton);
    bypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processor.apvts, "bypass", bypassButton);

    for (size_t i = 0; i < kMasterCurePresets.size(); ++i)
    {
        const auto& preset = kMasterCurePresets[i];
        auto btn = std::make_unique<PresetCardButton> (preset.name, preset.tagline);
        btn->setTooltip (preset.problemSolved);
        btn->onClick = [this, idx = static_cast<int> (i)]
        {
            processor.applyPreset (idx);
            refreshPresetSelection();
        };
        addAndMakeVisible (*btn);
        presetButtons[i] = std::move (btn);
    }

    const juce::Colour toneCol   (0xFF38BDF8);
    const juce::Colour glueCol   (0xFFF59E0B);
    const juce::Colour widthCol  (0xFFA855F7);
    const juce::Colour analogCol (0xFFFB7185);
    const juce::Colour loudCol   (0xFF10B981);

    setupKnob (warmthKnob,   "warmth",   "WARMTH 90Hz",  " dB", toneCol);
    setupKnob (mudCutKnob,   "mudCut",   "DE-MUD 280Hz", " dB", toneCol);
    setupKnob (presenceKnob, "presence", "PRESENCE",     " dB", toneCol);
    setupKnob (airKnob,      "air",      "AIR 10.5kHz",  " dB", toneCol);

    setupKnob (glueKnob,    "glue",    "GLUE COMP",    " %",  glueCol);
    setupKnob (widthKnob,   "width",   "STEREO WIDTH", " %",  widthCol);
    setupKnob (analogKnob,  "analog",  "ANALOG TAPE",  " %",  analogCol);
    setupKnob (driveKnob,   "drive",   "LOUDNESS",     " dB", loudCol);
    setupKnob (ceilingKnob, "ceiling", "CEILING",      " dB", juce::Colour (0xFFEF4444));

    refreshPresetSelection();
    setSize (880, 580);
    startTimerHz (30);
}

MasterCureAudioProcessorEditor::~MasterCureAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void MasterCureAudioProcessorEditor::setupKnob (KnobControl& k, const juce::String& paramId,
                                                const juce::String& title, const juce::String& suffix,
                                                juce::Colour accentColour)
{
    k.slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    k.slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 18);
    k.slider.setTextValueSuffix (suffix);
    k.slider.setColour (juce::Slider::rotarySliderFillColourId, accentColour);
    addAndMakeVisible (k.slider);

    k.label.setText (title, juce::dontSendNotification);
    k.label.setJustificationType (juce::Justification::centred);
    k.label.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    k.label.setColour (juce::Label::textColourId, juce::Colour (0xFFCBD5E1));
    addAndMakeVisible (k.label);

    k.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
        processor.apvts, paramId, k.slider);
}

void MasterCureAudioProcessorEditor::refreshPresetSelection()
{
    const int activeIdx = processor.activePresetIndex.load();
    for (size_t i = 0; i < presetButtons.size(); ++i)
        if (presetButtons[i] != nullptr)
            presetButtons[i]->setActive (static_cast<int> (i) == activeIdx);
    repaint();
}

void MasterCureAudioProcessorEditor::timerCallback()
{
    const float rawIn   = processor.meterInDb.load();
    const float rawOut  = processor.meterOutDb.load();
    const float rawComp = processor.meterCompGr.load();
    const float rawLim  = processor.meterLimGr.load();

    smoothInDb   = (rawIn   > smoothInDb)   ? rawIn   : std::max (-60.0f, smoothInDb   - 1.4f);
    smoothOutDb  = (rawOut  > smoothOutDb)  ? rawOut  : std::max (-60.0f, smoothOutDb  - 1.4f);
    smoothCompGr = (rawComp > smoothCompGr) ? rawComp : std::max (0.0f,   smoothCompGr - 0.35f);
    smoothLimGr  = (rawLim  > smoothLimGr)  ? rawLim  : std::max (0.0f,   smoothLimGr  - 0.45f);

    if (getHeight() > 445)
        repaint (0, 445, getWidth(), getHeight() - 445);
}

void MasterCureAudioProcessorEditor::drawMeterBar (juce::Graphics& g, juce::Rectangle<int> area,
                                                   const juce::String& title, float normValue,
                                                   const juce::String& readout, juce::Colour fillColour)
{
    g.setColour (juce::Colour (0xFF94A3B8));
    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.drawText (title, area.getX(), area.getY(), 190, 14, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xFFF1F5F9));
    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.drawText (readout, area.getRight() - 74, area.getY(), 74, 14, juce::Justification::centredRight);

    auto barRect = juce::Rectangle<float> (static_cast<float> (area.getX()),
                                           static_cast<float> (area.getY() + 17),
                                           static_cast<float> (area.getWidth()),
                                           10.0f);
    g.setColour (juce::Colour (0xFF0F131C));
    g.fillRoundedRectangle (barRect, 4.0f);

    const float clamped = std::clamp (normValue, 0.0f, 1.0f);
    if (clamped > 0.002f)
    {
        g.setColour (fillColour);
        g.fillRoundedRectangle (barRect.withWidth (barRect.getWidth() * clamped), 4.0f);
    }
}

void MasterCureAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xFF0E1118));

    g.setColour (juce::Colour (0xFF151A24));
    g.fillRect (0, 0, getWidth(), 54);
    g.setColour (juce::Colour (0xFF263042));
    g.drawHorizontalLine (54, 0.0f, static_cast<float> (getWidth()));

    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (juce::FontOptions (20.0f, juce::Font::bold)));
    g.drawText ("MASTERCURE", 20, 10, 175, 24, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xFF38BDF8));
    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.drawText ("PROBLEM-SOLVING ALL-IN-ONE MASTERING VST3", 20, 32, 340, 15, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xFF64748B));
    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.drawText ("STEP 1: PICK THE MIX PROBLEM YOU WANT TO FIX", 20, 64, 420, 16, juce::Justification::centredLeft);

    auto infoBanner = juce::Rectangle<float> (20.0f, 186.0f, static_cast<float> (getWidth() - 40), 42.0f);
    g.setColour (juce::Colour (0xFF151C2B));
    g.fillRoundedRectangle (infoBanner, 7.0f);
    g.setColour (juce::Colour (0xFF283A5E));
    g.drawRoundedRectangle (infoBanner, 7.0f, 1.0f);

    const int activeIdx = std::clamp (processor.activePresetIndex.load(), 0,
                                      static_cast<int> (kMasterCurePresets.size()) - 1);
    const auto& preset = kMasterCurePresets[static_cast<size_t> (activeIdx)];

    g.setColour (juce::Colour (0xFF38BDF8));
    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.drawText ("WHAT THIS FIXES:", 32, 193, 125, 28, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xFFE2E8F0));
    g.setFont (juce::Font (juce::FontOptions (12.2f)));
    g.drawFittedText (preset.problemSolved, 158, 190, getWidth() - 190, 34, juce::Justification::centredLeft, 2);

    auto drawPanel = [&g] (juce::Rectangle<float> r, const juce::String& heading)
    {
        g.setColour (juce::Colour (0xFF141923));
        g.fillRoundedRectangle (r, 9.0f);
        g.setColour (juce::Colour (0xFF232C3D));
        g.drawRoundedRectangle (r, 9.0f, 1.0f);

        g.setColour (juce::Colour (0xFF64748B));
        g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
        g.drawText (heading, static_cast<int> (r.getX()) + 14, static_cast<int> (r.getY()) + 8,
                    static_cast<int> (r.getWidth()) - 28, 14, juce::Justification::centredLeft);
    };

    drawPanel ({ 20.0f,  242.0f, 368.0f, 192.0f }, "TONE & CLARITY (OPTIONAL FINE-TUNING)");
    drawPanel ({ 400.0f, 242.0f, 460.0f, 192.0f }, "GLUE, SPACE, WARMTH & LOUDNESS");

    auto meterPanel = juce::Rectangle<float> (20.0f, 448.0f, static_cast<float> (getWidth() - 40), 116.0f);
    g.setColour (juce::Colour (0xFF141923));
    g.fillRoundedRectangle (meterPanel, 9.0f);
    g.setColour (juce::Colour (0xFF232C3D));
    g.drawRoundedRectangle (meterPanel, 9.0f, 1.0f);

    const int colW = (getWidth() - 84) / 2;
    const int leftX = 36;
    const int rightX = leftX + colW + 24;

    drawMeterBar (g, { leftX,  462, colW, 34 }, "INPUT PEAK",
                  (smoothInDb + 48.0f) / 48.0f,
                  juce::String (smoothInDb, 1) + " dB", juce::Colour (0xFF38BDF8));

    drawMeterBar (g, { rightX, 462, colW, 34 }, "OUTPUT PEAK (CEILING SAFE)",
                  (smoothOutDb + 48.0f) / 48.0f,
                  juce::String (smoothOutDb, 1) + " dB", juce::Colour (0xFF10B981));

    drawMeterBar (g, { leftX,  512, colW, 34 }, "GLUE COMPRESSION GR",
                  smoothCompGr / 12.0f,
                  "-" + juce::String (smoothCompGr, 1) + " dB", juce::Colour (0xFFF59E0B));

    drawMeterBar (g, { rightX, 512, colW, 34 }, "BRICKWALL LIMITER GR",
                  smoothLimGr / 12.0f,
                  "-" + juce::String (smoothLimGr, 1) + " dB", juce::Colour (0xFFEF4444));
}

void MasterCureAudioProcessorEditor::resized()
{
    bypassButton.setBounds (getWidth() - 130, 14, 110, 26);

    const int cardGap = 10;
    const int cardW = (getWidth() - 40 - cardGap * 3) / 4;
    const int cardH = 44;
    for (int i = 0; i < 8; ++i)
    {
        if (auto* btn = presetButtons[static_cast<size_t> (i)].get())
        {
            const int row = i / 4;
            const int col = i % 4;
            const int bx = 20 + col * (cardW + cardGap);
            const int by = 86 + row * (cardH + 8);
            btn->setBounds (bx, by, cardW, cardH);
        }
    }

    auto placeKnob = [] (KnobControl& k, int cx, int topY, int w)
    {
        k.label.setBounds (cx, topY, w, 16);
        k.slider.setBounds (cx + 4, topY + 20, w - 8, 126);
    };

    const int toneW = 86;
    placeKnob (warmthKnob,   30 + toneW * 0, 272, toneW);
    placeKnob (mudCutKnob,   30 + toneW * 1, 272, toneW);
    placeKnob (presenceKnob, 30 + toneW * 2, 272, toneW);
    placeKnob (airKnob,      30 + toneW * 3, 272, toneW);

    const int dynW = 88;
    placeKnob (glueKnob,    410 + dynW * 0, 272, dynW);
    placeKnob (widthKnob,   410 + dynW * 1, 272, dynW);
    placeKnob (analogKnob,  410 + dynW * 2, 272, dynW);
    placeKnob (driveKnob,   410 + dynW * 3, 272, dynW);
    placeKnob (ceilingKnob, 410 + dynW * 4, 272, dynW);
}
