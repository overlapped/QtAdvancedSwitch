#ifndef ADVANCEDSWITCH_H
#define ADVANCEDSWITCH_H

#include <QWidget>
#include <QParallelAnimationGroup>
#include <QPropertyAnimation>
#include <QColor>
#include <QSoundEffect>
#include <QTimer>
#include <QPainter>

class AdvancedSwitch : public QWidget {
    Q_OBJECT
    Q_PROPERTY(qreal handlePos READ handlePos WRITE setHandlePos)
    Q_PROPERTY(qreal opacity READ opacity WRITE setOpacity)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY toggled)
    Q_PROPERTY(QColor trackColorOn READ trackColorOn WRITE setTrackColorOn)
    Q_PROPERTY(QColor trackColorOff READ trackColorOff WRITE setTrackColorOff)
    Q_PROPERTY(QColor handleColor READ handleColor WRITE setHandleColor)
    Q_PROPERTY(int animationDuration READ animationDuration WRITE setAnimationDuration)
    Q_PROPERTY(DragMode dragMode READ dragMode WRITE setDragMode)
    Q_PROPERTY(int dragThreshold READ dragThreshold WRITE setDragThreshold)
    Q_PROPERTY(MaterialVariant materialVariant READ materialVariant WRITE setMaterialVariant)
    Q_PROPERTY(bool rippleEffect READ rippleEffect WRITE setRippleEffect)
    Q_PROPERTY(int elevation READ elevation WRITE setElevation)
    
    // Свойства для анимации ripple
    Q_PROPERTY(qreal rippleRadius READ rippleRadius WRITE setRippleRadius)
    Q_PROPERTY(qreal rippleOpacity READ rippleOpacity WRITE setRippleOpacity)

public:
    // Drag & Drop режимы
    enum class DragMode {
        Disabled,
        Instant,
        Threshold,
        Precise,
        Hybrid
    };
    Q_ENUM(DragMode)

    // Material Design варианты
    enum class MaterialVariant {
        Classic,
        Modern,
        Minimal,
        Gradient
    };
    Q_ENUM(MaterialVariant)

    explicit AdvancedSwitch(QWidget *parent = nullptr);
    ~AdvancedSwitch();
    
    // Основные методы
    bool isChecked() const { return m_checked; }
    void setChecked(bool checked, bool animated = true);
    
    // Цвета
    QColor trackColorOn() const { return m_trackColorOn; }
    QColor trackColorOff() const { return m_trackColorOff; }
    QColor handleColor() const { return m_handleColor; }
    
    void setTrackColorOn(const QColor &color);
    void setTrackColorOff(const QColor &color);
    void setHandleColor(const QColor &color);
    
    // Анимация
    int animationDuration() const { return m_handleAnimation ? m_handleAnimation->duration() : 250; }
    void setAnimationDuration(int ms);
    
    // Текстовые метки
    void setShowLabels(bool show);
    bool showLabels() const { return m_showLabels; }
    
    void setOnText(const QString &text);
    QString onText() const { return m_onText; }
    
    void setOffText(const QString &text);
    QString offText() const { return m_offText; }
    
    // Drag & Drop настройки
    DragMode dragMode() const { return m_dragMode; }
    void setDragMode(DragMode mode);
    
    int dragThreshold() const { return m_dragThreshold; }
    void setDragThreshold(int threshold);
    
    bool isDraggable() const { return m_dragMode != DragMode::Disabled; }
    bool isPreciseMode() const { return m_dragMode == DragMode::Precise; }
    
    void setSnapEnabled(bool enabled);
    bool isSnapEnabled() const { return m_snapEnabled; }
    
    void setSnapThreshold(int threshold);
    int snapThreshold() const { return m_snapThreshold; }
    
    // Material Design настройки
    MaterialVariant materialVariant() const { return m_materialVariant; }
    void setMaterialVariant(MaterialVariant variant);
    
    bool rippleEffect() const { return m_rippleEnabled; }
    void setRippleEffect(bool enabled);
    
    int elevation() const { return m_elevation; }
    void setElevation(int elevation);
    
    void setMaterialAccentColor(const QColor &color);
    void setMaterialDisabledColor(const QColor &color);
    
    // Звуковые эффекты
    void setSoundEnabled(bool enabled);
    bool isSoundEnabled() const { return m_soundEnabled; }
    
    void setSoundVolume(float volume);
    float soundVolume() const { return m_soundVolume; }
    
    void setSoundFile(const QString &filePath);
    void setDragStartSound(const QString &filePath);
    void setDragEndSound(const QString &filePath);
    
    // Виброотклик
    void setHapticFeedbackEnabled(bool enabled);
    bool isHapticFeedbackEnabled() const { return m_hapticEnabled; }
    
    void setDragHapticEnabled(bool enabled);
    bool isDragHapticEnabled() const { return m_dragHapticEnabled; }
    
    // Ripple свойства
    qreal rippleRadius() const { return m_rippleRadius; }
    void setRippleRadius(qreal radius);
    
    qreal rippleOpacity() const { return m_rippleOpacity; }
    void setRippleOpacity(qreal opacity);
    
    // Размеры
    QSize sizeHint() const override { return QSize(70, 36); }
    QSize minimumSizeHint() const override { return QSize(50, 26); }

