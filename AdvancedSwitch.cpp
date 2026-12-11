/**
 * @file AdvancedSwitch.cpp
 * @brief Реализация базового виджета переключателя AdvancedSwitch.
 * @details Содержит логику анимации, обработки мыши, отрисовки, звуковых
 *          эффектов и тактильной обратной связи переключателя.
 */

#include "AdvancedSwitch.h"
#include <QPainter>
#include <QMouseEvent>
#include <QGraphicsDropShadowEffect>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QDebug>

#ifdef Q_OS_ANDROID
#include <QAndroidJniObject>
#endif

/**
 * @brief Создаёт переключатель и инициализирует его параметры по умолчанию.
 */
AdvancedSwitch::AdvancedSwitch(QWidget *parent)
    : QWidget(parent)
    , m_checked(true)
    , m_hovered(false)
    , m_dragging(false)
    , m_showLabels(true)
    , m_soundEnabled(false)
    , m_hapticEnabled(false)
    , m_dragHapticEnabled(true)
    , m_snapEnabled(true)
    , m_dragMode(DragMode::Hybrid)
    , m_dragThreshold(10)
    , m_snapThreshold(15)
    , m_dragThresholdReached(false)
    , m_dragStartedEmitted(false)
    , m_handlePos(0)
    , m_opacity(1.0)
    , m_dragStartX(0)
    , m_dragStartPos(0)
    , m_minHandlePos(0)
    , m_maxHandlePos(0)
    , m_trackColorOn(76, 175, 80)
    , m_trackColorOff(158, 158, 158)
    , m_handleColor(255, 255, 255)
    , m_onText("ON")
    , m_offText("OFF")
    , m_animationGroup(nullptr)
    , m_handleAnimation(nullptr)
    , m_opacityAnimation(nullptr)
    , m_clickSound(nullptr)
    , m_dragStartSound(nullptr)
    , m_dragEndSound(nullptr)
    , m_soundVolume(0.5f)
{
    setFixedSize(70, 36);
    setCursor(Qt::PointingHandCursor);
    
    setupAnimations();
    updateHandleBounds();
    
    // Начальное положение ручки должно соответствовать начальному состоянию
    setHandlePos(calculateTargetPosition(m_checked));
    setOpacity(m_checked ? 1.0 : 0.0);

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(4);
    shadow->setOffset(0, 1);
    shadow->setColor(QColor(0, 0, 0, 80));
    setGraphicsEffect(shadow);
    
    m_clickSound = new QSoundEffect(this);
    m_clickSound->setVolume(m_soundVolume);
    
    m_dragStartSound = new QSoundEffect(this);
    m_dragStartSound->setVolume(m_soundVolume * 0.7f);
    
    m_dragEndSound = new QSoundEffect(this);
    m_dragEndSound->setVolume(m_soundVolume * 0.7f);
}

/**
 * @brief Уничтожает переключатель.
 * @details Останавливает активную группу анимаций перед освобождением ресурсов.
 */
AdvancedSwitch::~AdvancedSwitch()
{
    if (m_animationGroup) {
        m_animationGroup->stop();
    }
}

/**
 * @brief Создаёт и настраивает группу анимаций переключения.
 */
void AdvancedSwitch::setupAnimations()
{
    m_animationGroup = new QParallelAnimationGroup(this);
    
    m_handleAnimation = new QPropertyAnimation(this, "handlePos", this);
    m_handleAnimation->setDuration(250);
    m_handleAnimation->setEasingCurve(QEasingCurve::OutCubic);
    
    m_opacityAnimation = new QPropertyAnimation(this, "opacity", this);
    m_opacityAnimation->setDuration(250);
    m_opacityAnimation->setEasingCurve(QEasingCurve::OutCubic);
    
    m_animationGroup->addAnimation(m_handleAnimation);
    m_animationGroup->addAnimation(m_opacityAnimation);
    
    connect(m_animationGroup, &QParallelAnimationGroup::finished, 
            this, &AdvancedSwitch::onAnimationFinished);
}

