#ifndef __ADVANCED_SWITCH_H__
#define __ADVANCED_SWITCH_H__

#include <QWidget>
#include <QFont>
#include <QParallelAnimationGroup>
#include <QPropertyAnimation>
#include <QColor>
#include <QSoundEffect>

class SwitchDragHandler;

/**
 * @file AdvancedSwitch.h
 * @brief Заголовочный файл базового виджета переключателя AdvancedSwitch.
 * @details Содержит объявление класса AdvancedSwitch — настраиваемого
 *          переключателя с анимацией, перетаскиванием ручки, звуковыми
 *          эффектами и тактильной обратной связью.
 */

/**
 * @class AdvancedSwitch
 * @brief Настраиваемый переключатель с поддержкой Drag & Drop.
 * @details Виджет отображает дорожку и круглую ручку, положение которой
 *          анимируется при изменении состояния. Поддерживаются пять режимов
 *          перетаскивания (@ref DragMode), текстовые метки ON/OFF, настройка
 *          цветов, длительности анимации, звуков и вибрации.
 * @note Благодаря Q_PROPERTY класс можно использовать в QML и анимировать
 *       его свойства через QPropertyAnimation.
 */
class AdvancedSwitch : public QWidget {
    Q_OBJECT

    /** @brief Позиция ручки по горизонтали в пикселях.
     *  @details Значение изменяется анимацией при переключении состояния
     *           и напрямую — при перетаскивании ручки пользователем. */
    Q_PROPERTY(qreal handlePos READ handlePos WRITE setHandlePos)

    /** @brief Прозрачность активного цвета дорожки.
     *  @details Плавно изменяется от 0.0 (выключено) до 1.0 (включено)
     *           синхронно с перемещением ручки. */
    Q_PROPERTY(qreal opacity READ opacity WRITE setOpacity)

    /** @brief Текущее состояние переключателя.
     *  @details Значение true соответствует включённому состоянию,
     *           false — выключенному. При изменении испускается сигнал
     *           @ref toggled. */
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY toggled)

    /** @brief Цвет дорожки во включённом состоянии. */
    Q_PROPERTY(QColor trackColorOn READ trackColorOn WRITE setTrackColorOn)

    /** @brief Цвет дорожки в выключенном состоянии. */
    Q_PROPERTY(QColor trackColorOff READ trackColorOff WRITE setTrackColorOff)

    /** @brief Цвет ручки переключателя. */
    Q_PROPERTY(QColor handleColor READ handleColor WRITE setHandleColor)

    /** @brief Длительность анимации переключения в миллисекундах. */
    Q_PROPERTY(int animationDuration READ animationDuration WRITE setAnimationDuration)

    /** @brief Режим перетаскивания ручки. */
    Q_PROPERTY(DragMode dragMode READ dragMode WRITE setDragMode)

    /** @brief Порог перетаскивания в пикселях. */
    Q_PROPERTY(int dragThreshold READ dragThreshold WRITE setDragThreshold)

    /** @brief Форма переключателя: круглый (Pill) или квадратный/прямоугольный (Square). */
    Q_PROPERTY(Shape shape READ shape WRITE setShape NOTIFY shapeChanged)

