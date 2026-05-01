# InFalsusFailMock

When playing In Falsus, if your left hand shifts incorrectly and accidentally presses G or Caps Lock, a sound will play as a reminder.

## Features

- 🔊 **Audio Alert** - Plays custom audio when G or CapsLock is pressed
- 🎛️ **GUI Interface** - Intuitive Qt GUI, no command line needed
- 🎚️ **Volume Control** - Adjustable volume (0-100%)
- ⚙️ **Flexible Config** - Enable/disable key listening independently
- 💾 **Auto Save** - Settings automatically saved
- 📋 **Real-time Log** - Display all key trigger events

## Quick Start

1. Download the latest release version from the Releases page.


2. Extract it and run `InFalsusFailMock-GUI.exe`.


## Building from Source

### Prerequisites

- Qt 5.15 or higher
- MinGW or MSVC compiler

### Build Steps

```powershell
# 1. Generate Makefile
qmake InFalsusFailMock-GUI.pro

# 2. Build project
mingw32-make

# 3. Run
cd dist\release
.\InFalsusFailMock-GUI.exe
```
*PS：during compliation, do not include Chinese or other non-ASCII characters in the file path*

## Usage

### Interface

- **Audio File** - Click "Browse..." to select WAV audio file
- **Volume Control** - Drag slider to adjust volume (0-100%)
- **Key Listening** - Check boxes to enable/disable key monitoring
- **Start/Stop** - Click to begin/end key listening
