/**
 * @file conf/texture/player_texture.cpp
 */

#include "conf/texture/player_texture.hpp"

#include <cstdlib>
#include <filesystem>

#include <SFML/Graphics/Texture.hpp>
#include <spdlog/spdlog.h>

#include "conf/conf.hpp"

namespace {

sf::Texture player_texture_resource; ///< 唯一的玩家贴图对象。

}



namespace conf::texture {

void init_player_texture()
{
    const auto& path = conf::executable_path();
    const auto texture_path = path.parent_path() / "assets" / "entity" / "player.png";

    if (!player_texture_resource.loadFromFile(texture_path))
    {
        spdlog::error("加载玩家贴图失败：{}", texture_path.string());
        std::exit(1);
    }
}

auto player_texture() -> const sf::Texture&
{
    return player_texture_resource;
}

}
