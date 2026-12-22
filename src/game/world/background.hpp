/**
 * @file game/world/background.hpp
 */

#pragma once

#include <SFML/Graphics/Drawable.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/System/Vector2.hpp>

/**
 * @namespace game::world
 * @brief 游戏世界相关类。
 */
namespace game::world {

/**
 * @class Background
 * @brief 游戏页面背景。
 */
class Background : public sf::Drawable
{
private:
    sf::VertexArray m_vertices; ///< 背景顶点数组。

public:
    /**
     * @brief 构造背景。
     * @param size 背景尺寸。
     */
    explicit Background(sf::Vector2u size);

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};

}
