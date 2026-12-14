/**
 * @file MaterialSwitchTest.cpp
 * @brief Модульные тесты для Material/AdvancedSwitch.
 *
 * Дополнительно к базовому набору проверяется завершение анимации ripple
 * и сигнал rippleFinished.
 */

#include <QtTest>
#include <QSignalSpy>
#include <QWindow>
#include <QColor>
#include <QPixmap>
#include <QImage>

#include "Material/AdvancedSwitch.h"

namespace {

constexpr int WIDGET_WIDTH = 70;
constexpr int WIDGET_HEIGHT = 36;
constexpr int HANDLE_SIZE = 28;
constexpr int HANDLE_MARGIN = 4;
constexpr int MIDDLE_Y = WIDGET_HEIGHT / 2;

constexpr qreal MIN_HANDLE_POS = HANDLE_MARGIN;
constexpr qreal MAX_HANDLE_POS = WIDGET_WIDTH - HANDLE_SIZE - HANDLE_MARGIN;
constexpr qreal MIDDLE_POS = (MIN_HANDLE_POS + MAX_HANDLE_POS) / 2.0;

/// Возвращает текущую позицию ручки через Q_PROPERTY handlePos.
qreal handlePos(const AdvancedSwitch &switchWidget)
{
    return switchWidget.property("handlePos").toReal();
}

/// Центр ручки в координатах виджета.
QPoint handleCenter(const AdvancedSwitch &switchWidget)
{
    return QPoint(qRound(handlePos(switchWidget)) + HANDLE_SIZE / 2, MIDDLE_Y);
}

/**
 * @brief Показывает виджет и возвращает окно для событий QTest уровня QPA.
 *
 * QTest::mouseMove(QWidget*) в Qt 5 использует QCursor::setPos и не работает
 * на offscreen-платформе, поэтому drag-события отправляются через QWindow.
 */
QWindow *showSwitch(AdvancedSwitch &switchWidget)
{
    switchWidget.show();
    if (!QTest::qWaitForWindowExposed(&switchWidget)) {
        return nullptr;
    }
    return switchWidget.window()->windowHandle();
}

/// Переводит координаты виджета в координаты его окна.
QPoint toWindowPos(AdvancedSwitch &switchWidget, const QPoint &widgetPos)
{
    QWindow *window = switchWidget.window()->windowHandle();
    Q_ASSERT(window);
    return window->mapFromGlobal(switchWidget.mapToGlobal(widgetPos));
}

} // namespace

/**
 * @class MaterialSwitchTest
 * @brief Тесты Material-варианта AdvancedSwitch.
 */
class MaterialSwitchTest : public QObject
{
    Q_OBJECT

private slots:
    void initialState();
    void checkedStateHandlePositions();

    void clickTogglesStateAndEmitsSignals();
    void clickOnHandleTogglesStateInHybridMode();
    void toggleAnimationEmitsFinished();

    void instantDragTogglesAtThreshold();
    void instantDragBelowThresholdKeepsState();

    void thresholdDragTogglesAfterThreshold();
    void thresholdDragBelowThresholdReturnsHandle();

    void hybridDragTogglesAcrossMidpoint();
    void hybridDragBelowMidpointReturnsHandle();

    void preciseDragSnapsToOppositeState();
    void preciseDragTooFarFromEdgeReturnsHandle();

    void resizeRecalculatesHandlePosition();

    void rippleAnimationFinishesAfterClick();
    void rippleEffectDisabledDoesNotStart();

    void materialVariantSwitching();
    void elevationAndAccentColors();
    void rippleRadiusOpacitySetters();
    void materialSizeHintMinimumSizeHint();

    void shapeDefaultIsPill();
    void setShapeEmitsShapeChanged();
    void squareShapeRendering();
};

