#include "MainWindow.h"
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QSplitter>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QDateTime>
#include <QFont>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_centralWidget(nullptr)
    , m_audioPathEdit(nullptr)
    , m_browseBtn(nullptr)
    , m_volumeSlider(nullptr)
    , m_volumeLabel(nullptr)
    , m_checkG(nullptr)
    , m_checkCapsLock(nullptr)
    , m_startBtn(nullptr)
    , m_stopBtn(nullptr)
    , m_testBtn(nullptr)
    , m_logTextEdit(nullptr)
    , m_listening(false)
{
    // Initialize managers
    m_configManager = std::make_unique<ConfigManager>();
    m_configManager->load();

    m_audioManager = std::make_unique<AudioManager>(this);
    m_keyListener = std::make_unique<KeyListener>(this);

    setupUi();
    connectSignals();
    loadSettings();

    addLog("系统启动完成");
    addLog("按 '启动' 按钮开始监听按键");
}

MainWindow::~MainWindow()
{
    saveSettings();
    if (m_listening) {
        qApp->removeNativeEventFilter(m_keyListener.get());
    }
}

void MainWindow::setupUi()
{
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);

    // Main layout with splitter
    auto* mainLayout = new QHBoxLayout(m_centralWidget);
    auto* splitter = new QSplitter(Qt::Horizontal, this);

    // Left panel - Settings
    auto* leftPanel = new QWidget(this);
    auto* leftLayout = new QVBoxLayout(leftPanel);

    // Settings group
    auto* settingsGroup = new QGroupBox("设置", this);
    auto* settingsLayout = new QFormLayout(settingsGroup);

    // Audio file selection
    m_audioPathEdit = new QLineEdit(this);
    m_audioPathEdit->setReadOnly(true);
    m_browseBtn = new QPushButton("浏览...", this);

    auto* audioLayout = new QHBoxLayout();
    audioLayout->addWidget(m_audioPathEdit, 1);
    audioLayout->addWidget(m_browseBtn);
    settingsLayout->addRow("音频文件:", audioLayout);

    // Volume control
    m_volumeSlider = new QSlider(Qt::Horizontal, this);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setTickPosition(QSlider::TicksBelow);
    m_volumeSlider->setTickInterval(10);

    m_volumeLabel = new QLabel("80%", this);

    auto* volumeLayout = new QHBoxLayout();
    volumeLayout->addWidget(m_volumeSlider, 1);
    volumeLayout->addWidget(m_volumeLabel);
    settingsLayout->addRow("音量:", volumeLayout);

    // Key checkboxes
    m_checkG = new QCheckBox("监听 G 键", this);
    m_checkCapsLock = new QCheckBox("监听 CapsLock 键", this);

    settingsLayout->addRow("", m_checkG);
    settingsLayout->addRow("", m_checkCapsLock);

    leftLayout->addWidget(settingsGroup);

    // Buttons
    auto* buttonLayout = new QHBoxLayout();
    m_startBtn = new QPushButton("启动", this);
    m_startBtn->setMinimumHeight(40);
    m_startBtn->setEnabled(true);

    m_stopBtn = new QPushButton("停止", this);
    m_stopBtn->setMinimumHeight(40);
    m_stopBtn->setEnabled(false);

    m_testBtn = new QPushButton("测试音频", this);
    m_testBtn->setMinimumHeight(40);

    buttonLayout->addWidget(m_startBtn);
    buttonLayout->addWidget(m_stopBtn);
    buttonLayout->addWidget(m_testBtn);

    leftLayout->addLayout(buttonLayout);

    // Info label
    auto* infoLabel = new QLabel("提示: 长按 ESC 键 3 秒退出程序", this);
    infoLabel->setStyleSheet("color: gray; font-size: 10px;");
    infoLabel->setAlignment(Qt::AlignCenter);
    leftLayout->addWidget(infoLabel);

    leftLayout->addStretch();

    // Right panel - Logs
    auto* rightPanel = new QWidget(this);
    auto* rightLayout = new QVBoxLayout(rightPanel);

    auto* logGroup = new QGroupBox("实时日志", this);
    auto* logLayout = new QVBoxLayout(logGroup);

    m_logTextEdit = new QTextEdit(this);
    m_logTextEdit->setReadOnly(true);
    m_logTextEdit->setFont(QFont("Consolas", 9));

    logLayout->addWidget(m_logTextEdit);

    rightLayout->addWidget(logGroup);

    // Add panels to splitter
    splitter->addWidget(leftPanel);
    splitter->addWidget(rightPanel);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 2);

    mainLayout->addWidget(splitter);

    // Window properties
    setWindowTitle("InFalsusFailMock - 按键监听工具");
    resize(m_configManager->windowWidth(), m_configManager->windowHeight());
    setMinimumSize(600, 400);
}

