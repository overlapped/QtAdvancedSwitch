#ifndef ADVANCEDSWITCH_H
#define ADVANCEDSWITCH_H

#include <QWidget>
#include <QFont>
#include <QParallelAnimationGroup>
#include <QPropertyAnimation>
#include <QColor>
#include <QSoundEffect>
#include <QTimer>
#include <QPainter>

/**
 * @file Material/AdvancedSwitch.h
 * @brief Заголовочный файл переключателя AdvancedSwitch в стиле Material Design.
 * @details Содержит объявление класса AdvancedSwitch с вариантами оформления
 *          Material Design, ripple-эффектом и настраиваемой высотой тени.
 */

/**
 * @class AdvancedSwitch
 * @brief Переключатель в стиле Material Design с ripple-эффектом.
 * @details Расширяет возможности базового переключателя: поддерживает четыре
 *          варианта оформления (@ref MaterialVariant), анимацию ripple при
 *          нажатии, настраиваемую высоту тени (elevation), а также все режимы
 *          перетаскивания (@ref DragMode), звуки и тактильную обратную связь.
 * @note Класс имеет то же имя, что и базовый AdvancedSwitch из корневого
 *       каталога проекта, но является самостоятельной реализацией.
 */
class AdvancedSwitch : public QWidget {
    Q_OBJECT

    /** @brief Позиция ручки по горизонтали в пикселях.
     *  @details Изменяется анимацией при переключении состояния и напрямую
     *           при перетаскивании ручки пользователем. */
    Q_PROPERTY(qreal handlePos READ handlePos WRITE setHandlePos)

    /** @brief Прозрачность активного цвета дорожки.
     *  @details Плавно изменяется от 0.0 (выключено) до 1.0 (включено)
     *           синхронно с перемещением ручки. */
    Q_PROPERTY(qreal opacity READ opacity WRITE setOpacity)

    /** @brief Текущее состояние переключателя.
     *  @details true — включён, false — выключен. При изменении испускается
     *           сигнал @ref toggled. */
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

    /** @brief Вариант оформления Material Design. */
    Q_PROPERTY(MaterialVariant materialVariant READ materialVariant WRITE setMaterialVariant)

    /** @brief Признак включения ripple-эффекта. */
    Q_PROPERTY(bool rippleEffect READ rippleEffect WRITE setRippleEffect)

    /** @brief Высота тени (elevation) в диапазоне от 0 до 24. */
    Q_PROPERTY(int elevation READ elevation WRITE setElevation)

    /** @brief Текущий радиус ripple-эффекта в пикселях.
     *  @details Используется QPropertyAnimation для анимации раскрытия круга. */
    Q_PROPERTY(qreal rippleRadius READ rippleRadius WRITE setRippleRadius)

    /** @brief Текущая прозрачность ripple-эффекта.
     *  @details Используется QPropertyAnimation для анимации затухания. */
    Q_PROPERTY(qreal rippleOpacity READ rippleOpacity WRITE setRippleOpacity)

public:
    /**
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
     * @brief Варианты оформления переключателя в стиле Material Design.
     */
    enum class MaterialVariant {
        Classic,            ///< Классический Material: синяя включённая дорожка.
        Modern,             ///< Современный: зелёная дорожка и светлый фон.
        Minimal,            ///< Минималистичный: полупрозрачная дорожка без скруглений.
        Gradient            ///< Градиентная дорожка с плавным переходом цвета.
    };
    Q_ENUM(MaterialVariant)

    /**
     * @brief Создаёт переключатель в стиле Material Design.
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
     * @note Если перетаскивание активно (m_dragging == true), состояние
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
    void setDragThreshold(int threshold);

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
    void setSnapThreshold(int threshold);

    /**
     * @brief Возвращает порог снаппинга.
     * @return Порог снаппинга в пикселях.
     */
    int snapThreshold() const { return m_snapThreshold; }

    /**
     * @brief Возвращает текущий вариант оформления.
     * @return Активный вариант Material Design.
     */
    MaterialVariant materialVariant() const { return m_materialVariant; }

    /**
     * @brief Задаёт вариант оформления Material Design.
     * @param variant Новый вариант оформления.
     * @details Обновляет цвета дорожки и ручки в соответствии с выбранным
     *          вариантом и перерисовывает виджет.
     */
    void setMaterialVariant(MaterialVariant variant);

