/**
 * @file game/entity/enemy.cpp
 */

#include "game/entity/enemy.hpp"

#include <random>

#include <SFML/System/Vector2.hpp>

#include "game/entity/slime.hpp"

namespace {

std::mt19937 enemy_random_engine{ std::random_device{}() }; ///< 敌人生成随机数引擎，所有敌人类型共用。

}



namespace game::entity {

auto create_enemy(sf::Vector2f position) -> Enemy
{
    return Enemy{ game::entity::Slime{ create_slime_data(position) } };
}

auto create_enemy_spawn_position(sf::Vector2f player_position, sf::Vector2u screen_size) -> sf::Vector2f
{
    const float half_width{ static_cast<float>(screen_size.x) / 2.0f + EnemySpawnMargin };
    const float half_height{ static_cast<float>(screen_size.y) / 2.0f + EnemySpawnMargin };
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
