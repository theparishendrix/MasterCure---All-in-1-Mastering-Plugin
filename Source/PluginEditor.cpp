#include "PluginEditor.h"
#include <algorithm>

MasterCureLookAndFeel::MasterCureLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, juce::Colour (0xFFE2E8F0));
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xFF121620));
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xFF283142));
    setColour (juce::TextButton::buttonColourId, juce::Colour (0xFF1D2433));
    setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xFF28344A));
    setColour (juce::TextButton::textColourOffId, juce::Colour (0xFFE2E8F0));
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

PresetCardButton::PresetCardButton (const juce::String& titleText, const juce::String& subtitleText, bool rockMetalStyle)
    : juce::Button (titleText), title (titleText), subtitle (subtitleText), isRockMetal (rockMetalStyle)
{
    setMouseCursor (juce::MouseCursor::PointingHandCursor);
}

void PresetCardButton::paintButton (juce::Graphics& g, bool highlighted, bool down)
{
    auto bounds = getLocalBounds().toFloat().reduced (1.0f);

    const juce::Colour activeBg     = isRockMetal ? juce::Colour (0xFF4A1D24) : juce::Colour (0xFF1D3B6E);
    const juce::Colour activeBorder = isRockMetal ? juce::Colour (0xFFF97316) : juce::Colour (0xFF3B82F6);
    const juce::Colour activeBar    = isRockMetal ? juce::Colour (0xFFFB923C) : juce::Colour (0xFF38BDF8);
    const juce::Colour activeSub    = isRockMetal ? juce::Colour (0xFFFDBA74) : juce::Colour (0xFF93C5FD);

    juce::Colour bg = active      ? activeBg
                    : down        ? juce::Colour (0xFF242C3D)
                    : highlighted ? (isRockMetal ? juce::Colour (0xFF261C22) : juce::Colour (0xFF1F2636))
                                  : (isRockMetal ? juce::Colour (0xFF1B161D) : juce::Colour (0xFF171C28));

    juce::Colour border = active      ? activeBorder
                        : highlighted ? (isRockMetal ? juce::Colour (0xFF9A3412) : juce::Colour (0xFF475569))
                                      : (isRockMetal ? juce::Colour (0xFF3D252C) : juce::Colour (0xFF273042));

    g.setColour (bg);
    g.fillRoundedRectangle (bounds, 7.0f);
    g.setColour (border);
    g.drawRoundedRectangle (bounds, 7.0f, active ? 1.8f : 1.0f);

    if (active)
    {
        g.setColour (activeBar);
        g.fillRoundedRectangle (bounds.getX() + 8.0f, bounds.getY() + 7.0f, 3.5f, bounds.getHeight() - 14.0f, 2.0f);
    }

    const int textLeft = active ? 18 : 12;
    g.setColour (active ? juce::Colours::white : juce::Colour (0xFFE2E8F0));
    g.setFont (juce::Font (juce::FontOptions (13.2f, juce::Font::bold)));
    g.drawText (title, textLeft, 6, getWidth() - textLeft - 8, 18, juce::Justification::centredLeft, true);

    g.setColour (active ? activeSub : juce::Colour (0xFF94A3B8));
    g.setFont (juce::Font (juce::FontOptions (11.0f)));
    g.drawText (subtitle, textLeft, 24, getWidth() - textLeft - 8, 16, juce::Justification::centredLeft, true);
}