    /**
     * @brief Возвращает признак включения ripple-эффекта.
     * @return true, если ripple-эффект включён, иначе false.
     */
    bool rippleEffect() const { return m_rippleEnabled; }

    /**
     * @brief Включает или отключает ripple-эффект.
     * @param enabled true — показывать анимацию ripple при нажатии.
     */
    void setRippleEffect(bool enabled);

    /**
     * @brief Возвращает высоту тени.
     * @return Высота тени (elevation) в диапазоне от 0 до 24.
     */
    int elevation() const { return m_elevation; }

    /**
     * @brief Задаёт высоту тени.
     * @param elevation Высота тени от 0 до 24 (значение ограничивается).
     */
    void setElevation(int elevation);

    /**
     * @brief Задаёт акцентный цвет Material Design.
     * @param color Новый акцентный цвет.
     * @details Применяется к дорожке включённого состояния в варианте
     *          MaterialVariant::Classic.
     */
    void setMaterialAccentColor(const QColor &color);

    /**
     * @brief Задаёт цвет неактивного состояния Material Design.
     * @param color Новый цвет для выключенного состояния.
     * @details Применяется в варианте MaterialVariant::Classic.
     */
    void setMaterialDisabledColor(const QColor &color);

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
     * @brief Возвращает текущий радиус ripple-эффекта.
     * @return Радиус в пикселях.
     */
    qreal rippleRadius() const { return m_rippleRadius; }

    /**
     * @brief Задаёт радиус ripple-эффекта.
     * @param radius Новый радиус в пикселях.
     */
    void setRippleRadius(qreal radius);

    /**
     * @brief Возвращает текущую прозрачность ripple-эффекта.
     * @return Прозрачность в диапазоне от 0.0 до 1.0.
     */
    qreal rippleOpacity() const { return m_rippleOpacity; }

    /**
     * @brief Задаёт прозрачность ripple-эффекта.
     * @param opacity Новое значение прозрачности.
     */
    void setRippleOpacity(qreal opacity);

    /**
     * @brief Возвращает рекомендуемый размер виджета.
     * @return Размер 70×36 пикселей.
     */
    QSize sizeHint() const override { return QSize(70, 36); }

    /**
     * @brief Возвращает минимальный допустимый размер виджета.
     * @return Минимальный размер 50×26 пикселей.
     */
    QSize minimumSizeHint() const override { return QSize(50, 26); }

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

    /**
     * @brief Испускается при запуске ripple-анимации.
     */
    void rippleStarted();

    /**
     * @brief Испускается по завершении ripple-анимации.
     */
    void rippleFinished();

protected:
    /**
     * @brief Отрисовывает дорожку, ripple-эффект, метки и ручку.
     * @param event Событие перерисовки.
     */
    void paintEvent(QPaintEvent *event) override;

    /**
     * @brief Обрабатывает нажатие кнопки мыши.
     * @param event Событие нажатия.
     * @details Запускает ripple-эффект и в зависимости от режима начинает
     *          перетаскивание либо переключает состояние по клику.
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
     * @brief Обрабатывает завершение группы анимаций переключения.
     */
    void onAnimationFinished();

    /**
     * @brief Обрабатывает завершение анимации расширения ripple.
     * @details Запускает анимацию затухания ripple-эффекта.
     */
    void onRippleAnimationFinished();

    /**
     * @brief Обрабатывает завершение анимации затухания ripple.
     * @details Сбрасывает состояние ripple и испускает сигнал rippleFinished.
     */
    void onRippleFadeFinished();

private:
    /// Создаёт и настраивает группу анимаций переключения.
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

    /// Обновляет цвета элементов в соответствии с вариантом оформления.
    void updateMaterialColors();

    /// Запускает ripple-анимацию из указанной точки.
    void startRippleEffect(const QPoint &pos);

    /// Обновляет параметры тени в соответствии с высотой elevation.
    void updateElevation();

    // Методы отрисовки Material Design
    /// Отрисовывает классическую дорожку Material Design.
    void paintClassicMaterialTrack(QPainter &painter, const QRect &rect);

    /// Отрисовывает современную дорожку Material Design с градиентом.
    void paintModernMaterialTrack(QPainter &painter, const QRect &rect);

    /// Отрисовывает минималистичную дорожку Material Design.
    void paintMinimalMaterialTrack(QPainter &painter, const QRect &rect);

