/**
 * @file game/spell/spell.cpp
 */

#include "game/spell/spell.hpp"

#include <optional>
#include <string_view>
#include <variant>

#include "conf/spell/spell_config.hpp"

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

auto create_spell_by_id(int id) -> std::optional<Spell>
{
    if (conf::spell::spark_config().data.id == id)
        return Spell{ create_spark() };

    return std::nullopt;
}

auto create_spell_by_name(std::string_view name) -> std::optional<Spell>
{
    if (std::string_view{ conf::spell::spark_config().data.name } == name)
        return Spell{ create_spark() };

    return std::nullopt;
}

void set_spell_position(Spell& spell, sf::Vector2f position)
{
    std::visit(
        [position](auto& spell_object) -> void
        {
            spell_object.set_position(position);
        },
        spell
    );
}

}