signals:
    void toggled(bool checked);
    /// Испускается, когда клик пользователя приводит к переключению состояния
    void clicked(bool checked = false);
    void animationStarted();
    void animationFinished();
    void dragStarted();
    void dragMoved(int delta, qreal position);
    void dragEnded(bool snapped, bool finalState);
    void dragThresholdReached();
    void rippleStarted();
    void rippleFinished();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void enterEvent(QEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    
    qreal handlePos() const { return m_handlePos; }
    void setHandlePos(qreal pos);
    
    qreal opacity() const { return m_opacity; }
    void setOpacity(qreal opacity);
    
    void updateHandleBounds();
    bool isPointOverHandle(const QPoint &point) const;
    /// Притягивает ручку к ближайшему состоянию; возвращает true, если снаппинг сработал
    bool snapToNearestState();

private slots:
    void onAnimationFinished();
    void onRippleAnimationFinished();
    void onRippleFadeFinished();

private:
    void setupAnimations();
    void settleHandle();
    void updateCursorForDragMode();
    void playSound(const QString &type);
    void triggerHapticFeedback(bool isDrag = false);
    QRectF getHandleRect() const;
    qreal calculateTargetPosition(bool checked) const;
    void updateMaterialColors();
    void startRippleEffect(const QPoint &pos);
    void updateElevation();
    
    // Методы отрисовки Material Design
    void paintClassicMaterialTrack(QPainter &painter, const QRect &rect);
    void paintModernMaterialTrack(QPainter &painter, const QRect &rect);
    void paintMinimalMaterialTrack(QPainter &painter, const QRect &rect);
    void paintGradientMaterialTrack(QPainter &painter, const QRect &rect);
    void paintMaterialHandle(QPainter &painter);
    
    // Состояния
    bool m_checked;
    bool m_hovered;
    bool m_dragging;
    bool m_showLabels;
    bool m_soundEnabled;
    bool m_hapticEnabled;
    bool m_dragHapticEnabled;
    bool m_snapEnabled;
    bool m_rippleEnabled;
    bool m_rippleActive;
    
    // Drag & Drop настройки
    DragMode m_dragMode;
    int m_dragThreshold;
    int m_snapThreshold;
    bool m_dragThresholdReached;
    bool m_dragStartedEmitted;
    
    // Material Design параметры
    MaterialVariant m_materialVariant;
    int m_elevation;
    QColor m_materialAccent;
    QColor m_materialDisabled;
    
    // Позиции
    qreal m_handlePos;
    qreal m_opacity;
    qreal m_dragStartX;
    qreal m_dragStartPos;
    qreal m_minHandlePos;
    qreal m_maxHandlePos;
    
    // Ripple эффект
    QPointF m_rippleCenter;
    qreal m_rippleRadius;
    qreal m_rippleOpacity;
    QPropertyAnimation *m_rippleAnimation;
    QPropertyAnimation *m_rippleFadeAnimation;
    
    // Цвета
    QColor m_trackColorOn;
    QColor m_trackColorOff;
    QColor m_handleColor;
    
    // Тексты
    QString m_onText;
    QString m_offText;
    
    // Анимации
    QParallelAnimationGroup *m_animationGroup;
    QPropertyAnimation *m_handleAnimation;
    QPropertyAnimation *m_opacityAnimation;
    
    // Звук
    QSoundEffect *m_clickSound;
    QSoundEffect *m_dragStartSound;
    QSoundEffect *m_dragEndSound;
    float m_soundVolume;
    
    // Константы
    static constexpr int HANDLE_MARGIN = 4;
    static constexpr int HANDLE_SIZE = 28;
    static constexpr int TRACK_HEIGHT = 32;
};

#endif // ADVANCEDSWITCH_H
