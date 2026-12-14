#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QCheckBox>
#include <QSlider>
#include <QSpinBox>
#include <QColorDialog>
#include <QFileDialog>
#include <QComboBox>
#include <QDateTime>
#include "AdvancedSwitch.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    QWidget window;
    window.setWindowTitle("🔥 AdvancedSwitch - Professional Edition with Drag & Drop");
    window.setMinimumSize(500, 750);
    window.setStyleSheet("background-color: #f5f5f5;");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(&window);
    
    // Лог событий (объявляем досрочно, чтобы можно было подключать сигналы)
    QLabel *debugLog = new QLabel("Ready");
    debugLog->setStyleSheet("background-color: #fff; border: 1px solid #ddd; padding: 5px; font-family: monospace; font-size: 10px;");
    debugLog->setMaximumHeight(60);
    debugLog->setWordWrap(true);
    
    auto updateLog = [&](const QString &message) {
        QString currentLog = debugLog->text();
        QStringList lines = currentLog.split("\n");
        while (lines.size() >= 3) {
            lines.removeFirst();
        }
        lines.append(QDateTime::currentDateTime().toString("hh:mm:ss") + " - " + message);
        debugLog->setText(lines.join("\n"));
    };
    
    // Заголовок
    QLabel *title = new QLabel("Advanced Switch Control");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #333; margin: 20px;");
    mainLayout->addWidget(title);
    
    // Группа демонстрации
    QGroupBox *demoGroup = new QGroupBox("Live Demo");
    demoGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QVBoxLayout *demoLayout = new QVBoxLayout(demoGroup);
    
    AdvancedSwitch *premiumSwitch = new AdvancedSwitch();
    premiumSwitch->setChecked(true);
    premiumSwitch->setShowLabels(true);
    premiumSwitch->setOnText("ON");
    premiumSwitch->setOffText("OFF");
    premiumSwitch->setFixedSize(60, 32);
    
    // Управление формой переключателя
    QLabel *shapeLabel = new QLabel("Shape:");
    QComboBox *shapeCombo = new QComboBox();
    shapeCombo->addItem("Pill", (int)AdvancedSwitch::Shape::Pill);
    shapeCombo->addItem("Square", (int)AdvancedSwitch::Shape::Square);
    shapeCombo->setCurrentIndex(0);
    QObject::connect(shapeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     &window, [&](int index) {
        AdvancedSwitch::Shape shape = static_cast<AdvancedSwitch::Shape>(
            shapeCombo->itemData(index).toInt()
        );
        premiumSwitch->setShape(shape);
        updateLog(QString("Shape set to: %1").arg(shape == AdvancedSwitch::Shape::Pill ? "Pill" : "Square"));
    });
    
    QLabel *statusLabel = new QLabel("STATUS: ACTIVE");
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #4CAF50; margin: 15px;");
    
    // Информация о текущем режиме drag
    QLabel *dragInfoLabel = new QLabel("Drag Mode: Hybrid");
    dragInfoLabel->setAlignment(Qt::AlignCenter);
    dragInfoLabel->setStyleSheet("font-size: 12px; color: #666; margin: 5px;");
    
    QHBoxLayout *shapeLayout = new QHBoxLayout();
    shapeLayout->addWidget(shapeLabel);
    shapeLayout->addWidget(shapeCombo);
    
    demoLayout->addWidget(premiumSwitch, 0, Qt::AlignCenter);
    demoLayout->addWidget(statusLabel);
    demoLayout->addWidget(dragInfoLabel);
    demoLayout->addLayout(shapeLayout);
    mainLayout->addWidget(demoGroup);
    
    // Группа настроек внешнего вида
    QGroupBox *appearanceGroup = new QGroupBox("Appearance");
    appearanceGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QVBoxLayout *appearanceLayout = new QVBoxLayout(appearanceGroup);
    
    // Цвета
    QHBoxLayout *colorLayout = new QHBoxLayout();
    QPushButton *colorOnBtn = new QPushButton("🎨 ON Color");
    QPushButton *colorOffBtn = new QPushButton("🎨 OFF Color");
    QPushButton *colorHandleBtn = new QPushButton("🎨 Handle Color");
    colorLayout->addWidget(colorOnBtn);
    colorLayout->addWidget(colorOffBtn);
    colorLayout->addWidget(colorHandleBtn);
    appearanceLayout->addLayout(colorLayout);
    
    // Скорость анимации
    QHBoxLayout *speedLayout = new QHBoxLayout();
    QLabel *speedLabel = new QLabel("Animation Speed:");
    QSlider *speedSlider = new QSlider(Qt::Horizontal);
    speedSlider->setRange(0, 500);
    speedSlider->setValue(250);
    QLabel *speedValue = new QLabel("250ms");
    speedLayout->addWidget(speedLabel);
    speedLayout->addWidget(speedSlider);
    speedLayout->addWidget(speedValue);
    appearanceLayout->addLayout(speedLayout);
    
    // Размер
    QHBoxLayout *sizeLayout = new QHBoxLayout();
    QLabel *sizeLabel = new QLabel("Switch Size:");
    QSpinBox *widthSpin = new QSpinBox();
    widthSpin->setRange(70, 150);
    widthSpin->setValue(100);
    QSpinBox *heightSpin = new QSpinBox();
    heightSpin->setRange(36, 64);
    heightSpin->setValue(48);
    sizeLayout->addWidget(sizeLabel);
    sizeLayout->addWidget(new QLabel("Width:"));
    sizeLayout->addWidget(widthSpin);
    sizeLayout->addWidget(new QLabel("Height:"));
    sizeLayout->addWidget(heightSpin);
    sizeLayout->addStretch();
    appearanceLayout->addLayout(sizeLayout);
    
    // Опции внешнего вида
    QCheckBox *showLabelsCheck = new QCheckBox("Show ON/OFF Labels");
    showLabelsCheck->setChecked(true);
    appearanceLayout->addWidget(showLabelsCheck);
    
    mainLayout->addWidget(appearanceGroup);
    
    // Группа Drag & Drop настроек
    QGroupBox *dragGroup = new QGroupBox("Drag & Drop Settings");
    dragGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QVBoxLayout *dragLayout = new QVBoxLayout(dragGroup);
    
    // Выбор режима Drag
    QHBoxLayout *modeLayout = new QHBoxLayout();
    QLabel *modeLabel = new QLabel("Drag Mode:");
    QComboBox *dragModeCombo = new QComboBox();
    dragModeCombo->addItem("🚫 Disabled", (int)AdvancedSwitch::DragMode::Disabled);
    dragModeCombo->addItem("⚡ Instant", (int)AdvancedSwitch::DragMode::Instant);
    dragModeCombo->addItem("📏 Threshold", (int)AdvancedSwitch::DragMode::Threshold);
    dragModeCombo->addItem("🎯 Precise", (int)AdvancedSwitch::DragMode::Precise);
    dragModeCombo->addItem("🔄 Hybrid", (int)AdvancedSwitch::DragMode::Hybrid);
    dragModeCombo->setCurrentIndex(4);
    modeLayout->addWidget(modeLabel);
    modeLayout->addWidget(dragModeCombo);
    modeLayout->addStretch();
    dragLayout->addLayout(modeLayout);
    
    // Порог перетаскивания
    QHBoxLayout *thresholdLayout = new QHBoxLayout();
    QLabel *thresholdLabel = new QLabel("Drag Threshold (px):");
    QSpinBox *thresholdSpin = new QSpinBox();
    thresholdSpin->setRange(5, 50);
    thresholdSpin->setValue(10);
    thresholdSpin->setToolTip("Минимальное расстояние для активации drag");
    thresholdLayout->addWidget(thresholdLabel);
    thresholdLayout->addWidget(thresholdSpin);
    thresholdLayout->addStretch();
    dragLayout->addLayout(thresholdLayout);
    
    // Настройки Precise режима
    QFrame *preciseFrame = new QFrame();
    preciseFrame->setFrameStyle(QFrame::StyledPanel);
    QVBoxLayout *preciseLayout = new QVBoxLayout(preciseFrame);
    
    QCheckBox *snapCheck = new QCheckBox("Enable Snap (прилипание)");
    snapCheck->setChecked(true);
    
    QHBoxLayout *snapThresholdLayout = new QHBoxLayout();
    QLabel *snapThresholdLabel = new QLabel("Snap Threshold (px):");
    QSpinBox *snapThresholdSpin = new QSpinBox();
    snapThresholdSpin->setRange(5, 30);
    snapThresholdSpin->setValue(15);
    snapThresholdSpin->setToolTip("Расстояние до края для автоматического прилипания");
    snapThresholdLayout->addWidget(snapThresholdLabel);
    snapThresholdLayout->addWidget(snapThresholdSpin);
    snapThresholdLayout->addStretch();
    
    preciseLayout->addWidget(snapCheck);
    preciseLayout->addLayout(snapThresholdLayout);
    dragLayout->addWidget(preciseFrame);
    
    // Звуковые эффекты
    QGroupBox *soundGroup = new QGroupBox("Sound Effects");
    QVBoxLayout *soundLayout = new QVBoxLayout(soundGroup);
    
    QCheckBox *soundCheck = new QCheckBox("Enable Sound Effects");
    soundCheck->setChecked(false);
    
    QHBoxLayout *volumeLayout = new QHBoxLayout();
    QLabel *volumeLabel = new QLabel("Volume:");
    QSlider *volumeSlider = new QSlider(Qt::Horizontal);
    volumeSlider->setRange(0, 100);
    volumeSlider->setValue(50);
    QLabel *volumeValue = new QLabel("50%");
    volumeLayout->addWidget(volumeLabel);
    volumeLayout->addWidget(volumeSlider);
    volumeLayout->addWidget(volumeValue);
    
    QPushButton *loadSoundBtn = new QPushButton("📁 Load Custom Click Sound");
    loadSoundBtn->setEnabled(false);
    
    soundLayout->addWidget(soundCheck);
    soundLayout->addLayout(volumeLayout);
    soundLayout->addWidget(loadSoundBtn);
    dragLayout->addWidget(soundGroup);
    
    // Haptic feedback
    QGroupBox *hapticGroup = new QGroupBox("Haptic Feedback");
    QVBoxLayout *hapticLayout = new QVBoxLayout(hapticGroup);
    
    QCheckBox *hapticCheck = new QCheckBox("Enable Haptic Feedback");
    hapticCheck->setChecked(false);
    
    QCheckBox *dragHapticCheck = new QCheckBox("Enable Haptic on Drag");
    dragHapticCheck->setChecked(true);
    dragHapticCheck->setEnabled(false);
    
    hapticLayout->addWidget(hapticCheck);
    hapticLayout->addWidget(dragHapticCheck);
    dragLayout->addWidget(hapticGroup);
    
    mainLayout->addWidget(dragGroup);
    
    // Информационная панель
    QGroupBox *infoGroup = new QGroupBox("Information & Debug");
    infoGroup->setStyleSheet("QGroupBox { font-weight: bold; }");
    QVBoxLayout *infoLayout = new QVBoxLayout(infoGroup);
    
    QLabel *infoLabel = new QLabel(
        "✨ Features:\n"
        "• Smooth animations with configurable speed\n"
        "• 5 Drag & Drop modes with custom thresholds\n"
        "• Hover effects and visual feedback\n"
        "• Sound effects with custom sounds\n"
        "• Haptic feedback (vibration)\n"
        "• Full color customization\n"
        "• ON/OFF labels\n"
        "• Touch-friendly interface\n"
        "• Shape: Pill (круглая) / Square (прямоугольная)\n\n"
        "🎯 Drag Modes:\n"
        "• Disabled: Drag полностью отключен\n"
        "• Instant: Мгновенное переключение при drag\n"
        "• Threshold: Переключение после превышения порога\n"
        "• Precise: Точное позиционирование со снаппингом\n"
        "• Hybrid: Комбинация клика и drag (рекомендуется)"
    );
    infoLabel->setStyleSheet("color: #666; font-size: 11px;");
    infoLabel->setWordWrap(true);
    infoLayout->addWidget(infoLabel);
    
    infoLayout->addWidget(debugLog);
    
    mainLayout->addWidget(infoGroup);
    mainLayout->addStretch();
    
    // Подключаем сигналы основного переключателя
    QObject::connect(premiumSwitch, &AdvancedSwitch::toggled, 
                     &window, [&](bool checked) {
                          statusLabel->setText(checked ? "STATUS: ACTIVE ✓" : "STATUS: INACTIVE ✗");
                          statusLabel->setStyleSheet(QString(
                              "font-size: 18px; font-weight: bold; margin: 15px; color: %1;")
                              .arg(checked ? "#4CAF50" : "#F44336"));
                          updateLog(QString("State changed to: %1").arg(checked ? "ON" : "OFF"));
                      });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::animationStarted,
                     &window, [&]() { updateLog("Animation started"); });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::animationFinished,
                     &window, [&]() { updateLog("Animation finished"); });
    
    // Drag & Drop сигналы
    QObject::connect(premiumSwitch, &AdvancedSwitch::dragStarted,
                     &window, [&]() { updateLog("🚀 Drag started"); });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::dragMoved,
                     &window, [&](int delta, qreal pos) {
                          updateLog(QString("📐 Drag moved - delta: %1, pos: %2").arg(delta).arg(pos, 0, 'f', 0));
                      });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::dragEnded,
                     &window, [&](bool snapped, bool finalState) {
                          updateLog(QString("🏁 Drag ended - snapped: %1, final: %2")
                               .arg(snapped ? "yes" : "no")
                               .arg(finalState ? "ON" : "OFF"));
                      });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::dragThresholdReached,
                     &window, [&]() { updateLog("⚡ Drag threshold reached!"); });
    
    // Подключаем настройки внешнего вида
    QObject::connect(colorOnBtn, &QPushButton::clicked, 
                     &window, [&]() {
                        QColor color = QColorDialog::getColor(
                            premiumSwitch->trackColorOn(),
                            &window,
                            "Select ON Color"
                        );
                        if (color.isValid()) {
                            premiumSwitch->setTrackColorOn(color);
                            updateLog(QString("ON color changed to: %1").arg(color.name()));
                        }
                    });
    
    QObject::connect(colorOffBtn, &QPushButton::clicked, 
                     &window, [&]() {
                        QColor color = QColorDialog::getColor(
                            premiumSwitch->trackColorOff(),
                            &window,
                            "Select OFF Color"
                        );
                        if (color.isValid()) {
                            premiumSwitch->setTrackColorOff(color);
                            updateLog(QString("OFF color changed to: %1").arg(color.name()));
                        }
                    });
    
    QObject::connect(colorHandleBtn, &QPushButton::clicked, 
                     &window, [&]() {
                        QColor color = QColorDialog::getColor(
                            premiumSwitch->handleColor(),
                            &window,
                            "Select Handle Color"
                        );
                        if (color.isValid()) {
                            premiumSwitch->setHandleColor(color);
                            updateLog(QString("Handle color changed to: %1").arg(color.name()));
                        }
                    });
    
    QObject::connect(speedSlider, &QSlider::valueChanged, 
                     &window, [&](int value) {
                          premiumSwitch->setAnimationDuration(value);
                          speedValue->setText(QString::number(value) + "ms");
                          updateLog(QString("Animation speed set to: %1ms").arg(value));
                      });
    
    QObject::connect(widthSpin, QOverload<int>::of(&QSpinBox::valueChanged),
                     &window, [&](int width) {
                          premiumSwitch->setFixedSize(width, heightSpin->value());
                          updateLog(QString("Size changed to: %1x%2").arg(width).arg(heightSpin->value()));
                      });
    
    QObject::connect(heightSpin, QOverload<int>::of(&QSpinBox::valueChanged),
                     &window, [&](int height) {
                          premiumSwitch->setFixedSize(widthSpin->value(), height);
                          updateLog(QString("Size changed to: %1x%2").arg(widthSpin->value()).arg(height));
                      });
    
    QObject::connect(showLabelsCheck, &QCheckBox::toggled,
                     &window, [&](bool checked) {
                          premiumSwitch->setShowLabels(checked);
                          updateLog(QString("Labels %1").arg(checked ? "shown" : "hidden"));
                      });
    
    // Подключаем Drag & Drop настройки
    QObject::connect(dragModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     &window, [&](int index) {
                          AdvancedSwitch::DragMode mode = static_cast<AdvancedSwitch::DragMode>(
                              dragModeCombo->itemData(index).toInt()
                          );
                          premiumSwitch->setDragMode(mode);
                          
                          QString modeName;
                          switch(mode) {
                              case AdvancedSwitch::DragMode::Disabled: modeName = "Disabled"; break;
                              case AdvancedSwitch::DragMode::Instant: modeName = "Instant"; break;
                              case AdvancedSwitch::DragMode::Threshold: modeName = "Threshold"; break;
                              case AdvancedSwitch::DragMode::Precise: modeName = "Precise"; break;
                              case AdvancedSwitch::DragMode::Hybrid: modeName = "Hybrid"; break;
                          }
                          dragInfoLabel->setText(QString("Drag Mode: %1").arg(modeName));
                          
                          // Показываем/скрываем настройки Precise режима
                          preciseFrame->setVisible(mode == AdvancedSwitch::DragMode::Precise);
                          
                          updateLog(QString("Drag mode changed to: %1").arg(modeName));
                      });
    
    QObject::connect(thresholdSpin, QOverload<int>::of(&QSpinBox::valueChanged),
                     &window, [&](int value) {
                          premiumSwitch->setDragThreshold(value);
                          updateLog(QString("Drag threshold set to: %1px").arg(value));
                      });
    
    QObject::connect(snapCheck, &QCheckBox::toggled,
                     &window, [&](bool checked) {
                          premiumSwitch->setSnapEnabled(checked);
                          updateLog(QString("Snap %1").arg(checked ? "enabled" : "disabled"));
                      });
    
    QObject::connect(snapThresholdSpin, QOverload<int>::of(&QSpinBox::valueChanged),
                     &window, [&](int value) {
                          premiumSwitch->setSnapThreshold(value);
                          updateLog(QString("Snap threshold set to: %1px").arg(value));
                      });
    
    // Звуковые настройки
    QObject::connect(soundCheck, &QCheckBox::toggled,
                     &window, [&](bool checked) {
                          premiumSwitch->setSoundEnabled(checked);
                          loadSoundBtn->setEnabled(checked);
                          updateLog(QString("Sound effects %1").arg(checked ? "enabled" : "disabled"));
                      });
    
    QObject::connect(volumeSlider, &QSlider::valueChanged,
                     &window, [&](int value) {
                          float volume = value / 100.0f;
                          premiumSwitch->setSoundVolume(volume);
                          volumeValue->setText(QString::number(value) + "%");
                          updateLog(QString("Volume set to: %1%").arg(value));
                      });
    
    QObject::connect(loadSoundBtn, &QPushButton::clicked,
                     &window, [&]() {
                        QString filePath = QFileDialog::getOpenFileName(
                            &window,
                            "Select Sound File",
                            "",
                            "Sound Files (*.wav *.mp3)"
                        );
                        if (!filePath.isEmpty()) {
                            premiumSwitch->setSoundFile(filePath);
                            updateLog(QString("Custom sound loaded: %1").arg(filePath));
                        }
                    });
    
    // Haptic настройки
    QObject::connect(hapticCheck, &QCheckBox::toggled,
                     &window, [&](bool checked) {
                          premiumSwitch->setHapticFeedbackEnabled(checked);
                          dragHapticCheck->setEnabled(checked);
                          updateLog(QString("Haptic feedback %1").arg(checked ? "enabled" : "disabled"));
                      });
    
    QObject::connect(dragHapticCheck, &QCheckBox::toggled,
                     &window, [&](bool checked) {
                          premiumSwitch->setDragHapticEnabled(checked);
                          updateLog(QString("Drag haptic %1").arg(checked ? "enabled" : "disabled"));
                      });
    
    // Устанавливаем начальные значения
    preciseFrame->setVisible(false);
    
    window.show();
    return app.exec();
}