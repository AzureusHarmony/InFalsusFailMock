#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QCheckBox>
#include <QTextEdit>
#include <QCloseEvent>
#include <memory>
#include "KeyListener.h"
#include "AudioManager.h"
#include "ConfigManager.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onBrowseAudio();
    void onVolumeChanged(int value);
    void onStartStop();
    void onGKeyPressed();
    void onCapsLockPressed();
    void onCheckGChanged(int state);
    void onCheckCapsLockChanged(int state);
    void onAudioLoaded(const QString& path);
    void onPlaybackError(const QString& error);

private:
    void setupUi();
    void connectSignals();
    void loadSettings();
    void saveSettings();
    void addLog(const QString& message);
    void updateButtonStates(bool listening);

    // UI Components
    QWidget* m_centralWidget;
    QLineEdit* m_audioPathEdit;
    QPushButton* m_browseBtn;
    QSlider* m_volumeSlider;
    QLabel* m_volumeLabel;
    QCheckBox* m_checkG;
    QCheckBox* m_checkCapsLock;
    QPushButton* m_startBtn;
    QPushButton* m_stopBtn;
    QPushButton* m_testBtn;
    QTextEdit* m_logTextEdit;

    // Logic Components
    std::unique_ptr<KeyListener> m_keyListener;
    std::unique_ptr<AudioManager> m_audioManager;
    std::unique_ptr<ConfigManager> m_configManager;

    bool m_listening;
};

#endif // MAINWINDOW_H