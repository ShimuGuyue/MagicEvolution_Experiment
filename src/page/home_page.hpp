/**
 * @file page/home_page.hpp
 */

#pragma once

#include <SFML/Graphics/Text.hpp>

#include "page/page.hpp"

/**
 * @namespace page
 * @brief 页面相关类。
 */
namespace page {

/**
 * @class HomePage
 * @brief 主页页面。
 */
class HomePage : public Page
{
private:
    sf::Text m_start_button;    ///< 开始游戏按钮。
    sf::Text m_test_button;     ///< 测试页面按钮。
    sf::Text m_settings_button; ///< 设置按钮。
    sf::Text m_quit_button;     ///< 退出游戏按钮。

public:
    /**
     * @brief 构造主页页面。
     */
    HomePage();

public:
    void update() override;

    void process_event(const sf::Event& event) override;

    void resize(sf::Vector2u window_size) override;

    void render(sf::RenderWindow& window) const override;

};

}
