[English](https://github.com/AzureusHarmony/InFalsusFailMock/blob/master/README-EN.md)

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

1. 在Releases页面下载最新发布版本。

2. 解压并运行`InFalsusFailMock-GUI.exe`。

## 从源码编译

### 前置要求

- Qt 5.15 或更高版本
- MinGW 或 MSVC 编译器

### 编译步骤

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
