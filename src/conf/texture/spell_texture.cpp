/**
 * @file conf/texture/spell_texture.cpp
 */

#include "conf/texture/spell_texture.hpp"

#include <cstdlib>
#include <filesystem>

#include <SFML/Graphics/Texture.hpp>
#include <spdlog/spdlog.h>

#include "conf/spell/spell_config.hpp"

namespace {

/**
 * @brief 全局唯一火花弹贴图。
 */
sf::Texture spark_texture_resource;

}



namespace conf::texture {

void init_spark_texture()
{
    const auto& texture_path{ conf::spell::spark_config().texture_path };

    if (!spark_texture_resource.loadFromFile(texture_path))
    {
        spdlog::error("加载火花弹贴图失败：{}", texture_path.string());
        std::exit(1);
    }
}

auto spark_texture() -> const sf::Texture&
{
    return spark_texture_resource;
}

void init_all_spell_texture()
{
    init_spark_texture();
}

}
