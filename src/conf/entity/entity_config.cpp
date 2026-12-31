/**
 * @file conf/entity/entity_config.cpp
 */

#include "conf/entity/entity_config.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>

#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

#include "conf/conf.hpp"

namespace {

/**
 * @brief 全局唯一实体默认数据。
 */
conf::entity::EntityConfig player_config_resource;
conf::entity::EntityConfig slime_config_resource;

/**
 * @brief 将阵营名称转换为阵营枚举。
 * @param name 阵营名称。
 * @return 阵营枚举；名称无效时为无阵营。
 */
[[nodiscard]] auto parse_faction(std::string_view name) -> game::entity::Faction
{
    using game::entity::Faction;
    if (name == "None")
        return Faction::None;
    if (name == "Human")
        return Faction::Human;
    if (name == "Monster")
        return Faction::Monster;

    spdlog::error("加载实体配置失败：阵营 {} 无效。", name);
    std::exit(1);
}

/**
 * @brief 从 JSON 文件加载实体配置。
 * @param path 配置文件路径。
 * @return 实体配置。
 */
[[nodiscard]] auto load_entity_config(const std::filesystem::path& path) -> conf::entity::EntityConfig
{
    // 检查配置文件可读
    std::ifstream file{ path };
    if (!file.is_open())
    {
        spdlog::error("加载实体配置失败：无法打开文件 [{}]", path.string());
        std::exit(1);
    }

    nlohmann::json json;
    file >> json;

    // 检查配置文件结构
    if (!json.is_object())
    {
        spdlog::error("加载实体配置失败：[{}] 配置文件不合法。", path.string());
        std::exit(1);
    }

    // 检查标识字段：id
    if (!json.contains("id") || !json["id"].is_number_integer())
    {
        spdlog::error("加载实体配置失败：配置文件 [{}] 缺少整数字段 [id]。", path.string());
        std::exit(1);
    }
    const int id{ json["id"].get<int>() };

    // 检查名称字段：name
    if (!json.contains("name") || !json["name"].is_string())
    {
        spdlog::error("加载实体配置失败：配置文件 [{}] 缺少字符串字段 [name]。", path.string());
        std::exit(1);
    }
    const auto name{ json["name"].get<std::string>() };
    if (name.empty())
    {
        spdlog::error("加载实体配置失败：配置文件 [{}] 的 [name] 字段不能为空。", path.string());
        std::exit(1);
    }

    // 检查最大生命值字段：health_max
    if (!json.contains("health_max") || !json["health_max"].is_number())
    {
        spdlog::error("加载实体配置失败：配置文件 [{}] 缺少数字字段：[health_max]。", path.string());
        std::exit(1);
    }
    const float health_max{ json["health_max"].get<float>() };
    if (health_max <= 0.0f)
    {
        spdlog::error("加载实体配置失败：配置文件 [{}] 的 [health_max] 字段值需大于 0。", path.string());
        std::exit(1);
    }

    // 检查移动速度字段：move_speed
    if (!json.contains("move_speed") || !json["move_speed"].is_number())
    {
        spdlog::error("加载实体配置失败：配置文件 [{}] 缺少数字字段：[move_speed]。", path.string());
        std::exit(1);
    }
    const float move_speed{ json["move_speed"].get<float>() };
    if (move_speed < 0.0f)
    {
        spdlog::error("加载实体配置失败：配置文件 [{}] 的 [move_speed] 字段值需大于等于 0。", path.string());
        std::exit(1);
    }

    // 检查阵营字段：faction
    if (!json.contains("faction") || !json["faction"].is_string())
    {
        spdlog::error("加载实体配置失败：配置文件 [{}] 缺少字符串字段 [faction]。", path.string());
        std::exit(1);
    }
    const auto faction_name{ json["faction"].get<std::string>() };
    const auto faction{ parse_faction(faction_name) };

    // 检查贴图路径字段：texture_path
    if (!json.contains("texture_path") || !json["texture_path"].is_string())
    {
        spdlog::error("加载实体配置失败：配置文件 [{}] 缺少字符串字段 [texture_path]。", path.string());
        std::exit(1);
    }
    const std::filesystem::path texture_path{ json["texture_path"].get<std::string>() };
    if (texture_path.empty())
    {
        spdlog::error("加载实体配置失败：{} 的 texture_path 不能为空", path.string());
        std::exit(1);
    }

    return conf::entity::EntityConfig{
        id,
        name,
        health_max,
        move_speed,
        faction,
        path.parent_path() / texture_path
    };
}

}



namespace conf::entity {

void init_player_config()
{
    const auto config_path{
        conf::executable_path().parent_path() / "assets" / "entity" / "player.json"
    };
    player_config_resource = load_entity_config(config_path);
}

auto player_config() -> const EntityConfig&
{
    return player_config_resource;
}

void init_slime_config()
{
    const auto config_path{
        conf::executable_path().parent_path() / "assets" / "entity" / "slime.json"
    };
    slime_config_resource = load_entity_config(config_path);
}

auto slime_config() -> const EntityConfig&
{
    return slime_config_resource;
}

void init_all_entity_config()
{
    init_player_config();
    init_slime_config();
}

}
