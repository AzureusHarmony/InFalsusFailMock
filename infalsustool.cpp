#include <windows.h>
#include <mmsystem.h>
#include <iostream>

#pragma comment(lib, "winmm.lib")

static bool JustPressed(int vk, SHORT& prev){
    short cur = GetAsyncKeyState(vk);
    bool downNow = (cur & 0x8000) != 0;
    bool downPrev = (prev & 0x8000) != 0;
    prev = cur;

    return downNow && !downPrev;
}

static void BuildAudioPath(char outPath[MAX_PATH]){
    GetModuleFileNameA(NULL, outPath, MAX_PATH);

    char* last = outPath;
    for(char* it = outPath; *it; ++it){
        if (*it == '\\') last = it;
    }
    *(last + 1) = '\0';
    lstrcatA(outPath, "audio.wav");
}

// 子进程：同步播放，播放完才退出
static void PlayWavAsync(){
    char path[MAX_PATH]{};
    BuildAudioPath(path);
    PlaySoundA(path, NULL, SND_FILENAME | SND_SYNC | SND_NODEFAULT);
}

// 主进程：每次触发都启动一个"自己 --play"的子进程来播放，互不干扰
static void SpawnSelfPlay(){
    char exePath[MAX_PATH]{};
    GetModuleFileNameA(NULL, exePath, MAX_PATH);

    char cmdLine[1024]{};
    wsprintfA(cmdLine, "\"%s\" --play", exePath);

    STARTUPINFOA si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};

    if(CreateProcessA(NULL, cmdLine, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)){
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

int main(int argc, char** argv){

    // 如果是子进程，直接播放后退出
    if(argc >= 2 && lstrcmpA(argv[1], "--play") == 0){
        PlayWavAsync();
        return 0;
    }

    std::cout << "后台热键监听中：G / CapsLock（长按3s ESC退出）\n";
    
    SHORT prevG = 0, prevCaps = 0;
    
    bool escHolding = false;
    ULONGLONG escDownSince = 0;

    for(;;){
        bool escDown = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
        if (escDown){
            if (!escHolding){
                escHolding = true;
                escDownSince = GetTickCount64();
                std::cout << "ESC 按下，开始计时...\n";
            } else {
                if (GetTickCount64() - escDownSince >= 3000) {
                    break;
                } else {
                    if ((GetTickCount64() - escDownSince) % 1000 == 0){
                        std::cout << "ESC 已按下 " << (GetTickCount64() - escDownSince) / 1000.0 << " 秒...\n";
                    }
                }
            }
        } else {
            escHolding = false;
        }

        if (JustPressed('G', prevG)) {
            std::cout << "按键:G" << std::endl;
            SpawnSelfPlay();
        }
        if (JustPressed(VK_CAPITAL, prevCaps)) {
            std::cout << "按键:CapsLock" << std::endl;
            SpawnSelfPlay();
        }
        Sleep(5); // 降低 CPU 占用
    }

    std::cout << "退出中...\n";
    return 0;
}