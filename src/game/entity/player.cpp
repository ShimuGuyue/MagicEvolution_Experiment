/**
 * @file game/entity/player.cpp
 */

#include "game/entity/player.hpp"

#include <SFML/Window/Keyboard.hpp>

#include "conf/entity/entity_config.hpp"
#include "conf/texture/entity_texture.hpp"

namespace {

inline constexpr float MoveSpeed{ 100.0f }; ///< 玩家移动速度，单位为像素每秒。

}



namespace game::entity {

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

void Player::move(float delta_time)
{
    sf::Vector2f direction{ 0.0f, 0.0f };
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        direction.y -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    {
        direction.y += 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        direction.x -= 1.0f;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        direction.x += 1.0f;
    }

    if (direction.lengthSquared() > 0.0f)
    {
        m_data.position += direction.normalized() * MoveSpeed * delta_time;
        m_sprite.setPosition(m_data.position);
    }
}

void Player::attack()
{ }

auto create_player_data() -> EntityData
{
    const auto& config{ conf::entity::player_config() };
    return {
        { 0.0f, 0.0f },
        config.health_max,
        config.health_max,
        config.faction
    };
}

}
