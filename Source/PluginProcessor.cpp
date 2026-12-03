#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <algorithm>

MasterCureAudioProcessor::MasterCureAudioProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "MASTERCURE_PARAMS", createParameterLayout())
{
    activePresetIndex.store (2); // Default parameters match Preset 2: Streaming Armor
}

juce::AudioProcessorValueTreeState::ParameterLayout MasterCureAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "drive", 1 }, "Loudness Drive",
        juce::NormalisableRange<float> (-6.0f, 12.0f, 0.1f), 2.2f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "warmth", 1 }, "Warmth (90 Hz)",
        juce::NormalisableRange<float> (-6.0f, 6.0f, 0.1f), 0.5f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mudCut", 1 }, "De-Mud (280 Hz)",
        juce::NormalisableRange<float> (-6.0f, 6.0f, 0.1f), -0.5f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "presence", 1 }, "Presence (2.8 kHz)",
        juce::NormalisableRange<float> (-6.0f, 6.0f, 0.1f), 0.3f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "air", 1 }, "Air (10.5 kHz)",
        juce::NormalisableRange<float> (-6.0f, 6.0f, 0.1f), 0.9f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "glue", 1 }, "Glue Compression",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f), 28.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "width", 1 }, "Stereo Width",
        juce::NormalisableRange<float> (50.0f, 150.0f, 1.0f), 105.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "analog", 1 }, "Analog Warmth",
        juce::NormalisableRange<float> (0.0f, 100.0f, 1.0f), 18.0f));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "ceiling", 1 }, "Output Ceiling",
        juce::NormalisableRange<float> (-3.0f, -0.1f, 0.1f), -1.0f));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "bypass", 1 }, "Master Bypass", false));

    params.push_back (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "monoCheck", 1 }, "Mono Check", false));

    return { params.begin(), params.end() };
}

void MasterCureAudioProcessor::applyPreset (int presetIndex)
{
    if (presetIndex < 0 || presetIndex >= static_cast<int> (kMasterCurePresets.size()))
        return;

    const auto& p = kMasterCurePresets[static_cast<size_t> (presetIndex)];
    activePresetIndex.store (presetIndex);

    auto setParam = [this] (const juce::String& id, float value)
    {
        if (auto* param = apvts.getParameter (id))
            param->setValueNotifyingHost (param->convertTo0to1 (value));
    };

    setParam ("drive",    p.driveDb);
    setParam ("warmth",   p.warmthDb);
    setParam ("mudCut",   p.mudCutDb);
    setParam ("presence", p.presenceDb);
    setParam ("air",      p.airDb);
    setParam ("glue",     p.gluePct);
    setParam ("width",    p.widthPct);
    setParam ("analog",   p.analogPct);
    setParam ("ceiling",  p.ceilingDb);
}

bool MasterCureAudioProcessor::isPresetModified() const noexcept
{
    const int idx = activePresetIndex.load();
    if (idx < 0 || idx >= static_cast<int> (kMasterCurePresets.size()))
        return false;

    const auto& p = kMasterCurePresets[static_cast<size_t> (idx)];
    auto differs = [this] (const juce::String& id, float expected, float tol) -> bool
    {
        if (const auto* raw = apvts.getRawParameterValue (id))
            return std::abs (raw->load() - expected) > tol;
        return false;
    };

    return differs ("drive",    p.driveDb,    0.06f)
        || differs ("warmth",   p.warmthDb,   0.06f)
        || differs ("mudCut",   p.mudCutDb,   0.06f)
        || differs ("presence", p.presenceDb, 0.06f)
        || differs ("air",      p.airDb,      0.06f)
        || differs ("glue",     p.gluePct,    0.6f)
        || differs ("width",    p.widthPct,   0.6f)
        || differs ("analog",   p.analogPct,  0.6f)
        || differs ("ceiling",  p.ceilingDb,  0.06f);
}

void MasterCureAudioProcessor::setCurrentProgram (int index)
{
    applyPreset (index);
}

