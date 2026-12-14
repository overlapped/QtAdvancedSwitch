#ifndef MATERIALCOLORCONSTANTS_HPP
#define MATERIALCOLORCONSTANTS_HPP

#include <QColor>

/**
 * @file MaterialColorConstants.hpp
 * @brief Общие константы цветов Material Design для AdvancedSwitch и его делегатов.
 * @details Содержит эталонные цвета вариантов оформления Material Design,
 *          используемые как в виджете AdvancedSwitch, так и в
 *          AdvancedTableSwitchDelegate. Единый источник истины исключает
 *          визуальное расхождение между редактором и отрисовкой в таблице.
 */

/**
 * @namespace MaterialColorConstants
 * @brief Константы цветов вариантов оформления Material Design.
 */
namespace MaterialColorConstants {

/// Акцентный цвет Classic (Material Blue 500).
inline const QColor ClassicAccent(33, 150, 243);

/// Цвет неактивного состояния Classic (Material Grey 500 с альфой).
inline const QColor ClassicDisabled(158, 158, 158);

/// Акцентный цвет Modern (Material Green 500).
inline const QColor ModernAccent(76, 175, 80);

/// Цвет неактивного состояния Modern.
inline const QColor ModernDisabled(224, 224, 224);

/// Акцентный цвет Minimal (чёрный с альфой 80).
inline const QColor MinimalAccent(0, 0, 0, 80);

/// Цвет неактивного состояния Minimal.
inline const QColor MinimalDisabled(0, 0, 0, 40);

/// Акцентный цвет Gradient (Deep Purple 500).
inline const QColor GradientAccent(103, 58, 183);

/// Цвет неактивного состояния Gradient.
inline const QColor GradientDisabled(224, 224, 224);

/// Цвет ручки переключателя (белый).
inline const QColor HandleColor(255, 255, 255);

} // namespace MaterialColorConstants

#endif // MATERIALCOLORCONSTANTS_HPP
