/**
 * @file game/world/background.hpp
 */

#pragma once

#include <SFML/Graphics/Drawable.hpp>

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
public:
    /**
     * @brief 构造背景。
     */
    Background() = default;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};

}
