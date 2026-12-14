/**
 * @file BasicSwitchTest.cpp
 * @brief Модульные тесты для базового AdvancedSwitch (корень проекта).
 *
 * Проверяется начальное состояние, переключение кликом, все режимы
 * перетаскивания ручки и пересчёт её позиции при изменении размера виджета.
 */

#include <QtTest>
#include <QSignalSpy>
#include <QWindow>
#include <QCoreApplication>
#include <QEvent>
#include <QPixmap>
#include <QImage>

#include "AdvancedSwitch.h"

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
 * @class BasicSwitchTest
 * @brief Тесты базового виджета AdvancedSwitch.
 */
class BasicSwitchTest : public QObject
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

    void testLabelsSetters();
    void testDragSignals();

    void dragModeDisabled();
    void setCheckedSameStateNoOp();
    void dragThresholdAndSnapSetters();
    void colorsAndAnimationDurationSetters();
    void soundAndHaptic();
    void enterLeaveHover();
    void paintDuringDrag();
    void resizeDuringAnimation();
    void sizeHintMinimumSizeHint();

    void shapeDefaultIsPill();
    void setShapeEmitsShapeChanged();
    void squareShapeRendering();
};

void BasicSwitchTest::initialState()
{
    AdvancedSwitch switchWidget;

    QVERIFY(switchWidget.isChecked());
    QCOMPARE(switchWidget.width(), WIDGET_WIDTH);
    QCOMPARE(switchWidget.height(), WIDGET_HEIGHT);
    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS);
    QCOMPARE(switchWidget.property("opacity").toReal(), 1.0);
}

void BasicSwitchTest::checkedStateHandlePositions()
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

void BasicSwitchTest::clickTogglesStateAndEmitsSignals()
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

void BasicSwitchTest::clickOnHandleTogglesStateInHybridMode()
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

void BasicSwitchTest::toggleAnimationEmitsFinished()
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

void BasicSwitchTest::instantDragTogglesAtThreshold()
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

void BasicSwitchTest::instantDragBelowThresholdKeepsState()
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

void BasicSwitchTest::thresholdDragTogglesAfterThreshold()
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

void BasicSwitchTest::thresholdDragBelowThresholdReturnsHandle()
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

void BasicSwitchTest::hybridDragTogglesAcrossMidpoint()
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

void BasicSwitchTest::hybridDragBelowMidpointReturnsHandle()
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

void BasicSwitchTest::preciseDragSnapsToOppositeState()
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

void BasicSwitchTest::preciseDragTooFarFromEdgeReturnsHandle()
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

void BasicSwitchTest::resizeRecalculatesHandlePosition()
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

void BasicSwitchTest::testLabelsSetters()
{
    AdvancedSwitch switchWidget;

    // Проверяем setShowLabels
    switchWidget.setShowLabels(false);
    QVERIFY(!switchWidget.showLabels());
    QCOMPARE(switchWidget.onText(), QStringLiteral("ON"));
    QCOMPARE(switchWidget.offText(), QStringLiteral("OFF"));

    switchWidget.setShowLabels(true);
    QVERIFY(switchWidget.showLabels());

    // Проверяем setOnText
    switchWidget.setOnText(QStringLiteral("ВКЛ"));
    QCOMPARE(switchWidget.onText(), QStringLiteral("ВКЛ"));

    // Проверяем setOffText
    switchWidget.setOffText(QStringLiteral("ВЫКЛ"));
    QCOMPARE(switchWidget.offText(), QStringLiteral("ВЫКЛ"));
}

void BasicSwitchTest::testDragSignals()
{
    AdvancedSwitch switchWidget;
    switchWidget.setChecked(false, false);
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Hybrid);

    QSignalSpy dragStartedSpy(&switchWidget, &AdvancedSwitch::dragStarted);
    QSignalSpy dragMovedSpy(&switchWidget, &AdvancedSwitch::dragMoved);
    QSignalSpy dragEndedSpy(&switchWidget, &AdvancedSwitch::dragEnded);

    QWindow *window = showSwitch(switchWidget);
    QVERIFY(window);

    const QPoint start = toWindowPos(switchWidget, handleCenter(switchWidget));
    const QPoint finish = start + QPoint(22, 0);

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QCOMPARE(dragStartedSpy.count(), 0);

    QTest::mouseMove(window, finish);
    QCOMPARE(dragStartedSpy.count(), 1);
    QVERIFY(dragMovedSpy.count() >= 1);

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, finish);
    QCOMPARE(dragEndedSpy.count(), 1);
}

