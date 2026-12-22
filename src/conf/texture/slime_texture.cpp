/**
 * @file conf/texture/slime_texture.cpp
 */

#include "conf/texture/slime_texture.hpp"

#include <cstdlib>
#include <filesystem>

#include <SFML/Graphics/Texture.hpp>
#include <spdlog/spdlog.h>

#include "conf/conf.hpp"

namespace {

sf::Texture slime_texture_resource; ///< 唯一的史莱姆贴图对象。

}



namespace conf::texture {

void init_slime_texture()
{
    const auto& path = conf::executable_path();
    const auto texture_path = path.parent_path() / "assets" / "entity" / "slime.png";

    if (!slime_texture_resource.loadFromFile(texture_path))
    {
        spdlog::error("加载史莱姆贴图失败：{}", texture_path.string());
        std::exit(1);
    }
}

auto slime_texture() -> const sf::Texture&
{
    return slime_texture_resource;
}

}
