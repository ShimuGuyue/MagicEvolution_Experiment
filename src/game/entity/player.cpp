/**
 * @file game/entity/player.cpp
 */

#include "game/entity/player.hpp"

#include "conf/texture/player_texture.hpp"

namespace game::entity
{

Player::Player(EntityData data)
    : m_data(data)
    , m_sprite(conf::texture::player_texture())
{
    m_sprite.setPosition(m_data.position);
}

auto Player::data() const -> const EntityData&
{
    return m_data;
}

auto Player::texture() const -> const sf::Texture&
{
    return m_sprite.getTexture();
}

auto Player::sprite() const -> const sf::Sprite&
{
    return m_sprite;
}

void Player::move()
{ }

void Player::attack()
{ }

}
