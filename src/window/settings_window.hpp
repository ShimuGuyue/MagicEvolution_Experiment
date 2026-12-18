/**
 * @file window/settings_window.hpp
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
 * @class SettingsWindow
 * @brief 设置窗口。
 */
class SettingsWindow : public Window
{
private:
    sf::Text m_title_text; ///< 页面标题文本。

public:
    /**
     * @brief 构建设置窗口。
     */
    SettingsWindow();

    /**
     * @brief 使用已有窗口构建设置窗口。
     * @param window 已有的 SFML 窗口。
     */
    explicit SettingsWindow(sf::RenderWindow&& window);

    void update() override;

    [[nodiscard]] auto handle_action() -> std::unique_ptr<Window> override;

protected:
    void process_event(const sf::Event& event) override;

    void render_content(sf::RenderWindow& window) override;

};

}
