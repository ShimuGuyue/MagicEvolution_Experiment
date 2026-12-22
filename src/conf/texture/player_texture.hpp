/**
 * @file conf/texture/player_texture.hpp
 */

#pragma once

#include <SFML/Graphics/Texture.hpp>

/**
 * @namespace conf::texture
 * @brief 贴图资源相关功能。
 */
namespace conf::texture {

/**
 * @brief 加载玩家贴图。
 */
void init_player_texture();

/**
 * @brief 获取玩家贴图。
 * @details 由 init_player_texture() 保证玩家贴图可用。
 * @return 玩家贴图的只读引用。
 */
[[nodiscard]] auto player_texture() -> const sf::Texture&;

}