public:
    /**
     * @enum DragMode
     * @brief Режимы перетаскивания ручки переключателя.
     * @details Определяют, как виджет реагирует на нажатие и перемещение
     *          указателя мыши.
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
     * @enum Shape
     * @brief Форма дорожки и ручки переключателя.
     * @details Pill — классическая круглая форма (используется по умолчанию
     *          для обратной совместимости), Square — квадратная/прямоугольная
     *          форма с небольшим скруглением углов.
     */
    enum class Shape {
        Pill,           ///< Круглая дорожка и круглая ручка (по умолчанию).
        Square          ///< Квадратная/прямоугольная дорожка и ручка.
    };
    Q_ENUM(Shape)

    /**
     * @brief Создаёт переключатель.
     * @param parent Родительский виджет (может быть nullptr).
     */
    explicit AdvancedSwitch(QWidget *parent = nullptr);

    /**
     * @brief Уничтожает переключатель.
     * @details Останавливает активную группу анимаций перед разрушением объекта.
     */
    ~AdvancedSwitch();

    // Запрет копирования и перемещения — виджет не копируем.
    AdvancedSwitch(const AdvancedSwitch &) = delete;
    AdvancedSwitch &operator=(const AdvancedSwitch &) = delete;
    AdvancedSwitch(AdvancedSwitch &&) = delete;
    AdvancedSwitch &operator=(AdvancedSwitch &&) = delete;

    /**
     * @brief Возвращает текущее состояние переключателя.
     * @return true, если переключатель включён, иначе false.
     */
    bool isChecked() const { return m_checked; }

    /**
     * @brief Устанавливает состояние переключателя.
     * @param checked Новое состояние: true — включено, false — выключено.
     * @param animated true для плавной анимации перехода, false — мгновенно.
     * @note Если состояние не изменилось и перетаскивание не выполняется,
     *       метод не производит никаких действий (ранний возврат).
     * @note Если переташивание активно (m_dragging == true), состояние
     *       обновляется даже при совпадении с текущим, чтобы не прервать
     *       драг пользователя.
     */
    void setChecked(bool checked, bool animated = true);

    /**
     * @brief Возвращает цвет дорожки во включённом состоянии.
     * @return Текущий цвет дорожки включённого переключателя.
     */
    QColor trackColorOn() const { return m_trackColorOn; }

    /**
     * @brief Возвращает цвет дорожки в выключенном состоянии.
     * @return Текущий цвет дорожки выключенного переключателя.
     */
    QColor trackColorOff() const { return m_trackColorOff; }

    /**
     * @brief Возвращает цвет ручки переключателя.
     * @return Текущий цвет ручки.
     */
    QColor handleColor() const { return m_handleColor; }

    /**
     * @brief Задаёт цвет дорожки во включённом состоянии.
     * @param color Новый цвет дорожки.
     */
    void setTrackColorOn(const QColor &color);

    /**
     * @brief Задаёт цвет дорожки в выключенном состоянии.
     * @param color Новый цвет дорожки.
     */
    void setTrackColorOff(const QColor &color);

    /**
     * @brief Задаёт цвет ручки переключателя.
     * @param color Новый цвет ручки.
     */
    void setHandleColor(const QColor &color);

    /**
     * @brief Возвращает длительность анимации переключения.
     * @return Длительность анимации в миллисекундах.
     */
    int animationDuration() const { return m_handleAnimation ? m_handleAnimation->duration() : 250; }

    /**
     * @brief Задаёт длительность анимации переключения.
     * @param ms Длительность анимации в миллисекундах.
     */
    void setAnimationDuration(int ms);

    /**
     * @brief Включает или отключает отображение текстовых меток ON/OFF.
     * @param show true — показывать метки, false — скрыть.
     */
    void setShowLabels(bool show);

    /**
     * @brief Возвращает признак отображения текстовых меток.
     * @return true, если метки отображаются, иначе false.
     */
    bool showLabels() const { return m_showLabels; }

    /**
     * @brief Задаёт текст метки для включённого состояния.
     * @param text Текст метки (по умолчанию «ON»).
     */
    void setOnText(const QString &text);

    /**
     * @brief Возвращает текст метки для включённого состояния.
     * @return Текст метки включённого состояния.
     */
    QString onText() const { return m_onText; }

    /**
     * @brief Задаёт текст метки для выключенного состояния.
     * @param text Текст метки (по умолчанию «OFF»).
     */
    void setOffText(const QString &text);

    /**
     * @brief Возвращает текст метки для выключенного состояния.
     * @return Текст метки выключенного состояния.
     */
    QString offText() const { return m_offText; }

    /** @brief Шрифт текстовых меток ON/OFF. */
    Q_PROPERTY(QFont labelFont READ labelFont WRITE setLabelFont)

    /**
     * @brief Возвращает шрифт текстовых меток.
     * @return Текущий шрифт меток.
     */
    QFont labelFont() const { return m_labelFont; }

    /**
     * @brief Задаёт шрифт текстовых меток ON/OFF.
     * @param font Новый шрифт меток.
     */
    void setLabelFont(const QFont &font);

    /**
     * @brief Возвращает текущий режим перетаскивания.
     * @return Активный режим Drag & Drop.
     */
    DragMode dragMode() const { return m_dragMode; }

    /**
     * @brief Задаёт режим перетаскивания.
     * @param mode Новый режим Drag & Drop.
     * @details Также обновляет форму курсора в соответствии с режимом.
     */
    void setDragMode(DragMode mode);

    /**
     * @brief Возвращает порог перетаскивания.
     * @return Порог в пикселях.
     */
    int dragThreshold() const { return m_dragThreshold; }

    /**
     * @brief Задаёт порог перетаскивания.
     * @param threshold Порог в пикселях (значения меньше 5 приводятся к 5).
     */
    void setDragThreshold(int threshold);  // в пикселях

    /**
     * @brief Возвращает форму переключателя.
     * @return Текущая форма: Pill — круглый, Square — квадратный/прямоугольный.
     */
    Shape shape() const { return m_shape; }

    /**
     * @brief Задаёт форму переключателя.
     * @param shape Новая форма (Pill или Square).
     * @details При изменении формы виджет перерисовывается и испускается
     *          сигнал shapeChanged. По умолчанию используется Pill
     *          (круглая форма) для обратной совместимости.
     */
    void setShape(Shape shape);

    /**
     * @brief Проверяет, включено ли перетаскивание.
     * @return true, если режим перетаскивания отличен от DragMode::Disabled.
     */
    bool isDraggable() const { return m_dragMode != DragMode::Disabled; }

    /**
     * @brief Проверяет, используется ли режим точного позиционирования.
     * @return true, если активен DragMode::Precise.
     */
    bool isPreciseMode() const { return m_dragMode == DragMode::Precise; }

    /**
     * @brief Включает или отключает снаппинг ручки к краям.
     * @param enabled true — притягивать ручку к ближайшему состоянию.
     */
    void setSnapEnabled(bool enabled);

    /**
     * @brief Возвращает признак включения снаппинга.
     * @return true, если снаппинг включён, иначе false.
     */
    bool isSnapEnabled() const { return m_snapEnabled; }

    /**
     * @brief Задаёт порог снаппинга.
     * @param threshold Порог в пикселях (значения меньше 5 приводятся к 5).
     */
    void setSnapThreshold(int threshold);  // в пикселях

    /**
     * @brief Возвращает порог снаппинга.
     * @return Порог снаппинга в пикселях.
     */
    int snapThreshold() const { return m_snapThreshold; }

    /**
     * @brief Включает или отключает звуковые эффекты.
     * @param enabled true — воспроизводить звуки при переключении.
     */
    void setSoundEnabled(bool enabled);

    /**
     * @brief Возвращает признак включения звуковых эффектов.
     * @return true, если звуки включены, иначе false.
     */
    bool isSoundEnabled() const { return m_soundEnabled; }

    /**
     * @brief Задаёт громкость звуковых эффектов.
     * @param volume Громкость в диапазоне от 0.0 до 1.0 (значение ограничивается).
     */
    void setSoundVolume(float volume);

    /**
     * @brief Возвращает громкость звуковых эффектов.
     * @return Громкость в диапазоне от 0.0 до 1.0.
     */
    float soundVolume() const { return m_soundVolume; }

    /**
     * @brief Задаёт звуковой файл для клика переключения.
     * @param filePath Путь к локальному звуковому файлу.
     */
    void setSoundFile(const QString &filePath);

    /**
     * @brief Задаёт звуковой файл для начала перетаскивания.
     * @param filePath Путь к локальному звуковому файлу.
     */
    void setDragStartSound(const QString &filePath);

    /**
     * @brief Задаёт звуковой файл для окончания перетаскивания.
     * @param filePath Путь к локальному звуковому файлу.
     */
    void setDragEndSound(const QString &filePath);

    /**
     * @brief Включает или отключает тактильную обратную связь.
     * @param enabled true — включить вибрацию при переключении.
     */
    void setHapticFeedbackEnabled(bool enabled);

    /**
     * @brief Возвращает признак включения тактильной обратной связи.
     * @return true, если вибрация включена, иначе false.
     */
    bool isHapticFeedbackEnabled() const { return m_hapticEnabled; }

    /**
     * @brief Включает или отключает вибрацию при перетаскивании.
     * @param enabled true — вибрировать при начале и пороге перетаскивания.
     * @note Действует только при включённой общей тактильной обратной связи.
     */
    void setDragHapticEnabled(bool enabled);

    /**
     * @brief Возвращает признак включения вибрации при перетаскивании.
     * @return true, если вибрация при перетаскивании включена, иначе false.
     */
    bool isDragHapticEnabled() const { return m_dragHapticEnabled; }

    /**
     * @brief Возвращает рекомендуемый размер виджета.
     * @return Размер 60×32 пикселя.
     */
    QSize sizeHint() const override { return QSize(60, 32); }

    /**
     * @brief Возвращает минимальный допустимый размер виджета.
     * @return Минимальный размер 50×26 пикселей.
     */
    QSize minimumSizeHint() const override { return QSize(50, 26); }

    /** @brief Признак доступности перетаскивания. */
    Q_PROPERTY(bool draggable READ isDraggable)

    /** @brief Признак точного режима позиционирования. */
    Q_PROPERTY(bool preciseMode READ isPreciseMode)

    /** @brief Текущая позиция ручки (синоним свойства handlePos). */
    Q_PROPERTY(int currentHandlePosition READ handlePos)

