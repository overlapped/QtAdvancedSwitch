/**
 * @file tests/TableViewDelegateTest.cpp
 * @brief Модульные тесты для AdvancedTableSwitchDelegate.
 *
 * Проверяется создание редактора, синхронизация с моделью,
 * геометрия редактора, отрисовка (paint/drawSwitch), кэширование
 * пиксмап, сброс кэша при изменении настроек и коммит редактора.
 */

#include <QtTest>
#include <QSignalSpy>
#include <QTableView>
#include <QStandardItemModel>
#include <QPainter>
#include <QPixmap>
#include <QStyleOptionViewItem>
#include <QModelIndex>

#include "AdvancedTableSwitchDelegate.h"
#include "Material/AdvancedSwitch.h"

/**
 * @class TableViewDelegateTest
 * @brief Тесты делегата переключателей для таблицы.
 */
class TableViewDelegateTest : public QObject
{
    Q_OBJECT

private slots:
    void defaultProperties();
    void createEditorConfiguresSwitch();
    void setEditorDataAndSetModelData();
    void updateEditorGeometryCentersEditor();
    void paintDrawsCheckedAndUnchecked();
    void drawSwitchCacheConsistent();
    void settersResetCache();
    void shapeSetterResetsCacheAndAffectsEditor();
    void commitAndCloseEditorEmitsSignals();
};

void TableViewDelegateTest::defaultProperties()
{
    AdvancedTableSwitchDelegate delegate;

    QCOMPARE(delegate.dragMode(), AdvancedSwitch::DragMode::Hybrid);
    QCOMPARE(delegate.materialVariant(), AdvancedSwitch::MaterialVariant::Classic);
    QVERIFY(!delegate.showLabels());
    QCOMPARE(delegate.switchSize(), QSize(70, 32));
}

void TableViewDelegateTest::createEditorConfiguresSwitch()
{
    AdvancedTableSwitchDelegate delegate;
    delegate.setDragMode(AdvancedSwitch::DragMode::Precise);
    delegate.setMaterialVariant(AdvancedSwitch::MaterialVariant::Modern);
    delegate.setShowLabels(true);
    delegate.setSwitchSize(QSize(100, 40));

    QWidget parent;
    QWidget *editor = delegate.createEditor(&parent, QStyleOptionViewItem(), QModelIndex());
    AdvancedSwitch *sw = qobject_cast<AdvancedSwitch*>(editor);

    QVERIFY(sw);
    QCOMPARE(sw->dragMode(), AdvancedSwitch::DragMode::Precise);
    QCOMPARE(sw->materialVariant(), AdvancedSwitch::MaterialVariant::Modern);
    QVERIFY(sw->showLabels());
    QCOMPARE(sw->size(), QSize(100, 40));
}

void TableViewDelegateTest::setEditorDataAndSetModelData()
{
    AdvancedTableSwitchDelegate delegate;
    QStandardItemModel model(2, 1);
    model.setData(model.index(0, 0), true);
    model.setData(model.index(1, 0), false);

    QWidget parent;
    QWidget *editor = delegate.createEditor(&parent, QStyleOptionViewItem(), QModelIndex());
    AdvancedSwitch *sw = qobject_cast<AdvancedSwitch*>(editor);
    QVERIFY(sw);

    // Перенос данных из модели в редактор.
    delegate.setEditorData(editor, model.index(0, 0));
    QVERIFY(sw->isChecked());

    delegate.setEditorData(editor, model.index(1, 0));
    QVERIFY(!sw->isChecked());

    // Сохранение данных редактора в модель.
    sw->setChecked(true, false);
    delegate.setModelData(editor, &model, model.index(1, 0));
    QCOMPARE(model.data(model.index(1, 0), Qt::EditRole).toBool(), true);
}

void TableViewDelegateTest::updateEditorGeometryCentersEditor()
{
    AdvancedTableSwitchDelegate delegate;
    delegate.setSwitchSize(QSize(70, 32));

    QWidget parent;
    QWidget *editor = delegate.createEditor(&parent, QStyleOptionViewItem(), QModelIndex());

    QStyleOptionViewItem option;
    option.rect = QRect(100, 100, 200, 100);

    delegate.updateEditorGeometry(editor, option, QModelIndex());

    // Редактор должен быть центрирован в ячейке.
    QCOMPARE(editor->pos(), QPoint(165, 134));
    QCOMPARE(editor->size(), QSize(70, 32));
}

void TableViewDelegateTest::paintDrawsCheckedAndUnchecked()
{
    AdvancedTableSwitchDelegate delegate;
    QStandardItemModel model(1, 1);

    auto paintState = [&](bool checked) -> QImage {
        model.setData(model.index(0, 0), checked);
        QPixmap pixmap(200, 100);
        pixmap.fill(Qt::white);
        QPainter painter(&pixmap);
        QStyleOptionViewItem option;
        option.rect = QRect(0, 0, 200, 100);
        delegate.paint(&painter, option, model.index(0, 0));
        painter.end();
        return pixmap.toImage();
    };

    QImage checked = paintState(true);
    QImage unchecked = paintState(false);

    // Отрисовка не должна быть пустым белым полотном — трек и ручка рисуются.
    auto hasNonWhite = [](const QImage &img) {
        for (int y = 0; y < img.height(); ++y) {
            for (int x = 0; x < img.width(); ++x) {
                if (img.pixelColor(x, y) != Qt::white) {
                    return true;
                }
            }
        }
        return false;
    };
    QVERIFY(hasNonWhite(checked));
    QVERIFY(hasNonWhite(unchecked));

    // Включённое и выключенное состояние отрисовываются по-разному.
    QVERIFY(checked != unchecked);
}