void MaterialSwitchTest::initialState()
{
    AdvancedSwitch switchWidget;

    QVERIFY(switchWidget.isChecked());
    QCOMPARE(switchWidget.width(), WIDGET_WIDTH);
    QCOMPARE(switchWidget.height(), WIDGET_HEIGHT);
    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS);
    QCOMPARE(switchWidget.property("opacity").toReal(), 1.0);
}

void MaterialSwitchTest::checkedStateHandlePositions()
{
    AdvancedSwitch switchWidget;
    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);

    switchWidget.setChecked(false, false);
    QVERIFY(!switchWidget.isChecked());
    QCOMPARE(handlePos(switchWidget), MIN_HANDLE_POS);
    QCOMPARE(switchWidget.property("opacity").toReal(), 0.0);
    QCOMPARE(toggledSpy.count(), 1);
    QCOMPARE(toggledSpy.at(0).at(0).toBool(), false);

    switchWidget.setChecked(true, false);
    QVERIFY(switchWidget.isChecked());
    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS);
    QCOMPARE(toggledSpy.count(), 2);
    QCOMPARE(toggledSpy.at(1).at(0).toBool(), true);
}

void MaterialSwitchTest::clickTogglesStateAndEmitsSignals()
{
    AdvancedSwitch switchWidget;
    switchWidget.setChecked(false, false); // ручка слева, клик справа — вне ручки

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy clickedSpy(&switchWidget, &AdvancedSwitch::clicked);
    QSignalSpy animationStartedSpy(&switchWidget, &AdvancedSwitch::animationStarted);

    QTest::mouseClick(&switchWidget, Qt::LeftButton, Qt::NoModifier,
                      QPoint(WIDGET_WIDTH - 15, MIDDLE_Y));

    QVERIFY(switchWidget.isChecked());
    QCOMPARE(toggledSpy.count(), 1);
    QCOMPARE(clickedSpy.count(), 1);
    QCOMPARE(toggledSpy.at(0).at(0).toBool(), true);
    QCOMPARE(clickedSpy.at(0).at(0).toBool(), true);
    QVERIFY(animationStartedSpy.count() >= 1);
    QTRY_VERIFY(qAbs(handlePos(switchWidget) - MAX_HANDLE_POS) < 0.5);

    // Теперь ручка справа, клик слева снова переключает состояние.
    QTest::mouseClick(&switchWidget, Qt::LeftButton, Qt::NoModifier,
                      QPoint(10, MIDDLE_Y));

    QVERIFY(!switchWidget.isChecked());
    QCOMPARE(toggledSpy.count(), 2);
    QCOMPARE(clickedSpy.count(), 2);
    QCOMPARE(toggledSpy.at(1).at(0).toBool(), false);
    QCOMPARE(clickedSpy.at(1).at(0).toBool(), false);
    QTRY_VERIFY(qAbs(handlePos(switchWidget) - MIN_HANDLE_POS) < 0.5);
}

void MaterialSwitchTest::clickOnHandleTogglesStateInHybridMode()
{
    AdvancedSwitch switchWidget;
    switchWidget.setChecked(false, false);

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy clickedSpy(&switchWidget, &AdvancedSwitch::clicked);

    // Клик без перемещения по ручке: нажатие начинает drag, отпускание — клик.
    QTest::mouseClick(&switchWidget, Qt::LeftButton, Qt::NoModifier,
                      handleCenter(switchWidget));

    QVERIFY(switchWidget.isChecked());
    QCOMPARE(toggledSpy.count(), 1);
    QCOMPARE(clickedSpy.count(), 1);
    QTRY_VERIFY(qAbs(handlePos(switchWidget) - MAX_HANDLE_POS) < 0.5);
}

void MaterialSwitchTest::toggleAnimationEmitsFinished()
{
    AdvancedSwitch switchWidget;

    QSignalSpy startedSpy(&switchWidget, &AdvancedSwitch::animationStarted);
    QSignalSpy finishedSpy(&switchWidget, &AdvancedSwitch::animationFinished);
    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);

    switchWidget.setChecked(false);

    QCOMPARE(toggledSpy.count(), 1);
    QCOMPARE(startedSpy.count(), 1);
    QVERIFY(finishedSpy.wait(2000));
    QCOMPARE(finishedSpy.count(), 1);
    QVERIFY(qAbs(handlePos(switchWidget) - MIN_HANDLE_POS) < 0.5);
}