MasterCureAudioProcessorEditor::MasterCureAudioProcessorEditor (MasterCureAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setLookAndFeel (&lookAndFeel);

    monoButton.setColour (juce::ToggleButton::textColourId, juce::Colour (0xFFF8FAFC));
    monoButton.setColour (juce::ToggleButton::tickColourId, juce::Colour (0xFFF59E0B));
    monoButton.setTooltip ("Sum output to mono to check guitar/stereo phase compatibility.");
    addAndMakeVisible (monoButton);
    monoAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processor.apvts, "monoCheck", monoButton);

    bypassButton.setColour (juce::ToggleButton::textColourId, juce::Colour (0xFFF8FAFC));
    bypassButton.setColour (juce::ToggleButton::tickColourId, juce::Colour (0xFFEF4444));
    bypassButton.setTooltip ("Bypass all mastering processing to compare dry vs. mastered.");
    addAndMakeVisible (bypassButton);
    bypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
        processor.apvts, "bypass", bypassButton);

    resetPresetButton.setTooltip ("Reload the active preset's original knob settings.");
    resetPresetButton.onClick = [this]
    {
        processor.applyPreset (processor.activePresetIndex.load());
        refreshPresetSelection();
    };
    addAndMakeVisible (resetPresetButton);

    prevPresetButton.setTooltip ("Previous mastering preset");
    prevPresetButton.onClick = [this]
    {
        const int total = static_cast<int> (kMasterCurePresets.size());
        const int nextIdx = (processor.activePresetIndex.load() + total - 1) % total;
        processor.applyPreset (nextIdx);
        refreshPresetSelection();
    };
    addAndMakeVisible (prevPresetButton);

    nextPresetButton.setTooltip ("Next mastering preset");
    nextPresetButton.onClick = [this]
    {
        const int total = static_cast<int> (kMasterCurePresets.size());
        const int nextIdx = (processor.activePresetIndex.load() + 1) % total;
        processor.applyPreset (nextIdx);
        refreshPresetSelection();
    };
    addAndMakeVisible (nextPresetButton);

    resetPeaksButton.setTooltip ("Reset peak hold indicators");
    resetPeaksButton.onClick = [this]
    {
        holdInDb  = -60.0f;
        holdOutDb = -60.0f;
        repaint (0, 520, getWidth(), getHeight() - 520);
    };
    addAndMakeVisible (resetPeaksButton);

    for (size_t i = 0; i < kMasterCurePresets.size(); ++i)
    {
        const auto& preset = kMasterCurePresets[i];
        auto btn = std::make_unique<PresetCardButton> (preset.name, preset.tagline, preset.isRockMetal);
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
    setSize (900, 660);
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

void MasterCureAudioProcessorEditor::updateKnobDoubleClickDefaults()
{
    const int activeIdx = std::clamp (processor.activePresetIndex.load(), 0,
                                      static_cast<int> (kMasterCurePresets.size()) - 1);
    const auto& p = kMasterCurePresets[static_cast<size_t> (activeIdx)];

    warmthKnob.slider.setDoubleClickReturnValue   (true, static_cast<double> (p.warmthDb));
    mudCutKnob.slider.setDoubleClickReturnValue   (true, static_cast<double> (p.mudCutDb));
    presenceKnob.slider.setDoubleClickReturnValue (true, static_cast<double> (p.presenceDb));
    airKnob.slider.setDoubleClickReturnValue      (true, static_cast<double> (p.airDb));
    glueKnob.slider.setDoubleClickReturnValue     (true, static_cast<double> (p.gluePct));
    widthKnob.slider.setDoubleClickReturnValue    (true, static_cast<double> (p.widthPct));
    analogKnob.slider.setDoubleClickReturnValue   (true, static_cast<double> (p.analogPct));
    driveKnob.slider.setDoubleClickReturnValue    (true, static_cast<double> (p.driveDb));
    ceilingKnob.slider.setDoubleClickReturnValue  (true, static_cast<double> (p.ceilingDb));
}

void MasterCureAudioProcessorEditor::refreshPresetSelection()
{
    const int activeIdx = processor.activePresetIndex.load();
    lastDisplayedPreset = activeIdx;
    for (size_t i = 0; i < presetButtons.size(); ++i)
        if (presetButtons[i] != nullptr)
            presetButtons[i]->setActive (static_cast<int> (i) == activeIdx);

    updateKnobDoubleClickDefaults();
    repaint();
}

void MasterCureAudioProcessorEditor::timerCallback()
{
    const int currentPreset = processor.activePresetIndex.load();
    if (currentPreset != lastDisplayedPreset)
        refreshPresetSelection();

    const bool modNow = processor.isPresetModified();
    if (modNow != lastModifiedState)
    {
        lastModifiedState = modNow;
        repaint (20, 256, getWidth() - 40, 50);
    }

    const float rawIn   = processor.meterInDb.load();
    const float rawOut  = processor.meterOutDb.load();
    const float rawComp = processor.meterCompGr.load();
    const float rawLim  = processor.meterLimGr.load();
    const float rawLufs = processor.meterLufs.load();

    smoothInDb   = (rawIn   > smoothInDb)   ? rawIn   : std::max (-60.0f, smoothInDb   - 1.4f);
    smoothOutDb  = (rawOut  > smoothOutDb)  ? rawOut  : std::max (-60.0f, smoothOutDb  - 1.4f);
    if (rawIn  > holdInDb)  holdInDb  = rawIn;
    if (rawOut > holdOutDb) holdOutDb = rawOut;
    smoothCompGr = (rawComp > smoothCompGr) ? rawComp : std::max (0.0f,   smoothCompGr - 0.35f);
    smoothLimGr  = (rawLim  > smoothLimGr)  ? rawLim  : std::max (0.0f,   smoothLimGr  - 0.45f);
    smoothLufs   = smoothLufs * 0.85f + rawLufs * 0.15f;

    if (getHeight() > 520)
        repaint (0, 520, getWidth(), getHeight() - 520);
}

void MasterCureAudioProcessorEditor::drawMeterBar (juce::Graphics& g, juce::Rectangle<int> area,
                                                   const juce::String& title, float normValue,
                                                   const juce::String& readout, juce::Colour fillColour)
{
    g.setColour (juce::Colour (0xFF94A3B8));
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.drawText (title, area.getX(), area.getY(), area.getWidth() - 96, 14, juce::Justification::centredLeft, true);

    g.setColour (juce::Colour (0xFFF1F5F9));
    g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    g.drawText (readout, area.getRight() - 100, area.getY(), 100, 14, juce::Justification::centredRight);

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

    // Top Header Bar
    g.setColour (juce::Colour (0xFF151A24));
    g.fillRect (0, 0, getWidth(), 54);
    g.setColour (juce::Colour (0xFF263042));
    g.drawHorizontalLine (54, 0.0f, static_cast<float> (getWidth()));

    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (juce::FontOptions (20.0f, juce::Font::bold)));
    g.drawText ("MASTERCURE", 20, 9, 155, 24, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xFF38BDF8));
    g.setFont (juce::Font (juce::FontOptions (11.5f, juce::Font::bold)));
    g.drawText ("v2.0", 162, 13, 42, 18, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xFF94A3B8));
    g.setFont (juce::Font (juce::FontOptions (11.2f, juce::Font::bold)));
    g.drawText ("PROBLEM-SOLVING ALL-IN-ONE MASTERING SUITE", 20, 32, 360, 15, juce::Justification::centredLeft);

    // Preset Section Labels
    g.setColour (juce::Colour (0xFF64748B));
    g.setFont (juce::Font (juce::FontOptions (10.8f, juce::Font::bold)));
    g.drawText ("STEP 1: PICK THE MIX PROBLEM YOU WANT TO FIX  -  GENERAL CURES", 20, 62, 540, 16, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xFFFB923C));
    g.setFont (juce::Font (juce::FontOptions (10.8f, juce::Font::bold)));
    g.drawText ("ROCK & METAL CURES", 20, 185, 260, 15, juce::Justification::centredLeft);

    // Diagnostic "What This Fixes" Banner
    auto infoBanner = juce::Rectangle<float> (20.0f, 258.0f, static_cast<float> (getWidth() - 40), 46.0f);
    g.setColour (juce::Colour (0xFF151C2B));
    g.fillRoundedRectangle (infoBanner, 7.0f);
    g.setColour (juce::Colour (0xFF283A5E));
    g.drawRoundedRectangle (infoBanner, 7.0f, 1.0f);

    const int activeIdx = std::clamp (processor.activePresetIndex.load(), 0,
                                      static_cast<int> (kMasterCurePresets.size()) - 1);
    const auto& preset = kMasterCurePresets[static_cast<size_t> (activeIdx)];
    const bool modified = processor.isPresetModified();

    g.setColour (preset.isRockMetal ? juce::Colour (0xFFFB923C) : juce::Colour (0xFF38BDF8));
    g.setFont (juce::Font (juce::FontOptions (11.2f, juce::Font::bold)));
    g.drawText (modified ? "FIXES [MODIFIED]:" : "WHAT THIS FIXES:",
                32, 267, 132, 28, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xFFE2E8F0));
    g.setFont (juce::Font (juce::FontOptions (12.0f)));
    g.drawFittedText (preset.problemSolved, 166, 263, getWidth() - 282, 36, juce::Justification::centredLeft, 2);

    // Two Control Group Panels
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

    drawPanel ({ 20.0f,  316.0f, 376.0f, 196.0f }, "TONE & CLARITY (DOUBLE-CLICK KNOB TO RESET)");
    drawPanel ({ 408.0f, 316.0f, 472.0f, 196.0f }, "GLUE, SPACE, WARMTH & LOUDNESS");

    // Live Meter Bridge Panel
    auto meterPanel = juce::Rectangle<float> (20.0f, 524.0f, static_cast<float> (getWidth() - 40), 120.0f);
    g.setColour (juce::Colour (0xFF141923));
    g.fillRoundedRectangle (meterPanel, 9.0f);
    g.setColour (juce::Colour (0xFF232C3D));
    g.drawRoundedRectangle (meterPanel, 9.0f, 1.0f);

    const int colW = 274;
    const int leftX = 36;
    const int midX  = 326;

    const juce::String inStr = juce::String (smoothInDb, 1) + " / pk " + juce::String (holdInDb, 1);
    const juce::String outStr = juce::String (smoothOutDb, 1) + " / pk " + juce::String (holdOutDb, 1);

    drawMeterBar (g, { leftX, 538, colW, 34 }, "INPUT PEAK",
                  (smoothInDb + 48.0f) / 48.0f, inStr, juce::Colour (0xFF38BDF8));

    drawMeterBar (g, { midX,  538, colW, 34 }, "OUTPUT PEAK (SAFE)",
                  (smoothOutDb + 48.0f) / 48.0f, outStr, juce::Colour (0xFF10B981));

    drawMeterBar (g, { leftX, 590, colW, 34 }, "GLUE COMPRESSION GR",
                  smoothCompGr / 12.0f,
                  "-" + juce::String (smoothCompGr, 1) + " dB", juce::Colour (0xFFF59E0B));

    drawMeterBar (g, { midX,  590, colW, 34 }, "BRICKWALL LIMITER GR",
                  smoothLimGr / 12.0f,
                  "-" + juce::String (smoothLimGr, 1) + " dB", juce::Colour (0xFFEF4444));

    // Short-Term LUFS Loudness Box
    auto lufsBox = juce::Rectangle<float> (618.0f, 536.0f, 246.0f, 96.0f);
    g.setColour (juce::Colour (0xFF0F131C));
    g.fillRoundedRectangle (lufsBox, 7.0f);
    g.setColour (juce::Colour (0xFF28344A));
    g.drawRoundedRectangle (lufsBox, 7.0f, 1.0f);

    g.setColour (juce::Colour (0xFF94A3B8));
    g.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
    g.drawText ("SHORT-TERM LUFS", 630, 542, 140, 16, juce::Justification::centredLeft);

    const juce::Colour lufsCol = (smoothLufs > -7.0f)  ? juce::Colour (0xFFEF4444)
                               : (smoothLufs > -11.5f) ? juce::Colour (0xFFF59E0B)
                                                       : juce::Colour (0xFF10B981);
    const juce::String lufsText = (smoothLufs <= -59.5f)
        ? "--.- LUFS"
        : (juce::String (smoothLufs, 1) + " LUFS");

    g.setColour (lufsCol);
    g.setFont (juce::Font (juce::FontOptions (25.0f, juce::Font::bold)));
    g.drawText (lufsText, 630, 566, 222, 32, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xFF64748B));
    g.setFont (juce::Font (juce::FontOptions (10.3f)));
    g.drawText ("Stream: -14  |  Rock/Metal: -9 to -7", 630, 606, 226, 16, juce::Justification::centredLeft);
}

