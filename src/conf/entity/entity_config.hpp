/**
 * @file conf/entity/entity_config.hpp
 */

#pragma once

#include <filesystem>
#include <string>

#include "game/entity/faction.hpp"

/**
 * @namespace conf::entity
 * @brief 实体配置相关功能。
 */
namespace conf::entity {

/**
 * @struct EntityConfig
 * @brief 实体默认属性配置。
 * @details 配置中的贴图路径为相对于配置文件所在目录的相对路径。
 */
struct EntityConfig
{
    int id;                              ///< 实体标识符。
    std::string name;                    ///< 名称。
    float health_max;                    ///< 最大生命值。
    float move_speed;                    ///< 移动速度，单位为像素每秒。
    game::entity::Faction faction;       ///< 阵营。
    std::filesystem::path texture_path;  ///< 贴图路径。
};

/**
 * @brief 加载玩家配置。
 */
void init_player_config();

/**
 * @brief 获取玩家配置。
 * @details 由 init_player_config() 保证玩家配置可用。
 * @return 玩家配置的只读引用。
 */
[[nodiscard]] auto player_config() -> const EntityConfig&;

/**
 * @brief 加载史莱姆配置。
 */
void init_slime_config();

/**
 * @brief 获取史莱姆配置。
 * @details 由 init_slime_config() 保证史莱姆配置可用。
 * @return 史莱姆配置的只读引用。
 */
[[nodiscard]] auto slime_config() -> const EntityConfig&;

/**
 * @brief 加载所有实体配置。
 * @details 调用该文件下所有 init_*_config() 函数。
 */
void init_all_entity_config();

}