void MaterialSwitchTest::instantDragTogglesAtThreshold()
{
    AdvancedSwitch switchWidget;
    switchWidget.setChecked(false, false);
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Instant);

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy thresholdSpy(&switchWidget, &AdvancedSwitch::dragThresholdReached);
    QSignalSpy dragEndedSpy(&switchWidget, &AdvancedSwitch::dragEnded);

    QWindow *window = showSwitch(switchWidget);
    QVERIFY(window);

    const QPoint start = toWindowPos(switchWidget, handleCenter(switchWidget));
    const QPoint finish = start + QPoint(22, 0); // delta 22 > dragThreshold (10)

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(window, finish);

    QVERIFY(switchWidget.isChecked());
    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS);
    QCOMPARE(toggledSpy.count(), 1);
    QCOMPARE(thresholdSpy.count(), 1);
    QCOMPARE(dragEndedSpy.count(), 0);

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, finish);

    QCOMPARE(dragEndedSpy.count(), 1);
    QCOMPARE(dragEndedSpy.at(0).at(0).toBool(), true);
    QCOMPARE(dragEndedSpy.at(0).at(1).toBool(), true);
    QVERIFY(switchWidget.isChecked());
}

void MaterialSwitchTest::instantDragBelowThresholdKeepsState()
{
    AdvancedSwitch switchWidget; // checked = true, ручка справа
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Instant);

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy thresholdSpy(&switchWidget, &AdvancedSwitch::dragThresholdReached);
    QSignalSpy dragEndedSpy(&switchWidget, &AdvancedSwitch::dragEnded);

    QWindow *window = showSwitch(switchWidget);
    QVERIFY(window);

    const QPoint start = toWindowPos(switchWidget, handleCenter(switchWidget));
    const QPoint finish = start - QPoint(8, 0); // delta 8 <= dragThreshold (10)

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(window, finish);

    QVERIFY(switchWidget.isChecked());
    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS);
    QCOMPARE(toggledSpy.count(), 0);
    QCOMPARE(thresholdSpy.count(), 0);

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, finish);

    QCOMPARE(dragEndedSpy.count(), 1);
    QCOMPARE(dragEndedSpy.at(0).at(0).toBool(), false);
    QCOMPARE(dragEndedSpy.at(0).at(1).toBool(), true);
    QVERIFY(switchWidget.isChecked());
}

void MaterialSwitchTest::thresholdDragTogglesAfterThreshold()
{
    AdvancedSwitch switchWidget;
    switchWidget.setChecked(false, false);
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Threshold);

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy thresholdSpy(&switchWidget, &AdvancedSwitch::dragThresholdReached);
    QSignalSpy dragEndedSpy(&switchWidget, &AdvancedSwitch::dragEnded);

    QWindow *window = showSwitch(switchWidget);
    QVERIFY(window);

    const QPoint start = toWindowPos(switchWidget, handleCenter(switchWidget));
    const QPoint finish = toWindowPos(switchWidget, QPoint(45, MIDDLE_Y)); // delta 27 > dragThreshold (10)

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(window, finish);

    QVERIFY(!switchWidget.isChecked());
    QCOMPARE(handlePos(switchWidget), MIN_HANDLE_POS + (finish.x() - start.x()));
    QCOMPARE(thresholdSpy.count(), 1);
    QCOMPARE(toggledSpy.count(), 0);

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, finish);

    QVERIFY(switchWidget.isChecked());
    QCOMPARE(toggledSpy.count(), 1);
    QCOMPARE(dragEndedSpy.count(), 1);
    QCOMPARE(dragEndedSpy.at(0).at(0).toBool(), true);
    QCOMPARE(dragEndedSpy.at(0).at(1).toBool(), true);
    QTRY_VERIFY(qAbs(handlePos(switchWidget) - MAX_HANDLE_POS) < 0.5);
}