void MasterCureAudioProcessorEditor::resized()
{
    bypassButton.setBounds      (getWidth() - 128, 13, 108, 28);
    resetPresetButton.setBounds (getWidth() - 242, 14, 104, 26);
    monoButton.setBounds        (getWidth() - 360, 13, 110, 28);

    const int cardGap = 10;
    const int cardW = (getWidth() - 40 - cardGap * 3) / 4;
    const int cardH = 44;

    for (size_t i = 0; i < presetButtons.size(); ++i)
    {
        if (auto* btn = presetButtons[i].get())
        {
            const int idx = static_cast<int> (i);
            const int row = idx / 4;
            const int col = idx % 4;
            const int bx = 20 + col * (cardW + cardGap);
            const int by = (row < 2) ? (82 + row * (cardH + 8))
                                     : 204; // Row 3 (Rock & Metal Cures) below sub-header
            btn->setBounds (bx, by, cardW, cardH);
        }
    }

    prevPresetButton.setBounds (getWidth() - 98, 268, 32, 26);
    nextPresetButton.setBounds (getWidth() - 60, 268, 32, 26);
    resetPeaksButton.setBounds (782, 541, 72, 19);

    auto placeKnob = [] (KnobControl& k, int cx, int topY, int w)
    {
        k.label.setBounds (cx, topY, w, 16);
        k.slider.setBounds (cx + 4, topY + 20, w - 8, 128);
    };

    const int toneW = 88;
    placeKnob (warmthKnob,   32 + toneW * 0, 346, toneW);
    placeKnob (mudCutKnob,   32 + toneW * 1, 346, toneW);
    placeKnob (presenceKnob, 32 + toneW * 2, 346, toneW);
    placeKnob (airKnob,      32 + toneW * 3, 346, toneW);

    const int dynW = 90;
    placeKnob (glueKnob,    419 + dynW * 0, 346, dynW);
    placeKnob (widthKnob,   419 + dynW * 1, 346, dynW);
    placeKnob (analogKnob,  419 + dynW * 2, 346, dynW);
    placeKnob (driveKnob,   419 + dynW * 3, 346, dynW);
    placeKnob (ceilingKnob, 419 + dynW * 4, 346, dynW);
}
