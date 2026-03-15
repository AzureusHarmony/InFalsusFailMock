#ifndef KEYLISTENER_H
#define KEYLISTENER_H

#include <QObject>
#include <QAbstractNativeEventFilter>
#include <windows.h>

class KeyListener : public QObject, public QAbstractNativeEventFilter
{
    Q_OBJECT
public:
    explicit KeyListener(QObject* parent = nullptr);
    ~KeyListener();

    bool nativeEventFilter(const QByteArray& eventType, void* message, long* result) override;

    void setListenG(bool enable) { m_listenG = enable; }
    void setListenCapsLock(bool enable) { m_listenCapsLock = enable; }

signals:
    void gKeyPressed();
    void capsLockPressed();

private:
    bool m_listenG;
    bool m_listenCapsLock;
    SHORT m_prevEsc;

    bool m_escHolding;
    quint64 m_escDownSince;
};

#endif // KEYLISTENER_H