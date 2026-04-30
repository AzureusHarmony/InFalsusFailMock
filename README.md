# InFalsusFailMock

让你在游玩 In Falsus 时，如果左手位移歪了导致按到 G 键或者大写锁定键会播放音频提醒你。

## 功能特性

- 🔊 **音频提醒** - 按下 G 键或 CapsLock 键时播放自定义音频
- 🎛️ **图形界面** - 直观的 Qt GUI，无需命令行操作
- 🎚️ **音量控制** - 支持 0-100% 音量调节
- ⚙️ **灵活配置** - 可独立启用/禁用按键监听
- 💾 **自动保存** - 配置自动保存，下次启动恢复设置
- 📋 **实时日志** - 显示所有按键触发事件

## 快速开始

### 使用预编译版本

1. 从 `dist/release/` 目录复制 `InFalsusFailMock-GUI.exe` 到任意位置
2. 将音频文件重命名为 `audio.wav` 并放在同一目录
3. 双击运行程序
4. 点击"启动"按钮开始监听按键

### 从源码编译

#### 前置要求

- Qt 5.15 或更高版本
- MinGW 或 MSVC 编译器

#### 编译步骤

```powershell
# 1. 生成 Makefile
qmake InFalsusFailMock-GUI.pro

# 2. 编译项目
mingw32-make

# 3. 运行程序
cd dist\release
.\InFalsusFailMock-GUI.exe
```
*PS：编译时，文件路径不要包含中文等非ASCII码字符*

## 使用说明

### 界面操作

- **音频文件** - 点击"浏览..."选择 WAV 格式音频文件
- **音量控制** - 拖动滑块调整播放音量（0-100%）
- **按键监听** - 勾选复选框启用/禁用对应按键监听
- **启动/停止** - 点击按钮开始或结束按键监听
- **测试音频** - 预览当前音频文件效果

### 快捷键

- **长按 ESC 键 3 秒** - 退出程序

## 音频要求

- 格式：WAV
- 文件名：audio.wav
- 位置：与可执行文件同一目录

## 技术栈

- **框架**: Qt 5.15/6.x (Widgets + Multimedia)
- **语言**: C++17
- **编译器**: MinGW 或 MSVC
- **平台**: Windows

## 许可证

请参阅 LICENSE 文件。

---

**English Version**

When playing In Falsus, if your left hand shifts incorrectly and accidentally presses G or Caps Lock, a sound will play as a reminder.

## Features

- 🔊 **Audio Alert** - Plays custom audio when G or CapsLock is pressed
- 🎛️ **GUI Interface** - Intuitive Qt GUI, no command line needed
- 🎚️ **Volume Control** - Adjustable volume (0-100%)
- ⚙️ **Flexible Config** - Enable/disable key listening independently
- 💾 **Auto Save** - Settings automatically saved
- 📋 **Real-time Log** - Display all key trigger events

## Quick Start

### Using Pre-built Version

1. Copy `InFalsusFailMock-GUI.exe` from `dist/release/` to any location
2. Rename your audio file to `audio.wav` and place it in the same directory
3. Double-click to run
4. Click "Start" button to begin listening

### Building from Source

#### Prerequisites

- Qt 5.15 or higher
- MinGW or MSVC compiler

#### Build Steps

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
- **Test Audio** - Preview current audio file

### Shortcuts

- **Hold ESC for 3 seconds** - Exit application

## Audio Requirements

- Format: WAV
- Filename: audio.wav
- Location: Same directory as executable

## Tech Stack

- **Framework**: Qt 5.15/6.x (Widgets + Multimedia)
- **Language**: C++17
- **Compiler**: MinGW or MSVC
- **Platform**: Windows

## License

See LICENSE file.