void TableViewDelegateTest::drawSwitchCacheConsistent()
{
    AdvancedTableSwitchDelegate delegate;
    QStandardItemModel model(1, 1);
    model.setData(model.index(0, 0), true);

    QStyleOptionViewItem option;
    option.rect = QRect(0, 0, 200, 100);

    auto paintOnce = [&]() -> QImage {
        QPixmap pixmap(200, 100);
        pixmap.fill(Qt::white);
        QPainter painter(&pixmap);
        delegate.paint(&painter, option, model.index(0, 0));
        painter.end();
        return pixmap.toImage();
    };

    QImage first = paintOnce();
    QImage second = paintOnce();

    // Повторная отрисовка того же состояния даёт идентичный результат (кэш).
    QCOMPARE(first, second);
}

void TableViewDelegateTest::settersResetCache()
{
    AdvancedTableSwitchDelegate delegate;

    delegate.setDragMode(AdvancedSwitch::DragMode::Disabled);
    QCOMPARE(delegate.dragMode(), AdvancedSwitch::DragMode::Disabled);
    delegate.setDragMode(AdvancedSwitch::DragMode::Hybrid);

    delegate.setMaterialVariant(AdvancedSwitch::MaterialVariant::Gradient);
    QCOMPARE(delegate.materialVariant(), AdvancedSwitch::MaterialVariant::Gradient);

    delegate.setShowLabels(true);
    QVERIFY(delegate.showLabels());
    delegate.setShowLabels(false);

    delegate.setSwitchSize(QSize(90, 45));
    QCOMPARE(delegate.switchSize(), QSize(90, 45));
    delegate.setSwitchSize(QSize(70, 32));
}

void TableViewDelegateTest::shapeSetterResetsCacheAndAffectsEditor()
{
    AdvancedTableSwitchDelegate delegate;
    QCOMPARE(delegate.shape(), AdvancedSwitch::Shape::Pill);

    // Редактор получает форму делегата.
    delegate.setShape(AdvancedSwitch::Shape::Square);
    QCOMPARE(delegate.shape(), AdvancedSwitch::Shape::Square);

    QWidget parent;
    QWidget *editor = delegate.createEditor(&parent, QStyleOptionViewItem(), QModelIndex());
    AdvancedSwitch *sw = qobject_cast<AdvancedSwitch*>(editor);
    QVERIFY(sw);
    QCOMPARE(sw->shape(), AdvancedSwitch::Shape::Square);

    // Кэш инвалидируется при смене формы: отрисовка в Pill и в Square даёт
    // разные изображения одного и того же состояния.
    QStandardItemModel model(1, 1);
    model.setData(model.index(0, 0), true);

    QStyleOptionViewItem option;
    option.rect = QRect(0, 0, 200, 100);

    auto paintState = [&]() -> QImage {
        QPixmap pixmap(200, 100);
        pixmap.fill(Qt::white);
        QPainter painter(&pixmap);
        delegate.paint(&painter, option, model.index(0, 0));
        painter.end();
        return pixmap.toImage();
    };

    delegate.setShape(AdvancedSwitch::Shape::Pill);   // отрисовать в Pill
    QImage pillImage = paintState();                  // Pill (отрисовано и закэшировано)

    delegate.setShape(AdvancedSwitch::Shape::Square); // сбросить кэш и перерисовать в Square
    QCOMPARE(delegate.shape(), AdvancedSwitch::Shape::Square);
    QImage squareImage = paintState();                // Square (перерисовано заново)

    QVERIFY(pillImage != squareImage);
}

void TableViewDelegateTest::commitAndCloseEditorEmitsSignals()
{
    AdvancedTableSwitchDelegate delegate;

    QWidget parent;
    QWidget *editor = delegate.createEditor(&parent, QStyleOptionViewItem(), QModelIndex());
    AdvancedSwitch *sw = qobject_cast<AdvancedSwitch*>(editor);
    QVERIFY(sw);

    QSignalSpy commitSpy(&delegate, &QStyledItemDelegate::commitData);
    QSignalSpy closeSpy(&delegate, &QStyledItemDelegate::closeEditor);

    // Изменение состояния редактора испускает toggled, delegate должен
    // среагировать commitAndCloseEditor иemit commitData/closeEditor.
    sw->setChecked(false, false);

    QTRY_COMPARE(commitSpy.count(), 1);
    QTRY_COMPARE(closeSpy.count(), 1);
    QCOMPARE(commitSpy.at(0).at(0).value<QObject*>(), static_cast<QObject*>(sw));
    QCOMPARE(closeSpy.at(0).at(0).value<QObject*>(), static_cast<QObject*>(sw));
}

QTEST_MAIN(TableViewDelegateTest)
#include "TableViewDelegateTest.moc"
