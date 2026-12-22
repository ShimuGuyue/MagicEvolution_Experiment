/**
 * @file conf/texture/floor_texture.hpp
 */

#pragma once

#include <SFML/Graphics/Texture.hpp>

/**
 * @namespace conf::texture
 * @brief 贴图资源相关功能。
 */
namespace conf::texture {

/**
 * @brief 加载地板贴图。
 */
void init_floor_texture();

/**
 * @brief 获取地板贴图。
 * @details 由 init_floor_texture() 保证地板贴图可用。
 * @return 地板贴图的只读引用。
 */
[[nodiscard]] auto floor_texture() -> const sf::Texture&;

}