void MaterialSwitchTest::thresholdDragBelowThresholdReturnsHandle()
{
    AdvancedSwitch switchWidget; // checked = true, ручка справа
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Threshold);

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy thresholdSpy(&switchWidget, &AdvancedSwitch::dragThresholdReached);
    QSignalSpy dragEndedSpy(&switchWidget, &AdvancedSwitch::dragEnded);

    QWindow *window = showSwitch(switchWidget);
    QVERIFY(window);

    const QPoint start = toWindowPos(switchWidget, handleCenter(switchWidget));
    const QPoint finish = start - QPoint(7, 0); // delta 7 <= dragThreshold (10)

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(window, finish);

    QVERIFY(switchWidget.isChecked());
    QVERIFY(handlePos(switchWidget) < MAX_HANDLE_POS);
    QCOMPARE(thresholdSpy.count(), 0);
    QCOMPARE(toggledSpy.count(), 0);

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, finish);

    QCOMPARE(dragEndedSpy.count(), 1);
    QCOMPARE(dragEndedSpy.at(0).at(0).toBool(), false);
    QCOMPARE(dragEndedSpy.at(0).at(1).toBool(), true);
    QVERIFY(switchWidget.isChecked());
    QCOMPARE(toggledSpy.count(), 0);
    QTRY_VERIFY(qAbs(handlePos(switchWidget) - MAX_HANDLE_POS) < 0.5);
}

void MaterialSwitchTest::hybridDragTogglesAcrossMidpoint()
{
    AdvancedSwitch switchWidget;
    switchWidget.setChecked(false, false);
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Hybrid);

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy dragStartedSpy(&switchWidget, &AdvancedSwitch::dragStarted);
    QSignalSpy dragMovedSpy(&switchWidget, &AdvancedSwitch::dragMoved);
    QSignalSpy dragEndedSpy(&switchWidget, &AdvancedSwitch::dragEnded);
    QSignalSpy clickedSpy(&switchWidget, &AdvancedSwitch::clicked);

    QWindow *window = showSwitch(switchWidget);
    QVERIFY(window);

    const QPoint start = toWindowPos(switchWidget, handleCenter(switchWidget));
    const QPoint finish = toWindowPos(switchWidget, QPoint(55, MIDDLE_Y)); // за серединой трека, ручка упирается в правый край

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(window, finish);

    QVERIFY(!switchWidget.isChecked());
    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS);
    QCOMPARE(dragStartedSpy.count(), 1);
    QVERIFY(dragMovedSpy.count() >= 1);
    QCOMPARE(clickedSpy.count(), 0);

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, finish);

    QVERIFY(switchWidget.isChecked());
    QCOMPARE(toggledSpy.count(), 1);
    QCOMPARE(dragEndedSpy.count(), 1);
    QCOMPARE(dragEndedSpy.at(0).at(0).toBool(), false);
    QCOMPARE(dragEndedSpy.at(0).at(1).toBool(), true);
    QCOMPARE(clickedSpy.count(), 0);
    QTRY_VERIFY(qAbs(handlePos(switchWidget) - MAX_HANDLE_POS) < 0.5);
}

