/**
 * @file ui/mouse_cursor.hpp
 */

#pragma once

#include <SFML/Graphics/RenderWindow.hpp>

/**
 * @namespace ui
 * @brief 界面相关类。
 */
namespace ui {

/**
 * @brief 初始化鼠标指针资源。
 */
void init_mouse_cursor();

/**
 * @brief 隐藏系统鼠标指针。
 * @details 调用后由 render_mouse_cursor() 负责绘制窗口内的鼠标指针。
 * @param window 目标窗口。
 */
void hide_system_mouse_cursor(sf::RenderWindow& window);

/**
 * @brief 渲染鼠标指针。
 * @details 以窗口默认视图绘制，不受页面视图缩放与滚动影响。
 * @param window 目标窗口。
 */
void render_mouse_cursor(sf::RenderWindow& window);

}
