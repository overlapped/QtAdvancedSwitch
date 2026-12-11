#ifndef __ADVANCED_SWITCH_H__
#define __ADVANCED_SWITCH_H__

#include <QWidget>
#include <QParallelAnimationGroup>
#include <QPropertyAnimation>
#include <QColor>
#include <QSoundEffect>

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

public:
    // Режимы Drag & Drop
    enum class DragMode {
        Disabled,           // Drag отключен
        Instant,            // Мгновенное переключение при drag
        Threshold,          // Переключение после превышения порога
        Precise,            // Точное позиционирование (ползунок)
        Hybrid              // Гибридный: drag + клик
    };
    Q_ENUM(DragMode)

    explicit AdvancedSwitch(QWidget *parent = nullptr);
    ~AdvancedSwitch();
    
    bool isChecked() const { return m_checked; }
    void setChecked(bool checked, bool animated = true);
    
    QColor trackColorOn() const { return m_trackColorOn; }
    QColor trackColorOff() const { return m_trackColorOff; }
    QColor handleColor() const { return m_handleColor; }
    
    void setTrackColorOn(const QColor &color);
    void setTrackColorOff(const QColor &color);
    void setHandleColor(const QColor &color);
    
    int animationDuration() const { return m_handleAnimation ? m_handleAnimation->duration() : 250; }
    void setAnimationDuration(int ms);
    
    void setShowLabels(bool show);
    bool showLabels() const { return m_showLabels; }
    
    void setOnText(const QString &text);
    QString onText() const { return m_onText; }
    
    void setOffText(const QString &text);
    QString offText() const { return m_offText; }
    
    DragMode dragMode() const { return m_dragMode; }
    void setDragMode(DragMode mode);
    
    int dragThreshold() const { return m_dragThreshold; }
    void setDragThreshold(int threshold);  // в пикселях
    
    bool isDraggable() const { return m_dragMode != DragMode::Disabled; }
    bool isPreciseMode() const { return m_dragMode == DragMode::Precise; }
    
    void setSnapEnabled(bool enabled);
    bool isSnapEnabled() const { return m_snapEnabled; }
    
    void setSnapThreshold(int threshold);  // в пикселях
    int snapThreshold() const { return m_snapThreshold; }
    
    void setSoundEnabled(bool enabled);
    bool isSoundEnabled() const { return m_soundEnabled; }
    
    void setSoundVolume(float volume);
    float soundVolume() const { return m_soundVolume; }
    
    void setSoundFile(const QString &filePath);
    
    void setDragStartSound(const QString &filePath);
    void setDragEndSound(const QString &filePath);
    
    void setHapticFeedbackEnabled(bool enabled);
    bool isHapticFeedbackEnabled() const { return m_hapticEnabled; }
    
    void setDragHapticEnabled(bool enabled);
    bool isDragHapticEnabled() const { return m_dragHapticEnabled; }
    
    QSize sizeHint() const override { return QSize(60, 32); }
    QSize minimumSizeHint() const override { return QSize(50, 26); }
    
    Q_PROPERTY(bool draggable READ isDraggable)
    Q_PROPERTY(bool preciseMode READ isPreciseMode)
    Q_PROPERTY(int currentHandlePosition READ handlePos)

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

private:
    void setupAnimations();
    void settleHandle();
    void updateCursorForDragMode();
    void playSound(const QString &type);
    void triggerHapticFeedback(bool isDrag = false);
    QRectF getHandleRect() const;
    qreal calculateTargetPosition(bool checked) const;
    
    bool m_checked;
    bool m_hovered;
    bool m_dragging;
    bool m_showLabels;
    bool m_soundEnabled;
    bool m_hapticEnabled;
    bool m_dragHapticEnabled;
    bool m_snapEnabled;
    
    DragMode m_dragMode;
    int m_dragThreshold;        // Порог для активации переключения
    int m_snapThreshold;        // Порог для снаппинга
    bool m_dragThresholdReached;
    bool m_dragStartedEmitted;
    
    qreal m_handlePos;
    qreal m_opacity;
    qreal m_dragStartX;
    qreal m_dragStartPos;
    qreal m_minHandlePos;
    qreal m_maxHandlePos;
    
    QColor m_trackColorOn;
    QColor m_trackColorOff;
    QColor m_handleColor;
    
    QString m_onText;
    QString m_offText;
    
    QParallelAnimationGroup *m_animationGroup;
    QPropertyAnimation *m_handleAnimation;
    QPropertyAnimation *m_opacityAnimation;
    
    QSoundEffect *m_clickSound;
    QSoundEffect *m_dragStartSound;
    QSoundEffect *m_dragEndSound;
    float m_soundVolume;
    
    static constexpr int HANDLE_MARGIN = 4;
    static constexpr int HANDLE_SIZE = 28;
    static constexpr int TRACK_HEIGHT = 32;
};

#endif // #ifndef __ADVANCED_SWITCH_H__