void MaterialSwitchTest::hybridDragBelowMidpointReturnsHandle()
{
    AdvancedSwitch switchWidget; // checked = true, ручка справа
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Hybrid);

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy dragStartedSpy(&switchWidget, &AdvancedSwitch::dragStarted);
    QSignalSpy dragEndedSpy(&switchWidget, &AdvancedSwitch::dragEnded);

    QWindow *window = showSwitch(switchWidget);
    QVERIFY(window);

    const QPoint start = toWindowPos(switchWidget, handleCenter(switchWidget));
    const QPoint finish = start - QPoint(6, 0); // drag начался, но ручка осталась справа от середины

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(window, finish);

    QCOMPARE(dragStartedSpy.count(), 1);
    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS - 6);
    QVERIFY(handlePos(switchWidget) > MIDDLE_POS);
    QVERIFY(switchWidget.isChecked());

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, finish);

    QCOMPARE(dragEndedSpy.count(), 1);
    QCOMPARE(dragEndedSpy.at(0).at(0).toBool(), false);
    QCOMPARE(dragEndedSpy.at(0).at(1).toBool(), true);
    QCOMPARE(toggledSpy.count(), 0);
    QVERIFY(switchWidget.isChecked());
    QTRY_VERIFY(qAbs(handlePos(switchWidget) - MAX_HANDLE_POS) < 0.5);
}

void MaterialSwitchTest::preciseDragSnapsToOppositeState()
{
    AdvancedSwitch switchWidget;
    switchWidget.setChecked(false, false);
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Precise);

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy dragStartedSpy(&switchWidget, &AdvancedSwitch::dragStarted);
    QSignalSpy dragMovedSpy(&switchWidget, &AdvancedSwitch::dragMoved);
    QSignalSpy dragEndedSpy(&switchWidget, &AdvancedSwitch::dragEnded);

    QWindow *window = showSwitch(switchWidget);
    QVERIFY(window);

    const QPoint start = toWindowPos(switchWidget, QPoint(35, MIDDLE_Y)); // Precise позволяет начать drag в любом месте
    const QPoint finish = toWindowPos(switchWidget, QPoint(62, MIDDLE_Y)); // delta 27, позиция 31 — ближе к правому краю

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(window, finish);

    QCOMPARE(handlePos(switchWidget), MIN_HANDLE_POS + 27);
    QCOMPARE(dragStartedSpy.count(), 1);
    QVERIFY(dragMovedSpy.count() >= 1);

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, finish);

    QVERIFY(switchWidget.isChecked());
    QCOMPARE(toggledSpy.count(), 1);
    QCOMPARE(dragEndedSpy.count(), 1);
    QCOMPARE(dragEndedSpy.at(0).at(0).toBool(), true);
    QCOMPARE(dragEndedSpy.at(0).at(1).toBool(), true);
    QTRY_VERIFY(qAbs(handlePos(switchWidget) - MAX_HANDLE_POS) < 0.5);
}

void MaterialSwitchTest::preciseDragTooFarFromEdgeReturnsHandle()
{
    AdvancedSwitch switchWidget; // checked = true, ручка справа
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Precise);

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy dragEndedSpy(&switchWidget, &AdvancedSwitch::dragEnded);

    QWindow *window = showSwitch(switchWidget);
    QVERIFY(window);

    const QPoint start = toWindowPos(switchWidget, QPoint(20, MIDDLE_Y));
    const QPoint finish = toWindowPos(switchWidget, QPoint(2, MIDDLE_Y)); // позиция 20: дальше snapThreshold (15) от левого края

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(window, finish);

    QCOMPARE(handlePos(switchWidget), 20.0);
    QVERIFY(switchWidget.isChecked());

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, finish);

    QCOMPARE(dragEndedSpy.count(), 1);
    QCOMPARE(dragEndedSpy.at(0).at(0).toBool(), false);
    QCOMPARE(dragEndedSpy.at(0).at(1).toBool(), true);
    QCOMPARE(toggledSpy.count(), 0);
    QVERIFY(switchWidget.isChecked());
    QTRY_VERIFY(qAbs(handlePos(switchWidget) - MAX_HANDLE_POS) < 0.5);
}

