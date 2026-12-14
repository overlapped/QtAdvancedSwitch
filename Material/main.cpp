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
#include <QTabWidget>
#include <QDateTime>
#include "AdvancedSwitch.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    QWidget window;
    window.setWindowTitle("🔥 AdvancedSwitch - Ultimate Edition with Material Design");
    window.setMinimumSize(550, 850);
    window.setStyleSheet("background-color: #f5f5f5;");
    
    QVBoxLayout *mainLayout = new QVBoxLayout(&window);
    
    // Заголовок
    QLabel *title = new QLabel("Advanced Switch Control");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 22px; font-weight: bold; color: #333; margin: 15px;");
    mainLayout->addWidget(title);
    
    // Создаем вкладки для организации настроек
    QTabWidget *tabWidget = new QTabWidget();
    tabWidget->setStyleSheet("QTabWidget::pane { border: 1px solid #ddd; background: white; }");
    
    // ==================== Вкладка 1: Демонстрация ====================
    QWidget *demoTab = new QWidget();
    QVBoxLayout *demoLayout = new QVBoxLayout(demoTab);
    
    AdvancedSwitch *premiumSwitch = new AdvancedSwitch();
    premiumSwitch->setChecked(true);
    premiumSwitch->setShowLabels(true);
    premiumSwitch->setOnText("ON");
    premiumSwitch->setOffText("OFF");
    premiumSwitch->setFixedSize(110, 52);
    
    QLabel *statusLabel = new QLabel("STATUS: ACTIVE");
    statusLabel->setAlignment(Qt::AlignCenter);
    statusLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #4CAF50; margin: 15px;");
    
    QLabel *dragInfoLabel = new QLabel("Drag Mode: Hybrid");
    dragInfoLabel->setAlignment(Qt::AlignCenter);
    dragInfoLabel->setStyleSheet("font-size: 12px; color: #666; margin: 5px;");
    
    QLabel *materialInfoLabel = new QLabel("Material: Classic");
    materialInfoLabel->setAlignment(Qt::AlignCenter);
    materialInfoLabel->setStyleSheet("font-size: 12px; color: #666; margin: 5px;");
    
    demoLayout->addWidget(premiumSwitch, 0, Qt::AlignCenter);
    demoLayout->addWidget(statusLabel);
    demoLayout->addWidget(dragInfoLabel);
    demoLayout->addWidget(materialInfoLabel);
    demoLayout->addStretch();
    
    tabWidget->addTab(demoTab, "🎮 Live Demo");
    
    // ==================== Вкладка 2: Внешний вид ====================
    QWidget *appearanceTab = new QWidget();
    QVBoxLayout *appearanceLayout = new QVBoxLayout(appearanceTab);
    
    // Цвета
    QGroupBox *colorGroup = new QGroupBox("Colors");
    QVBoxLayout *colorLayout = new QVBoxLayout(colorGroup);
    
    QHBoxLayout *colorBtnLayout = new QHBoxLayout();
    QPushButton *colorOnBtn = new QPushButton("🎨 ON Color");
    QPushButton *colorOffBtn = new QPushButton("🎨 OFF Color");
    QPushButton *colorHandleBtn = new QPushButton("🎨 Handle Color");
    colorBtnLayout->addWidget(colorOnBtn);
    colorBtnLayout->addWidget(colorOffBtn);
    colorBtnLayout->addWidget(colorHandleBtn);
    colorLayout->addLayout(colorBtnLayout);
    appearanceLayout->addWidget(colorGroup);
    
    // Размер и анимация
    QGroupBox *sizeAnimGroup = new QGroupBox("Size & Animation");
    QVBoxLayout *sizeAnimLayout = new QVBoxLayout(sizeAnimGroup);
    
    QHBoxLayout *speedLayout = new QHBoxLayout();
    QLabel *speedLabel = new QLabel("Animation Speed:");
    QSlider *speedSlider = new QSlider(Qt::Horizontal);
    speedSlider->setRange(0, 500);
    speedSlider->setValue(250);
    QLabel *speedValue = new QLabel("250ms");
    speedLayout->addWidget(speedLabel);
    speedLayout->addWidget(speedSlider);
    speedLayout->addWidget(speedValue);
    sizeAnimLayout->addLayout(speedLayout);
    
    QHBoxLayout *sizeLayout = new QHBoxLayout();
    QLabel *sizeLabel = new QLabel("Switch Size:");
    QSpinBox *widthSpin = new QSpinBox();
    widthSpin->setRange(70, 150);
    widthSpin->setValue(110);
    QSpinBox *heightSpin = new QSpinBox();
    heightSpin->setRange(36, 64);
    heightSpin->setValue(52);
    sizeLayout->addWidget(sizeLabel);
    sizeLayout->addWidget(new QLabel("Width:"));
    sizeLayout->addWidget(widthSpin);
    sizeLayout->addWidget(new QLabel("Height:"));
    sizeLayout->addWidget(heightSpin);
    sizeLayout->addStretch();
    sizeAnimLayout->addLayout(sizeLayout);
    
    // Управление формой
    QHBoxLayout *shapeLayout = new QHBoxLayout();
    QLabel *shapeLabel = new QLabel("Shape:");
    QComboBox *shapeCombo = new QComboBox();
    shapeCombo->addItem("Pill", (int)AdvancedSwitch::Shape::Pill);
    shapeCombo->addItem("Square", (int)AdvancedSwitch::Shape::Square);
    shapeCombo->setCurrentIndex(0);
    QObject::connect(shapeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     &window, [premiumSwitch, updateLog](int index) {
        AdvancedSwitch::Shape shape = static_cast<AdvancedSwitch::Shape>(
            shapeCombo->itemData(index).toInt()
        );
        premiumSwitch->setShape(shape);
        updateLog(QString("Shape set to: %1").arg(shape == AdvancedSwitch::Shape::Pill ? "Pill" : "Square"));
    });
    shapeLayout->addWidget(shapeLabel);
    shapeLayout->addWidget(shapeCombo);
    sizeAnimLayout->addLayout(shapeLayout);
    
    QCheckBox *showLabelsCheck = new QCheckBox("Show ON/OFF Labels");
    showLabelsCheck->setChecked(true);
    sizeAnimLayout->addWidget(showLabelsCheck);
    
    appearanceLayout->addWidget(sizeAnimGroup);
    appearanceLayout->addStretch();
    
    tabWidget->addTab(appearanceTab, "🎨 Appearance");
    
    // ==================== Вкладка 3: Drag & Drop ====================
    QWidget *dragTab = new QWidget();
    QVBoxLayout *dragLayout = new QVBoxLayout(dragTab);
    
    QGroupBox *dragModeGroup = new QGroupBox("Drag Mode");
    QVBoxLayout *dragModeLayout = new QVBoxLayout(dragModeGroup);
    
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
    dragModeLayout->addLayout(modeLayout);
    
    QHBoxLayout *thresholdLayout = new QHBoxLayout();
    QLabel *thresholdLabel = new QLabel("Drag Threshold (px):");
    QSpinBox *thresholdSpin = new QSpinBox();
    thresholdSpin->setRange(5, 50);
    thresholdSpin->setValue(10);
    thresholdLayout->addWidget(thresholdLabel);
    thresholdLayout->addWidget(thresholdSpin);
    thresholdLayout->addStretch();
    dragModeLayout->addLayout(thresholdLayout);
    
    dragLayout->addWidget(dragModeGroup);
    
    QGroupBox *preciseGroup = new QGroupBox("Precise Mode Settings");
    QVBoxLayout *preciseLayout = new QVBoxLayout(preciseGroup);
    
    QCheckBox *snapCheck = new QCheckBox("Enable Snap (прилипание)");
    snapCheck->setChecked(true);
    
    QHBoxLayout *snapThresholdLayout = new QHBoxLayout();
    QLabel *snapThresholdLabel = new QLabel("Snap Threshold (px):");
    QSpinBox *snapThresholdSpin = new QSpinBox();
    snapThresholdSpin->setRange(5, 30);
    snapThresholdSpin->setValue(15);
    snapThresholdLayout->addWidget(snapThresholdLabel);
    snapThresholdLayout->addWidget(snapThresholdSpin);
    snapThresholdLayout->addStretch();
    
    preciseLayout->addWidget(snapCheck);
    preciseLayout->addLayout(snapThresholdLayout);
    dragLayout->addWidget(preciseGroup);
    
    // ==================== Вкладка 4: Material Design ====================
    QWidget *materialTab = new QWidget();
    QVBoxLayout *materialLayout = new QVBoxLayout(materialTab);
    
    QGroupBox *materialGroup = new QGroupBox("Material Design");
    QVBoxLayout *materialGroupLayout = new QVBoxLayout(materialGroup);
    
    QHBoxLayout *variantLayout = new QHBoxLayout();
    QLabel *variantLabel = new QLabel("Material Variant:");
    QComboBox *variantCombo = new QComboBox();
    variantCombo->addItem("🎨 Classic (Google Blue)", (int)AdvancedSwitch::MaterialVariant::Classic);
    variantCombo->addItem("✨ Modern (Material Green)", (int)AdvancedSwitch::MaterialVariant::Modern);
    variantCombo->addItem("🌿 Minimal", (int)AdvancedSwitch::MaterialVariant::Minimal);
    variantCombo->addItem("🌈 Gradient (Deep Purple)", (int)AdvancedSwitch::MaterialVariant::Gradient);
    variantCombo->setCurrentIndex(0);
    variantLayout->addWidget(variantLabel);
    variantLayout->addWidget(variantCombo);
    variantLayout->addStretch();
    materialGroupLayout->addLayout(variantLayout);
    
    QCheckBox *rippleCheck = new QCheckBox("Enable Ripple Effect (Material Design)");
    rippleCheck->setChecked(true);
    materialGroupLayout->addWidget(rippleCheck);
    
    QHBoxLayout *elevationLayout = new QHBoxLayout();
    QLabel *elevationLabel = new QLabel("Elevation (shadow depth):");
    QSlider *elevationSlider = new QSlider(Qt::Horizontal);
    elevationSlider->setRange(0, 24);
    elevationSlider->setValue(4);
    QLabel *elevationValue = new QLabel("4");
    elevationLayout->addWidget(elevationLabel);
    elevationLayout->addWidget(elevationSlider);
    elevationLayout->addWidget(elevationValue);
    materialGroupLayout->addLayout(elevationLayout);
    
    QPushButton *accentColorBtn = new QPushButton("🎨 Set Accent Color (Classic mode)");
    materialGroupLayout->addWidget(accentColorBtn);
    
    materialLayout->addWidget(materialGroup);
    materialLayout->addStretch();
    
    tabWidget->addTab(materialTab, "🎨 Material Design");
    
    // ==================== Вкладка 5: Звук и Вибрация ====================
    QWidget *soundTab = new QWidget();
    QVBoxLayout *soundLayout = new QVBoxLayout(soundTab);
    
    QGroupBox *soundGroup = new QGroupBox("Sound Effects");
    QVBoxLayout *soundGroupLayout = new QVBoxLayout(soundGroup);
    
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
    
    soundGroupLayout->addWidget(soundCheck);
    soundGroupLayout->addLayout(volumeLayout);
    soundGroupLayout->addWidget(loadSoundBtn);
    soundLayout->addWidget(soundGroup);
    
    QGroupBox *hapticGroup = new QGroupBox("Haptic Feedback");
    QVBoxLayout *hapticLayout = new QVBoxLayout(hapticGroup);
    
    QCheckBox *hapticCheck = new QCheckBox("Enable Haptic Feedback");
    hapticCheck->setChecked(false);
    
    QCheckBox *dragHapticCheck = new QCheckBox("Enable Haptic on Drag");
    dragHapticCheck->setChecked(true);
    dragHapticCheck->setEnabled(false);
    
    hapticLayout->addWidget(hapticCheck);
    hapticLayout->addWidget(dragHapticCheck);
    soundLayout->addWidget(hapticGroup);
    soundLayout->addStretch();
    
    tabWidget->addTab(soundTab, "🔊 Sound & Haptic");
    
    // ==================== Вкладка 6: Информация и Лог ====================
    QWidget *infoTab = new QWidget();
    QVBoxLayout *infoLayout = new QVBoxLayout(infoTab);
    
    QGroupBox *infoGroup = new QGroupBox("Information");
    QVBoxLayout *infoGroupLayout = new QVBoxLayout(infoGroup);
    
    QLabel *infoLabel = new QLabel(
        "<b>✨ AdvancedSwitch - Ultimate Edition Features:</b><br><br>"
        "<b>🎨 Material Design:</b><br>"
        "• 4 Material variants (Classic, Modern, Minimal, Gradient)<br>"
        "• Ripple effect on click<br>"
        "• Elevation system (0-24 levels)<br>"
        "• Material color scheme<br><br>"
        "<b>🖱️ Drag & Drop:</b><br>"
        "• 5 drag modes with custom thresholds<br>"
        "• Snap-to-position for precise mode<br>"
        "• Visual feedback during drag<br><br>"
        "<b>🔊 Multimedia:</b><br>"
        "• Sound effects with custom sounds<br>"
        "• Haptic feedback (vibration)<br>"
        "• Separate sounds for drag start/end<br><br>"
        "<b>🎨 Customization:</b><br>"
        "• Full color customization<br>"
        "• Adjustable animation speed<br>"
        "• Customizable size<br>"
        "• ON/OFF labels<br><br>"
        "<b>📊 Signals:</b><br>"
        "• toggled(checked)<br>"
        "• dragStarted/Moved/Ended<br>"
        "• rippleStarted/Finished<br>"
        "• animationStarted/Finished<br>"
    );
    infoLabel->setStyleSheet("color: #666; font-size: 11px;");
    infoLabel->setWordWrap(true);
    infoGroupLayout->addWidget(infoLabel);
    infoLayout->addWidget(infoGroup);
    
    QGroupBox *logGroup = new QGroupBox("Event Log");
    QVBoxLayout *logLayout = new QVBoxLayout(logGroup);
    
    QLabel *debugLog = new QLabel("Ready");
    debugLog->setStyleSheet("background-color: #fff; border: 1px solid #ddd; padding: 8px; font-family: monospace; font-size: 10px;");
    debugLog->setMinimumHeight(100);
    debugLog->setWordWrap(true);
    logLayout->addWidget(debugLog);
    
    QPushButton *clearLogBtn = new QPushButton("Clear Log");
    logLayout->addWidget(clearLogBtn);
    
    infoLayout->addWidget(logGroup);
    
    tabWidget->addTab(infoTab, "ℹ️ Info & Log");
    
    mainLayout->addWidget(tabWidget);
    
    // Функция для обновления лога
    auto updateLog = [debugLog](const QString &message) {
        QString currentLog = debugLog->text();
        QStringList lines = currentLog.split("\n");
        while (lines.size() >= 5) {
            lines.removeFirst();
        }
        lines.append(QDateTime::currentDateTime().toString("hh:mm:ss") + " - " + message);
        debugLog->setText(lines.join("\n"));
    };
    
    // Подключаем сигналы основного переключателя
    QObject::connect(premiumSwitch, &AdvancedSwitch::toggled, 
                     &window, [statusLabel, updateLog](bool checked) {
                          statusLabel->setText(checked ? "STATUS: ACTIVE ✓" : "STATUS: INACTIVE ✗");
                          statusLabel->setStyleSheet(QString(
                              "font-size: 20px; font-weight: bold; margin: 15px; color: %1;")
                              .arg(checked ? "#4CAF50" : "#F44336"));
                          updateLog(QString("State changed to: %1").arg(checked ? "ON" : "OFF"));
                      });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::animationStarted,
                     &window, [updateLog]() { updateLog("Animation started"); });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::animationFinished,
                     &window, [updateLog]() { updateLog("Animation finished"); });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::dragStarted,
                     &window, [updateLog]() { updateLog("🚀 Drag started"); });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::dragMoved,
                     &window, [updateLog](int delta, qreal pos) {
                          updateLog(QString("📐 Drag moved - delta: %1, pos: %2").arg(delta).arg(pos, 0, 'f', 0));
                      });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::dragEnded,
                     &window, [updateLog](bool snapped, bool finalState) {
                          updateLog(QString("🏁 Drag ended - snapped: %1, final: %2")
                               .arg(snapped ? "yes" : "no")
                               .arg(finalState ? "ON" : "OFF"));
                      });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::dragThresholdReached,
                     &window, [updateLog]() { updateLog("⚡ Drag threshold reached!"); });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::rippleStarted,
                     &window, [updateLog]() { updateLog("🌊 Ripple animation started"); });
    
    QObject::connect(premiumSwitch, &AdvancedSwitch::rippleFinished,
                     &window, [updateLog]() { updateLog("✨ Ripple animation finished"); });
    
    // Подключаем настройки внешнего вида
    QObject::connect(colorOnBtn, &QPushButton::clicked, 
                     &window, [premiumSwitch, updateLog]() {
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
                     &window, [premiumSwitch, updateLog]() {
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
                     &window, [premiumSwitch, updateLog]() {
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
                     &window, [premiumSwitch, speedValue, updateLog](int value) {
                          premiumSwitch->setAnimationDuration(value);
                          speedValue->setText(QString::number(value) + "ms");
                          updateLog(QString("Animation speed set to: %1ms").arg(value));
                      });
    
    QObject::connect(widthSpin, QOverload<int>::of(&QSpinBox::valueChanged),
                     &window, [premiumSwitch, heightSpin, updateLog](int width) {
                          premiumSwitch->setFixedSize(width, heightSpin->value());
                          updateLog(QString("Size changed to: %1x%2").arg(width).arg(heightSpin->value()));
                      });
    
    QObject::connect(heightSpin, QOverload<int>::of(&QSpinBox::valueChanged),
                     &window, [premiumSwitch, widthSpin, updateLog](int height) {
                          premiumSwitch->setFixedSize(widthSpin->value(), height);
                          updateLog(QString("Size changed to: %1x%2").arg(widthSpin->value()).arg(height));
                      });
    
    QObject::connect(showLabelsCheck, &QCheckBox::toggled,
                     &window, [premiumSwitch, updateLog](bool checked) {
                          premiumSwitch->setShowLabels(checked);
                          updateLog(QString("Labels %1").arg(checked ? "shown" : "hidden"));
                      });
    
    // Подключаем Drag & Drop настройки
    QObject::connect(dragModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     &window, [premiumSwitch, dragModeCombo, dragInfoLabel, preciseGroup, updateLog](int index) {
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
                          preciseGroup->setVisible(mode == AdvancedSwitch::DragMode::Precise);
                          
                          updateLog(QString("Drag mode changed to: %1").arg(modeName));
                      });
    
    QObject::connect(thresholdSpin, QOverload<int>::of(&QSpinBox::valueChanged),
                     &window, [premiumSwitch, updateLog](int value) {
                          premiumSwitch->setDragThreshold(value);
                          updateLog(QString("Drag threshold set to: %1px").arg(value));
                      });
    
    QObject::connect(snapCheck, &QCheckBox::toggled,
                     &window, [premiumSwitch, updateLog](bool checked) {
                          premiumSwitch->setSnapEnabled(checked);
                          updateLog(QString("Snap %1").arg(checked ? "enabled" : "disabled"));
                      });
    
    QObject::connect(snapThresholdSpin, QOverload<int>::of(&QSpinBox::valueChanged),
                     &window, [premiumSwitch, updateLog](int value) {
                          premiumSwitch->setSnapThreshold(value);
                          updateLog(QString("Snap threshold set to: %1px").arg(value));
                      });
    
    // Подключаем Material Design настройки
    QObject::connect(variantCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     &window, [premiumSwitch, variantCombo, materialInfoLabel, updateLog](int index) {
                          AdvancedSwitch::MaterialVariant variant = static_cast<AdvancedSwitch::MaterialVariant>(
                              variantCombo->itemData(index).toInt()
                          );
                          premiumSwitch->setMaterialVariant(variant);
                          
                          QString variantName;
                          switch(variant) {
                              case AdvancedSwitch::MaterialVariant::Classic: variantName = "Classic"; break;
                              case AdvancedSwitch::MaterialVariant::Modern: variantName = "Modern"; break;
                              case AdvancedSwitch::MaterialVariant::Minimal: variantName = "Minimal"; break;
                              case AdvancedSwitch::MaterialVariant::Gradient: variantName = "Gradient"; break;
                          }
                          materialInfoLabel->setText(QString("Material: %1").arg(variantName));
                          updateLog(QString("Material variant changed to: %1").arg(variantName));
                      });
    
    QObject::connect(rippleCheck, &QCheckBox::toggled,
                     &window, [premiumSwitch, updateLog](bool checked) {
                          premiumSwitch->setRippleEffect(checked);
                          updateLog(QString("Ripple effect %1").arg(checked ? "enabled" : "disabled"));
                      });
    
    QObject::connect(elevationSlider, &QSlider::valueChanged,
                     &window, [premiumSwitch, elevationValue, updateLog](int value) {
                          premiumSwitch->setElevation(value);
                          elevationValue->setText(QString::number(value));
                          updateLog(QString("Elevation set to: %1").arg(value));
                      });
    
    QObject::connect(accentColorBtn, &QPushButton::clicked,
                     &window, [premiumSwitch, updateLog]() {
                        QColor color = QColorDialog::getColor(
                            premiumSwitch->trackColorOn(),
                            &window,
                            "Select Material Accent Color"
                        );
                        if (color.isValid()) {
                            premiumSwitch->setMaterialAccentColor(color);
                            updateLog(QString("Accent color set to: %1").arg(color.name()));
                        }
                    });
    
    // Звуковые настройки
    QObject::connect(soundCheck, &QCheckBox::toggled,
                     &window, [premiumSwitch, loadSoundBtn, updateLog](bool checked) {
                          premiumSwitch->setSoundEnabled(checked);
                          loadSoundBtn->setEnabled(checked);
                          updateLog(QString("Sound effects %1").arg(checked ? "enabled" : "disabled"));
                      });
    
    QObject::connect(volumeSlider, &QSlider::valueChanged,
                     &window, [premiumSwitch, volumeValue, updateLog](int value) {
                          float volume = value / 100.0f;
                          premiumSwitch->setSoundVolume(volume);
                          volumeValue->setText(QString::number(value) + "%");
                          updateLog(QString("Volume set to: %1%").arg(value));
                      });
    
    QObject::connect(loadSoundBtn, &QPushButton::clicked,
                     &window, [premiumSwitch, updateLog]() {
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
                     &window, [premiumSwitch, dragHapticCheck, updateLog](bool checked) {
                          premiumSwitch->setHapticFeedbackEnabled(checked);
                          dragHapticCheck->setEnabled(checked);
                          updateLog(QString("Haptic feedback %1").arg(checked ? "enabled" : "disabled"));
                      });
    
    QObject::connect(dragHapticCheck, &QCheckBox::toggled,
                     &window, [premiumSwitch, updateLog](bool checked) {
                          premiumSwitch->setDragHapticEnabled(checked);
                          updateLog(QString("Drag haptic %1").arg(checked ? "enabled" : "disabled"));
                      });
    
    QObject::connect(clearLogBtn, &QPushButton::clicked,
                     &window, [debugLog]() {
                          debugLog->setText("Ready");
                      });
    
    // Устанавливаем начальные значения
    preciseGroup->setVisible(false);
    
    window.show();
    return app.exec();
}