/**
 * @file game/spell/spark.cpp
 */

#include "game/spell/spark.hpp"

#include <utility>

#include "conf/spell/spell_config.hpp"
#include "conf/texture/spell_texture.hpp"

namespace game::spell {

Spark::Spark(SpellData data)
    : m_data(std::move(data))
    , m_sprite(conf::texture::spark_texture())
{
    m_sprite.setPosition(m_data.position);
}

auto Spark::data() const -> const SpellData&
{
    return m_data;
}

auto Spark::texture() const -> const sf::Texture&
{
    return m_sprite.getTexture();
}

auto Spark::sprite() const -> const sf::Sprite&
{
    return m_sprite;
}

void Spark::set_position(sf::Vector2f position)
{
    m_data.position = position;
    m_sprite.setPosition(position);
}

void Spark::cast()
{ }

auto create_spark() -> Spark
{
    return Spark{ conf::spell::spark_config().data };
}

}
