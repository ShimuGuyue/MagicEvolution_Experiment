/**
 * @file game/spell/spell_data.hpp
 */

#pragma once

#include <string>

#include <SFML/System/Vector2.hpp>

/**
 * @namespace game::spell
 * @brief 法术相关类。
 */
namespace game::spell {

/**
 * @struct SpellData
 * @brief 法术共有属性数据。
 */
struct SpellData
{
    int id;                   ///< 法术标识符。
    std::string name;         ///< 法术名称。
    std::string type;         ///< 法术类型。
    float       mana_consume; ///< 法力消耗。
    float       power;        ///< 威力。
    float       speed;        ///< 速度，单位为像素每秒。
    sf::Vector2f position;    ///< 位置。
};

}
