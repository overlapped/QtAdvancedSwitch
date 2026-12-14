#ifndef ADVANCEDTABLESWITCHDELEGATE_H
#define ADVANCEDTABLESWITCHDELEGATE_H

#include <QStyledItemDelegate>
#include <QHash>
#include <QPointer>
#include <QPixmap>
#include "AdvancedSwitch.h"

/**
 * @file TableView/AdvancedTableSwitchDelegate.h
 * @brief Заголовочный файл делегата таблицы с переключателями AdvancedSwitch.
 * @details Содержит объявление класса AdvancedTableSwitchDelegate, который
 *          отображает и редактирует логические значения в ячейках таблицы
 *          с помощью виджета AdvancedSwitch.
 */

/**
 * @class AdvancedTableSwitchDelegate
 * @brief Делегат элементов таблицы, отображающий переключатели AdvancedSwitch.
 * @details Заменяет стандартный редактор логических значений на переключатель
 *          в стиле Material Design. Поддерживает кэширование отрисованных
 *          состояний (включено/выключено) с учётом devicePixelRatio, а также
 *          общие настройки для всех переключателей таблицы: режим
 *          перетаскивания, вариант оформления, текстовые метки и размер.
 * @note Класс использует AdvancedSwitch из каталога Material.
 */
class AdvancedTableSwitchDelegate : public QStyledItemDelegate {
    Q_OBJECT

    /** @brief Режим перетаскивания создаваемых переключателей. */
    Q_PROPERTY(AdvancedSwitch::DragMode dragMode READ dragMode WRITE setDragMode)

    /** @brief Вариант оформления создаваемых переключателей. */
    Q_PROPERTY(AdvancedSwitch::MaterialVariant materialVariant READ materialVariant WRITE setMaterialVariant)

    /** @brief Признак отображения текстовых меток ON/OFF. */
    Q_PROPERTY(bool showLabels READ showLabels WRITE setShowLabels)

    /** @brief Размер создаваемых переключателей. */
    Q_PROPERTY(QSize switchSize READ switchSize WRITE setSwitchSize)

    /** @brief Форма переключателей: круглый (Pill) или квадратный/прямоугольный (Square). */
    Q_PROPERTY(AdvancedSwitch::Shape shape READ shape WRITE setShape)

public:
    /**
     * @brief Создаёт делегат переключателей.
     * @param parent Родительский объект (может быть nullptr).
     */
    explicit AdvancedTableSwitchDelegate(QObject *parent = nullptr);
    
    /**
     * @brief Возвращает режим перетаскивания переключателей.
     * @return Активный режим Drag & Drop.
     */
    AdvancedSwitch::DragMode dragMode() const { return m_dragMode; }

    /**
     * @brief Задаёт режим перетаскивания переключателей.
     * @param mode Новый режим Drag & Drop.
     */
    void setDragMode(AdvancedSwitch::DragMode mode);
    
    /**
     * @brief Возвращает вариант оформления переключателей.
     * @return Активный вариант Material Design.
     */
    AdvancedSwitch::MaterialVariant materialVariant() const { return m_materialVariant; }

    /**
     * @brief Задаёт вариант оформления переключателей.
     * @param variant Новый вариант Material Design.
     * @details Сбрасывает кэш отрисованных состояний.
     */
    void setMaterialVariant(AdvancedSwitch::MaterialVariant variant);
    
    /**
     * @brief Возвращает признак отображения текстовых меток.
     * @return true, если метки ON/OFF отображаются, иначе false.
     */
    bool showLabels() const { return m_showLabels; }

    /**
     * @brief Включает или отключает отображение текстовых меток.
     * @param show true — показывать метки ON/OFF, false — скрыть.
     * @details Сбрасывает кэш отрисованных состояний.
     */
    void setShowLabels(bool show);
    
    /**
     * @brief Возвращает размер переключателей.
     * @return Размер переключателя в пикселях.
     */
    QSize switchSize() const { return m_switchSize; }

