/**
 * @file window/settings_window.hpp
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
 * @class SettingsWindow
 * @brief 设置窗口。
 */
class SettingsWindow : public Window
{
public:
    void update() override;

protected:
    void process_event(const sf::Event& event) override;

    void render_content(sf::RenderWindow& window) override;

};

}
