#include "AudioManager.h"
#include <QFileInfo>
#include <QDebug>

AudioManager::AudioManager(QObject* parent)
    : QObject(parent)
    , m_mediaPlayer(new QMediaPlayer(this))
    , m_playlist(new QMediaPlaylist(this))
    , m_loaded(false)
{
    m_playlist->setPlaybackMode(QMediaPlaylist::CurrentItemOnce);
    m_mediaPlayer->setPlaylist(m_playlist);

    connect(m_mediaPlayer, QOverload<QMediaPlayer::Error>::of(&QMediaPlayer::error), this, &AudioManager::onMediaError);
    connect(m_mediaPlayer, &QMediaPlayer::mediaStatusChanged, this, &AudioManager::onMediaStatusChanged);
}

AudioManager::~AudioManager()
{
    if (m_mediaPlayer) {
        m_mediaPlayer->stop();
        m_mediaPlayer->deleteLater();
    }
}

bool AudioManager::loadAudio(const QString& path)
{
    QFileInfo fileInfo(path);
    if (!fileInfo.exists()) {
        emit playbackError("Audio file does not exist: " + path);
        m_loaded = false;
        return false;
    }

    if (!fileInfo.fileName().toLower().endsWith(".wav")) {
        emit playbackError("Only WAV format is supported");
        m_loaded = false;
        return false;
    }

    m_mediaPlayer->stop();
    m_playlist->clear();
    m_playlist->addMedia(QUrl::fromLocalFile(path));

    m_loaded = true;
    emit audioLoaded(path);
    return true;
}

void AudioManager::play()
{
    if (!m_loaded) {
        emit playbackError("No audio loaded");
        return;
    }

    if (m_mediaPlayer->state() == QMediaPlayer::PlayingState) {
        m_mediaPlayer->stop();
    }

    m_mediaPlayer->play();
}

void AudioManager::setVolume(int volume)
{
    if (volume < 0) volume = 0;
    if (volume > 100) volume = 100;

    m_mediaPlayer->setVolume(volume);
}

void AudioManager::onMediaError(QMediaPlayer::Error /*error*/)
{
    QString errorMsg = "Audio error: " + m_mediaPlayer->errorString();
    emit playbackError(errorMsg);
    qDebug() << errorMsg;
}

void AudioManager::onMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    qDebug() << "Media status changed:" << status;

    if (status == QMediaPlayer::InvalidMedia) {
        emit playbackError("Invalid media format");
    }
}