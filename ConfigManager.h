#ifndef CONFIGMANAGER_H
#define CONFIGMANAGER_H

#include <QString>
#include <QSettings>

class ConfigManager
{
public:
    explicit ConfigManager();
    ~ConfigManager();

    void load();
    void save();

    // Audio settings
    QString audioPath() const { return m_audioPath; }
    void setAudioPath(const QString& path);
    int volume() const { return m_volume; }
    void setVolume(int volume);

    // Key settings
    bool listenG() const { return m_listenG; }
    void setListenG(bool enable);
    bool listenCapsLock() const { return m_listenCapsLock; }
    void setListenCapsLock(bool enable);

    // Window settings
    int windowWidth() const { return m_windowWidth; }
    int windowHeight() const { return m_windowHeight; }
    void setWindowSize(int width, int height);

private:
    QSettings m_settings;

    QString m_audioPath;
    int m_volume;
    bool m_listenG;
    bool m_listenCapsLock;
    int m_windowWidth;
    int m_windowHeight;
};

#endif // CONFIGMANAGER_H