/**
 * @file window/home_window.hpp
 */

#pragma once

#include "window/window.hpp"

/**
 * @namespace window
 * @brief 窗口相关类。
 */
namespace window
{

/**
 * @class HomeWindow
 * @brief 主页窗口。
 */
class HomeWindow : public Window
{
public:
    void update() override;

protected:
    void process_event(const sf::Event& event) override;

    void render_content(sf::RenderWindow& window) override;

};

}
