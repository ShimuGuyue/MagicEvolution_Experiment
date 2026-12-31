/**
 * @file conf/spell/spell_config.cpp
 */

#include "conf/spell/spell_config.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

#include "conf/conf.hpp"

namespace {

/**
 * @brief 全局唯一火花弹配置。
 */
conf::spell::SpellConfig spark_config_resource;

/**
 * @brief 从 JSON 文件加载法术配置。
 * @param path 配置文件路径。
 * @return 法术配置。
 */
[[nodiscard]] auto load_spell_config(const std::filesystem::path& path) -> conf::spell::SpellConfig
{
    // 检查配置文件可读
    std::ifstream file{ path };
    if (!file.is_open())
    {
        spdlog::error("加载法术配置失败：无法打开文件 [{}]", path.string());
        std::exit(1);
    }

    nlohmann::json json;
    file >> json;

    // 检查配置文件结构
    if (!json.is_object())
    {
        spdlog::error("加载法术配置失败：[{}] 配置文件不合法。", path.string());
        std::exit(1);
    }

    // 检查标识字段：id
    if (!json.contains("id") || !json["id"].is_number_integer())
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 缺少整数字段 [id]。", path.string());
        std::exit(1);
    }
    const int id{ json["id"].get<int>() };

    // 检查名称字段：name
    if (!json.contains("name") || !json["name"].is_string())
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 缺少字符串字段 [name]。", path.string());
        std::exit(1);
    }
    const auto name{ json["name"].get<std::string>() };
    if (name.empty())
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 的 [name] 字段不能为空。", path.string());
        std::exit(1);
    }

    // 检查类型字段：type
    if (!json.contains("type") || !json["type"].is_string())
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 缺少字符串字段 [type]。", path.string());
        std::exit(1);
    }
    const auto type{ json["type"].get<std::string>() };
    if (type.empty())
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 的 [type] 字段不能为空。", path.string());
        std::exit(1);
    }

    // 检查法力消耗字段：mana_consume
    if (!json.contains("mana_consume") || !json["mana_consume"].is_number())
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 缺少数字字段 [mana_consume]。", path.string());
        std::exit(1);
    }
    const float mana_consume{ json["mana_consume"].get<float>() };
    if (mana_consume < 0.0f)
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 的 [mana_consume] 字段值需大于等于 0。", path.string());
        std::exit(1);
    }

    // 检查威力字段：power
    if (!json.contains("power") || !json["power"].is_number())
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 缺少数字字段 [power]。", path.string());
        std::exit(1);
    }
    const float power{ json["power"].get<float>() };
    if (power < 0.0f)
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 的 [power] 字段值需大于等于 0。", path.string());
        std::exit(1);
    }

    // 检查速度字段：speed
    if (!json.contains("speed") || !json["speed"].is_number())
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 缺少数字字段 [speed]。", path.string());
        std::exit(1);
    }
    const float speed{ json["speed"].get<float>() };
    if (speed < 0.0f)
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 的 [speed] 字段值需大于等于 0。", path.string());
        std::exit(1);
    }

    // 检查贴图路径字段：texture_path
    if (!json.contains("texture_path") || !json["texture_path"].is_string())
    {
        spdlog::error("加载法术配置失败：配置文件 [{}] 缺少字符串字段 [texture_path]。", path.string());
        std::exit(1);
    }
    const std::filesystem::path texture_path{ json["texture_path"].get<std::string>() };
    if (texture_path.empty())
    {
        spdlog::error("加载法术配置失败：{} 的 texture_path 不能为空。", path.string());
        std::exit(1);
    }

    return conf::spell::SpellConfig{
        game::spell::SpellData{
            id,
            name,
            type,
            mana_consume,
            power,
            speed,
            { 0.0f, 0.0f }
        },
        path.parent_path() / texture_path
    };
}

}



namespace conf::spell {

void init_spark_config()
{
    const auto config_path{
        conf::executable_path().parent_path() / "assets" / "spell" / "spark.json"
    };
    spark_config_resource = load_spell_config(config_path);
}

auto spark_config() -> const SpellConfig&
{
    return spark_config_resource;
}

void init_all_spell_config()
{
    init_spark_config();
}

}
