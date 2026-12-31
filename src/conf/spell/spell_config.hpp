/**
 * @file conf/spell/spell_config.hpp
 */

#pragma once

#include <filesystem>

#include "game/spell/spell_data.hpp"

/**
 * @namespace conf::spell
 * @brief 法术配置相关功能。
 */
namespace conf::spell {

/**
 * @struct SpellConfig
 * @brief 法术默认属性配置。
 * @details 配置中的贴图路径为相对于配置文件所在目录的相对路径。
 */
struct SpellConfig
{
    game::spell::SpellData data;         ///< 法术共有属性数据。
    std::filesystem::path texture_path;  ///< 贴图路径。
};

/**
 * @brief 加载火花弹配置。
 */
void init_spark_config();

/**
 * @brief 获取火花弹配置。
 * @details 由 init_spark_config() 保证火花弹配置可用。
 * @return 火花弹配置的只读引用。
 */
[[nodiscard]] auto spark_config() -> const SpellConfig&;

/**
 * @brief 加载所有法术配置。
 * @details 调用该文件下所有 init_*_config() 函数。
 */
void init_all_spell_config();

}