signals:
    /**
     * @brief Испускается при изменении состояния переключателя.
     * @param checked Новое состояние: true — включено, false — выключено.
     */
    void toggled(bool checked);

    /**
     * @brief Испускается при клике пользователя по переключателю.
     * @param checked Состояние после клика.
     */
    void clicked(bool checked = false);

    /**
     * @brief Испускается в начале анимации переключения.
     */
    void animationStarted();

    /**
     * @brief Испускается по завершении анимации переключения.
     */
    void animationFinished();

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

    /**
     * @brief Испускается при изменении формы переключателя.
     * @param shape Новая форма переключателя.
     */
    void shapeChanged(Shape shape);

protected:
    /**
     * @brief Отрисовывает дорожку, метки и ручку переключателя.
     * @param event Событие перерисовки.
     */
    void paintEvent(QPaintEvent *event) override;

    /**
     * @brief Обрабатывает нажатие кнопки мыши.
     * @param event Событие нажатия.
     * @details В зависимости от режима запускает перетаскивание либо
     *          переключает состояние по клику.
     */
    void mousePressEvent(QMouseEvent *event) override;

    /**
     * @brief Обрабатывает перемещение указателя мыши.
     * @param event Событие перемещения.
     * @details Перемещает ручку и испускает сигналы перетаскивания, если
     *          перетаскивание активно.
     */
    void mouseMoveEvent(QMouseEvent *event) override;

    /**
     * @brief Обрабатывает отпускание кнопки мыши.
     * @param event Событие отпускания.
     * @details Завершает перетаскивание, при необходимости выполняет снаппинг
     *          и испускает сигнал dragEnded.
     */
    void mouseReleaseEvent(QMouseEvent *event) override;

    /**
     * @brief Обрабатывает показ виджета.
     * @param event Событие показа.
     * @details Пересчитывает границы позиции ручки, так как в конструкторе
     *          размер виджета ещё может быть неактуален.
     */
    void showEvent(QShowEvent *event) override;

    /**
     * @brief Обрабатывает наведение указателя на виджет.
     * @param event Событие входа указателя.
     */
    void enterEvent(QEvent *event) override;

    /**
     * @brief Обрабатывает уход указателя с виджета.
     * @param event Событие выхода указателя.
     */
    void leaveEvent(QEvent *event) override;

    /**
     * @brief Обрабатывает изменение размера виджета.
     * @param event Событие изменения размера.
     */
    void resizeEvent(QResizeEvent *event) override;

    /**
     * @brief Возвращает текущую позицию ручки.
     * @return Позиция ручки по горизонтали в пикселях.
     */
    qreal handlePos() const { return m_handlePos; }

    /**
     * @brief Задаёт позицию ручки.
     * @param pos Новая позиция ручки по горизонтали в пикселях.
     */
    void setHandlePos(qreal pos);

    /**
     * @brief Возвращает прозрачность активного цвета дорожки.
     * @return Значение прозрачности от 0.0 до 1.0.
     */
    qreal opacity() const { return m_opacity; }

    /**
     * @brief Задаёт прозрачность активного цвета дорожки.
     * @param opacity Новое значение прозрачности от 0.0 до 1.0.
     */
    void setOpacity(qreal opacity);

    /**
     * @brief Пересчитывает допустимые границы позиции ручки.
     */
    void updateHandleBounds();

    /**
     * @brief Проверяет, находится ли точка над ручкой.
     * @param point Точка в координатах виджета.
     * @return true, если точка попадает в область ручки.
     */
    bool isPointOverHandle(const QPoint &point) const;

    /**
     * @brief Притягивает ручку к ближайшему состоянию.
     * @return true, если снаппинг сработал.
     */
    bool snapToNearestState();

