/**
 * @file game/world/background.cpp
 */

#include "game/world/background.hpp"

#include <cmath>
#include <cstddef>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/PrimitiveType.hpp>
#include <SFML/Graphics/RenderStates.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Vertex.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>

#include "conf/texture/floor_texture.hpp"

namespace game::world {

void Background::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
    const sf::Vector2u texture_size{ conf::texture::floor_texture().getSize() };
    const sf::Vector2f texture_size_f{
        static_cast<float>(texture_size.x),
        static_cast<float>(texture_size.y)
    };
    const sf::View& view{ target.getView() };
    const sf::Vector2f view_center{ view.getCenter() };
    const sf::Vector2f view_size{ view.getSize() };

    const float left  { view_center.x - view_size.x / 2.0f };
    const float top   { view_center.y - view_size.y / 2.0f };
    const float right { left + view_size.x };
    const float bottom{ top  + view_size.y };

    const int first_column{ static_cast<int>(std::floor(left   / texture_size_f.x)) };
    const int last_column { static_cast<int>(std::ceil (right  / texture_size_f.x)) };
    const int first_row   { static_cast<int>(std::floor(top    / texture_size_f.y)) };
    const int last_row    { static_cast<int>(std::ceil (bottom / texture_size_f.y)) };
    const int columns{ last_column - first_column };
    const int rows   { last_row    - first_row };

    sf::VertexArray vertices{
        sf::PrimitiveType::Triangles,
        static_cast<std::size_t>(columns) * static_cast<std::size_t>(rows) * 6
    };

    std::size_t vertex_index{ 0 };
    for (int row{ first_row }; row < last_row; ++row)
    {
        for (int column{ first_column }; column < last_column; ++column)
        {
            const float tile_left  { static_cast<float>(column) * texture_size_f.x };
            const float tile_top   { static_cast<float>(row)    * texture_size_f.y };
            const float tile_right { tile_left + texture_size_f.x };
            const float tile_bottom{ tile_top  + texture_size_f.y };

            vertices[vertex_index++] = sf::Vertex{ { tile_left, tile_top },     sf::Color::White, { 0.0f,             0.0f } };
            vertices[vertex_index++] = sf::Vertex{ { tile_right, tile_top },    sf::Color::White, { texture_size_f.x, 0.0f } };
            vertices[vertex_index++] = sf::Vertex{ { tile_right, tile_bottom }, sf::Color::White, { texture_size_f.x, texture_size_f.y } };
            vertices[vertex_index++] = sf::Vertex{ { tile_right, tile_bottom }, sf::Color::White, { texture_size_f.x, texture_size_f.y } };
            vertices[vertex_index++] = sf::Vertex{ { tile_left, tile_bottom },  sf::Color::White, { 0.0f,             texture_size_f.y } };
            vertices[vertex_index++] = sf::Vertex{ { tile_left, tile_top },     sf::Color::White, { 0.0f,             0.0f } };
        }
    }

    states.texture = &conf::texture::floor_texture();
    target.draw(vertices, states);
}

}
