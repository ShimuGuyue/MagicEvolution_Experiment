/**
 * @file game/spell/spell.hpp
 */

#pragma once

#include <variant>

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

#include "game/spell/spark.hpp"
#include "game/spell/spell_data.hpp"

/**
 * @namespace game::spell
 * @brief 法术相关类。
 */
namespace game::spell {

/**
 * @brief 所有法术的共用类型。
 */
using Spell = std::variant<
    game::spell::Spark
>;

/**
 * @brief 获取法术属性数据。
 * @param spell 法术对象。
 * @return 法术属性数据的只读引用。
 */
[[nodiscard]] auto spell_data(const Spell& spell) -> const SpellData&;

/**
 * @brief 获取法术贴图。
 * @param spell 法术对象。
 * @return 法术贴图的只读引用。
 */
[[nodiscard]] auto spell_texture(const Spell& spell) -> const sf::Texture&;

/**
 * @brief 获取法术贴图精灵。
 * @param spell 法术对象。
 * @return 法术贴图精灵的只读引用。
 */
[[nodiscard]] auto spell_sprite(const Spell& spell) -> const sf::Sprite&;

/**
 * @brief 施法。
 * @param spell 法术对象。
 */
void cast_spell(Spell& spell);

}
