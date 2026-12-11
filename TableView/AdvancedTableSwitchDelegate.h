#ifndef ADVANCEDTABLESWITCHDELEGATE_H
#define ADVANCEDTABLESWITCHDELEGATE_H

#include <QStyledItemDelegate>
#include <QHash>
#include <QPointer>
#include <QPixmap>
#include "AdvancedSwitch.h"

class AdvancedTableSwitchDelegate : public QStyledItemDelegate {
    Q_OBJECT
    Q_PROPERTY(AdvancedSwitch::DragMode dragMode READ dragMode WRITE setDragMode)
    Q_PROPERTY(AdvancedSwitch::MaterialVariant materialVariant READ materialVariant WRITE setMaterialVariant)
    Q_PROPERTY(bool showLabels READ showLabels WRITE setShowLabels)
    Q_PROPERTY(QSize switchSize READ switchSize WRITE setSwitchSize)

public:
    explicit AdvancedTableSwitchDelegate(QObject *parent = nullptr);
    
    // Настройки для всех переключателей в таблице
    AdvancedSwitch::DragMode dragMode() const { return m_dragMode; }
    void setDragMode(AdvancedSwitch::DragMode mode);
    
    AdvancedSwitch::MaterialVariant materialVariant() const { return m_materialVariant; }
    void setMaterialVariant(AdvancedSwitch::MaterialVariant variant);
    
    bool showLabels() const { return m_showLabels; }
    void setShowLabels(bool show);
    
    QSize switchSize() const { return m_switchSize; }
    void setSwitchSize(const QSize &size);
    
    // Делегат методы
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                         const QModelIndex &index) const override;
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                     const QModelIndex &index) const override;
    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                             const QModelIndex &index) const override;
    void paint(QPainter *painter, const QStyleOptionViewItem &option,
              const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;

private slots:
    void commitAndCloseEditor();

private:
    QPixmap drawSwitch(bool checked, qreal devicePixelRatio) const;
    
    AdvancedSwitch::DragMode m_dragMode;
    AdvancedSwitch::MaterialVariant m_materialVariant;
    bool m_showLabels;
    QSize m_switchSize;
    // Ключ — только идентификатор редактора (не разыменовывается),
    // значение обёрнуто в QPointer, так как редакторами владеет view.
    mutable QHash<const QWidget*, QPointer<AdvancedSwitch>> m_editors;
    mutable QHash<bool, QPixmap> m_cachedPixmaps;  // Кэш для отрисованных переключателей
};

#endif // ADVANCEDTABLESWITCHDELEGATE_H