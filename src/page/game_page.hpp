/**
 * @file page/game_page.hpp
 */

#pragma once

#include <vector>

#include <SFML/System/Clock.hpp>

#include "game/entity/enemy.hpp"
#include "game/entity/player.hpp"
#include "game/inventory/inventory.hpp"
#include "game/world/background.hpp"
#include "page/page.hpp"
#include "ui/inventory_ui.hpp"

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
    game::entity::Player m_player;              ///< 玩家对象。
    game::world::Background m_background;       ///< 游戏背景。
    std::vector<game::entity::Enemy> m_enemies; ///< 敌人列表。
    game::inventory::Inventory m_inventory;     ///< 背包。
    ui::InventoryUI m_inventory_ui;             ///< 背包界面。
    sf::Clock m_clock;                          ///< 游戏页面更新时钟。
    float m_spawn_elapsed;                      ///< 敌人生成计时，单位为秒。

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
