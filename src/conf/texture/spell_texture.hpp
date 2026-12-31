/**
 * @file conf/texture/spell_texture.hpp
 */

#pragma once

#include <SFML/Graphics/Texture.hpp>

/**
 * @namespace conf::texture
 * @brief 贴图资源相关功能。
 */
namespace conf::texture {

/**
 * @brief 加载火花弹贴图。
 */
void init_spark_texture();

/**
 * @brief 获取火花弹贴图。
 * @details 由 init_spark_texture() 保证火花弹贴图可用。
 * @return 火花弹贴图的只读引用。
 */
[[nodiscard]] auto spark_texture() -> const sf::Texture&;

/**
 * @brief 加载所有法术贴图。
 * @details 调用该文件下所有 init_*_texture() 函数。
 */
void init_all_spell_texture();

}
