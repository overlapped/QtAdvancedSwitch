# QtAdvancedSwitch

[![C++20](https://img.shields.io/badge/C%2B%2B-20-blue.svg)](https://en.cppreference.com/w/cpp)
[![Qt 5](https://img.shields.io/badge/Qt-5-41CD52.svg)](https://www.qt.io/)
[![CMake 3.16+](https://img.shields.io/badge/CMake-3.16%2B-064F8C.svg)](https://cmake.org/)
[![QtTest](https://img.shields.io/badge/tests-QtTest-25A162.svg)](#тестирование)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**QtAdvancedSwitch** — набор переключателей для Qt Widgets: лёгкий базовый виджет, реализация в стиле Material Design с ripple-эффектом и HiDPI-делегат для отображения логических значений в `QTableView`.

Все компоненты написаны на C++20, используют только Qt и не требуют сторонних зависимостей.

![Screenshot](docs/screenshots/screenshot.png)

## Возможности

- **Базовый `AdvancedSwitch`** — плавная анимация ручки и дорожки, текстовые метки ON/OFF, настраиваемые цвета, длительность анимации, hover-эффекты и корректная обработка изменения размера.
- **Четыре активных режима перетаскивания** — `Instant`, `Threshold`, `Precise` и `Hybrid` (плюс `Disabled`), настраиваемые пороги drag и снаппинга.
- **Material Design** — варианты оформления `Classic`, `Modern`, `Minimal` и `Gradient`, анимация Ripple, тень с настраиваемой высотой (elevation 0–24) и акцентные цвета.
- **Форма переключателя** — добавлен переключатель между круглым (`Pill`, по умолчанию) и прямоугольным/квадратным (`Square`) видом дорожки и ручки. Управляется через `Q_PROPERTY(Shape shape READ shape WRITE setShape NOTIFY shapeChanged)` и `enum class Shape { Pill, Square }`.
- **`AdvancedTableSwitchDelegate`** — делегат для `QTableView` с кэшированием отрисованных состояний и корректной работой на HiDPI-экранах (учёт `devicePixelRatio`).
- **Обратная связь** — звуковые эффекты через `QSoundEffect`, тактильный отклик на мобильных платформах, сигналы о начале и завершении анимации и перетаскивания.
- **Качество** — более 40 тест-кейсов QtTest в трёх наборах (`BasicSwitchTest`, `MaterialSwitchTest`, `TableViewDelegateTest`), покрытие измеряется через `BUILD_COVERAGE` (gcov/lcov), Doxygen-документация и отдельная цель сборки `docs`.

## Структура репозитория

```text
QtAdvancedSwitch/
├── AdvancedSwitch.h / .cpp        # базовый переключатель
├── SwitchDragHandler.hpp / .cpp   # общая логика Drag & Drop (перетаскивание, снаппинг, пороги)
├── main.cpp                       # демонстрационное приложение базового виджета
├── CMakeLists.txt                 # сборка демо, тестов и документации
├── Doxyfile                       # конфигурация Doxygen
├── MaterialColorConstants.hpp     # общие константы цветов Material Design
├── Material/
│   ├── AdvancedSwitch.h / .cpp    # переключатель в стиле Material Design
│   ├── main.cpp                   # демо с настройкой стиля, ripple и elevation
│   └── CMakeLists.txt             # самостоятельный пример
├── TableView/
│   ├── AdvancedTableSwitchDelegate.h / .cpp  # HiDPI-делегат для QTableView
│   ├── main.cpp                   # демо таблицы с переключателями
│   └── CMakeLists.txt             # самостоятельный пример
├── tests/
│   ├── BasicSwitchTest.cpp        # тесты базового виджета (QtTest)
│   ├── MaterialSwitchTest.cpp     # тесты Material-виджета (QtTest)
│   └── TableViewDelegateTest.cpp  # тесты делегата таблицы (QtTest)
├── LICENSE
└── README.md
```

> Каталоги `Material/` и `TableView/` — отдельные CMake-проекты с собственными демонстрационными приложениями. Корневой `CMakeLists.txt` собирает базовое демо, тесты и документацию.

## Примеры использования

### Базовый AdvancedSwitch

```cpp
#include <QApplication>
#include <QDebug>
#include <QVBoxLayout>
#include "AdvancedSwitch.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    auto *layout = new QVBoxLayout(&window);
    auto *darkMode = new AdvancedSwitch(&window);

    darkMode->setChecked(true);
    darkMode->setShowLabels(true);
    darkMode->setOnText("ON");
    darkMode->setOffText("OFF");
    darkMode->setDragMode(AdvancedSwitch::DragMode::Hybrid);
    darkMode->setDragThreshold(10);
    darkMode->setAnimationDuration(250);
    darkMode->setTrackColorOn(QColor("#4CAF50"));
    darkMode->setHandleColor(Qt::white);

    QObject::connect(darkMode, &AdvancedSwitch::toggled, &window, [](bool checked) {
        qDebug() << "Dark mode:" << checked;
    });

    layout->addWidget(darkMode, 0, Qt::AlignCenter);
    window.resize(320, 160);
    window.show();
    return app.exec();
}
```

### Material-вариант

```cpp
#include <QApplication>
#include <QDebug>
#include <QVBoxLayout>
#include "AdvancedSwitch.h"   // Material/ добавлен в include-каталоги цели

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    auto *layout = new QVBoxLayout(&window);
    auto *switchBtn = new AdvancedSwitch(&window);

    switchBtn->setMaterialVariant(AdvancedSwitch::MaterialVariant::Modern);
    switchBtn->setRippleEffect(true);
    switchBtn->setElevation(6);
    switchBtn->setMaterialAccentColor(QColor("#00BCD4"));
    switchBtn->setShowLabels(false);
    switchBtn->setDragMode(AdvancedSwitch::DragMode::Precise);
    switchBtn->setSnapEnabled(true);
    switchBtn->setSnapThreshold(15);

    QObject::connect(switchBtn, &AdvancedSwitch::rippleFinished, &window, []() {
        qDebug() << "Ripple animation finished";
    });

    layout->addWidget(switchBtn, 0, Qt::AlignCenter);
    window.resize(320, 160);
    window.show();
    return app.exec();
}
```

### Управление формой переключателя

```cpp
// Переключение на квадратную форму (с небольшим скруглением углов 2.0 px).
switchWidget->setShape(AdvancedSwitch::Shape::Square);

// Возвращаемую форму можно прочитать через свойство shape().
AdvancedSwitch::Shape currentShape = switchWidget->shape();

// По умолчанию Pill (круглая форма) для обратной совместимости.
```
```

```cmake
add_executable(material-demo main.cpp
    Material/AdvancedSwitch.cpp
    Material/AdvancedSwitch.h
)
target_include_directories(material-demo PRIVATE Material)
target_link_libraries(material-demo PRIVATE Qt5::Widgets Qt5::Multimedia)
```

> ⚠️ Базовый и Material-классы называются одинаково — `AdvancedSwitch`. Не подключайте оба заголовка в одну цель: для Material-варианта добавьте в include-каталоги только `Material/`, а для базового — корень проекта.

### Делегат для QTableView

```cpp
#include <QApplication>
#include <QHeaderView>
#include <QStandardItemModel>
#include <QTableView>
#include "AdvancedTableSwitchDelegate.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QStandardItemModel model(3, 2);
    model.setHorizontalHeaderLabels({"Setting", "Enabled"});

    const QStringList names{"Dark Mode", "Notifications", "Auto-start"};
    for (int row = 0; row < names.size(); ++row) {
        model.setItem(row, 0, new QStandardItem(names.at(row)));

        auto *item = new QStandardItem;
        item->setData(row % 2 == 0, Qt::EditRole);
        item->setFlags(item->flags() | Qt::ItemIsEditable);
        model.setItem(row, 1, item);
    }

    QTableView table;
    table.setModel(&model);
    table.horizontalHeader()->setStretchLastSection(true);
    table.setEditTriggers(QAbstractItemView::AllEditTriggers);

    auto *delegate = new AdvancedTableSwitchDelegate(&table);
    delegate->setDragMode(AdvancedSwitch::DragMode::Hybrid);
    delegate->setMaterialVariant(AdvancedSwitch::MaterialVariant::Classic);
    delegate->setShowLabels(false);
    delegate->setSwitchSize(QSize(70, 32));
    table.setItemDelegateForColumn(1, delegate);

    table.resize(480, 220);
    table.show();
    return app.exec();
}
```

```cmake
add_executable(table-demo main.cpp
    TableView/AdvancedTableSwitchDelegate.cpp
    TableView/AdvancedTableSwitchDelegate.h
    Material/AdvancedSwitch.cpp
    Material/AdvancedSwitch.h
)
target_include_directories(table-demo PRIVATE Material TableView)
target_link_libraries(table-demo PRIVATE Qt5::Widgets Qt5::Multimedia)
```

Делегат читает и записывает значение через `Qt::EditRole`, поэтому модель должна возвращать `bool` для этой роли.

## Режимы перетаскивания

| Режим | Поведение |
| --- | --- |
| `Disabled` | Перетаскивание отключено, работает только клик. |
| `Instant` | Состояние переключается сразу при превышении порога drag. |
| `Threshold` | Переключение происходит при отпускании, если порог был превышен. |
| `Precise` | Ручка точно следует за курсором и снаппится к краям по порогу. |
| `Hybrid` | Комбинация клика и перетаскивания (рекомендуемый режим). |

## Требования

- Компилятор с поддержкой **C++20** (GCC, Clang, MSVC).
- **CMake 3.10+**.
- **Qt 5** с модулями `Core`, `Widgets` и `Multimedia`; для тестов — `Test`.
- Для документации: **Doxygen**; для графов вызовов — **Graphviz**.
- Для измерения покрытия: **gcov** и **lcov** или **gcovr** (опционально, через `-DBUILD_COVERAGE=ON`).

## Сборка и запуск

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel

./build/AdvancedSwitchExample
```

Если Qt установлен не в стандартный префикс, укажите путь к нему:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/5.15.2/gcc_64
```

Тесты включены по умолчанию. Чтобы собрать только демо, используйте `-DBUILD_TESTING=OFF`.

Отдельные демонстрационные проекты:

```bash
# Material Design
cmake -S Material -B build-material -DCMAKE_BUILD_TYPE=Release
cmake --build build-material --parallel
./build-material/AdvancedSwitchUltimate

# QTableView
cmake -S TableView -B build-table -DCMAKE_BUILD_TYPE=Release
cmake --build build-table --parallel
./build-table/AdvancedSwitchDelegateExample
```

## Тестирование

В проекте три набора QtTest — `BasicSwitchTest`, `MaterialSwitchTest` и `TableViewDelegateTest` (более 40 тест-кейсов). Проверяются начальное состояние, клики, все режимы drag, снаппинг, анимации, ripple-эффект, пересчёт позиции ручки при изменении размера, отрисовка делегата, кэширование пиксмап и синхронизация с моделью `QTableView`.

```bash
ctest --test-dir build --output-on-failure
```

CMake автоматически выставляет `QT_QPA_PLATFORM=offscreen`, поэтому тесты работают без графического окружения и подходят для CI. Отдельные наборы можно запустить вручную:

```bash
./build/BasicSwitchTest
./build/MaterialSwitchTest
./build/TableViewDelegateTest
```

### Измерение покрытия кода

Сборка с поддержкой gcov/lcov для анализа покрытия:

```bash
cmake -S . -B build-coverage -DCMAKE_BUILD_TYPE=Debug -DBUILD_COVERAGE=ON
cmake --build build-coverage --parallel
ctest --test-dir build-coverage --output-on-failure
gcovr --html --html-details -o coverage.html build-coverage
```

Требуются `gcov` и `lcov`/`gcovr` в системе.

## Документация

Doxygen-документация генерируется в `build/docs/html`:

```bash
cmake --build build --target docs
xdg-open build/docs/html/index.html
```

Цель `docs` создаётся только при найденном Doxygen. Конфигурация `Doxyfile` включает HTML с деревом навигации, просмотр исходников и графы вызовов; каталоги `build/` и `tests/` исключены.

## Лицензия

Проект распространяется по лицензии [MIT](LICENSE). © 2026 Alexey Serebryakoff.
