#ifndef SWITCHDRAGHANDLER_HPP
#define SWITCHDRAGHANDLER_HPP

#include <QObject>
#include <QPoint>
#include <QPointF>
#include <QRectF>
#include <QCursor>

/**
 * @file SwitchDragHandler.hpp
 * @brief Заголовок класса SwitchDragHandler — общая логика Drag & Drop для переключателей.
 * @details Инкапсулирует дублирующийся код обработки мыши, снаппинга и
 *          перетаскивания ручки из базового и Material вариантов AdvancedSwitch.
 */

/**
 * @class SwitchDragHandler
 * @brief Обработчик перетаскивания ручки переключателя.
 * @details Содержит всю логику работы с режимами Drag & Drop
 *          (Disabled, Instant, Threshold, Precise, Hybrid), включая отслеживание
 *          порога перетаскивания, снаппинг и связанные сигналы.
 * @note Класс не зависит от визуального представления — виджет вызывает его
 *       методы из своих mouse*Event и самостоятельно обновляет состояние.
 */
class SwitchDragHandler : public QObject {
    Q_OBJECT

public:
    /**
     * @enum DragMode
     * @brief Режимы перетаскивания ручки переключателя.
     */
    enum class DragMode {
        Disabled,           ///< Перетаскивание отключено, доступен только клик.
        Instant,            ///< Мгновенное переключение при превышении порога.
        Threshold,          ///< Переключение после превышения порога при отпускании.
        Precise,            ///< Точное позиционирование ручки со снаппингом.
        Hybrid              ///< Гибридный режим: перетаскивание и клик.
    };
    Q_ENUM(DragMode)

    /**
     * @brief Создаёт обработчик перетаскивания.
     * @param parent Родительский объект.
     */
    explicit SwitchDragHandler(QObject *parent = nullptr);

    /**
     * @brief Задаёт режим перетаскивания.
     * @param mode Новый режим Drag & Drop.
     */
    void setDragMode(DragMode mode);

    /**
     * @brief Задаёт порог перетаскивания.
     * @param threshold Порог в пикселях (значения меньше 5 приводятся к 5).
     */
    void setDragThreshold(int threshold);

    /**
     * @brief Включает или отключает снаппинг ручки к краям.
     * @param enabled true — притягивать ручку к ближайшему состоянию.
     */
    void setSnapEnabled(bool enabled);

    /**
     * @brief Задаёт порог снаппинга.
     * @param threshold Порог в пикселях (значения меньше 5 приводятся к 5).
     */
    void setSnapThreshold(int threshold);

    /**
     * @brief Включает или отключает вибрацию при перетаскивании.
     * @param enabled true — вибрировать при начале и пороге перетаскивания.
     */
    void setDragHapticEnabled(bool enabled);

    // Геттеры
    DragMode dragMode() const { return m_dragMode; }
    int dragThreshold() const { return m_dragThreshold; }
    int snapThreshold() const { return m_snapThreshold; }
    bool isSnapEnabled() const { return m_snapEnabled; }
    bool isDragHapticEnabled() const { return m_dragHapticEnabled; }
    bool isDragging() const { return m_dragging; }
    qreal dragStartX() const { return m_dragStartX; }
    qreal dragStartPos() const { return m_dragStartPos; }

    /**
     * @brief Обрабатывает нажатие кнопки мыши.
     * @param pos Позиция нажатия в координатах виджета.
     * @param isOverHandle Точка нажатия попадает в область ручки.
     * @param startDragging [out] true, если нужно начать перетаскивание.
     * @param toggleState [out] true, если нужно переключить состояние.
     * @param emitClicked [out] true, если нужно испустить clicked.
     * @return true, если событие обработано (accept).
     */
    bool handleMousePress(const QPoint &pos, bool isOverHandle,
                          bool &startDragging, bool &toggleState, bool &emitClicked);

