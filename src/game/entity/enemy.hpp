/**
 * @file game/entity/enemy.hpp
 */

#pragma once

#include <cstddef>
#include <variant>

#include <SFML/System/Vector2.hpp>

#include "game/entity/slime.hpp"

/**
 * @namespace game::entity
 * @brief 实体相关数据。
 */
namespace game::entity {

/**
 * @union Enemy
 * @brief 所有敌人的共用类型。
 */
using Enemy = std::variant<
    game::entity::Slime
>;

inline constexpr float EnemySpawnInterval{ 0.5f }; ///< 敌人生成间隔，所有敌人类型共用，单位为秒。
inline constexpr float EnemySpawnMargin{ 32.0f }; ///< 敌人生成位置超出屏幕的距离，所有敌人类型共用，单位为像素。
inline constexpr std::size_t MaxEnemyCount{ 100 }; ///< 敌人总数量上限，所有敌人类型共用。

/**
 * @brief 创建敌人对象。
 * @param position 敌人初始位置。
 * @return 敌人对象。
 */
[[nodiscard]] auto create_enemy(sf::Vector2f position) -> Enemy;

/**
 * @brief 在屏幕外创建敌人的随机位置。
 * @param player_position 玩家位置。
 * @param screen_size 屏幕尺寸。
 * @return 屏幕外随机位置。
 */
[[nodiscard]] auto create_enemy_spawn_position(
    sf::Vector2f player_position,
    sf::Vector2u screen_size
) -> sf::Vector2f;

}
