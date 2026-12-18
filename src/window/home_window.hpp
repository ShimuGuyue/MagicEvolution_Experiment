/**
 * @file window/home_window.hpp
 */

#pragma once

#include <memory>

#include <SFML/Graphics/Text.hpp>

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
private:
    sf::Text m_start_button;    ///< 开始游戏按钮。
    sf::Text m_settings_button; ///< 设置按钮。
    sf::Text m_quit_button;     ///< 退出游戏按钮。

public:
    /**
     * @brief 构造主页窗口。
     */
    HomeWindow();

    /**
     * @brief 使用已有窗口构造主页窗口。
     * @param window 已有的 SFML 窗口。
     */
    explicit HomeWindow(sf::RenderWindow&& window);

    void update() override;

    [[nodiscard]] auto handle_action() -> std::unique_ptr<Window> override;

protected:
    void process_event(const sf::Event& event) override;

    void render_content(sf::RenderWindow& window) override;

};

}
