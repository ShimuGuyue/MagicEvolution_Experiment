/**
 * @file conf/texture/floor_texture.cpp
 */

#include "conf/texture/floor_texture.hpp"

#include <cstdlib>
#include <filesystem>

#include <SFML/Graphics/Texture.hpp>
#include <spdlog/spdlog.h>

#include "conf/conf.hpp"

namespace {

sf::Texture floor_texture_resource; ///< 唯一的地板贴图对象。

}



namespace conf::texture {

void init_floor_texture()
{
    const auto& path = conf::executable_path();
    const auto texture_path = path.parent_path() / "assets" / "image" / "floor" / "floor.png";

    if (!floor_texture_resource.loadFromFile(texture_path))
    {
        spdlog::error("加载地板贴图失败：{}", texture_path.string());
        std::exit(1);
    }
}

auto floor_texture() -> const sf::Texture&
{
    return floor_texture_resource;
}

}
