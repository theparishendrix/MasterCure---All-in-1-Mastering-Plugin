#pragma once
#include <array>
#include <juce_core/juce_core.h>

struct MasteringPreset
{
    const char* name;
    const char* tagline;
    const char* problemSolved;
    bool isRockMetal;
    float driveDb;     // -6.0 to +12.0 dB
    float warmthDb;    // -6.0 to +6.0 dB (90 Hz Low Shelf)
    float mudCutDb;    // -6.0 to +6.0 dB (280 Hz Bell)
    float presenceDb;  // -6.0 to +6.0 dB (2800 Hz Bell)
    float airDb;       // -6.0 to +6.0 dB (10.5 kHz High Shelf)
    float gluePct;     // 0 to 100 %
    float widthPct;    // 50 to 150 %
    float analogPct;   // 0 to 100 %
    float ceilingDb;   // -3.0 to -0.1 dB
};

inline constexpr std::array<MasteringPreset, 12> kMasterCurePresets = {{
    // --- General Mastering Cures (Original 8) ---
    {
        "Mud Buster",
        "De-Box & Tighten",
        "Fixes boomy, cloudy, or boxy mixes by carving out low-mid buildup (280 Hz), tightening sub rumble, and restoring crisp upper definition.",
        false, 3.0f,  0.4f, -2.5f,  1.2f,  1.0f, 30.0f, 106.0f, 15.0f, -1.0f
    },
    {
        "Mix Glue",
        "Console Cohesion",
        "Fixes disconnected mixes where drums, vocals, and instruments sound pasted on top of each other using warm bus compression and analog tape saturation.",
        false, 3.2f,  1.0f, -0.4f,  0.2f,  0.6f, 58.0f, 102.0f, 42.0f, -0.8f
    },
    {
        "Streaming Armor",
        "Safe -14 LUFS",
        "Fixes tracks getting penalized, crushed, or distorted by Spotify, YouTube, and Apple Music loudness normalization with balanced punch and a -1.0 dB ceiling.",
        false, 2.2f,  0.5f, -0.5f,  0.3f,  0.9f, 28.0f, 105.0f, 18.0f, -1.0f
    },
    {
        "Radio-Ready Loud",
        "Commercial Slam",
        "Fixes quiet, timid mixes that sound small next to pro releases by stacking clean drive, tight glue compression, and a -0.3 dB brickwall ceiling.",
        false, 6.2f,  1.1f, -0.8f,  0.9f,  1.6f, 48.0f, 112.0f, 28.0f, -0.3f
    },
    {
        "Claustrophobia Cure",
        "Widen & Open Up",
        "Fixes narrow, flat, or dull mixes that feel trapped between the speakers by lifting top-end air and widening stereo sides while keeping bass centered.",
        false, 3.5f,  0.3f, -0.8f,  0.6f,  2.8f, 32.0f, 126.0f, 20.0f, -0.6f
    },
    {
        "De-Harsh Velvet",
        "Smooth Ear Fatigue",
        "Fixes piercing vocals, brittle cymbals, and harsh mixes by taming 2.8 kHz presence bite and rounding sharp transients with rich analog warmth.",
        false, 2.8f,  1.4f,  0.2f, -2.3f, -0.4f, 42.0f, 100.0f, 52.0f, -0.8f
    },
    {
        "Sub & Club Slam",
        "Heavy Low-End Punch",
        "Fixes thin low-end on EDM, hip-hop, and heavy tracks with a focused 90 Hz weight lift, mono-safe sub bass, assertive glue, and loud club headroom.",
        false, 6.8f,  2.6f, -1.0f, -0.3f,  1.5f, 52.0f, 118.0f, 34.0f, -0.2f
    },
    {
        "Voice & Podcast Polish",
        "Broadcast Clarity",
        "Fixes uneven, quiet, or rumbly spoken word and podcasts with firm leveling compression, low-end cleanup, vocal presence lift, and focused center image.",
        false, 4.5f, -1.5f, -1.4f,  2.4f,  1.1f, 68.0f,  75.0f, 12.0f, -1.0f
    },

    // --- Rock & Metal Cures (New 4) ---
    {
        "Guitar Wall Unclog",
        "Rock & Metal Clarity",
        "Fixes dense rock and metal mixes where distorted guitars bury the snare and vocals by clearing 280 Hz congestion, lifting 2.8 kHz bite, and keeping bass tight.",
        true,  4.6f,  0.8f, -2.2f,  1.8f,  1.1f, 44.0f, 114.0f, 26.0f, -0.5f
    },
    {
        "Modern Metal Crusher",
        "Tight Djent & Chug",
        "Fixes soft, loose metal masters that lack aggression by driving fast brickwall loudness, carving low-mid mud, tightening palm mutes, and adding crisp sheen.",
        true,  7.0f,  1.6f, -2.4f,  1.5f,  1.8f, 54.0f, 116.0f, 24.0f, -0.2f
    },
    {
        "Arena Rock Punch",
        "Big Drums & Grit",
        "Fixes small, polite rock recordings that lack live energy by gluing drums and guitars together with warm console compression, tape grit, and wide stereo guitars.",
        true,  5.0f,  1.5f, -1.0f,  1.0f,  1.2f, 60.0f, 118.0f, 46.0f, -0.5f
    },
    {
        "Fizz & Cymbal Tamer",
        "De-Buzz Heavy Mixes",
        "Fixes fizzy amp sims, harsh hi-hats, and fatiguing metal overheads by pulling back gritty upper-mids and brittle highs while keeping riffs heavy and loud.",
        true,  5.4f,  1.8f, -0.8f, -1.9f, -1.4f, 48.0f, 108.0f, 40.0f, -0.4f
    }
}};
