#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <atomic>
#include <cmath>
#include "Presets.h"

class SimpleBiquad
{
public:
    void reset() noexcept
    {
        x1 = x2 = y1 = y2 = 0.0f;
    }

    void setHighPass (double sampleRate, double freq, double q) noexcept
    {
        const double w0 = 2.0 * juce::MathConstants<double>::pi * freq / sampleRate;
        const double cosw0 = std::cos (w0);
        const double sinw0 = std::sin (w0);
        const double alpha = sinw0 / (2.0 * q);
        const double a0 = 1.0 + alpha;
        b0 = static_cast<float> (((1.0 + cosw0) * 0.5) / a0);
        b1 = static_cast<float> (-(1.0 + cosw0) / a0);
        b2 = static_cast<float> (((1.0 + cosw0) * 0.5) / a0);
        a1 = static_cast<float> ((-2.0 * cosw0) / a0);
        a2 = static_cast<float> ((1.0 - alpha) / a0);
    }

    void setLowShelf (double sampleRate, double freq, double gainDb) noexcept
    {
        const double A = std::pow (10.0, gainDb / 40.0);
        const double w0 = 2.0 * juce::MathConstants<double>::pi * freq / sampleRate;
        const double cosw0 = std::cos (w0);
        const double sinw0 = std::sin (w0);
        const double alpha = sinw0 * 0.7071067811865476;
        const double sq = 2.0 * std::sqrt (A) * alpha;
        const double a0 = (A + 1.0) + (A - 1.0) * cosw0 + sq;
        b0 = static_cast<float> ((A * ((A + 1.0) - (A - 1.0) * cosw0 + sq)) / a0);
        b1 = static_cast<float> ((2.0 * A * ((A - 1.0) - (A + 1.0) * cosw0)) / a0);
        b2 = static_cast<float> ((A * ((A + 1.0) - (A - 1.0) * cosw0 - sq)) / a0);
        a1 = static_cast<float> ((-2.0 * ((A - 1.0) + (A + 1.0) * cosw0)) / a0);
        a2 = static_cast<float> (((A + 1.0) + (A - 1.0) * cosw0 - sq) / a0);
    }

    void setPeak (double sampleRate, double freq, double q, double gainDb) noexcept
    {
        const double A = std::pow (10.0, gainDb / 40.0);
        const double w0 = 2.0 * juce::MathConstants<double>::pi * freq / sampleRate;
        const double cosw0 = std::cos (w0);
        const double sinw0 = std::sin (w0);
        const double alpha = sinw0 / (2.0 * q);
        const double a0 = 1.0 + alpha / A;
        b0 = static_cast<float> ((1.0 + alpha * A) / a0);
        b1 = static_cast<float> ((-2.0 * cosw0) / a0);
        b2 = static_cast<float> ((1.0 - alpha * A) / a0);
        a1 = static_cast<float> ((-2.0 * cosw0) / a0);
        a2 = static_cast<float> ((1.0 - alpha / A) / a0);
    }

    void setHighShelf (double sampleRate, double freq, double gainDb) noexcept
    {
        const double A = std::pow (10.0, gainDb / 40.0);
        const double w0 = 2.0 * juce::MathConstants<double>::pi * freq / sampleRate;
        const double cosw0 = std::cos (w0);
        const double sinw0 = std::sin (w0);
        const double alpha = sinw0 * 0.7071067811865476;
        const double sq = 2.0 * std::sqrt (A) * alpha;
        const double a0 = (A + 1.0) - (A - 1.0) * cosw0 + sq;
        b0 = static_cast<float> ((A * ((A + 1.0) + (A - 1.0) * cosw0 + sq)) / a0);
        b1 = static_cast<float> ((-2.0 * A * ((A - 1.0) + (A + 1.0) * cosw0)) / a0);
        b2 = static_cast<float> ((A * ((A + 1.0) + (A - 1.0) * cosw0 - sq)) / a0);
        a1 = static_cast<float> ((2.0 * ((A - 1.0) - (A + 1.0) * cosw0)) / a0);
        a2 = static_cast<float> (((A + 1.0) - (A - 1.0) * cosw0 - sq) / a0);
    }

    inline float process (float x) noexcept
    {
        const float y = b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;
        if (! std::isfinite (y))
        {
            reset();
            return 0.0f;
        }
        x2 = x1;
        x1 = x;
        y2 = y1;
        y1 = y;
        return y;
    }

private:
    float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
    float x1 = 0.0f, x2 = 0.0f, y1 = 0.0f, y2 = 0.0f;
};

class MasterCureAudioProcessor : public juce::AudioProcessor
{
public:
    MasterCureAudioProcessor();
    ~MasterCureAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return static_cast<int> (kMasterCurePresets.size()); }
    int getCurrentProgram() override { return activePresetIndex.load(); }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    void applyPreset (int presetIndex);
    bool isPresetModified() const noexcept;

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    std::atomic<int> activePresetIndex { 2 }; // Default: Streaming Armor
    std::atomic<float> meterInDb   { -60.0f };
    std::atomic<float> meterOutDb  { -60.0f };
    std::atomic<float> meterCompGr { 0.0f };
    std::atomic<float> meterLimGr  { 0.0f };
    std::atomic<float> meterLufs   { -60.0f };

private:
    void updateFilters (float warmthDb, float mudCutDb, float presenceDb, float airDb) noexcept;

    double currentSampleRate = 44100.0;

    SimpleBiquad hpL, hpR;
    SimpleBiquad lsL, lsR;
    SimpleBiquad mudL, mudR;
    SimpleBiquad presL, presR;
    SimpleBiquad hsL, hsR;
    SimpleBiquad sideHp;

    // ITU-R BS.1770 K-weighting filters for Short-Term LUFS meter
    SimpleBiquad kwShelfL, kwShelfR;
    SimpleBiquad kwHpL, kwHpR;

    float lastWarmth = 999.0f;
    float lastMud = 999.0f;
    float lastPresence = 999.0f;
    float lastAir = 999.0f;

    float compEnv = 0.0f;
    float limGain = 1.0f;
    float lufsMeanSq = 0.0f;

    float compAttCoeff = 0.99f;
    float compRelCoeff = 0.999f;
    float limAttCoeff = 0.95f;
    float limRelCoeff = 0.999f;
    float lufsCoeff = 0.9999f;
    float smoothCoeff = 0.995f;

    float smDriveLin = 1.0f;
    float smWidth = 1.05f;
    float smSatAmt = 0.18f;
    float smCeilLin = 0.89125f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MasterCureAudioProcessor)
};