/**
 * @brief Задаёт режим перетаскивания и обновляет курсор.
 */
void AdvancedSwitch::setDragMode(DragMode mode)
{
    m_dragMode = mode;
    updateCursorForDragMode();
    update();
}

/**
 * @brief Обновляет форму курсора в соответствии с режимом перетаскивания.
 */
void AdvancedSwitch::updateCursorForDragMode()
{
    switch (m_dragMode) {
        case DragMode::Disabled:
            setCursor(Qt::ArrowCursor);
            break;
        case DragMode::Precise:
            setCursor(Qt::SizeHorCursor);
            break;
        default:
            setCursor(Qt::PointingHandCursor);
            break;
    }
}

/**
 * @brief Задаёт порог перетаскивания.
 */
void AdvancedSwitch::setDragThreshold(int threshold)
{
    m_dragThreshold = qMax(5, threshold);
}

/**
 * @brief Включает или отключает снаппинг ручки к краям.
 */
void AdvancedSwitch::setSnapEnabled(bool enabled)
{
    m_snapEnabled = enabled;
}

/**
 * @brief Задаёт порог снаппинга.
 */
void AdvancedSwitch::setSnapThreshold(int threshold)
{
    m_snapThreshold = qMax(5, threshold);
}

/**
 * @brief Задаёт звуковой файл для начала перетаскивания.
 */
void AdvancedSwitch::setDragStartSound(const QString &filePath)
{
    if (m_dragStartSound) {
        m_dragStartSound->setSource(QUrl::fromLocalFile(filePath));
    }
}

/**
 * @brief Задаёт звуковой файл для окончания перетаскивания.
 */
void AdvancedSwitch::setDragEndSound(const QString &filePath)
{
    if (m_dragEndSound) {
        m_dragEndSound->setSource(QUrl::fromLocalFile(filePath));
    }
}

/**
 * @brief Включает или отключает вибрацию при перетаскивании.
 */
void AdvancedSwitch::setDragHapticEnabled(bool enabled)
{
    m_dragHapticEnabled = enabled;
}

/**
 * @brief Пересчитывает допустимые границы позиции ручки.
 */
void AdvancedSwitch::updateHandleBounds()
{
    m_minHandlePos = HANDLE_MARGIN;
    m_maxHandlePos = width() - HANDLE_SIZE - HANDLE_MARGIN;
}

/**
 * @brief Проверяет, находится ли точка над ручкой.
 */
bool AdvancedSwitch::isPointOverHandle(const QPoint &point) const
{
    QRectF handleRect = getHandleRect();
    return handleRect.contains(point);
}

/**
 * @brief Вычисляет целевую позицию ручки для заданного состояния.
 * @param checked Состояние переключателя.
 * @return Позиция ручки по горизонтали в пикселях.
 */
qreal AdvancedSwitch::calculateTargetPosition(bool checked) const
{
    return checked ? m_maxHandlePos : m_minHandlePos;
}

/**
 * @brief Возвращает ручку к позиции текущего состояния с анимацией.
 */
void AdvancedSwitch::settleHandle()
{
    emit animationStarted();

    m_handleAnimation->setEndValue(calculateTargetPosition(m_checked));
    m_opacityAnimation->setEndValue(m_checked ? 1.0 : 0.0);
    m_animationGroup->start();
}

/**
 * @brief Притягивает ручку к ближайшему состоянию.
 */
bool AdvancedSwitch::snapToNearestState()
{
    if (!m_snapEnabled) {
        // Снаппинг выключен — не оставляем ручку между краями
        settleHandle();
        return false;
    }

    const qreal midPoint = (m_minHandlePos + m_maxHandlePos) / 2.0;
    const bool shouldBeChecked = m_handlePos > midPoint;
    const bool canSnap =
        qAbs(m_handlePos - calculateTargetPosition(shouldBeChecked)) <= m_snapThreshold;

    if (canSnap && shouldBeChecked != m_checked) {
        setChecked(shouldBeChecked);
        return true;
    }

    // Либо состояние уже совпадает, либо бросок слишком далёк от края:
    // в обоих случаях ручка должна вернуться к текущему состоянию
    settleHandle();
    return canSnap;
}

