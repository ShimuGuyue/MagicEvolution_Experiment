/**
 * @file page/game_page.hpp
 */

#pragma once

#include <SFML/System/Clock.hpp>

#include "game/entity/player.hpp"
#include "game/world/background.hpp"
#include "page/page.hpp"

/**
 * @namespace page
 * @brief 页面相关类。
 */
namespace page {

/**
 * @class GamePage
 * @brief 游戏页面。
 */
class GamePage : public Page
{
private:
    game::entity::Player m_player;        ///< 玩家对象。
    game::world::Background m_background; ///< 游戏背景。
    sf::Clock m_clock;                    ///< 游戏页面更新时钟。

public:
    /**
     * @brief 构造游戏页面。
     */
    GamePage();

public:
    void update() override;

    void process_event(const sf::Event& event) override;

    void resize(sf::Vector2u window_size) override;

    void render(sf::RenderWindow& window) const override;

};

}
