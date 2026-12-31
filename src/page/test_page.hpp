/**
 * @file page/test_page.hpp
 */

#pragma once

#include <string_view>
#include <vector>

#include <SFML/System/Clock.hpp>

#include "game/entity/player.hpp"
#include "game/inventory/inventory.hpp"
#include "game/spell/spell.hpp"
#include "game/world/background.hpp"
#include "page/page.hpp"
#include "ui/input_box.hpp"
#include "ui/inventory_ui.hpp"

/**
 * @namespace page
 * @brief 页面相关类。
 */
namespace page {

/**
 * @class TestPage
 * @brief 测试页面。
 * @details 与游戏页面相同，但不执行敌人生成逻辑。
 */
class TestPage : public Page
{
private:
    game::entity::Player m_player;              ///< 玩家对象。
    game::world::Background m_background;       ///< 游戏背景。
    game::inventory::Inventory m_inventory;     ///< 背包。
    ui::InventoryUI m_inventory_ui;             ///< 背包界面。
    ui::InputBox m_input_box;                   ///< 输入框。
    sf::Clock m_clock;                          ///< 测试页面更新时钟。
    std::vector<game::spell::Spell> m_spells;   ///< 法术列表。
    sf::Vector2u m_window_size;                 ///< 窗口大小。

private:
    /**
     * @brief 将窗口位置转换为游戏世界位置。
     * @param window_position 窗口位置。
     * @return 游戏世界位置。
     */
    [[nodiscard]] auto window_to_world(sf::Vector2f window_position) const -> sf::Vector2f;

    /**
     * @brief 处理输入框提交的命令。
     * @param command 命令文本。
     */
    void process_input_command(std::string_view command);

public:
    /**
     * @brief 构造测试页面。
     */
    TestPage();

public:
    void update() override;

    void process_event(const sf::Event& event) override;

    void resize(sf::Vector2u window_size) override;

    void render(sf::RenderWindow& window) const override;

};

}
