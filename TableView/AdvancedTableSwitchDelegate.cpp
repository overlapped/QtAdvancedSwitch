/**
 * @file TableView/AdvancedTableSwitchDelegate.cpp
 * @brief Реализация делегата таблицы с переключателями AdvancedSwitch.
 * @details Содержит создание редакторов, синхронизацию данных модели,
 *          отрисовку переключателей и кэширование изображений.
 */

#include "AdvancedTableSwitchDelegate.h"
#include "MaterialColorConstants.hpp"
#include <QApplication>
#include <QPainter>
#include <QDebug>

/**
 * @brief Создаёт делегат переключателей.
 */
AdvancedTableSwitchDelegate::AdvancedTableSwitchDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
    , m_dragMode(AdvancedSwitch::DragMode::Hybrid)
    , m_materialVariant(AdvancedSwitch::MaterialVariant::Classic)
    , m_shape(AdvancedSwitch::Shape::Pill)
    , m_showLabels(false)
    , m_switchSize(70, 32)
{
}

/**
 * @brief Задаёт режим перетаскивания переключателей.
 */
void AdvancedTableSwitchDelegate::setDragMode(AdvancedSwitch::DragMode mode)
{
    m_dragMode = mode;
}

/**
 * @brief Задаёт вариант оформления переключателей.
 */
void AdvancedTableSwitchDelegate::setMaterialVariant(AdvancedSwitch::MaterialVariant variant)
{
    m_materialVariant = variant;
    // Оформление влияет на отрисовку — сбрасываем кэш
    m_cachedPixmaps.clear();
}

/**
 * @brief Включает или отключает отображение текстовых меток.
 */
void AdvancedTableSwitchDelegate::setShowLabels(bool show)
{
    m_showLabels = show;
    // Наличие текстовых меток влияет на отрисовку — сбрасываем кэш
    m_cachedPixmaps.clear();
}

/**
 * @brief Задаёт размер переключателей.
 */
void AdvancedTableSwitchDelegate::setSwitchSize(const QSize &size)
{
    m_switchSize = size;
    // Очищаем кэш при изменении размера
    m_cachedPixmaps.clear();
}

void AdvancedTableSwitchDelegate::setShape(AdvancedSwitch::Shape shape)
{
    m_shape = shape;
    // Форма влияет на отрисовку — инвалидируем кэш пиксмап
    m_cachedPixmaps.clear();
}

/**
 * @brief Формирует ключ кэша с учётом состояния и devicePixelRatio.
 * @param checked Состояние переключателя.
 * @param devicePixelRatio Коэффициент масштабирования устройства вывода.
 * @return Строка-ключ для QHash.
 */
QString AdvancedTableSwitchDelegate::cacheKey(bool checked, qreal devicePixelRatio) const
{
    return QString("%1:%2").arg(checked ? 1 : 0).arg(devicePixelRatio, 0, 'f', 3);
}

/**
 * @brief Создаёт редактор-переключатель для ячейки.
 */
QWidget *AdvancedTableSwitchDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                                                   const QModelIndex &index) const
{
    Q_UNUSED(option)
    Q_UNUSED(index)
    
    AdvancedSwitch *switchBtn = new AdvancedSwitch(parent);
    switchBtn->setFixedSize(m_switchSize);
    switchBtn->setDragMode(m_dragMode);
    switchBtn->setMaterialVariant(m_materialVariant);
    switchBtn->setShape(m_shape);
    switchBtn->setShowLabels(m_showLabels);
    
    connect(switchBtn, &AdvancedSwitch::toggled, 
            this, &AdvancedTableSwitchDelegate::commitAndCloseEditor);
    
    m_editors.insert(switchBtn, switchBtn);
    
    return switchBtn;
}

/**
 * @brief Переносит данные из модели в редактор.
 */
void AdvancedTableSwitchDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    AdvancedSwitch *switchBtn = qobject_cast<AdvancedSwitch*>(editor);
    if (switchBtn) {
        bool value = index.data(Qt::EditRole).toBool();
        switchBtn->setChecked(value, false);
    }
}