void BasicSwitchTest::dragModeDisabled()
{
    AdvancedSwitch switchWidget;
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Disabled);

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy clickedSpy(&switchWidget, &AdvancedSwitch::clicked);
    QSignalSpy dragStartedSpy(&switchWidget, &AdvancedSwitch::dragStarted);
    QSignalSpy dragMovedSpy(&switchWidget, &AdvancedSwitch::dragMoved);
    QSignalSpy dragEndedSpy(&switchWidget, &AdvancedSwitch::dragEnded);

    QVERIFY(!switchWidget.isDraggable());

    // Клик в режиме Disabled не должен ничего переключать.
    QTest::mouseClick(&switchWidget, Qt::LeftButton, Qt::NoModifier,
                      QPoint(WIDGET_WIDTH - 15, MIDDLE_Y));

    QVERIFY(switchWidget.isChecked()); // состояние не изменилось (по умолчанию true)
    QCOMPARE(toggledSpy.count(), 0);
    QCOMPARE(clickedSpy.count(), 0);
    QCOMPARE(dragStartedSpy.count(), 0);
    QCOMPARE(dragMovedSpy.count(), 0);
    QCOMPARE(dragEndedSpy.count(), 0);
}

void BasicSwitchTest::setCheckedSameStateNoOp()
{
    AdvancedSwitch switchWidget; // checked = true

    QSignalSpy toggledSpy(&switchWidget, &AdvancedSwitch::toggled);
    QSignalSpy startedSpy(&switchWidget, &AdvancedSwitch::animationStarted);

    // Повторная установка того же состояния не должна ничего делать.
    switchWidget.setChecked(true, true);
    switchWidget.setChecked(true, false);

    QCOMPARE(toggledSpy.count(), 0);
    QCOMPARE(startedSpy.count(), 0);
    QVERIFY(switchWidget.isChecked());
    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS);
}

void BasicSwitchTest::dragThresholdAndSnapSetters()
{
    AdvancedSwitch switchWidget;

    // Значения меньше 5 приводятся к 5.
    switchWidget.setDragThreshold(3);
    QCOMPARE(switchWidget.dragThreshold(), 5);

    switchWidget.setDragThreshold(20);
    QCOMPARE(switchWidget.dragThreshold(), 20);

    switchWidget.setSnapThreshold(2);
    QCOMPARE(switchWidget.snapThreshold(), 5);

    switchWidget.setSnapThreshold(30);
    QCOMPARE(switchWidget.snapThreshold(), 30);

    // setSnapEnabled / isSnapEnabled.
    QVERIFY(switchWidget.isSnapEnabled());
    switchWidget.setSnapEnabled(false);
    QVERIFY(!switchWidget.isSnapEnabled());
    switchWidget.setSnapEnabled(true);
    QVERIFY(switchWidget.isSnapEnabled());
}

void BasicSwitchTest::colorsAndAnimationDurationSetters()
{
    AdvancedSwitch switchWidget;

    QColor red(255, 0, 0);
    QColor green(0, 255, 0);
    QColor blue(0, 0, 255);

    switchWidget.setTrackColorOn(red);
    QCOMPARE(switchWidget.trackColorOn(), red);

    switchWidget.setTrackColorOff(green);
    QCOMPARE(switchWidget.trackColorOff(), green);

    switchWidget.setHandleColor(blue);
    QCOMPARE(switchWidget.handleColor(), blue);

    switchWidget.setAnimationDuration(500);
    QCOMPARE(switchWidget.animationDuration(), 500);

    switchWidget.setAnimationDuration(100);
    QCOMPARE(switchWidget.animationDuration(), 100);
}