/**
 * @brief Устанавливает состояние переключателя.
 */
void AdvancedSwitch::setChecked(bool checked, bool animated)
{
    if (m_checked == checked && !m_dragging)
        return;
    
    bool oldState = m_checked;
    m_checked = checked;
    
    if (animated && !m_dragging) {
        emit animationStarted();
        
        qreal targetPos = calculateTargetPosition(m_checked);
        m_handleAnimation->setEndValue(targetPos);
        m_opacityAnimation->setEndValue(m_checked ? 1.0 : 0.0);
        m_animationGroup->start();
        
        if (oldState != m_checked) {
            playSound("click");
            triggerHapticFeedback(false);
        }
    } else if (!m_dragging) {
        setHandlePos(calculateTargetPosition(m_checked));
        setOpacity(m_checked ? 1.0 : 0.0);
        update();
    }
    
    if (oldState != m_checked) {
        emit toggled(m_checked);
    }
}

/**
 * @brief Задаёт цвет дорожки во включённом состоянии.
 */
void AdvancedSwitch::setTrackColorOn(const QColor &color)
{
    m_trackColorOn = color;
    update();
}

/**
 * @brief Задаёт цвет дорожки в выключенном состоянии.
 */
void AdvancedSwitch::setTrackColorOff(const QColor &color)
{
    m_trackColorOff = color;
    update();
}

/**
 * @brief Задаёт цвет ручки переключателя.
 */
void AdvancedSwitch::setHandleColor(const QColor &color)
{
    m_handleColor = color;
    update();
}

/**
 * @brief Задаёт длительность анимации переключения.
 */
void AdvancedSwitch::setAnimationDuration(int ms)
{
    if (m_handleAnimation) {
        m_handleAnimation->setDuration(ms);
    }
    if (m_opacityAnimation) {
        m_opacityAnimation->setDuration(ms);
    }
}

/**
 * @brief Включает или отключает отображение текстовых меток ON/OFF.
 */
void AdvancedSwitch::setShowLabels(bool show)
{
    m_showLabels = show;
    update();
}

/**
 * @brief Задаёт текст метки для включённого состояния.
 */
void AdvancedSwitch::setOnText(const QString &text)
{
    m_onText = text;
    update();
}

/**
 * @brief Задаёт текст метки для выключенного состояния.
 */
void AdvancedSwitch::setOffText(const QString &text)
{
    m_offText = text;
    update();
}

/**
 * @brief Включает или отключает звуковые эффекты.
 */
void AdvancedSwitch::setSoundEnabled(bool enabled)
{
    m_soundEnabled = enabled;
}

/**
 * @brief Задаёт громкость звуковых эффектов.
 */
void AdvancedSwitch::setSoundVolume(float volume)
{
    m_soundVolume = qBound(0.0f, volume, 1.0f);
    if (m_clickSound) m_clickSound->setVolume(m_soundVolume);
    if (m_dragStartSound) m_dragStartSound->setVolume(m_soundVolume * 0.7f);
    if (m_dragEndSound) m_dragEndSound->setVolume(m_soundVolume * 0.7f);
}

/**
 * @brief Задаёт звуковой файл для клика переключения.
 */
void AdvancedSwitch::setSoundFile(const QString &filePath)
{
    if (m_clickSound) {
        m_clickSound->setSource(QUrl::fromLocalFile(filePath));
    }
}

/**
 * @brief Включает или отключает тактильную обратную связь.
 */
void AdvancedSwitch::setHapticFeedbackEnabled(bool enabled)
{
    m_hapticEnabled = enabled;
}

/**
 * @brief Воспроизводит звук указанного типа.
 * @param type Тип звука: "click", "dragStart" или "dragEnd".
 */
