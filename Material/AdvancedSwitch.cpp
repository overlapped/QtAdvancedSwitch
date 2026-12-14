/**
 * @file Material/AdvancedSwitch.cpp
 * @brief Реализация переключателя AdvancedSwitch в стиле Material Design.
 * @details Содержит логику анимации, ripple-эффекта, обработки мыши,
 *          отрисовки вариантов Material Design, звуковых эффектов и
 *          тактильной обратной связи.
 */

#include "AdvancedSwitch.h"
#include "MaterialColorConstants.hpp"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QGraphicsDropShadowEffect>
#include <QPropertyAnimation>
#include <QParallelAnimationGroup>
#include <QDebug>

#ifdef Q_OS_ANDROID
#include <QAndroidJniObject>
#endif

/**
 * @brief Создаёт переключатель в стиле Material Design.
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
    , m_rippleEnabled(true)
    , m_rippleActive(false)
    , m_dragMode(DragMode::Hybrid)
    , m_dragThreshold(10)
    , m_snapThreshold(15)
    , m_shape(Shape::Pill)
    , m_dragThresholdReached(false)
    , m_dragStartedEmitted(false)
    , m_materialVariant(MaterialVariant::Classic)
    , m_elevation(4)
    , m_materialAccent(33, 150, 243)
    , m_materialDisabled(158, 158, 158)
    , m_handlePos(0)
    , m_opacity(1.0)
    , m_dragStartX(0)
    , m_dragStartPos(0)
    , m_minHandlePos(0)
    , m_maxHandlePos(0)
    , m_rippleRadius(0)
    , m_rippleOpacity(0)
    , m_rippleAnimation(nullptr)
    , m_rippleFadeAnimation(nullptr)
    , m_trackColorOn(76, 175, 80)
    , m_trackColorOff(158, 158, 158)
    , m_handleColor(255, 255, 255)
    , m_onText("ON")
    , m_offText("OFF")
    , m_labelFont(QFont("Arial", 9, QFont::Bold))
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
    updateMaterialColors();
    updateElevation();
    
    // Начальное положение ручки должно соответствовать начальному состоянию
    setHandlePos(calculateTargetPosition(m_checked));
    setOpacity(m_checked ? 1.0 : 0.0);

    // Инициализация звуков
    m_clickSound = new QSoundEffect(this);
    m_clickSound->setVolume(m_soundVolume);
    
    m_dragStartSound = new QSoundEffect(this);
    m_dragStartSound->setVolume(m_soundVolume * 0.7f);
    
    m_dragEndSound = new QSoundEffect(this);
    m_dragEndSound->setVolume(m_soundVolume * 0.7f);
    
    // Инициализация анимаций для ripple
    m_rippleAnimation = new QPropertyAnimation(this, "rippleRadius", this);
    m_rippleAnimation->setDuration(400);
    m_rippleAnimation->setEasingCurve(QEasingCurve::OutCubic);
    
    m_rippleFadeAnimation = new QPropertyAnimation(this, "rippleOpacity", this);
    m_rippleFadeAnimation->setDuration(200);
    m_rippleFadeAnimation->setEasingCurve(QEasingCurve::OutCubic);
    
    connect(m_rippleAnimation, &QPropertyAnimation::finished, 
            this, &AdvancedSwitch::onRippleAnimationFinished);
    connect(m_rippleFadeAnimation, &QPropertyAnimation::finished,
            this, &AdvancedSwitch::onRippleFadeFinished);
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
 * @brief Обновляет параметры тени в соответствии с высотой elevation.
 */
void AdvancedSwitch::updateElevation()
{
    QGraphicsDropShadowEffect *shadow = qobject_cast<QGraphicsDropShadowEffect*>(graphicsEffect());
    if (!shadow && m_elevation > 0) {
        shadow = new QGraphicsDropShadowEffect(this);
        setGraphicsEffect(shadow);
    }
    
    if (shadow) {
        int blurRadius = 2 + m_elevation / 3;
        int offset = 1 + m_elevation / 8;
        shadow->setBlurRadius(blurRadius);
        shadow->setOffset(0, offset);
        shadow->setColor(QColor(0, 0, 0, 30 + m_elevation * 2));
    }
    update();
}

/**
 * @brief Обновляет цвета элементов в соответствии с вариантом оформления.
 */
