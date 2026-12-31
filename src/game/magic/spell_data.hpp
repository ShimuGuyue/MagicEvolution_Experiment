/**
 * @file game/magic/spell_data.hpp
 */

#pragma once

#include <string>

/**
 * @namespace game::magic
 * @brief 法术与法杖相关类。
 */
namespace game::magic {

/**
 * @struct SpellData
 * @brief 法术共有属性数据。
 */
struct SpellData
{
    std::string name;         ///< 法术名称。
    std::string type;         ///< 法术类型。
    float       mana_consume; ///< 法力消耗。
    float       power;        ///< 威力。
    float       speed;        ///< 速度，单位为像素每秒。
};

}