void MaterialSwitchTest::resizeRecalculatesHandlePosition()
{
    AdvancedSwitch switchWidget;

    // Снимаем фиксированный размер, установленный в конструкторе.
    switchWidget.setMinimumSize(0, 0);
    switchWidget.setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    switchWidget.show();
    QVERIFY(QTest::qWaitForWindowExposed(&switchWidget));

    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS);

    switchWidget.resize(120, WIDGET_HEIGHT);
    QTRY_COMPARE(switchWidget.width(), 120);
    QTRY_COMPARE(handlePos(switchWidget), 120.0 - HANDLE_SIZE - HANDLE_MARGIN);

    switchWidget.setChecked(false, false);
    QCOMPARE(handlePos(switchWidget), MIN_HANDLE_POS);

    switchWidget.resize(140, WIDGET_HEIGHT);
    QTRY_COMPARE(switchWidget.width(), 140);
    QCOMPARE(handlePos(switchWidget), MIN_HANDLE_POS);

    switchWidget.setChecked(true, false);
    QCOMPARE(handlePos(switchWidget), 140.0 - HANDLE_SIZE - HANDLE_MARGIN);
}

void MaterialSwitchTest::rippleAnimationFinishesAfterClick()
{
    AdvancedSwitch switchWidget;
    switchWidget.setChecked(false, false); // ручка слева, клик справа — вне ручки

    QSignalSpy startedSpy(&switchWidget, &AdvancedSwitch::rippleStarted);
    QSignalSpy finishedSpy(&switchWidget, &AdvancedSwitch::rippleFinished);

    QTest::mouseClick(&switchWidget, Qt::LeftButton, Qt::NoModifier,
                      QPoint(WIDGET_WIDTH - 15, MIDDLE_Y));

    QCOMPARE(startedSpy.count(), 1);
    QCOMPARE(finishedSpy.count(), 0);
    QVERIFY(finishedSpy.wait(3000));
    QCOMPARE(finishedSpy.count(), 1);
    QCOMPARE(switchWidget.rippleRadius(), 0.0);
    QCOMPARE(switchWidget.rippleOpacity(), 0.0);
}

void MaterialSwitchTest::rippleEffectDisabledDoesNotStart()
{
    AdvancedSwitch switchWidget;
    switchWidget.setChecked(false, false);
    switchWidget.setRippleEffect(false);

    QSignalSpy startedSpy(&switchWidget, &AdvancedSwitch::rippleStarted);
    QSignalSpy finishedSpy(&switchWidget, &AdvancedSwitch::rippleFinished);

    QTest::mouseClick(&switchWidget, Qt::LeftButton, Qt::NoModifier,
                      QPoint(WIDGET_WIDTH - 15, MIDDLE_Y));

    QCOMPARE(startedSpy.count(), 0);
    QCOMPARE(finishedSpy.count(), 0);
    QVERIFY(switchWidget.isChecked());
}

void MaterialSwitchTest::materialVariantSwitching()
{
    AdvancedSwitch switchWidget;

    QCOMPARE(switchWidget.materialVariant(), AdvancedSwitch::MaterialVariant::Classic);

    switchWidget.setMaterialVariant(AdvancedSwitch::MaterialVariant::Modern);
    QCOMPARE(switchWidget.materialVariant(), AdvancedSwitch::MaterialVariant::Modern);
    QCOMPARE(switchWidget.trackColorOn(), QColor(76, 175, 80));

    switchWidget.setMaterialVariant(AdvancedSwitch::MaterialVariant::Minimal);
    QCOMPARE(switchWidget.materialVariant(), AdvancedSwitch::MaterialVariant::Minimal);

    switchWidget.setMaterialVariant(AdvancedSwitch::MaterialVariant::Gradient);
    QCOMPARE(switchWidget.materialVariant(), AdvancedSwitch::MaterialVariant::Gradient);

    // Возврат к Classic.
    switchWidget.setMaterialVariant(AdvancedSwitch::MaterialVariant::Classic);
    QCOMPARE(switchWidget.materialVariant(), AdvancedSwitch::MaterialVariant::Classic);
    QCOMPARE(switchWidget.trackColorOn(), QColor(33, 150, 243));
}

