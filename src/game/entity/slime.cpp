/**
 * @file game/entity/slime.cpp
 */

#include "game/entity/slime.hpp"

#include "conf/texture/slime_texture.hpp"

namespace game::entity {

Slime::Slime(EntityData data)
    : m_data(data)
    , m_sprite(conf::texture::slime_texture())
{
    m_data.faction = Faction::Monster;
    m_sprite.setPosition(m_data.position);
}

auto Slime::data() const -> const EntityData&
{
    return m_data;
}

auto Slime::texture() const -> const sf::Texture&
{
    return m_sprite.getTexture();
}

auto Slime::sprite() const -> const sf::Sprite&
{
    return m_sprite;
}

}