/**
 * @brief Сохраняет данные редактора в модель.
 */
void AdvancedTableSwitchDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                              const QModelIndex &index) const
{
    AdvancedSwitch *switchBtn = qobject_cast<AdvancedSwitch*>(editor);
    if (switchBtn) {
        model->setData(index, switchBtn->isChecked(), Qt::EditRole);
    }
}

/**
 * @brief Обновляет геометрию редактора в ячейке.
 */
void AdvancedTableSwitchDelegate::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                                                      const QModelIndex &index) const
{
    Q_UNUSED(index)
    
    QRect rect = option.rect;
    int x = rect.x() + (rect.width() - editor->width()) / 2;
    int y = rect.y() + (rect.height() - editor->height()) / 2;
    editor->setGeometry(x, y, editor->width(), editor->height());
}

/**
 * @brief Отрисовывает переключатель в заданном состоянии в pixmap.
 * @param checked Состояние переключателя: true — включён, false — выключен.
 * @param devicePixelRatio Коэффициент масштабирования устройства вывода.
 * @return Готовое изображение переключателя.
 */
QPixmap AdvancedTableSwitchDelegate::drawSwitch(bool checked, qreal devicePixelRatio) const
{
    // Рисуем в физических пикселях, чтобы переключатель оставался чётким на HiDPI-экранах.
    // QPainter учитывает devicePixelRatio pixmap, поэтому дальнейшие координаты — логические.
    const QSize pixmapSize(qRound(m_switchSize.width() * devicePixelRatio),
                           qRound(m_switchSize.height() * devicePixelRatio));
    QPixmap pixmap(pixmapSize);
    pixmap.setDevicePixelRatio(devicePixelRatio);
    pixmap.fill(Qt::transparent);
    
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Рисуем трек
    QRect trackRect(0, 0, m_switchSize.width(), m_switchSize.height());
    QColor trackColor;
    
    if (checked) {
        switch (m_materialVariant) {
            case AdvancedSwitch::MaterialVariant::Classic:
                trackColor = MaterialColorConstants::ClassicAccent;
                break;
            case AdvancedSwitch::MaterialVariant::Modern:
                trackColor = MaterialColorConstants::ModernAccent;
                break;
            case AdvancedSwitch::MaterialVariant::Minimal:
                trackColor = MaterialColorConstants::MinimalAccent;
                break;
            case AdvancedSwitch::MaterialVariant::Gradient:
                trackColor = MaterialColorConstants::GradientAccent;
                break;
        }
    } else {
        trackColor = MaterialColorConstants::ClassicDisabled;
        trackColor.setAlpha(120);
    }
    
    // При Square — прямоугольная дорожка с небольшим скруглением 2.0 px,
    // при Pill — классическая полностью скруглённая дорожка.
    const qreal trackRadius = (m_shape == AdvancedSwitch::Shape::Square) ? 2.0 : trackRect.height() / 2.0;
    painter.setBrush(trackColor);
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(trackRect, trackRadius, trackRadius);
    
    // Рисуем ручку
    int handleSize = m_switchSize.height() - 8;
    int handleMargin = 4;
    int handlePos = checked ? m_switchSize.width() - handleSize - handleMargin : handleMargin;
    int handleY = (m_switchSize.height() - handleSize) / 2;
    const bool squareHandle = (m_shape == AdvancedSwitch::Shape::Square);
    
    // Добавляем градиент для ручки
    QRadialGradient gradient(handlePos + handleSize/2, handleY + handleSize/2, handleSize/2);
    gradient.setColorAt(0, QColor(255, 255, 255));
    gradient.setColorAt(0.7, QColor(255, 255, 255));
    gradient.setColorAt(1, QColor(240, 240, 240));
    
    painter.setBrush(gradient);
    painter.setPen(QPen(QColor(0, 0, 0, 40), 1.5));
    if (squareHandle) {
        painter.drawRoundedRect(handlePos, handleY, handleSize, handleSize, 2.0, 2.0);
    } else {
        painter.drawEllipse(handlePos, handleY, handleSize, handleSize);
    }
    
    // Добавляем блик
    QRectF innerRect(handlePos + 2, handleY + 2, handleSize - 4, handleSize - 4);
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
    
    // Рисуем иконку внутри ручки
    painter.setPen(QPen(QColor(0, 0, 0, 100), 1.8));
    painter.setBrush(Qt::NoBrush);
    
    QPointF center(handlePos + handleSize/2, handleY + handleSize/2);
    if (checked) {
        // Рисуем галочку
        painter.drawLine(center.x() - 4, center.y(), center.x(), center.y() + 4);
        painter.drawLine(center.x(), center.y() + 4, center.x() + 5, center.y() - 3);
    } else {
        // Рисуем кружок
        painter.drawEllipse(center, 2, 2);
    }
    
    // Добавляем текстовые метки если нужно
    if (m_showLabels) {
        painter.setPen(QPen(QColor(255, 255, 255, 180), 1));
        painter.setFont(QFont("Arial", 8, QFont::Bold));
        
        if (!checked) {
            painter.drawText(QRect(handleSize + handleMargin, 0, 
                                   m_switchSize.width() - handleSize - handleMargin * 2, 
                                   m_switchSize.height()), 
                            Qt::AlignVCenter | Qt::AlignRight, "OFF");
        } else {
            painter.drawText(QRect(handleMargin, 0, 
                                   m_switchSize.width() - handleSize - handleMargin * 2, 
                                   m_switchSize.height()), 
                            Qt::AlignVCenter | Qt::AlignLeft, "ON");
        }
    }
    
    painter.end();
    return pixmap;
}