const juce::String MasterCureAudioProcessor::getProgramName (int index)
{
    if (index >= 0 && index < static_cast<int> (kMasterCurePresets.size()))
        return kMasterCurePresets[static_cast<size_t> (index)].name;
    return {};
}

void MasterCureAudioProcessor::prepareToPlay (double sampleRate, int)
{
    currentSampleRate = std::max (8000.0, sampleRate);

    hpL.reset();      hpR.reset();
    lsL.reset();      lsR.reset();
    mudL.reset();     mudR.reset();
    presL.reset();    presR.reset();
    hsL.reset();      hsR.reset();
    sideHp.reset();
    kwShelfL.reset(); kwShelfR.reset();
    kwHpL.reset();    kwHpR.reset();

    hpL.setHighPass (currentSampleRate, 28.0, 0.7071);
    hpR.setHighPass (currentSampleRate, 28.0, 0.7071);
    sideHp.setHighPass (currentSampleRate, 120.0, 0.7071);

    // K-weighting pre-filters (BS.1770 approximation)
    kwShelfL.setHighShelf (currentSampleRate, 1681.97, 4.0);
    kwShelfR.setHighShelf (currentSampleRate, 1681.97, 4.0);
    kwHpL.setHighPass (currentSampleRate, 38.135, 0.500327);
    kwHpR.setHighPass (currentSampleRate, 38.135, 0.500327);

    compAttCoeff = std::exp (-1.0f / static_cast<float> (0.020 * currentSampleRate));
    compRelCoeff = std::exp (-1.0f / static_cast<float> (0.140 * currentSampleRate));
    limAttCoeff  = std::exp (-1.0f / static_cast<float> (0.0004 * currentSampleRate));
    limRelCoeff  = std::exp (-1.0f / static_cast<float> (0.085 * currentSampleRate));
    lufsCoeff    = std::exp (-1.0f / static_cast<float> (1.500 * currentSampleRate));
    smoothCoeff  = std::exp (-1.0f / static_cast<float> (0.012 * currentSampleRate));

    smDriveLin = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("drive")->load());
    smWidth    = apvts.getRawParameterValue ("width")->load() * 0.01f;
    smSatAmt   = apvts.getRawParameterValue ("analog")->load() * 0.01f;
    smCeilLin  = juce::Decibels::decibelsToGain (apvts.getRawParameterValue ("ceiling")->load());

    compEnv = 0.0f;
    limGain = 1.0f;
    lufsMeanSq = 0.0f;
    lastWarmth = lastMud = lastPresence = lastAir = 999.0f;
}

void MasterCureAudioProcessor::releaseResources() {}

bool MasterCureAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto outSet = layouts.getMainOutputChannelSet();
    if (outSet != juce::AudioChannelSet::mono() && outSet != juce::AudioChannelSet::stereo())
        return false;

    return layouts.getMainInputChannelSet() == outSet;
}

void MasterCureAudioProcessor::updateFilters (float warmthDb, float mudCutDb, float presenceDb, float airDb) noexcept
{
    if (std::abs (warmthDb - lastWarmth) > 0.001f)
    {
        lsL.setLowShelf (currentSampleRate, 90.0, warmthDb);
        lsR.setLowShelf (currentSampleRate, 90.0, warmthDb);
        lastWarmth = warmthDb;
    }
    if (std::abs (mudCutDb - lastMud) > 0.001f)
    {
        mudL.setPeak (currentSampleRate, 280.0, 0.90, mudCutDb);
        mudR.setPeak (currentSampleRate, 280.0, 0.90, mudCutDb);
        lastMud = mudCutDb;
    }
    if (std::abs (presenceDb - lastPresence) > 0.001f)
    {
        presL.setPeak (currentSampleRate, 2800.0, 0.85, presenceDb);
        presR.setPeak (currentSampleRate, 2800.0, 0.85, presenceDb);
        lastPresence = presenceDb;
    }
    if (std::abs (airDb - lastAir) > 0.001f)
    {
        hsL.setHighShelf (currentSampleRate, 10500.0, airDb);
        hsR.setHighShelf (currentSampleRate, 10500.0, airDb);
        lastAir = airDb;
    }
}

void MasterCureAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    if (numChannels == 0 || numSamples == 0)
        return;

    const bool bypassed    = apvts.getRawParameterValue ("bypass")->load() > 0.5f;
    const bool monoCheck   = apvts.getRawParameterValue ("monoCheck")->load() > 0.5f;
    const float driveDb    = apvts.getRawParameterValue ("drive")->load();
    const float warmthDb   = apvts.getRawParameterValue ("warmth")->load();
    const float mudCutDb   = apvts.getRawParameterValue ("mudCut")->load();
    const float presenceDb = apvts.getRawParameterValue ("presence")->load();
    const float airDb      = apvts.getRawParameterValue ("air")->load();
    const float gluePct    = apvts.getRawParameterValue ("glue")->load();
    const float widthPct   = apvts.getRawParameterValue ("width")->load();
    const float analogPct  = apvts.getRawParameterValue ("analog")->load();
    const float ceilingDb  = apvts.getRawParameterValue ("ceiling")->load();

    updateFilters (warmthDb, mudCutDb, presenceDb, airDb);

    const float targetDriveLin = juce::Decibels::decibelsToGain (driveDb);
    const float targetCeilLin  = juce::Decibels::decibelsToGain (ceilingDb);
    const float targetWidth    = widthPct * 0.01f;
    const float targetSatAmt   = analogPct * 0.01f;

    const float compAmt      = gluePct * 0.01f;
    const float compThreshDb = -2.0f - compAmt * 18.0f;
    const float compRatio    = 1.0f + compAmt * 2.4f;
    const float compMakeup   = juce::Decibels::decibelsToGain (compAmt * 2.5f);

    float* chL = buffer.getWritePointer (0);
    float* chR = (numChannels > 1) ? buffer.getWritePointer (1) : nullptr;

    float blockInPeak = 0.0f;
    float blockOutPeak = 0.0f;
    float blockCompGr = 0.0f;
    float blockLimGr = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        float l = std::isfinite (chL[i]) ? chL[i] : 0.0f;
        float r = (chR != nullptr && std::isfinite (chR[i])) ? chR[i] : l;

        smDriveLin = smoothCoeff * smDriveLin + (1.0f - smoothCoeff) * targetDriveLin;
        smWidth    = smoothCoeff * smWidth    + (1.0f - smoothCoeff) * targetWidth;
        smSatAmt   = smoothCoeff * smSatAmt   + (1.0f - smoothCoeff) * targetSatAmt;
        smCeilLin  = smoothCoeff * smCeilLin  + (1.0f - smoothCoeff) * targetCeilLin;

        const float inPk = std::max (std::abs (l), std::abs (r));
        if (inPk > blockInPeak) blockInPeak = inPk;

        if (! bypassed)
        {
            // 1. 28 Hz Sub-Rumble HPF + 4-Band Mastering EQ
            l = hpL.process (l);
            r = hpR.process (r);
            l = lsL.process (l);
            r = lsR.process (r);
            l = mudL.process (l);
            r = mudR.process (r);
            l = presL.process (l);
            r = presR.process (r);
            l = hsL.process (l);
            r = hsR.process (r);

            // 2. Stereo Glue Bus Compression
            float grDb = 0.0f;
            if (compAmt > 0.001f)
            {
                const float det = std::max (std::abs (l), std::abs (r));
                const float coeff = (det > compEnv) ? compAttCoeff : compRelCoeff;
                compEnv = coeff * compEnv + (1.0f - coeff) * det;

                const float envDb = juce::Decibels::gainToDecibels (compEnv, -100.0f);
                const float overDb = envDb - compThreshDb;
                if (overDb > 0.0f)
                    grDb = overDb * (1.0f - 1.0f / compRatio);

                const float cGain = juce::Decibels::decibelsToGain (-grDb) * compMakeup;
                l *= cGain;
                r *= cGain;
            }
            if (grDb > blockCompGr) blockCompGr = grDb;

            // 3. Mid/Side Width with Mono-Bass Protection below 120 Hz
            if (chR != nullptr)
            {
                const float mid = (l + r) * 0.5f;
                const float rawSide = (l - r) * 0.5f;
                const float highSide = sideHp.process (rawSide);
                const float lowSide = rawSide - highSide;
                const float procSide = lowSide * std::min (1.0f, smWidth) + highSide * smWidth;
                l = mid + procSide;
                r = mid - procSide;
            }

            // 4. Loudness Drive + Soft Analog Tape Saturation
            l *= smDriveLin;
            r *= smDriveLin;
            if (smSatAmt > 0.001f)
            {
                const float satDrive = 1.0f + smSatAmt * 3.0f;
                const float satNorm  = 1.0f / std::tanh (satDrive);
                const float sl = std::tanh (std::clamp (l * satDrive, -10.0f, 10.0f)) * satNorm;
                const float sr = std::tanh (std::clamp (r * satDrive, -10.0f, 10.0f)) * satNorm;
                l = l * (1.0f - smSatAmt) + sl * smSatAmt;
                r = r * (1.0f - smSatAmt) + sr * smSatAmt;
            }

            // 5. Brickwall Output Ceiling Limiter
            const float limPk = std::max (std::abs (l), std::abs (r));
            const float limTarget = (limPk > smCeilLin) ? (smCeilLin / limPk) : 1.0f;
            const float lCoeff = (limTarget < limGain) ? limAttCoeff : limRelCoeff;
            limGain = lCoeff * limGain + (1.0f - lCoeff) * limTarget;

            l *= limGain;
            r *= limGain;

            l = std::clamp (l, -smCeilLin, smCeilLin);
            r = std::clamp (r, -smCeilLin, smCeilLin);

            const float lGr = -juce::Decibels::gainToDecibels (limGain, -60.0f);
            if (lGr > blockLimGr) blockLimGr = lGr;
        }

        // Optional Mono Compatibility Check (sums output to mono for phase auditing)
        if (monoCheck && chR != nullptr)
        {
            const float monoSum = std::clamp ((l + r) * 0.5f, -smCeilLin, smCeilLin);
            l = monoSum;
            r = monoSum;
        }

        // K-weighted Short-Term Loudness (LUFS) metering
        const float kl = kwHpL.process (kwShelfL.process (l));
        const float kr = (chR != nullptr) ? kwHpR.process (kwShelfR.process (r)) : 0.0f;
        const float instPower = (chR != nullptr) ? (kl * kl + kr * kr) : (kl * kl);
        lufsMeanSq = lufsCoeff * lufsMeanSq + (1.0f - lufsCoeff) * instPower;

        const float outPk = std::max (std::abs (l), std::abs (r));
        if (outPk > blockOutPeak) blockOutPeak = outPk;

        chL[i] = l;
        if (chR != nullptr) chR[i] = r;
    }

    const float currentLufs = (lufsMeanSq > 1.0e-7f)
        ? std::clamp (-0.691f + 10.0f * std::log10 (lufsMeanSq), -60.0f, 0.0f)
        : -60.0f;

    meterInDb.store (juce::Decibels::gainToDecibels (blockInPeak, -60.0f));
    meterOutDb.store (juce::Decibels::gainToDecibels (blockOutPeak, -60.0f));
    meterCompGr.store (blockCompGr);
    meterLimGr.store (blockLimGr);
    meterLufs.store (currentLufs);
}

juce::AudioProcessorEditor* MasterCureAudioProcessor::createEditor()
{
    return new MasterCureAudioProcessorEditor (*this);
}

void MasterCureAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("activePresetIndex", activePresetIndex.load(), nullptr);
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}

void MasterCureAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
    {
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto tree = juce::ValueTree::fromXml (*xml);
            if (tree.hasProperty ("activePresetIndex"))
                activePresetIndex.store (static_cast<int> (tree.getProperty ("activePresetIndex")));
            apvts.replaceState (tree);
        }
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MasterCureAudioProcessor();
}
