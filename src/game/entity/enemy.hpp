/**
 * @file game/entity/enemy.hpp
 */

#pragma once

#include <variant>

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

}