    /**
     * @brief Обрабатывает перемещение мыши во время перетаскивания.
     * @param pos Текущая позиция курсора в координатах виджета.
     * @param dragStartX X-координата начала перетаскивания.
     * @param dragStartPos Позиция ручки в начале перетаскивания.
     * @param minPos Минимальная допустимая позиция ручки.
     * @param maxPos Максимальная допустимая позиция ручки.
     * @param newPos [out] Новая позиция ручки.
     * @param thresholdReached [out] true, если порог перетаскивания превышен.
     * @param dragStartedEmitted [out] true, если сигнал dragStarted уже испущен.
     * @param stateChanged [out] true, если состояние переключателя изменилось.
     */
    void handleMouseMove(const QPoint &pos, qreal dragStartX, qreal dragStartPos,
                         qreal minPos, qreal maxPos,
                         qreal &newPos, bool &thresholdReached,
                         bool &dragStartedEmitted, bool &stateChanged);

    /**
     * @brief Обрабатывает отпускание кнопки мыши.
     * @param handlePos Текущая позиция ручки.
     * @param minPos Минимальная допустимая позиция ручки.
     * @param maxPos Максимальная допустимая позиция ручки.
     * @param checked Текущее состояние переключателя.
     * @param newChecked [out] Новое состояние переключателя.
     * @param snapped [out] true, если ручка притянулась к целевому состоянию.
     * @param shouldToggle [out] true, если нужно переключить состояние.
     * @param shouldSettle [out] true, если нужно вернуть ручку в текущее состояние с анимацией.
     * @param emitClicked [out] true, если нужно испустить сигнал clicked.
     */
    void handleMouseRelease(qreal handlePos, qreal minPos, qreal maxPos, bool checked,
                            bool &newChecked, bool &snapped,
                            bool &shouldToggle, bool &shouldSettle,
                            bool &emitClicked);

    /**
     * @brief Вычисляет целевую позицию ручки для заданного состояния.
     * @param checked Состояние переключателя.
     * @param minPos Минимальная позиция ручки.
     * @param maxPos Максимальная позиция ручки.
     * @return Целевая позиция ручки по горизонтали.
     */
    qreal calculateTargetPosition(bool checked, qreal minPos, qreal maxPos) const;

    /**
     * @brief Пересчитывает допустимые границы позиции ручки.
     * @param minPos [out] Минимальная позиция ручки.
     * @param maxPos [out] Максимальная позиция ручки.
     * @param width Ширина виджета.
     */
    void updateHandleBounds(qreal &minPos, qreal &maxPos, int width) const;

    /**
     * @brief Проверяет, находится ли точка над ручкой.
     * @param point Точка в координатах виджета.
     * @param handleRect Прямоугольник ручки.
     * @return true, если точка попадает в область ручки.
     */
    bool isPointOverHandle(const QPoint &point, const QRectF &handleRect) const;

signals:
    /**
     * @brief Испускается в начале перетаскивания ручки.
     */
    void dragStarted();

    /**
     * @brief Испускается при перемещении ручки во время перетаскивания.
     * @param delta Смещение указателя относительно точки начала перетаскивания.
     * @param position Новая позиция ручки по горизонтали.
     */
    void dragMoved(int delta, qreal position);

    /**
     * @brief Испускается по завершении перетаскивания.
     * @param snapped true, если ручка притянулась к целевому состоянию.
     * @param finalState Итоговое состояние переключателя.
     */
    void dragEnded(bool snapped, bool finalState);

    /**
     * @brief Испускается при превышении порога перетаскивания.
     */
    void dragThresholdReached();

private:
    DragMode m_dragMode;            ///< Активный режим перетаскивания.
    int m_dragThreshold;            ///< Порог для активации переключения.
    int m_snapThreshold;            ///< Порог для снаппинга.
    bool m_snapEnabled;             ///< Снаппинг ручки к краям включён.
    bool m_dragHapticEnabled;       ///< Вибрация при перетаскивании включена.
    bool m_dragging;                ///< Выполняется перетаскивание ручки.
    qreal m_dragStartX;             ///< X-координата начала перетаскивания.
    qreal m_dragStartPos;           ///< Позиция ручки в начале перетаскивания.
    bool m_dragThresholdReached;    ///< Порог перетаскивания уже превышен.
    bool m_dragStartedEmitted;      ///< Сигнал dragStarted уже испущен.
};

#endif // SWITCHDRAGHANDLER_HPP
