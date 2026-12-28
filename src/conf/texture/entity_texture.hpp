/**
 * @file conf/texture/entity_texture.hpp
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

/**
 * @brief 加载所有实体贴图。
 * @details 调用该文件下所有 init_*_texture() 函数。
 */
void init_all_entity_texture();

}