void MaterialSwitchTest::elevationAndAccentColors()
{
    AdvancedSwitch switchWidget;

    QCOMPARE(switchWidget.elevation(), 4);

    switchWidget.setElevation(0);
    QCOMPARE(switchWidget.elevation(), 0);

    switchWidget.setElevation(24);
    QCOMPARE(switchWidget.elevation(), 24);

    // Значения вне диапазона [0, 24] ограничиваются.
    switchWidget.setElevation(-5);
    QCOMPARE(switchWidget.elevation(), 0);

    switchWidget.setElevation(100);
    QCOMPARE(switchWidget.elevation(), 24);

    // Акцентный цвет применяется к trackColorOn в варианте Classic.
    QColor accent(200, 50, 50);
    switchWidget.setMaterialAccentColor(accent);
    QCOMPARE(switchWidget.trackColorOn(), accent);

    // setMaterialDisabledColor не должен падать и сохраняет цвет.
    QColor disabledColor(100, 100, 100);
    switchWidget.setMaterialDisabledColor(disabledColor);
}

void MaterialSwitchTest::rippleRadiusOpacitySetters()
{
    AdvancedSwitch switchWidget;

    QCOMPARE(switchWidget.rippleRadius(), 0.0);
    QCOMPARE(switchWidget.rippleOpacity(), 0.0);

    switchWidget.setRippleRadius(50.0);
    QCOMPARE(switchWidget.rippleRadius(), 50.0);

    switchWidget.setRippleOpacity(0.5);
    QCOMPARE(switchWidget.rippleOpacity(), 0.5);
}

void MaterialSwitchTest::materialSizeHintMinimumSizeHint()
{
    AdvancedSwitch switchWidget;
    QCOMPARE(switchWidget.sizeHint(), QSize(70, 36));
    QCOMPARE(switchWidget.minimumSizeHint(), QSize(50, 26));
}

void MaterialSwitchTest::shapeDefaultIsPill()
{
    AdvancedSwitch switchWidget;
    QCOMPARE(switchWidget.shape(), AdvancedSwitch::Shape::Pill);
}

void MaterialSwitchTest::setShapeEmitsShapeChanged()
{
    AdvancedSwitch switchWidget;
    QSignalSpy spy(&switchWidget, &AdvancedSwitch::shapeChanged);

    switchWidget.setShape(AdvancedSwitch::Shape::Square);
    QCOMPARE(switchWidget.shape(), AdvancedSwitch::Shape::Square);
    QCOMPARE(spy.count(), 1);

    // Повторная установка той же формы не испускает сигнал.
    switchWidget.setShape(AdvancedSwitch::Shape::Square);
    QCOMPARE(spy.count(), 1);

    switchWidget.setShape(AdvancedSwitch::Shape::Pill);
    QCOMPARE(switchWidget.shape(), AdvancedSwitch::Shape::Pill);
    QCOMPARE(spy.count(), 2);
}

void MaterialSwitchTest::squareShapeRendering()
{
    AdvancedSwitch switchWidget;
    switchWidget.setShape(AdvancedSwitch::Shape::Square);
    switchWidget.show();
    QVERIFY(QTest::qWaitForWindowExposed(&switchWidget));

    QPixmap pixmap = switchWidget.grab();
    QImage image = pixmap.toImage();

    QVERIFY(!image.isNull());
    QCOMPARE(switchWidget.shape(), AdvancedSwitch::Shape::Square);

    // Нарисованы трек и ручка (хотя бы один небелый пиксель).
    bool hasNonWhite = false;
    for (int y = 0; y < image.height() && !hasNonWhite; ++y) {
        for (int x = 0; x < image.width() && !hasNonWhite; ++x) {
            if (image.pixelColor(x, y) != Qt::white) {
                hasNonWhite = true;
            }
        }
    }
    QVERIFY(hasNonWhite);

    // Квадратная дорожка закрашивает углы (пиксель угла не белый).
    QVERIFY(image.pixelColor(1, 3) != Qt::white);
}

QTEST_MAIN(MaterialSwitchTest)
#include "MaterialSwitchTest.moc"
