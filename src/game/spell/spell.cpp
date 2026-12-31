/**
 * @file game/spell/spell.cpp
 */

#include "game/spell/spell.hpp"

#include <variant>

namespace game::spell {

auto spell_data(const Spell& spell) -> const SpellData&
{
    return std::visit(
        [](const auto& spell_object) -> const SpellData&
        {
            return spell_object.data();
        },
        spell
    );
}

auto spell_texture(const Spell& spell) -> const sf::Texture&
{
    return std::visit(
        [](const auto& spell_object) -> const sf::Texture&
        {
            return spell_object.texture();
        },
        spell
    );
}

auto spell_sprite(const Spell& spell) -> const sf::Sprite&
{
    return std::visit(
        [](const auto& spell_object) -> const sf::Sprite&
        {
            return spell_object.sprite();
        },
        spell
    );
}

void cast_spell(Spell& spell)
{
    std::visit(
        [](auto& spell_object) -> void
        {
            spell_object.cast();
        },
        spell
    );
}

}
