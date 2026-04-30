#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include <QObject>
#include <QMediaPlayer>
#include <QMediaPlaylist>

class AudioManager : public QObject
{
    Q_OBJECT
public:
    explicit AudioManager(QObject* parent = nullptr);
    ~AudioManager();

    bool loadAudio(const QString& path);
    void play();
    void setVolume(int volume); // 0-100
    bool isLoaded() const { return m_loaded; }

signals:
    void playbackError(const QString& error);
    void audioLoaded(const QString& path);

private slots:
    void onMediaError(QMediaPlayer::Error error);
    void onMediaStatusChanged(QMediaPlayer::MediaStatus status);

private:
    QMediaPlayer* m_mediaPlayer;
    QMediaPlaylist* m_playlist;
    bool m_loaded;
};

#endif // AUDIOMANAGER_H