/**
 * @file conf/texture/slime_texture.hpp
 */

#pragma once

#include <SFML/Graphics/Texture.hpp>

/**
 * @namespace conf::texture
 * @brief 贴图资源相关功能。
 */
namespace conf::texture {

/**
 * @brief 加载史莱姆贴图。
 */
void init_slime_texture();

/**
 * @brief 获取史莱姆贴图。
 * @details 由 init_slime_texture() 保证史莱姆贴图可用。
 * @return 史莱姆贴图的只读引用。
 */
[[nodiscard]] auto slime_texture() -> const sf::Texture&;

}
