/**
 * @file window/game_window.hpp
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
 * @class GameWindow
 * @brief 游戏窗口。
 */
class GameWindow : public Window
{
private:
    sf::Text m_title_text; ///< 页面标题文本。

public:
    /**
     * @brief 构造游戏窗口。
     */
    GameWindow();

    void update() override;

    [[nodiscard]] auto handle_action() -> std::unique_ptr<Window> override;

protected:
    void process_event(const sf::Event& event) override;

    void render_content(sf::RenderWindow& window) override;

};

}