void BasicSwitchTest::soundAndHaptic()
{
    AdvancedSwitch switchWidget;

    QVERIFY(!switchWidget.isSoundEnabled());
    QVERIFY(!switchWidget.isHapticFeedbackEnabled());
    QVERIFY(switchWidget.isDragHapticEnabled()); // по умолчанию включено

    switchWidget.setSoundEnabled(true);
    QVERIFY(switchWidget.isSoundEnabled());

    switchWidget.setSoundVolume(0.8f);
    QCOMPARE(switchWidget.soundVolume(), 0.8f);

    // Громкость ограничивается диапазоном [0.0, 1.0].
    switchWidget.setSoundVolume(1.5f);
    QCOMPARE(switchWidget.soundVolume(), 1.0f);

    switchWidget.setSoundVolume(-0.5f);
    QCOMPARE(switchWidget.soundVolume(), 0.0f);

    switchWidget.setHapticFeedbackEnabled(true);
    QVERIFY(switchWidget.isHapticFeedbackEnabled());

    switchWidget.setDragHapticEnabled(false);
    QVERIFY(!switchWidget.isDragHapticEnabled());
}

void BasicSwitchTest::enterLeaveHover()
{
    AdvancedSwitch switchWidget;
    switchWidget.show();
    QVERIFY(QTest::qWaitForWindowExposed(&switchWidget));

    // Enter/leave события не должны ломать виджет и не меняют состояние.
    QCoreApplication::sendEvent(&switchWidget, new QEvent(QEvent::Enter));
    QVERIFY(switchWidget.isChecked());
    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS);

    QCoreApplication::sendEvent(&switchWidget, new QEvent(QEvent::Leave));
    QVERIFY(switchWidget.isChecked());
    QCOMPARE(handlePos(switchWidget), MAX_HANDLE_POS);
}

void BasicSwitchTest::paintDuringDrag()
{
    AdvancedSwitch switchWidget;
    switchWidget.setChecked(false, false);
    switchWidget.setDragMode(AdvancedSwitch::DragMode::Threshold);

    QWindow *window = showSwitch(switchWidget);
    QVERIFY(window);

    const QPoint start = toWindowPos(switchWidget, handleCenter(switchWidget));
    const QPoint finish = start + QPoint(20, 0); // перемещаем ручку вправо

    QTest::mousePress(window, Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(window, finish);

    // Во время перетаскивания ручка перемещается в пределах границ.
    QVERIFY(handlePos(switchWidget) > MIN_HANDLE_POS);
    QVERIFY(handlePos(switchWidget) <= MAX_HANDLE_POS);

    QTest::mouseRelease(window, Qt::LeftButton, Qt::NoModifier, finish);
}

void BasicSwitchTest::resizeDuringAnimation()
{
    AdvancedSwitch switchWidget;
    switchWidget.setMinimumSize(0, 0);
    switchWidget.setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    switchWidget.show();
    QVERIFY(QTest::qWaitForWindowExposed(&switchWidget));

    // Запускаем анимацию переключения.
    switchWidget.setChecked(false);

    // Пока анимация läuft, меняем размер виджета.
    switchWidget.resize(120, WIDGET_HEIGHT);
    QTRY_COMPARE(switchWidget.width(), 120);

    // Ручка должна оставаться в допустимых границах нового размера.
    const qreal maxPos = 120.0 - HANDLE_SIZE - HANDLE_MARGIN;
    QVERIFY(handlePos(switchWidget) >= MIN_HANDLE_POS);
    QVERIFY(handlePos(switchWidget) <= maxPos);

    // Дожидаемся окончания анимации.
    QSignalSpy finishedSpy(&switchWidget, &AdvancedSwitch::animationFinished);
    QVERIFY(finishedSpy.wait(2000));
}

void BasicSwitchTest::sizeHintMinimumSizeHint()
{
    AdvancedSwitch switchWidget;
    QCOMPARE(switchWidget.sizeHint(), QSize(60, 32));
    QCOMPARE(switchWidget.minimumSizeHint(), QSize(50, 26));
}

void BasicSwitchTest::shapeDefaultIsPill()
{
    AdvancedSwitch switchWidget;
    QCOMPARE(switchWidget.shape(), AdvancedSwitch::Shape::Pill);
}

void BasicSwitchTest::setShapeEmitsShapeChanged()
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

void BasicSwitchTest::squareShapeRendering()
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

QTEST_MAIN(BasicSwitchTest)
#include "BasicSwitchTest.moc"
