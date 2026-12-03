# MasterCure — All-in-One Problem-Solving Mastering VST3

MasterCure is a cross-platform **VST3** (and AU on macOS) mastering plugin built with **JUCE 9.0.6**.

## Included Presets (Named by the Mix Problem They Fix)
1. **Mud Buster** *(De-Box & Tighten)* — Carves out 280 Hz low-mid buildup and tightens sub-rumble.
2. **Mix Glue** *(Console Cohesion)* — Locks separate instruments together with warm bus compression and tape saturation.
3. **Streaming Armor** *(Safe -14 LUFS)* — Prevents Spotify/YouTube/Apple Music loudness penalties and codec clipping (-1.0 dB ceiling).
4. **Radio-Ready Loud** *(Commercial Slam)* — Pushes quiet mixes up to modern commercial loudness (-0.3 dB ceiling).
5. **Claustrophobia Cure** *(Widen & Open Up)* — Opens dark, narrow mixes with 10.5 kHz air and Mid/Side width while keeping sub-bass mono below 120 Hz.
6. **De-Harsh Velvet** *(Smooth Ear Fatigue)* — Tames piercing 2.8 kHz presence bite and softens sharp transients.
7. **Sub & Club Slam** *(Heavy Low-End Punch)* — Adds focused 90 Hz weight with mono-safe sub bass and club headroom.
8. **Voice & Podcast Polish** *(Broadcast Clarity)* — Levels uneven dialogue, removes rumble, and boosts speech clarity.

---

## Easiest Way to Get Your `.vst3` File (No Compiler / Zero Local Setup)

GitHub's free cloud servers compile the Windows, macOS (Apple Silicon + Intel Universal), and Linux `.vst3` binaries for you automatically:

1. Unzip `MasterCure-VST3-Builder.zip`.
2. Create a new repository on https://github.com/new (public or private).
3. Upload the contents of the `MasterCure-VST3` folder into that repo (make sure `.github/workflows/build-vst3.yml` is included).
4. Open the **Actions** tab in your GitHub repo -> select **Build MasterCure VST3** -> click **Run workflow**.
5. After ~5 minutes, scroll down to **Artifacts** and download your OS build:
   - **Windows**: Copy `MasterCure.vst3` into `C:\Program Files\Common Files\VST3\`
   - **macOS**: Copy `MasterCure.vst3` into `~/Library/Audio/Plug-Ins/VST3/`
   - **Linux**: Copy `MasterCure.vst3` into `~/.vst3/`
6. Rescan plugins in Reaper (or Ableton, FL Studio, Logic, Cubase, Studio One) and load **MasterCure**.

---

## Building Locally (Optional)

Requires **CMake 3.22+** and Visual Studio 2022 (Windows) or Xcode (macOS):

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --target MasterCure_VST3 --parallel
```

The compiled `MasterCure.vst3` plugin will be generated inside `build/MasterCure_artefacts/Release/VST3/`.
