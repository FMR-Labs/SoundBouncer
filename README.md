# Sound Bouncer

**Give Your Sound Some Space.**

<p align="center">
  <img alt="Sound Bouncer" title="Sound Bouncer" src="docs/SoundBouncer.png">
</p>

Sometimes, less is more. Sound Bouncer combines a subtly modulated delay with three carefully crafted algorithmic reverbs, offering three distinct spaces to add depth, dimension and movement to your sound.

Keep it simple or build rich, evolving atmospheres. The delay can be synchronized to your DAW tempo, with Quarter, Eighth and Dotted Eighth note divisions for perfectly timed echoes.

No unnecessary complexity. Just the perfect combination of delay and reverb to bring your sound to life.

**Explore. Craft. Find. Enjoy your own sound!**

This plugin models a real digital pedal that we developed.

---

Distributed as a free **Windows VST3 & CLAP and macOS VST3, CLAP & AU** plugin by [FMR Labs](https://github.com/FMR-Labs). Built with **iPlug2**.

> [!WARNING]
> The **macOS build is untested**: it has only been compiled (GitHub Actions), never run on a real Mac or in a DAW. It is a **universal build (Apple Silicon and Intel), macOS 13 or later**, and neither architecture has been run yet. **Beta testers wanted**: if you have a Mac, please report your results (macOS version, Mac type Intel or Apple Silicon, DAW) by opening an issue or writing to FMRLabsVST@gmail.com.

---

## Features

* Delay controls: **Delay**, **Feedback**, **Mix**, **Note**, **Right foot switch**
* Reverb controls: **Size**, **Filter**, **Mix**, **Type**, **Left foot switch**
* Mono or stereo (`1-1`, `2-2`), independent processing per channel
* Star-shaped activation LEDs
* Runs at any host sample rate: the engine works at 48 kHz, with automatic resampling when the host runs at another rate. The resampler latency is reported to the host.
* Lightweight: small algorithmic tasks, no allocation or lock on the audio thread

## How it works

### Delay
Activated with the **right footswitch**.

| Control | Function |
|---|---|
| Delay | delay time from 75 to 1000ms. When turned full to the right, it picks up the DAW's BPM. |
| Note | When synchronized to DAW's BPM, divide it by. |
| Feedback | Adjust the repetition level from 0 to 90%. |
| Mix | Adjust the amount of delay mixed with the input signal. |

### Reverb
Activated with the **left footswitch**.

| Control | Function |
|---|---|
| Type | Select betwwen Hall, Plate and Spring type reverb. |
| Size | Adjust the size of the reverb. |
| Filter | Filtering of the signal sent into the reverb. |
| Mix | Adjust the amount of reverb mixed with the input signal. |

## Signal chain

```
Host (any fs, 1-2 ch)
 → [fs ≠ 48 kHz] resampling → 48 kHz
 → Delay
 → Reverb
 → [fs ≠ 48 kHz] resampling → host fs
```

## Download

Download the latest `.zip` for your system from the **[Releases](../../releases)** page.


## About this repository (source code notice)

This repository contains the **iPlug2 wrapper and UI** of Neural Preamp: plugin class, parameters, UI layout, resources and CMake project.

* **The DSP engine is closed source and not included.** `CMakeLists.txt`, `SoundBouncer.cpp`, `SoundBouncerDSP.cpp` and `SoundBouncerGUI.cpp` reference it through `../FMR_Library/` (neural network inference, weights, EQ, resampler, pot curves, filters, and a custom UI control). **The project cannot be compiled from this repository alone.**
* **Images are not included** (the knob and background bitmaps). See [THIRD_PARTY.md](THIRD_PARTY.md) for their origin and licenses.
* It is published to share iPlug2 UI and parameter patterns, track issues and host documentation. Pre-compiled binaries will be distributed through GitHub Releases.

### Layout

| File | Role |
|---|---|
| `SoundBouncer.h / .cpp` | Plugin class, parameters |
| `SoundBouncerDSP.h / .cpp` | Plugin audio callback |
| `SoundBouncerGUI.h / .cpp` | Plugin UI |
| `config.h` | iPlug2 plugin configuration (IDs, channels, UI size, resources) |
| `CMakeLists.txt` | iPlug2 CMake project (VST3, CLAP and AU target) |
| `resources/` | Windows resources (`main.rc`, `resource.h`); images are not included |

### Building the wrapper structure (reference only)

Requires [iPlug2](https://github.com/iPlug2/iPlug2), CMake ≥ 3.14, a C++20 compiler, and the engine sources placed in `../FMR_Library/`:

```
cmake -B build -DIPLUG2_DIR=<path to iPlug2>
cmake --build build --config Release
```

## License

* **Source code in this repository** (iPlug2 UI and wrapper): [MIT License](LICENSE). The MIT license covers the code only. Fonts and images are not part of this repository and keep their own terms, see [THIRD_PARTY.md](THIRD_PARTY.md).
* **Compiled binaries (`.vst3`, `.clap`, `.component`)**: **Freeware**. Free to use in both personal and commercial music productions. You may redistribute the original, unmodified archive, free of charge. Reverse engineering, decompiling, reselling, or redistributing modified binaries is prohibited.

*VST is a trademark of Steinberg Media Technologies GmbH.*

*Audio Unit is a trademark of Apple, Inc.*

> **Note:** FMR Labs is an independent personal project and is not affiliated with FMR Audio.
