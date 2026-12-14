#include <QApplication>
#include <QTableView>
#include <QStandardItemModel>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QWidget>
#include <QPushButton>
#include <QDebug>
#include "AdvancedSwitch.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    QWidget window;
    window.setWindowTitle("AdvancedSwitch in TableView");
    window.setMinimumSize(800, 600);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(&window);
    
    QTableView tableView;
    tableView.setAlternatingRowColors(true);
    tableView.setSelectionBehavior(QAbstractItemView::SelectRows);
    
    // 1. Сначала создаем модель
    QStandardItemModel *model = new QStandardItemModel(10, 2, &tableView);
    model->setHorizontalHeaderLabels({"Setting", "Enabled"});
    
    // 2. Заполняем модель данными
    QStringList settings = {
        "Dark Mode", "System Tray", "Auto-start",
        "Notifications", "Sound Effects", "Animations",
        "Hardware Acceleration", "Developer Mode", "Beta Features", "Touch Mode"
    };
    
    for (int i = 0; i < 10; ++i) {
        model->setItem(i, 0, new QStandardItem(settings[i]));
        model->setItem(i, 1, new QStandardItem());
        model->item(i, 1)->setData(i % 2 == 0, Qt::EditRole);
        model->item(i, 1)->setFlags(model->item(i, 1)->flags() & ~Qt::ItemIsEditable);
    }
    
    // 3. Устанавливаем модель в таблицу
    tableView.setModel(model);
    
    // 4. Настраиваем колонки
    tableView.setColumnWidth(0, 200);
    tableView.setColumnWidth(1, 100);
    tableView.horizontalHeader()->setStretchLastSection(true);
    
    // 5. Теперь добавляем виджеты (после установки модели)
    AdvancedTableSwitchDelegate *delegate = new AdvancedTableSwitchDelegate(&tableView);
    delegate->setDragMode(AdvancedSwitch::DragMode::Hybrid);
    delegate->setMaterialVariant(AdvancedSwitch::MaterialVariant::Classic);
    delegate->setShowLabels(false);
    
    // Добавляем переключение формы переключателя
    QGroupBox *controlGroup = new QGroupBox("Control");
    QVBoxLayout *controlLayout = new QVBoxLayout(controlGroup);
    
    QLabel *shapeLabel = new QLabel("Switch Shape:");
    QComboBox *shapeCombo = new QComboBox();
    shapeCombo->addItem("Pill", (int)AdvancedSwitch::Shape::Pill);
    shapeCombo->addItem("Square", (int)AdvancedSwitch::Shape::Square);
    shapeCombo->setCurrentIndex(0);
    QObject::connect(shapeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                     &window, [delegate, &tableView](int index) {
        AdvancedSwitch::Shape shape = static_cast<AdvancedSwitch::Shape>(
            shapeCombo->itemData(index).toInt()
        );
        delegate->setShape(shape);
        tableView.viewport()->update();
        qDebug() << "Shape set to:" << (shape == AdvancedSwitch::Shape::Pill ? "Pill" : "Square");
    });
    controlLayout->addWidget(shapeLabel);
    controlLayout->addWidget(shapeCombo);
    
    for (int i = 0; i < 10; ++i) {
        AdvancedSwitch *switchBtn = new AdvancedSwitch(&tableView);
        switchBtn->setFixedSize(70, 32);
        switchBtn->setChecked(model->data(model->index(i, 1)).toBool());
        switchBtn->setDragMode(AdvancedSwitch::DragMode::Hybrid);
        switchBtn->setMaterialVariant(AdvancedSwitch::MaterialVariant::Classic);
        switchBtn->setShowLabels(false);
        switchBtn->setShape(AdvancedSwitch::Shape::Pill);
        
        // Сохраняем индексы для использования в лямбде
        int row = i;
        int col = 1;
        
        QObject::connect(switchBtn, &AdvancedSwitch::toggled, 
                         &window, [model, row, col](bool checked) {
                            model->setData(model->index(row, col), checked, Qt::EditRole);
                            qDebug() << "Switch at row" << row << "changed to:" << checked;
                        });
        
        tableView.setIndexWidget(model->index(i, 1), switchBtn);
    }
    
    mainLayout->addWidget(&tableView);
    
    // Добавляем панель управления
    mainLayout->addWidget(controlGroup);
    
    // Кнопки для управления
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *checkAllBtn = new QPushButton("Check All");
    QPushButton *uncheckAllBtn = new QPushButton("Uncheck All");
    
    buttonLayout->addWidget(checkAllBtn);
    buttonLayout->addWidget(uncheckAllBtn);
    buttonLayout->addStretch();
    mainLayout->addLayout(buttonLayout);
    
    QObject::connect(checkAllBtn, &QPushButton::clicked, &window, [model]() {
        for (int i = 0; i < model->rowCount(); ++i) {
            model->setData(model->index(i, 1), true, Qt::EditRole);
        }
    });
    
    QObject::connect(uncheckAllBtn, &QPushButton::clicked, &window, [model]() {
        for (int i = 0; i < model->rowCount(); ++i) {
            model->setData(model->index(i, 1), false, Qt::EditRole);
        }
    });
    
    window.show();
    return app.exec();
}