void AdvancedSwitch::updateMaterialColors()
{
    switch (m_materialVariant) {
        case MaterialVariant::Classic:
            m_trackColorOn = MaterialColorConstants::ClassicAccent;
            m_trackColorOff = MaterialColorConstants::ClassicDisabled;
            m_handleColor = MaterialColorConstants::HandleColor;
            break;
            
        case MaterialVariant::Modern:
            m_trackColorOn = MaterialColorConstants::ModernAccent;
            m_trackColorOff = MaterialColorConstants::ModernDisabled;
            m_handleColor = MaterialColorConstants::HandleColor;
            break;
            
        case MaterialVariant::Minimal:
            m_trackColorOn = MaterialColorConstants::MinimalAccent;
            m_trackColorOff = MaterialColorConstants::MinimalDisabled;
            m_handleColor = MaterialColorConstants::HandleColor;
            break;
            
        case MaterialVariant::Gradient:
            m_trackColorOn = MaterialColorConstants::GradientAccent;
            m_trackColorOff = MaterialColorConstants::GradientDisabled;
            m_handleColor = MaterialColorConstants::HandleColor;
            break;
    }
}

/**
 * @brief Задаёт вариант оформления Material Design.
 */
void AdvancedSwitch::setMaterialVariant(MaterialVariant variant)
{
    m_materialVariant = variant;
    updateMaterialColors();
    update();
}

/**
 * @brief Включает или отключает ripple-эффект.
 */
void AdvancedSwitch::setRippleEffect(bool enabled)
{
    m_rippleEnabled = enabled;
}

/**
 * @brief Задаёт высоту тени.
 */
void AdvancedSwitch::setElevation(int elevation)
{
    m_elevation = qBound(0, elevation, 24);
    updateElevation();
}

/**
 * @brief Задаёт акцентный цвет Material Design.
 */
void AdvancedSwitch::setMaterialAccentColor(const QColor &color)
{
    m_materialAccent = color;
    if (m_materialVariant == MaterialVariant::Classic) {
        m_trackColorOn = color;
        update();
    }
}

/**
 * @brief Задаёт цвет неактивного состояния Material Design.
 */
void AdvancedSwitch::setMaterialDisabledColor(const QColor &color)
{
    m_materialDisabled = color;
    if (m_materialVariant == MaterialVariant::Classic && !m_checked) {
        update();
    }
}

/**
 * @brief Запускает ripple-анимацию из указанной точки.
 * @param pos Точка нажатия в координатах виджета.
 */
void AdvancedSwitch::startRippleEffect(const QPoint &pos)
{
    if (!m_rippleEnabled) return;
    
    m_rippleCenter = pos;
    m_rippleOpacity = 0.6;
    m_rippleActive = true;
    
    m_rippleAnimation->stop();
    m_rippleFadeAnimation->stop();
    
    m_rippleAnimation->setStartValue(0);
    m_rippleAnimation->setEndValue(width() * 0.8);
    m_rippleAnimation->start();
    
    emit rippleStarted();
}

/**
 * @brief Обрабатывает завершение анимации расширения ripple.
 */
void AdvancedSwitch::onRippleAnimationFinished()
{
    if (!m_rippleActive) return;
    
    m_rippleFadeAnimation->setStartValue(0.6);
    m_rippleFadeAnimation->setEndValue(0);
    m_rippleFadeAnimation->start();
}

/**
 * @brief Обрабатывает завершение анимации затухания ripple.
 */
void AdvancedSwitch::onRippleFadeFinished()
{
    m_rippleActive = false;
    m_rippleRadius = 0;
    m_rippleOpacity = 0;
    emit rippleFinished();
    update();
}

/**
 * @brief Задаёт радиус ripple-эффекта.
 */
void AdvancedSwitch::setRippleRadius(qreal radius)
{
    m_rippleRadius = radius;
    update();
}

/**
 * @brief Задаёт прозрачность ripple-эффекта.
 */