    /**
     * @brief Задаёт размер переключателей.
     * @param size Новый размер переключателя в пикселях.
     * @details Сбрасывает кэш отрисованных состояний.
     */
    void setSwitchSize(const QSize &size);

    /**
     * @brief Возвращает форму переключателей.
     * @return Текущая форма (Pill — круглый, по умолчанию).
     */
    AdvancedSwitch::Shape shape() const { return m_shape; }

    /**
     * @brief Задаёт форму переключателей.
     * @param shape Новая форма переключателей.
     * @details Форма передаётся создаваемым редакторам, а кэш отрисованных
     *          состояний инвалидируется, так как внешний вид зависит от формы.
     */
    void setShape(AdvancedSwitch::Shape shape);
    
    /**
     * @brief Создаёт редактор-переключатель для ячейки.
     * @param parent Родительский виджет редактора.
     * @param option Параметры отображения элемента.
     * @param index Индекс модели, для которого создаётся редактор.
     * @return Указатель на созданный виджет AdvancedSwitch.
     */
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                         const QModelIndex &index) const override;

    /**
     * @brief Переносит данные из модели в редактор.
     * @param editor Редактор-переключатель.
     * @param index Индекс модели.
     */
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;

    /**
     * @brief Сохраняет данные редактора в модель.
     * @param editor Редактор-переключатель.
     * @param model Модель данных.
     * @param index Индекс модели.
     */
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                     const QModelIndex &index) const override;

    /**
     * @brief Обновляет геометрию редактора в ячейке.
     * @param editor Редактор-переключатель.
     * @param option Параметры отображения элемента.
     * @param index Индекс модели.
     * @details Размещает переключатель по центру ячейки.
     */
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                             const QModelIndex &index) const override;

    /**
     * @brief Отрисовывает переключатель в ячейке таблицы.
     * @param painter Художник для отрисовки.
     * @param option Параметры отображения элемента.
     * @param index Индекс модели.
     */
    void paint(QPainter *painter, const QStyleOptionViewItem &option,
              const QModelIndex &index) const override;

    /**
     * @brief Возвращает рекомендуемый размер ячейки.
     * @param option Параметры отображения элемента.
     * @param index Индекс модели.
     * @return Размер ячейки с учётом размера переключателя и отступов.
     */
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private slots:
    /**
     * @brief Фиксирует данные редактора и закрывает его.
     * @details Испускает сигналы commitData и closeEditor для указанного
     *          переключателя.
     */
    void commitAndCloseEditor();

private:
    /**
     * @brief Отрисовывает переключатель в заданном состоянии в pixmap.
     * @param checked Состояние переключателя: true — включён, false — выключен.
     * @param devicePixelRatio Коэффициент масштабирования устройства вывода.
     * @return Готовое изображение переключателя.
     */
    QPixmap drawSwitch(bool checked, qreal devicePixelRatio) const;
    
    /// Формирует ключ кэша с учётом состояния и devicePixelRatio.
    QString cacheKey(bool checked, qreal devicePixelRatio) const;
    
    AdvancedSwitch::DragMode m_dragMode;                ///< Режим перетаскивания переключателей.
    AdvancedSwitch::MaterialVariant m_materialVariant;  ///< Вариант оформления Material Design.
    AdvancedSwitch::Shape m_shape;                      ///< Форма переключателей (Pill — круглый).
    bool m_showLabels;                                  ///< Отображать текстовые метки ON/OFF.
    QSize m_switchSize;                                 ///< Размер переключателя.
    // Ключ — только идентификатор редактора (не разыменовывается),
    // значение обёрнуто в QPointer, так как редакторами владеет view.
    mutable QHash<const QWidget*, QPointer<AdvancedSwitch>> m_editors;  ///< Созданные редакторы-переключатели.
    mutable QHash<QString, QPixmap> m_cachedPixmaps;  ///< Кэш отрисованных переключателей (ключ — состояние + DPR).
};

#endif // ADVANCEDTABLESWITCHDELEGATE_H
