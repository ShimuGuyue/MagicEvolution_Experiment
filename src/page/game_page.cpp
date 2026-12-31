/**
 * @file page/game_page.cpp
 */

#include "page/game_page.hpp"

#include <algorithm>
#include <variant>

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>

#include "game/entity/enemy.hpp"
#include "game/entity/player.hpp"

namespace {

constexpr sf::Vector2u BasePixelSize{ 512, 320 }; ///< 游戏页面基础像素尺寸。

}



namespace page {

GamePage::GamePage()
    : m_player(game::entity::create_player_data())
    , m_background()
    , m_enemies()
    , m_inventory()
    , m_inventory_ui()
    , m_clock()
    , m_spawn_elapsed(0.0f)
{
    m_enemies.reserve(game::entity::MaxEnemyCount);
}

void GamePage::update()
{
    const float delta_time{ m_clock.restart().asSeconds() };
    m_player.move(delta_time);

    for (auto& enemy : m_enemies)
    {
        std::visit(
            [&](auto& enemy_object) -> void
            {
                enemy_object.move(delta_time, m_player.data().position);
            },
            enemy
        );
    }

    if (m_enemies.size() < game::entity::MaxEnemyCount)
    {
        m_spawn_elapsed += delta_time;
        while (m_spawn_elapsed >= game::entity::EnemySpawnInterval && m_enemies.size() < game::entity::MaxEnemyCount)
        {
            m_spawn_elapsed -= game::entity::EnemySpawnInterval;
            const sf::Vector2f spawn_position{
                game::entity::create_enemy_spawn_position(m_player.data().position, BasePixelSize)
            };
            m_enemies.emplace_back(game::entity::create_enemy(spawn_position));
        }
    }
}

void GamePage::process_event(const sf::Event& event)
{
    m_inventory.process_event(event);
}

void GamePage::resize(sf::Vector2u window_size)
{ }

void GamePage::render(sf::RenderWindow& window) const
{
    const sf::Vector2u window_size{ window.getSize() };
    // 计算不超过窗口的最大整数缩放倍数。
    const auto scale = std::min<uint32_t>(
        window_size.x / BasePixelSize.x,
        window_size.y / BasePixelSize.y
    );
    if (scale == 0)
        return;

    const sf::Vector2u scaled_size{
        BasePixelSize.x * scale,
        BasePixelSize.y * scale
    };
    const sf::Vector2u offset{
        (window_size.x - scaled_size.x) / 2,
        (window_size.y - scaled_size.y) / 2
    };
    // 将基础像素区域居中显示，窗口剩余区域保留黑边。
    const sf::FloatRect viewport{
        {
            static_cast<float>(offset.x) / static_cast<float>(window_size.x),
            static_cast<float>(offset.y) / static_cast<float>(window_size.y)
        },
        {
            static_cast<float>(scaled_size.x) / static_cast<float>(window_size.x),
            static_cast<float>(scaled_size.y) / static_cast<float>(window_size.y)
        }
    };
    const sf::Vector2f base_size{
        static_cast<float>(BasePixelSize.x),
        static_cast<float>(BasePixelSize.y)
    };

    const sf::View previous_view{ window.getView() };

    // 视野以玩家为中心，背景随镜头滚动，保持玩家居中。
    sf::View world_view{ m_player.data().position, base_size };
    world_view.setViewport(viewport);
    window.setView(world_view);
    window.draw(m_background);
    for (const auto& enemy : m_enemies)
    {
        std::visit(
            [&](const auto& enemy_object) -> void
            {
                window.draw(enemy_object.sprite());
            },
            enemy
        );
    }
    window.draw(m_player.sprite());
    window.setView(previous_view);

    if (m_inventory.is_open())
        m_inventory_ui.render(window, offset, scale);
}

}
