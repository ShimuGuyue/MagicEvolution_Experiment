/**
 * @file page/game_page.cpp
 */

#include "page/game_page.hpp"

#include <algorithm>
#include <cstddef>
#include <random>
#include <variant>

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>

#include "game/entity/entity_data.hpp"
#include "game/entity/slime.hpp"

namespace {

inline constexpr sf::Vector2u BasePixelSize{ 512, 320 }; ///< 游戏页面基础像素尺寸。
inline constexpr float EnemySpawnInterval{ 0.5f }; ///< 敌人生成间隔，所有敌人类型共用，单位为秒。
inline constexpr float EnemySpawnMargin{ 32.0f }; ///< 敌人生成位置超出屏幕的距离，所有敌人类型共用，单位为像素。
inline constexpr std::size_t MaxEnemyCount{ 100 }; ///< 敌人总数量上限，所有敌人类型共用。
std::mt19937 enemy_random_engine{ std::random_device{}() }; ///< 敌人生成随机数引擎，所有敌人类型共用。

/**
 * @brief 创建玩家实体属性数据。
 * @return 玩家实体属性数据。
 */
[[nodiscard]] auto create_player_data() -> game::entity::EntityData
{
    return {
        { 0.0f, 0.0f },
        100.0f,
        100.0f,
        game::entity::Faction::Human
    };
}

/**
 * @brief 创建史莱姆实体属性数据。
 * @param position 史莱姆初始位置。
 * @return 史莱姆实体属性数据。
 */
[[nodiscard]] auto create_slime_data(sf::Vector2f position) -> game::entity::EntityData
{
    return {
        position,
        100.0f,
        100.0f,
        game::entity::Faction::Monster
    };
}

/**
 * @brief 创建敌人对象。
 * @param position 敌人初始位置。
 * @return 敌人对象。
 */
[[nodiscard]] auto create_enemy(sf::Vector2f position) -> game::entity::Enemy
{
    return game::entity::Enemy{ game::entity::Slime{ create_slime_data(position) } };
}

/**
 * @brief 在屏幕外创建敌人的随机位置。
 * @param player_position 玩家位置。
 * @return 屏幕外随机位置。
 */
[[nodiscard]] auto create_enemy_spawn_position(sf::Vector2f player_position) -> sf::Vector2f
{
    const float half_width{ static_cast<float>(BasePixelSize.x) / 2.0f + EnemySpawnMargin };
    const float half_height{ static_cast<float>(BasePixelSize.y) / 2.0f + EnemySpawnMargin };
    std::uniform_int_distribution<int> side_distribution{ 0, 3 };
    std::uniform_real_distribution<float> horizontal_distribution{ -half_width, half_width };
    std::uniform_real_distribution<float> vertical_distribution{ -half_height, half_height };

    sf::Vector2f offset{ 0.0f, 0.0f };
    switch (side_distribution(enemy_random_engine))
    {
    case 0:
        offset = { horizontal_distribution(enemy_random_engine), -half_height };
        break;

    case 1:
        offset = { horizontal_distribution(enemy_random_engine), half_height };
        break;

    case 2:
        offset = { -half_width, vertical_distribution(enemy_random_engine) };
        break;

    case 3:
        offset = { half_width, vertical_distribution(enemy_random_engine) };
        break;

    }
    return player_position + offset;
}

}



namespace page {

GamePage::GamePage()
    : m_player(create_player_data())
    , m_background()
    , m_enemies()
    , m_clock()
    , m_spawn_elapsed(0.0f)
{
    m_enemies.reserve(MaxEnemyCount);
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

    if (m_enemies.size() < MaxEnemyCount)
    {
        m_spawn_elapsed += delta_time;
        while (m_spawn_elapsed >= EnemySpawnInterval && m_enemies.size() < MaxEnemyCount)
        {
            m_spawn_elapsed -= EnemySpawnInterval;
            const sf::Vector2f spawn_position{ create_enemy_spawn_position(m_player.data().position) };
            m_enemies.emplace_back(create_enemy(spawn_position));
        }
    }
}

void GamePage::process_event(const sf::Event& event)
{ }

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
}

}
