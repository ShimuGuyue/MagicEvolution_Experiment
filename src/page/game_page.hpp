/**
 * @file page/game_page.hpp
 */

#pragma once

#include <SFML/Graphics/Text.hpp>

#include "page/page.hpp"

/**
 * @namespace page
 * @brief 页面相关类。
 */
namespace page
{

/**
 * @class GamePage
 * @brief 游戏页面。
 */
class GamePage : public Page
{
private:
    sf::Text m_title_text; ///< 页面标题文本。

public:
    /**
     * @brief 构造游戏页面。
     */
    GamePage();

    void update() override;

    void process_event(const sf::Event& event) override;

    void resize(sf::Vector2u window_size) override;

    void render(sf::RenderWindow& window) const override;

};

}
