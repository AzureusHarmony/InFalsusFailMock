#include "KeyListener.h"
#include <QApplication>
#include <QDebug>

KeyListener::KeyListener(QObject* parent)
    : QObject(parent)
    , m_listenG(true)
    , m_listenCapsLock(true)
    , m_prevEsc(0)
    , m_escHolding(false)
    , m_escDownSince(0)
{
}

KeyListener::~KeyListener()
{
}

bool KeyListener::nativeEventFilter(const QByteArray& eventType, void* message, long* /*result*/)
{
    if (eventType == "windows_generic_MSG") {
        MSG* msg = static_cast<MSG*>(message);

        if (msg->message == WM_KEYDOWN || msg->message == WM_SYSKEYDOWN) {
            WPARAM key = msg->wParam;
            LPARAM lParam = msg->lParam;

            // Check if this is the initial key press (repeat count is 0)
            bool isInitialPress = ((lParam & 0x40000000) == 0);

            // ESC key handling - long press to exit
            if (key == VK_ESCAPE) {
                SHORT curEsc = GetAsyncKeyState(VK_ESCAPE);
                bool escDown = (curEsc & 0x8000) != 0;

                if (escDown && !m_escHolding) {
                    m_escHolding = true;
                    m_escDownSince = GetTickCount64();
                } else if (escDown && m_escHolding) {
                    if (GetTickCount64() - m_escDownSince >= 3000) {
                        // Long press detected - exit application
                        qApp->quit();
                    }
                } else if (!escDown) {
                    m_escHolding = false;
                }

                m_prevEsc = curEsc;
            }

            // G key detection
            if (isInitialPress && (key == 'G' || key == 'g') && m_listenG) {
                emit gKeyPressed();
            }

            // CapsLock key detection
            if (isInitialPress && key == VK_CAPITAL && m_listenCapsLock) {
                emit capsLockPressed();
            }
        }
    }

    return false;
}