void MainWindow::connectSignals()
{
    // Browse button
    connect(m_browseBtn, &QPushButton::clicked, this, &MainWindow::onBrowseAudio);

    // Volume slider
    connect(m_volumeSlider, &QSlider::valueChanged, this, &MainWindow::onVolumeChanged);

    // Start/Stop buttons
    connect(m_startBtn, &QPushButton::clicked, this, &MainWindow::onStartStop);
    connect(m_stopBtn, &QPushButton::clicked, this, &MainWindow::onStartStop);

    // Test button
    connect(m_testBtn, &QPushButton::clicked, m_audioManager.get(), &AudioManager::play);

    // Key checkboxes
    connect(m_checkG, &QCheckBox::stateChanged, this, &MainWindow::onCheckGChanged);
    connect(m_checkCapsLock, &QCheckBox::stateChanged, this, &MainWindow::onCheckCapsLockChanged);

    // Key listener signals
    connect(m_keyListener.get(), &KeyListener::gKeyPressed, this, &MainWindow::onGKeyPressed);
    connect(m_keyListener.get(), &KeyListener::capsLockPressed, this, &MainWindow::onCapsLockPressed);

    // Audio manager signals
    connect(m_audioManager.get(), &AudioManager::audioLoaded, this, &MainWindow::onAudioLoaded);
    connect(m_audioManager.get(), &AudioManager::playbackError, this, &MainWindow::onPlaybackError);
}

void MainWindow::loadSettings()
{
    // Load audio path
    m_audioPathEdit->setText(m_configManager->audioPath());
    m_audioManager->loadAudio(m_configManager->audioPath());

    // Load volume
    m_volumeSlider->setValue(m_configManager->volume());
    m_audioManager->setVolume(m_configManager->volume());
    m_volumeLabel->setText(QString("%1%").arg(m_configManager->volume()));

    // Load key settings
    m_checkG->setChecked(m_configManager->listenG());
    m_checkCapsLock->setChecked(m_configManager->listenCapsLock());

    // Apply to key listener
    m_keyListener->setListenG(m_configManager->listenG());
    m_keyListener->setListenCapsLock(m_configManager->listenCapsLock());
}

void MainWindow::saveSettings()
{
    m_configManager->setWindowSize(width(), height());
}

void MainWindow::addLog(const QString& message)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    m_logTextEdit->append(QString("[%1] %2").arg(timestamp, message));
}

void MainWindow::updateButtonStates(bool listening)
{
    m_startBtn->setEnabled(!listening);
    m_stopBtn->setEnabled(listening);
    m_listening = listening;

    // Disable settings while listening
    m_browseBtn->setEnabled(!listening);
    m_checkG->setEnabled(!listening);
    m_checkCapsLock->setEnabled(!listening);
}

void MainWindow::onBrowseAudio()
{
    QString path = QFileDialog::getOpenFileName(
        this,
        "选择音频文件",
        "",
        "WAV 文件 (*.wav)"
    );

    if (!path.isEmpty()) {
        m_audioPathEdit->setText(path);
        m_configManager->setAudioPath(path);

        if (m_audioManager->loadAudio(path)) {
            addLog("音频文件加载成功: " + path);
        } else {
            addLog("音频文件加载失败: " + path);
        }
    }
}

void MainWindow::onVolumeChanged(int value)
{
    m_volumeLabel->setText(QString("%1%").arg(value));
    m_audioManager->setVolume(value);
    m_configManager->setVolume(value);
}

void MainWindow::onStartStop()
{
    if (m_listening) {
        // Stop listening
        qApp->removeNativeEventFilter(m_keyListener.get());
        updateButtonStates(false);
        addLog("监听已停止");
    } else {
        // Start listening
        qApp->installNativeEventFilter(m_keyListener.get());
        updateButtonStates(true);
        addLog("监听已启动 - 等待按键...");
    }
}

void MainWindow::onGKeyPressed()
{
    addLog("触发: G 键");
    m_audioManager->play();
}

void MainWindow::onCapsLockPressed()
{
    addLog("触发: CapsLock 键");
    m_audioManager->play();
}

void MainWindow::onCheckGChanged(int state)
{
    bool enabled = (state == Qt::Checked);
    m_keyListener->setListenG(enabled);
    m_configManager->setListenG(enabled);
    addLog(enabled ? "已启用 G 键监听" : "已禁用 G 键监听");
}

void MainWindow::onCheckCapsLockChanged(int state)
{
    bool enabled = (state == Qt::Checked);
    m_keyListener->setListenCapsLock(enabled);
    m_configManager->setListenCapsLock(enabled);
    addLog(enabled ? "已启用 CapsLock 键监听" : "已禁用 CapsLock 键监听");
}

void MainWindow::onAudioLoaded(const QString& path)
{
    QFileInfo fi(path);
    addLog(QString("音频已就绪: %1 (%2MB)")
               .arg(fi.fileName())
               .arg(fi.size() / (1024.0 * 1024.0), 0, 'f', 2));
}

void MainWindow::onPlaybackError(const QString& error)
{
    addLog("播放错误: " + error);
    QMessageBox::warning(this, "播放错误", error);
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    saveSettings();
    if (m_listening) {
        qApp->removeNativeEventFilter(m_keyListener.get());
    }
    QMainWindow::closeEvent(event);
}