void AdvancedSwitch::playSound(const QString &type)
{
    if (!m_soundEnabled) return;
    
    if (type == "click" && m_clickSound && m_clickSound->isLoaded()) {
        m_clickSound->play();
    } else if (type == "dragStart" && m_dragStartSound && m_dragStartSound->isLoaded()) {
        m_dragStartSound->play();
    } else if (type == "dragEnd" && m_dragEndSound && m_dragEndSound->isLoaded()) {
        m_dragEndSound->play();
    }
}

/**
 * @brief Запускает тактильную обратную связь.
 * @param isDrag true, если отклик связан с перетаскиванием.
 * @details На Android вызывает вибрацию, на остальных платформах при
 *          переключении кратковременно изменяет прозрачность окна.
 */
void AdvancedSwitch::triggerHapticFeedback(bool isDrag)
{
    if (!m_hapticEnabled) return;
    if (isDrag && !m_dragHapticEnabled) return;
    
#ifdef Q_OS_ANDROID
    long duration = isDrag ? 20 : 50;
    QAndroidJniObject::callStaticMethod<void>("android/os/Vibrator", 
                                               "vibrate", "(J)V", duration);
#else
    if (!isDrag) {
        QPropertyAnimation *flash = new QPropertyAnimation(this, "windowOpacity");
        flash->setDuration(50);
        flash->setKeyValueAt(0, 0.8);
        flash->setKeyValueAt(1, 1.0);
        flash->start(QAbstractAnimation::DeleteWhenStopped);
    }
#endif
}

/**
 * @brief Отрисовывает дорожку, метки и ручку переключателя.
 */
void AdvancedSwitch::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    
    QRect trackRect(0, (height() - TRACK_HEIGHT) / 2, width(), TRACK_HEIGHT);
    QColor trackColor;
    
    if (m_checked) {
        trackColor = m_trackColorOn;
        trackColor.setAlphaF(0.7 + m_opacity * 0.3);
    } else {
        trackColor = m_trackColorOff;
        trackColor.setAlphaF(0.5);
    }
    
    painter.setBrush(trackColor);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(trackRect, TRACK_HEIGHT / 2, TRACK_HEIGHT / 2);
    
    QLinearGradient trackGradient(trackRect.topLeft(), trackRect.bottomRight());
    trackGradient.setColorAt(0, QColor(255, 255, 255, 30));
    trackGradient.setColorAt(1, QColor(0, 0, 0, 20));
    painter.setBrush(trackGradient);
    painter.drawRoundedRect(trackRect, TRACK_HEIGHT / 2, TRACK_HEIGHT / 2);
    
    if (m_hovered && !m_dragging && m_dragMode != DragMode::Disabled) {
        QRect highlightRect = trackRect.adjusted(1, 1, -1, -1);
        QLinearGradient gradient(0, 0, 0, height());
        gradient.setColorAt(0, QColor(255, 255, 255, 40));
        gradient.setColorAt(1, QColor(255, 255, 255, 0));
        painter.fillRect(highlightRect, gradient);
    }
    
    if (m_showLabels) {
        painter.setPen(QPen(QColor(255, 255, 255, 180), 1));
        painter.setFont(QFont("Arial", 9, QFont::Bold));
        
        if (!m_checked) {
            painter.drawText(QRect(HANDLE_SIZE + HANDLE_MARGIN, 0, 
                                   width() - HANDLE_SIZE - HANDLE_MARGIN * 2, height()), 
                            Qt::AlignVCenter | Qt::AlignRight, m_offText);
        } else {
            painter.drawText(QRect(HANDLE_MARGIN, 0, 
                                   width() - HANDLE_SIZE - HANDLE_MARGIN * 2, height()), 
                            Qt::AlignVCenter | Qt::AlignLeft, m_onText);
        }
    }
    
    QRectF handleRect = getHandleRect();
    
    if (m_dragging) {
        painter.setBrush(QColor(255, 255, 255, 80));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(handleRect.adjusted(-5, -5, 5, 5));
    }
    
    QRadialGradient gradient(handleRect.center(), HANDLE_SIZE / 2);
    gradient.setColorAt(0, m_handleColor);
    gradient.setColorAt(0.7, m_handleColor);
    gradient.setColorAt(1, m_handleColor.darker(120));
    
    painter.setBrush(gradient);
    painter.setPen(QPen(QColor(0, 0, 0, 40), 1.5));
    painter.drawEllipse(handleRect);
    
    QRectF innerRect = handleRect.adjusted(2, 2, -2, -2);
    QLinearGradient innerGradient(innerRect.topLeft(), innerRect.bottomRight());
    innerGradient.setColorAt(0, QColor(255, 255, 255, 120));
    innerGradient.setColorAt(0.5, QColor(255, 255, 255, 40));
    innerGradient.setColorAt(1, QColor(255, 255, 255, 0));
    painter.setBrush(innerGradient);
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(innerRect);
    
    painter.setPen(QPen(QColor(0, 0, 0, 100), 1.8));
    painter.setBrush(Qt::NoBrush);
    
    QPointF center = handleRect.center();
    if (m_checked) {
        painter.drawLine(center.x() - 5, center.y(), center.x(), center.y() + 4);
        painter.drawLine(center.x(), center.y() + 4, center.x() + 6, center.y() - 4);
    } else {
        painter.drawLine(center.x() - 4, center.y() - 4, center.x() + 4, center.y() + 4);
        painter.drawLine(center.x() + 4, center.y() - 4, center.x() - 4, center.y() + 4);
    }
}

