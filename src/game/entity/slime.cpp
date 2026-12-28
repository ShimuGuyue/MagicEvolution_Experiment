/**
 * @file game/entity/slime.cpp
 */

#include "game/entity/slime.hpp"

#include <algorithm>

#include <SFML/System/Vector2.hpp>

#include "conf/entity/entity_config.hpp"
#include "conf/texture/entity_texture.hpp"

namespace {

inline constexpr float MoveSpeed{ 30.0f }; ///< 史莱姆移动速度，单位为像素每秒。

}



namespace game::entity {

Slime::Slime(EntityData data)
    : m_data(data)
    , m_sprite(conf::texture::slime_texture())
{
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

void Slime::move(float delta_time, const sf::Vector2f& target_position)
{
    const sf::Vector2f offset{ target_position - m_data.position };
    const float distance{ offset.length() };
    if (distance > 0.0f)
    {
        const float step{ std::min(MoveSpeed * delta_time, distance) };
        m_data.position += offset / distance * step;
        m_sprite.setPosition(m_data.position);
    }
}

auto create_slime_data(sf::Vector2f position) -> EntityData
{
    const auto& config{ conf::entity::slime_config() };
    return {
        position,
        config.health_max,
        config.health_max,
        config.faction
    };
}

}
