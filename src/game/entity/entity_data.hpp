/**
 * @file game/entity/entity_data.hpp
 */

#pragma once

#include <string>

#include <SFML/System/Vector2.hpp>

#include "game/entity/faction.hpp"

/**
 * @namespace game::entity
 * @brief 实体相关数据。
 */
namespace game::entity {

/**
 * @struct EntityData
 * @brief 实体共有属性数据。
 */
struct EntityData
{
    int id;                        ///< 实体标识符。
    std::string name;              ///< 名称。
    sf::Vector2f position;         ///< 位置。
    float health;                  ///< 当前生命值。
    float health_max;              ///< 最大生命值。
    float move_speed;              ///< 移动速度，单位为像素每秒。
    game::entity::Faction faction; ///< 阵营。
};

}
