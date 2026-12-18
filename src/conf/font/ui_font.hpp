/**
 * @file conf/font/ui_font.hpp
 */

#pragma once

#include <SFML/Graphics/Font.hpp>

/**
 * @namespace conf::font
 * @brief 字体相关功能。
 */
namespace conf::font
{

/**
 * @brief 加载 UI 字体。
 */
void init_ui_font();

/**
 * @brief 获取 UI 字体。
 * @details 由 init_ui_font() 保证 UI 字体可用。
 * @return UI 字体的只读访问引用。
 */
[[nodiscard]] auto ui_font() -> const sf::Font&;

}
