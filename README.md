# Grain Engine

A granular synthesis VST3 plugin inspired by [Sound Guru's The Mangle](https://rekkerd.org/sound-guru-releases-mangle-granular-instrument/).

## Features (Planned)

### Core Granular Engine
- Adjustable grain rate (0.1 - 100 grains/second)
- Variable grain size (1ms - 1000ms)
- Position control with randomization
- Pitch shifting (-48 to +48 semitones) with randomization
- Stereo pan with randomization
- Per-grain envelope (attack/release)

### Inspired by The Mangle
- 8 independent layers/slots (planned)
- Animated grain visualization (planned)
- Drag & drop modulation system (planned)
- Dual sequencers for rhythmic patterns (planned)
- Multimode filter (LP/HP/BP/Notch)
- LFO modulation

## Building

### Prerequisites
- CMake 3.19 or higher
- C++17 compatible compiler
- Steinberg VST3 SDK
- Ninja (recommended for macOS without Xcode)

### Setup

1. Clone the VST3 SDK into the project directory:
```bash
git clone --recursive https://github.com/steinbergmedia/vst3sdk.git
```

2. Install build tools (macOS):
```bash
brew install cmake ninja
```

3. Create build directory and configure:
```bash
mkdir build && cd build
cmake -G Ninja -DCMAKE_BUILD_TYPE=Release ..
```

4. Build:
```bash
ninja
```

5. Install to system VST3 folder:
```bash
ninja install
```

The plugin will be installed to:
- **macOS**: `~/Library/Audio/Plug-Ins/VST3/`
- **Windows**: `C:\Program Files\Common Files\VST3\`
- **Linux**: `~/.vst3/`

### Platform-specific

**macOS (with Xcode):**
```bash
cmake -GXcode ..
xcodebuild -configuration Release
```

**macOS (without Xcode - using Ninja):**
```bash
cmake -G Ninja -DCMAKE_BUILD_TYPE=Release ..
ninja
```

**Windows (Visual Studio):**
```bash
cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release
```

**Linux:**
```bash
cmake -G Ninja -DCMAKE_BUILD_TYPE=Release ..
ninja
```

## Project Structure

```
grain-engine/
├── CMakeLists.txt              # Main build configuration
├── README.md
├── src/
│   ├── grainengine_cids.h      # Plugin IDs and parameter definitions
│   ├── grainengine_processor.h/.cpp  # Audio processor (DSP)
│   ├── grainengine_controller.h/.cpp # Parameter controller
│   ├── grainengine_entry.cpp   # Plugin factory
│   ├── version.h               # Version info
│   └── dsp/
│       ├── envelope.h/.cpp     # Grain envelope generator
│       ├── grain.h/.cpp        # Single grain implementation
│       ├── grain_cloud.h/.cpp  # Grain cloud manager
│       └── sample_buffer.h/.cpp # Audio sample storage
└── vst3sdk/                    # VST3 SDK (clone here)
```

## License

This project uses the [Steinberg VST3 SDK](https://github.com/steinbergmedia/vst3sdk) which is licensed under the MIT license.

## References

- [VST3 SDK Documentation](https://steinbergmedia.github.io/vst3_dev_portal/)
- [The Mangle by Sound Guru](https://rekkerd.org/sound-guru-releases-mangle-granular-instrument/)
