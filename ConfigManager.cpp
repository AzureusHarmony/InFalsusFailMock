#include "ConfigManager.h"
#include <QFileInfo>

ConfigManager::ConfigManager()
    : m_settings("InFalsusFailMock", "InFalsusFailMock-GUI")
    , m_audioPath("audio.wav")
    , m_volume(80)
    , m_listenG(true)
    , m_listenCapsLock(true)
    , m_windowWidth(800)
    , m_windowHeight(600)
{
}

ConfigManager::~ConfigManager()
{
    save();
}

void ConfigManager::load()
{
    m_settings.beginGroup("Audio");
    m_audioPath = m_settings.value("Path", "audio.wav").toString();
    m_volume = m_settings.value("Volume", 80).toInt();
    m_settings.endGroup();

    m_settings.beginGroup("Keys");
    m_listenG = m_settings.value("ListenG", true).toBool();
    m_listenCapsLock = m_settings.value("ListenCapsLock", true).toBool();
    m_settings.endGroup();

    m_settings.beginGroup("Window");
    m_windowWidth = m_settings.value("Width", 800).toInt();
    m_windowHeight = m_settings.value("Height", 600).toInt();
    m_settings.endGroup();
}

void ConfigManager::save()
{
    m_settings.beginGroup("Audio");
    m_settings.setValue("Path", m_audioPath);
    m_settings.setValue("Volume", m_volume);
    m_settings.endGroup();

    m_settings.beginGroup("Keys");
    m_settings.setValue("ListenG", m_listenG);
    m_settings.setValue("ListenCapsLock", m_listenCapsLock);
    m_settings.endGroup();

    m_settings.beginGroup("Window");
    m_settings.setValue("Width", m_windowWidth);
    m_settings.setValue("Height", m_windowHeight);
    m_settings.endGroup();

    m_settings.sync();
}

void ConfigManager::setAudioPath(const QString& path)
{
    m_audioPath = path;
    save();
}

void ConfigManager::setVolume(int volume)
{
    if (volume >= 0 && volume <= 100) {
        m_volume = volume;
        save();
    }
}

void ConfigManager::setListenG(bool enable)
{
    m_listenG = enable;
    save();
}

void ConfigManager::setListenCapsLock(bool enable)
{
    m_listenCapsLock = enable;
    save();
}

void ConfigManager::setWindowSize(int width, int height)
{
    m_windowWidth = width;
    m_windowHeight = height;
    save();
}