/**
 * @brief Возвращает прямоугольник ручки в координатах виджета.
 * @return Прямоугольник, занимаемый ручкой.
 */
QRectF AdvancedSwitch::getHandleRect() const
{
    int y = (height() - HANDLE_SIZE) / 2;
    return QRectF(m_handlePos, y, HANDLE_SIZE, HANDLE_SIZE);
}

/**
 * @brief Обрабатывает нажатие кнопки мыши.
 * @details В зависимости от режима запускает перетаскивание либо
 *          переключает состояние по клику.
 */
void AdvancedSwitch::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && m_dragMode != DragMode::Disabled) {
        if (m_dragMode == DragMode::Precise || isPointOverHandle(event->pos())) {
            m_dragging = true;
            m_dragStartX = event->pos().x();
            m_dragStartPos = m_handlePos;
            m_dragThresholdReached = false;
            m_dragStartedEmitted = false;
            
            if (m_dragMode == DragMode::Precise) {
                setCursor(Qt::ClosedHandCursor);
            } else {
                setCursor(Qt::ClosedHandCursor);
            }
            
            event->accept();
            update();
            return;
        }
        
        if (m_dragMode == DragMode::Hybrid) {
            setChecked(!m_checked);
            emit clicked(m_checked);
        }
    }
    QWidget::mousePressEvent(event);
}

/**
 * @brief Обрабатывает перемещение указателя мыши.
 * @details Перемещает ручку и испускает сигналы перетаскивания, если
 *          перетаскивание активно.
 */
