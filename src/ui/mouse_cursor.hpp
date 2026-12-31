/**
 * @file ui/mouse_cursor.hpp
 */

#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>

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
 * @brief 获取鼠标指针在窗口中的位置。
 * @details 返回窗口坐标系下的像素位置，不受页面视图缩放与滚动影响。
 * @param window 目标窗口。
 * @return 鼠标指针位置。
 */
[[nodiscard]] auto mouse_position(const sf::RenderWindow& window) -> sf::Vector2f;

/**
 * @brief 获取最近一次记录的鼠标指针窗口位置。
 * @details 位置由 mouse_position(window) 更新，供无法访问窗口的页面查询。
 * @return 鼠标指针位置。
 */
[[nodiscard]] auto last_mouse_position() -> sf::Vector2f;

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
