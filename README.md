# FormantSynth

FormantSynth is a formant-based software synthesizer with FM synthesis, a virtual piano, waveform plotting, and playback of MIDI-like note sequences stored as text files.

Fork / Windows build: [Kwasikot on X](https://x.com/Kwazikot)  
License: GPL

## History

I originally wrote this program by hand in C++, following one of the classic MIT articles on formant synthesis. In a later fork I added an OpenGL visualization — a small universe with particle streams driven by the music and a piano-roll layout of the notes — but the glue code (`TriangleWindow`, shaders, and `Scene.h`) was never committed to git. The particle engine itself survived in the another fork and has now been restored in this build.

This Windows build was put together with the help of a coding agent. Going forward, I will most likely keep extending the project through vibe coding — quick, iterative experiments rather than a strict long-term roadmap.

## Demo

[![FormantSynth demo](https://img.youtube.com/vi/aW4h4Ijj4y8/hqdefault.jpg)](https://www.youtube.com/watch?v=aW4h4Ijj4y8)

Click the thumbnail to play the demo on YouTube.

## Features

- **Formant synthesizer** — vowel-style sound generation with adjustable formants
- **FM synthesizer** — Yamaha-style FM engine with patch loading/saving
- **Synt Test** — experimental synthesis tab with waveform display
- **SVG formant UI** — visual formant control interface
- **MIDI text playback** — play songs from `.txt` files in `midi_data/`
- **On-screen piano** — keyboard input and note highlighting during playback
- **OpenGL visualization** — particle universe with motion blur and a scrolling piano-roll view synced to MIDI playback
- **Audio output** — Qt Multimedia on Windows; ALSA/PulseAudio on Linux

## MIDI data format

Songs are stored as tab-separated text files in `midi_data/`. Each line describes one note:

```
note  start_time  duration  midi_note  velocity  channel
```

Lines starting with `;` are treated as comments.

Example files included in the repository:

- `happy_birsday.txt`
- `bach1.txt` … `bach23.txt`
- `beethoven1.txt`
- `jackson1.txt`, `jackson2.txt`
- `netbop.txt`, `isr.txt`, `snoob1.txt`

Patches for different instruments/channels are stored in `patches/` as `.patch` files.

## Running on Windows

### Prerequisites

Build once with:

- Qt **5.12.12** (MinGW 64-bit)
- MinGW-w64 (e.g. via MSYS2)
- Qwt (prebuilt libraries are included in `3PartyLibs/`)

### Build

```bat
build.bat
```

This compiles the project, deploys Qt DLLs (including `Qt5OpenGL.dll`), and copies `settings/`, `midi_data/`, and `patches/` into `build/release/`.

### Run

```bat
run.bat
```

Play a specific song from the command line:

```bat
run.bat midi_data\happy_birsday.txt
run.bat midi_data\bach1.txt
```

### Using the GUI

1. Start `FormantSynth.exe` from `build/release/` (or use `run.bat`).
2. Select a file from the **MIDI file** dropdown above the piano.
3. Click **Play**, choose patches/channels in the dialog, and confirm.
4. Click **Stop** to stop playback.
5. Use **Browse...** or the menu **Play → Play MIDI file...** to open any `.txt` file.
6. Open the **OpenGL** tab to see note-driven visualization during playback.

Sound settings are stored in `settings/settings.ini`. For Windows, `use_driver=qt` is recommended.

## Building manually (Windows)

```powershell
$env:PATH = "C:\msys64\mingw64\bin;D:\Qt\5.12.12\mingw73_64\bin;" + $env:PATH
cd build
qmake ..\FormantSynth.pro CONFIG+=release
mingw32-make -j4
```

Then deploy runtime files:

```powershell
copy ..\3PartyLibs\lib\qwt.dll build\release\
copy D:\Qt\5.12.12\mingw73_64\bin\Qt5OpenGL.dll build\release\
D:\Qt\5.12.12\mingw73_64\bin\windeployqt.exe build\release\FormantSynth.exe
```

## Linux notes

On Linux, FormantSynth can use ALSA or PulseAudio. To use multiple voices through a software mixer, add the following to `~/.asoundrc` and restart the system, then select the `plug:dmix` device in the sound driver settings:

```
pcm.hw3mix {
    type dmix
    ipc_key 1939
    slave {
        pcm "hw:0,0"
        channels 8
        period_size 1024
        buffer_size 4096
        rate 48000
    }
}
```

## Project layout

| Path | Description |
|------|-------------|
| `Formant/` | Formant synthesizer engine and UI |
| `FM/` | FM synthesizer |
| `midi_data/` | Song files in text format |
| `patches/` | Instrument patches |
| `settings/` | Audio driver configuration |
| `openglwindow/` | OpenGL visualization |
| `3PartyLibs/` | Qwt libraries for Windows |
| `build/release/` | Compiled application (after build) |

## Branches

- `master` — original Linux-oriented codebase
- `mingw_build` — Windows/MinGW port with bundled Qwt and Qt audio driver