private slots:
    /**
     * @brief Обрабатывает завершение группы анимаций.
     */
    void onAnimationFinished();

private:
    /// Создаёт и настраивает группу анимаций.
    void setupAnimations();

    /// Возвращает ручку к позиции текущего состояния с анимацией.
    void settleHandle();

    /// Обновляет форму курсора в соответствии с режимом перетаскивания.
    void updateCursorForDragMode();

    /// Воспроизводит звук указанного типа ("click", "dragStart", "dragEnd").
    void playSound(const QString &type);

    /// Запускает тактильную обратную связь (вибрацию или визуальный отклик).
    void triggerHapticFeedback(bool isDrag = false);

    /// Возвращает прямоугольник ручки в координатах виджета.
    QRectF getHandleRect() const;

    /// Вычисляет целевую позицию ручки для заданного состояния.
    qreal calculateTargetPosition(bool checked) const;

    bool m_checked;                 ///< Текущее состояние переключателя.
    bool m_hovered;                 ///< Указатель наведён на виджет.
    bool m_dragging;                ///< Выполняется перетаскивание ручки.
    bool m_showLabels;              ///< Отображать текстовые метки ON/OFF.
    bool m_soundEnabled;            ///< Звуковые эффекты включены.
    bool m_hapticEnabled;           ///< Тактильная обратная связь включена.
    bool m_dragHapticEnabled;       ///< Вибрация при перетаскивании включена.
    bool m_snapEnabled;             ///< Снаппинг ручки к краям включён.

    DragMode m_dragMode;            ///< Активный режим перетаскивания (duplicated for Q_PROPERTY).
    int m_dragThreshold;            ///< Порог для активации переключения (duplicated for Q_PROPERTY).
    int m_snapThreshold;            ///< Порог для снаппинга (duplicated for Q_PROPERTY).
    Shape m_shape;                  ///< Форма переключателя (Pill — круглый, Square — квадратный).

    qreal m_handlePos;              ///< Текущая позиция ручки по горизонтали.
    qreal m_opacity;                ///< Прозрачность активного цвета дорожки.
    qreal m_dragStartX;             ///< X-координата начала перетаскивания.
    qreal m_dragStartPos;           ///< Позиция ручки в начале перетаскивания.
    qreal m_minHandlePos;           ///< Минимальная допустимая позиция ручки.
    qreal m_maxHandlePos;           ///< Максимальная допустимая позиция ручки.

    QColor m_trackColorOn;          ///< Цвет дорожки во включённом состоянии.
    QColor m_trackColorOff;         ///< Цвет дорожки в выключенном состоянии.
    QColor m_handleColor;           ///< Цвет ручки переключателя.

    QString m_onText;               ///< Текст метки включённого состояния.
    QString m_offText;              ///< Текст метки выключенного состояния.
    QFont m_labelFont;              ///< Шрифт текстовых меток ON/OFF.

    QParallelAnimationGroup *m_animationGroup;  ///< Группа анимаций переключения.
    QPropertyAnimation *m_handleAnimation;      ///< Анимация позиции ручки.
    QPropertyAnimation *m_opacityAnimation;     ///< Анимация прозрачности дорожки.

    QSoundEffect *m_clickSound;            ///< Звук клика переключения.
    QSoundEffect *m_dragStartSound;        ///< Звук начала перетаскивания.
    QSoundEffect *m_dragEndSound;          ///< Звук окончания перетаскивания.
    float m_soundVolume;                   ///< Громкость звуковых эффектов.

    SwitchDragHandler *m_dragHandler;      ///< Обработчик логики Drag & Drop.

    static constexpr int HANDLE_MARGIN = 4;   ///< Отступ ручки от края дорожки.
    static constexpr int HANDLE_SIZE = 28;    ///< Диаметр ручки в пикселях.
    static constexpr int TRACK_HEIGHT = 32;   ///< Высота дорожки в пикселях.
};

#endif // #ifndef __ADVANCED_SWITCH_H__