void AdvancedSwitch::setRippleOpacity(qreal opacity)
{
    m_rippleOpacity = opacity;
    update();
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
 * @brief Задаёт форму переключателя.
 */
void AdvancedSwitch::setShape(Shape shape)
{
    if (m_shape == shape)
        return;
    m_shape = shape;
    update();
    emit shapeChanged(m_shape);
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
 * @brief Задаёт шрифт текстовых меток ON/OFF.
 */
void AdvancedSwitch::setLabelFont(const QFont &font)
{
    m_labelFont = font;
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

// Методы отрисовки Material Design
/**
 * @brief Отрисовывает классическую дорожку Material Design.
 * @param painter Художник для отрисовки.
 * @param rect Прямоугольник дорожки.
 */
void AdvancedSwitch::paintClassicMaterialTrack(QPainter &painter, const QRect &rect)
{
    QColor trackColor = m_checked ? m_trackColorOn : m_trackColorOff;
    
    if (!m_checked) {
        trackColor.setAlpha(120);
    }
    
    painter.setBrush(trackColor);
    painter.setPen(Qt::NoPen);
    // Для Square — прямоугольная дорожка с малым скруглением, для Pill — окружность.
    const qreal trackRadius = (m_shape == Shape::Square) ? 2.0 : TRACK_HEIGHT / 2.0;
    painter.drawRoundedRect(rect, trackRadius, trackRadius);
}

/**
 * @brief Отрисовывает современную дорожку Material Design с градиентом.
 * @param painter Художник для отрисовки.
 * @param rect Прямоугольник дорожки.
 */
void AdvancedSwitch::paintModernMaterialTrack(QPainter &painter, const QRect &rect)
{
    QLinearGradient gradient(rect.topLeft(), rect.bottomRight());
    
    if (m_checked) {
        gradient.setColorAt(0, m_trackColorOn);
        gradient.setColorAt(1, m_trackColorOn.lighter(120));
    } else {
        gradient.setColorAt(0, m_trackColorOff);
        gradient.setColorAt(1, m_trackColorOff.darker(110));
    }
    
    painter.setBrush(gradient);
    painter.setPen(Qt::NoPen);
    const qreal trackRadius = (m_shape == Shape::Square) ? 2.0 : TRACK_HEIGHT / 2.0;
    painter.drawRoundedRect(rect, trackRadius, trackRadius);
}

/**
 * @brief Отрисовывает минималистичную дорожку Material Design.
 * @param painter Художник для отрисовки.
 * @param rect Прямоугольник дорожки.
 */
void AdvancedSwitch::paintMinimalMaterialTrack(QPainter &painter, const QRect &rect)
{
    QColor trackColor = m_checked ? m_trackColorOn : m_trackColorOff;
    painter.setBrush(trackColor);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(rect, 2, 2);
}

/**
 * @brief Отрисовывает градиентную дорожку Material Design.
 * @param painter Художник для отрисовки.
 * @param rect Прямоугольник дорожки.
 */
void AdvancedSwitch::paintGradientMaterialTrack(QPainter &painter, const QRect &rect)
{
    QLinearGradient gradient(rect.topLeft(), rect.bottomRight());
    
    if (m_checked) {
        gradient.setColorAt(0, m_trackColorOn);
        gradient.setColorAt(0.5, m_trackColorOn.lighter(115));
        gradient.setColorAt(1, m_trackColorOn);
    } else {
        gradient.setColorAt(0, m_trackColorOff);
        gradient.setColorAt(0.5, m_trackColorOff.lighter(105));
        gradient.setColorAt(1, m_trackColorOff);
    }
    
    painter.setBrush(gradient);
    painter.setPen(Qt::NoPen);
    const qreal trackRadius = (m_shape == Shape::Square) ? 2.0 : TRACK_HEIGHT / 2.0;
    painter.drawRoundedRect(rect, trackRadius, trackRadius);
}

/**
 * @brief Отрисовывает ручку переключателя в стиле Material Design.
 * @param painter Художник для отрисовки.
 */
void AdvancedSwitch::paintMaterialHandle(QPainter &painter)
{
    QRectF handleRect = getHandleRect();
    
    // Для Square — скруглённый прямоугольник (радиус 2.0 px), для Pill — круг.
    const bool squareHandle = (m_shape == Shape::Square);
    
    QRadialGradient gradient(handleRect.center(), HANDLE_SIZE / 2);
    gradient.setColorAt(0, m_handleColor);
    gradient.setColorAt(0.7, m_handleColor);
    gradient.setColorAt(1, m_handleColor.darker(105));
    
    QPen pen;
    if (m_elevation > 0) {
        pen.setColor(QColor(0, 0, 0, 30 + m_elevation * 2));
        pen.setWidth(1);
    } else {
        pen.setColor(QColor(0, 0, 0, 20));
        pen.setWidth(1);
    }
    painter.setBrush(gradient);
    painter.setPen(pen);
    if (squareHandle) {
        painter.drawRoundedRect(handleRect, 2.0, 2.0);
    } else {
        painter.drawEllipse(handleRect);
    }
    
    QRectF innerRect = handleRect.adjusted(2, 2, -2, -2);
    QLinearGradient innerGradient(innerRect.topLeft(), innerRect.bottomRight());
    innerGradient.setColorAt(0, QColor(255, 255, 255, 80));
    innerGradient.setColorAt(0.5, QColor(255, 255, 255, 20));
    innerGradient.setColorAt(1, QColor(255, 255, 255, 0));
    
    painter.setBrush(innerGradient);
    painter.setPen(Qt::NoPen);
    if (squareHandle) {
        painter.drawRoundedRect(innerRect, 2.0, 2.0);
    } else {
        painter.drawEllipse(innerRect);
    }
    
    painter.setPen(QPen(QColor(0, 0, 0, 80), 1.8));
    painter.setBrush(Qt::NoBrush);
    
    QPointF center = handleRect.center();
    if (m_checked) {
        painter.drawLine(center.x() - 4, center.y(), center.x(), center.y() + 4);
        painter.drawLine(center.x(), center.y() + 4, center.x() + 5, center.y() - 3);
    } else {
        painter.drawEllipse(center, 2, 2);
    }
}

/**
 * @brief Отрисовывает дорожку, ripple-эффект, метки и ручку.
 */
void AdvancedSwitch::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);
    
    // Рисуем трек
    QRect trackRect(0, (height() - TRACK_HEIGHT) / 2, width(), TRACK_HEIGHT);
    
    switch (m_materialVariant) {
        case MaterialVariant::Classic:
            paintClassicMaterialTrack(painter, trackRect);
            break;
        case MaterialVariant::Modern:
            paintModernMaterialTrack(painter, trackRect);
            break;
        case MaterialVariant::Minimal:
            paintMinimalMaterialTrack(painter, trackRect);
            break;
        case MaterialVariant::Gradient:
            paintGradientMaterialTrack(painter, trackRect);
            break;
    }
    
    // Hover эффект
    if (m_hovered && !m_dragging && m_dragMode != DragMode::Disabled) {
        QRect highlightRect = trackRect.adjusted(1, 1, -1, -1);
        QLinearGradient gradient(0, 0, 0, height());
        gradient.setColorAt(0, QColor(255, 255, 255, 40));
        gradient.setColorAt(1, QColor(255, 255, 255, 0));
        painter.fillRect(highlightRect, gradient);
    }
    
    // Ripple эффект
    if (m_rippleEnabled && m_rippleActive && m_rippleRadius > 0 && m_rippleOpacity > 0) {
        painter.save();
        if (m_shape == Shape::Square) {
            // Ограничиваем ripple контуром квадратной дорожки, чтобы круглый
            // ripple не выходил за её края.
            QPainterPath clipPath;
            clipPath.addRoundedRect(trackRect, 2.0, 2.0);
            painter.setClipPath(clipPath);
        }
        painter.setBrush(QColor(255, 255, 255, m_rippleOpacity * 100));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(m_rippleCenter, m_rippleRadius, m_rippleRadius);
        painter.restore();
    }
    
    // Текстовые метки
    if (m_showLabels) {
        painter.setPen(QPen(QColor(255, 255, 255, 180), 1));
        painter.setFont(m_labelFont);
        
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
    
    // Рисуем ручку
    paintMaterialHandle(painter);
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
 * @details Запускает ripple-эффект и в зависимости от режима начинает
 *          перетаскивание либо переключает состояние по клику.
 */
void AdvancedSwitch::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && m_dragMode != DragMode::Disabled) {
        if (m_dragMode == DragMode::Precise || isPointOverHandle(event->pos())) {
            startRippleEffect(event->pos());
            m_dragging = true;
            m_dragStartX = event->pos().x();
            m_dragStartPos = m_handlePos;
            m_dragThresholdReached = false;
            m_dragStartedEmitted = false;
            setCursor(Qt::ClosedHandCursor);
            event->accept();
            update();
            return;
        }
        
        if (m_dragMode == DragMode::Hybrid) {
            startRippleEffect(event->pos());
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
 * @brief Обрабатывает показ виджета.
 * @param event Событие показа.
 */
void AdvancedSwitch::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    updateHandleBounds();
    setHandlePos(calculateTargetPosition(m_checked));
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
 * @brief Обрабатывает завершение группы анимаций переключения.
 */
void AdvancedSwitch::onAnimationFinished()
{
    emit animationFinished();
}