void AdvancedSwitch::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging) {
        qreal delta = event->pos().x() - m_dragStartX;
        qreal newPos = m_dragStartPos + delta;
        
        switch (m_dragMode) {
            case DragMode::Instant:
                if (!m_dragThresholdReached && qAbs(delta) > m_dragThreshold) {
                    m_dragThresholdReached = true;
                    setChecked(!m_checked);
                    // setChecked() во время drag не двигает ручку — фиксируем позицию явно
                    setHandlePos(calculateTargetPosition(m_checked));
                    setOpacity(m_checked ? 1.0 : 0.0);
                    emit dragThresholdReached();
                    triggerHapticFeedback(true);
                }
                break;
                
            case DragMode::Threshold:
                if (!m_dragThresholdReached && qAbs(delta) > m_dragThreshold) {
                    m_dragThresholdReached = true;
                    emit dragThresholdReached();
                    triggerHapticFeedback(true);
                }
                newPos = qBound(m_minHandlePos, newPos, m_maxHandlePos);
                setHandlePos(newPos);
                break;
                
            case DragMode::Precise:
                newPos = qBound(m_minHandlePos, newPos, m_maxHandlePos);
                setHandlePos(newPos);
                
                if (!m_dragStartedEmitted) {
                    m_dragStartedEmitted = true;
                    emit dragStarted();
                    playSound("dragStart");
                    triggerHapticFeedback(true);
                }
                emit dragMoved(delta, newPos);
                break;
                
            case DragMode::Hybrid:
                newPos = qBound(m_minHandlePos, newPos, m_maxHandlePos);
                setHandlePos(newPos);
                
                if (!m_dragStartedEmitted && qAbs(delta) > 5) {
                    m_dragStartedEmitted = true;
                    emit dragStarted();
                    playSound("dragStart");
                }
                emit dragMoved(delta, newPos);
                break;
                
            default:
                break;
        }
        
        update();
        event->accept();
    } else {
        QWidget::mouseMoveEvent(event);
    }
}

/**
 * @brief Обрабатывает отпускание кнопки мыши.
 * @details Завершает перетаскивание, при необходимости выполняет снаппинг
 *          и испускает сигнал dragEnded.
 */
void AdvancedSwitch::mouseReleaseEvent(QMouseEvent *event)
{
    if (!m_dragging || event->button() != Qt::LeftButton) {
        QWidget::mouseReleaseEvent(event);
        return;
    }

    m_dragging = false;

    switch (m_dragMode) {
        case DragMode::Disabled:
            break;

        case DragMode::Instant:
            // Позиция ручки уже зафиксирована при превышении порога
            emit dragEnded(m_dragThresholdReached, m_checked);
            break;

        case DragMode::Threshold:
            if (m_dragThresholdReached) {
                setChecked(!m_checked);
            } else {
                settleHandle();
            }
            emit dragEnded(m_dragThresholdReached, m_checked);
            break;

        case DragMode::Precise: {
            const bool snapped = snapToNearestState();
            emit dragEnded(snapped, m_checked);
            playSound("dragEnd");
            break;
        }

        case DragMode::Hybrid:
            if (m_dragStartedEmitted) {
                const bool newChecked = m_handlePos > (m_minHandlePos + m_maxHandlePos) / 2.0;
                if (newChecked != m_checked) {
                    setChecked(newChecked);
                } else {
                    settleHandle();
                }
                emit dragEnded(false, m_checked);
                playSound("dragEnd");
            } else {
                setChecked(!m_checked);
                emit clicked(m_checked);
            }
            break;
    }

    updateCursorForDragMode();

    m_dragThresholdReached = false;
    m_dragStartedEmitted = false;
    update();
    event->accept();
}

/**
 * @brief Обрабатывает наведение указателя на виджет.
 */
void AdvancedSwitch::enterEvent(QEvent *event)
{
    m_hovered = true;
    update();
    QWidget::enterEvent(event);
}

/**
 * @brief Обрабатывает уход указателя с виджета.
 */
void AdvancedSwitch::leaveEvent(QEvent *event)
{
    m_hovered = false;
    update();
    QWidget::leaveEvent(event);
}

/**
 * @brief Обрабатывает изменение размера виджета.
 */
void AdvancedSwitch::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    updateHandleBounds();
    
    if (!m_animationGroup
        || m_animationGroup->state() != QAbstractAnimation::Running) {
        setHandlePos(calculateTargetPosition(m_checked));
    }
}

/**
 * @brief Задаёт позицию ручки.
 */
void AdvancedSwitch::setHandlePos(qreal pos)
{
    m_handlePos = pos;
    update();
}

/**
 * @brief Задаёт прозрачность активного цвета дорожки.
 */
void AdvancedSwitch::setOpacity(qreal opacity)
{
    m_opacity = opacity;
    update();
}

/**
 * @brief Обрабатывает завершение группы анимаций.
 */
void AdvancedSwitch::onAnimationFinished()
{
    emit animationFinished();
}