/**
 * @brief Отрисовывает переключатель в ячейке таблицы.
 * @details Использует кэш изображений с учётом devicePixelRatio.
 */
void AdvancedTableSwitchDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                       const QModelIndex &index) const
{
    // Рисуем фон ячейки
    QStyleOptionViewItem viewOption(option);
    QApplication::style()->drawControl(QStyle::CE_ItemViewItem, &viewOption, painter);
    
    // Получаем значение из модели
    bool checked = index.data(Qt::EditRole).toBool();
    
    // Учитываем devicePixelRatio поверхности отрисовки: на экранах с разным
    // масштабом кэш должен быть перерисован в физических пикселях.
    const QPaintDevice *paintDevice = painter->device();
    const qreal devicePixelRatio = paintDevice
        ? paintDevice->devicePixelRatioF()
        : qApp->devicePixelRatio();

    // Получаем или создаем pixmap для текущего состояния и DPR.
    const QString key = cacheKey(checked, devicePixelRatio);
    QPixmap pixmap = m_cachedPixmaps.value(key);
    if (pixmap.isNull()) {
        pixmap = drawSwitch(checked, devicePixelRatio);
        m_cachedPixmaps[key] = pixmap;
    }
    
    // Центрируем и рисуем pixmap в ячейке; drawPixmap использует
    // логический размер pixmap (физический размер / devicePixelRatio).
    const QSize logicalSize(qRound(pixmap.width() / pixmap.devicePixelRatio()),
                            qRound(pixmap.height() / pixmap.devicePixelRatio()));
    QRect rect = option.rect;
    int x = rect.x() + (rect.width() - logicalSize.width()) / 2;
    int y = rect.y() + (rect.height() - logicalSize.height()) / 2;
    
    painter->drawPixmap(x, y, pixmap);
}

/**
 * @brief Возвращает рекомендуемый размер ячейки.
 */
QSize AdvancedTableSwitchDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(option)
    Q_UNUSED(index)
    return QSize(m_switchSize.width() + 20, m_switchSize.height() + 10);
}

/**
 * @brief Фиксирует данные редактора и закрывает его.
 */
void AdvancedTableSwitchDelegate::commitAndCloseEditor()
{
    AdvancedSwitch *switchBtn = qobject_cast<AdvancedSwitch*>(sender());
    if (switchBtn) {
        emit commitData(switchBtn);
        emit closeEditor(switchBtn);
    }
}