    /// Отрисовывает градиентную дорожку Material Design.
    void paintGradientMaterialTrack(QPainter &painter, const QRect &rect);

    /// Отрисовывает ручку переключателя в стиле Material Design.
    void paintMaterialHandle(QPainter &painter);

    // Состояния
    bool m_checked;                 ///< Текущее состояние переключателя.
    bool m_hovered;                 ///< Указатель наведён на виджет.
    bool m_dragging;                ///< Выполняется перетаскивание ручки.
    bool m_showLabels;              ///< Отображать текстовые метки ON/OFF.
    bool m_soundEnabled;            ///< Звуковые эффекты включены.
    bool m_hapticEnabled;           ///< Тактильная обратная связь включена.
    bool m_dragHapticEnabled;       ///< Вибрация при перетаскивании включена.
    bool m_snapEnabled;             ///< Снаппинг ручки к краям включён.
    bool m_rippleEnabled;           ///< Ripple-эффект включён.
    bool m_rippleActive;            ///< Ripple-анимация выполняется.

    // Drag & Drop настройки
    DragMode m_dragMode;            ///< Активный режим перетаскивания.
    int m_dragThreshold;            ///< Порог для активации переключения.
    int m_snapThreshold;            ///< Порог для снаппинга.
    Shape m_shape;                  ///< Форма переключателя (Pill — круглый, Square — квадратный).
    bool m_dragThresholdReached;    ///< Порог перетаскивания уже превышен.
    bool m_dragStartedEmitted;      ///< Сигнал dragStarted уже испущен.

    // Material Design параметры
    MaterialVariant m_materialVariant;  ///< Активный вариант оформления.
    int m_elevation;                    ///< Высота тени (elevation).
    QColor m_materialAccent;            ///< Акцентный цвет Material Design.
    QColor m_materialDisabled;          ///< Цвет неактивного состояния.

    // Позиции
    qreal m_handlePos;              ///< Текущая позиция ручки по горизонтали.
    qreal m_opacity;                ///< Прозрачность активного цвета дорожки.
    qreal m_dragStartX;             ///< X-координата начала перетаскивания.
    qreal m_dragStartPos;           ///< Позиция ручки в начале перетаскивания.
    qreal m_minHandlePos;           ///< Минимальная допустимая позиция ручки.
    qreal m_maxHandlePos;           ///< Максимальная допустимая позиция ручки.

    // Ripple эффект
    QPointF m_rippleCenter;                     ///< Центр ripple-эффекта.
    qreal m_rippleRadius;                       ///< Текущий радиус ripple-эффекта.
    qreal m_rippleOpacity;                      ///< Текущая прозрачность ripple.
    QPropertyAnimation *m_rippleAnimation;      ///< Анимация расширения ripple.
    QPropertyAnimation *m_rippleFadeAnimation;  ///< Анимация затухания ripple.

    // Цвета
    QColor m_trackColorOn;          ///< Цвет дорожки во включённом состоянии.
    QColor m_trackColorOff;         ///< Цвет дорожки в выключенном состоянии.
    QColor m_handleColor;           ///< Цвет ручки переключателя.

    // Тексты
    QString m_onText;               ///< Текст метки включённого состояния.
    QString m_offText;              ///< Текст метки выключенного состояния.
    QFont m_labelFont;              ///< Шрифт текстовых меток ON/OFF.

    // Анимации
    QParallelAnimationGroup *m_animationGroup;  ///< Группа анимаций переключения.
    QPropertyAnimation *m_handleAnimation;      ///< Анимация позиции ручки.
    QPropertyAnimation *m_opacityAnimation;     ///< Анимация прозрачности дорожки.

    // Звук
    QSoundEffect *m_clickSound;            ///< Звук клика переключения.
    QSoundEffect *m_dragStartSound;        ///< Звук начала перетаскивания.
    QSoundEffect *m_dragEndSound;          ///< Звук окончания перетаскивания.
    float m_soundVolume;                   ///< Громкость звуковых эффектов.

    // Константы
    static constexpr int HANDLE_MARGIN = 4;   ///< Отступ ручки от края дорожки.
    static constexpr int HANDLE_SIZE = 28;    ///< Диаметр ручки в пикселях.
    static constexpr int TRACK_HEIGHT = 32;   ///< Высота дорожки в пикселях.
};

#endif // ADVANCEDSWITCH_H
