/**
 * @file SwitchDragHandler.cpp
 * @brief Реализация SwitchDragHandler — общей логики Drag & Drop для переключателей.
 * @details Содержит обработку мыши, снаппинг, перетаскивание ручки и связанную
 *          анимационную логику, общую для базового и Material вариантов.
 */

#include "SwitchDragHandler.hpp"
#include <QtGlobal>

SwitchDragHandler::SwitchDragHandler(QObject *parent)
    : QObject(parent)
    , m_dragMode(DragMode::Hybrid)
    , m_dragThreshold(10)
    , m_snapThreshold(15)
    , m_snapEnabled(true)
    , m_dragHapticEnabled(true)
    , m_dragging(false)
    , m_dragStartX(0)
    , m_dragStartPos(0)
    , m_dragThresholdReached(false)
    , m_dragStartedEmitted(false)
{
}

void SwitchDragHandler::setDragMode(DragMode mode)
{
    m_dragMode = mode;
}

void SwitchDragHandler::setDragThreshold(int threshold)
{
    m_dragThreshold = qMax(5, threshold);
}

void SwitchDragHandler::setSnapEnabled(bool enabled)
{
    m_snapEnabled = enabled;
}

void SwitchDragHandler::setSnapThreshold(int threshold)
{
    m_snapThreshold = qMax(5, threshold);
}

void SwitchDragHandler::setDragHapticEnabled(bool enabled)
{
    m_dragHapticEnabled = enabled;
}

bool SwitchDragHandler::handleMousePress(const QPoint &pos, bool isOverHandle,
                                         bool &startDragging, bool &toggleState, bool &emitClicked)
{
    startDragging = false;
    toggleState = false;
    emitClicked = false;

    if (m_dragMode == DragMode::Disabled) {
        return false;
    }

    if (m_dragMode == DragMode::Precise || isOverHandle) {
        startDragging = true;
        m_dragging = true;
        m_dragStartX = pos.x();
        m_dragStartPos = 0; // будет установлен виджетом
        m_dragThresholdReached = false;
        m_dragStartedEmitted = false;
        return true;
    }

    if (m_dragMode == DragMode::Hybrid) {
        toggleState = true;
        emitClicked = true;
        return true;
    }

    return false;
}

void SwitchDragHandler::handleMouseMove(const QPoint &pos, qreal dragStartX, qreal dragStartPos,
                                        qreal minPos, qreal maxPos,
                                        qreal &newPos, bool &thresholdReached,
                                        bool &dragStartedEmitted, bool &stateChanged)
{
    newPos = 0;
    thresholdReached = false;
    stateChanged = false;

    if (!m_dragging) {
        return;
    }

    m_dragStartPos = dragStartPos;

    qreal delta = pos.x() - dragStartX;
    qreal calculatedPos = m_dragStartPos + delta;

    switch (m_dragMode) {
    case DragMode::Instant:
        if (!m_dragThresholdReached && qAbs(delta) > m_dragThreshold) {
            m_dragThresholdReached = true;
            thresholdReached = true;
            stateChanged = true;
            // Руку позиционирует виджет после setChecked
            emit dragThresholdReached();
        }
        break;

    case DragMode::Threshold:
        if (!m_dragThresholdReached && qAbs(delta) > m_dragThreshold) {
            m_dragThresholdReached = true;
            thresholdReached = true;
            emit dragThresholdReached();
        }
        newPos = qBound(minPos, calculatedPos, maxPos);
        break;

    case DragMode::Precise:
        newPos = qBound(minPos, calculatedPos, maxPos);
        if (!m_dragStartedEmitted) {
            m_dragStartedEmitted = true;
            dragStartedEmitted = true;
            emit dragStarted();
        }
        emit dragMoved(delta, newPos);
        break;

    case DragMode::Hybrid:
        newPos = qBound(minPos, calculatedPos, maxPos);
        if (!m_dragStartedEmitted && qAbs(delta) > 5) {
            m_dragStartedEmitted = true;
            dragStartedEmitted = true;
            emit dragStarted();
        }
        emit dragMoved(delta, newPos);
        break;

    case DragMode::Disabled:
        break;
    }
}

void SwitchDragHandler::handleMouseRelease(qreal handlePos, qreal minPos, qreal maxPos,
                                           bool checked,
                                           bool &newChecked, bool &snapped,
                                           bool &shouldToggle, bool &shouldSettle,
                                           bool &emitClicked)
{
    newChecked = checked;
    snapped = false;
    shouldToggle = false;
    shouldSettle = false;
    emitClicked = false;

    if (!m_dragging) {
        return;
    }

    m_dragging = false;

    switch (m_dragMode) {
    case DragMode::Disabled:
        break;

    case DragMode::Instant:
        // Позиция ручки уже зафиксирована при превышении порога
        emit dragEnded(m_dragThresholdReached, checked);
        break;

    case DragMode::Threshold:
        if (m_dragThresholdReached) {
            shouldToggle = true;
            newChecked = !checked;
        } else {
            shouldSettle = true;
        }
        emit dragEnded(m_dragThresholdReached, newChecked);
        break;

    case DragMode::Precise: {
        const qreal midPoint = (minPos + maxPos) / 2.0;
        const bool shouldBeChecked = handlePos > midPoint;
        const bool canSnap =
            qAbs(handlePos - calculateTargetPosition(shouldBeChecked, minPos, maxPos)) <= m_snapThreshold;

        if (canSnap && shouldBeChecked != checked) {
            shouldToggle = true;
            newChecked = shouldBeChecked;
            snapped = true;
        } else {
            shouldSettle = true;
        }
        emit dragEnded(snapped, newChecked);
        break;
    }

    case DragMode::Hybrid:
        if (m_dragStartedEmitted) {
            const qreal midPoint = (minPos + maxPos) / 2.0;
            const bool newState = handlePos > midPoint;
            if (newState != checked) {
                shouldToggle = true;
                newChecked = newState;
            } else {
                shouldSettle = true;
            }
            emit dragEnded(false, newChecked);
        } else {
            shouldToggle = true;
            newChecked = !checked;
            emitClicked = true;
        }
        break;
    }

    m_dragThresholdReached = false;
    m_dragStartedEmitted = false;
}

qreal SwitchDragHandler::calculateTargetPosition(bool checked, qreal minPos, qreal maxPos) const
{
    return checked ? maxPos : minPos;
}

void SwitchDragHandler::updateHandleBounds(qreal &minPos, qreal &maxPos, int width) const
{
    static constexpr int HANDLE_MARGIN = 4;
    static constexpr int HANDLE_SIZE = 28;
    minPos = HANDLE_MARGIN;
    maxPos = width - HANDLE_SIZE - HANDLE_MARGIN;
}

bool SwitchDragHandler::isPointOverHandle(const QPoint &point, const QRectF &handleRect) const
{
    return handleRect.contains(point);
}
