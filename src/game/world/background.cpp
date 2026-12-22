/**
 * @file game/world/background.cpp
 */

#include "game/world/background.hpp"

#include <cstddef>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/PrimitiveType.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Vertex.hpp>

#include "conf/texture/floor_texture.hpp"

namespace game::world {

Background::Background(sf::Vector2u size)
    : m_vertices(sf::PrimitiveType::Triangles)
{
    const sf::Vector2u tile_size{ conf::texture::floor_texture().getSize() };
    const uint32_t columns{ size.x / tile_size.x };
    const uint32_t rows{ size.y / tile_size.y };
    const sf::Vector2f tile_size_f{
        static_cast<float>(tile_size.x),
        static_cast<float>(tile_size.y)
    };

    m_vertices.resize(static_cast<std::size_t>(columns) * rows * 6);

    std::size_t vertex_index{ 0 };
    for (uint32_t row{ 0 }; row < rows; ++row)
    {
        for (uint32_t column{ 0 }; column < columns; ++column)
        {
            const float left  { static_cast<float>(column * tile_size.x) };
            const float top   { static_cast<float>(row    * tile_size.y) };
            const float right { left + tile_size_f.x };
            const float bottom{ top  + tile_size_f.y };

            m_vertices[vertex_index++] = sf::Vertex{ { left, top },     sf::Color::White, { 0.0f,          0.0f } };
            m_vertices[vertex_index++] = sf::Vertex{ { right, top },    sf::Color::White, { tile_size_f.x, 0.0f } };
            m_vertices[vertex_index++] = sf::Vertex{ { right, bottom }, sf::Color::White, { tile_size_f.x, tile_size_f.y } };
            m_vertices[vertex_index++] = sf::Vertex{ { right, bottom }, sf::Color::White, { tile_size_f.x, tile_size_f.y } };
            m_vertices[vertex_index++] = sf::Vertex{ { left, bottom },  sf::Color::White, { 0.0f,          tile_size_f.y } };
            m_vertices[vertex_index++] = sf::Vertex{ { left, top },     sf::Color::White, { 0.0f,          0.0f } };
        }
    }
}

void Background::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    states.texture = &conf::texture::floor_texture();
    target.draw(m_vertices, states);
}

}
