/**
 * @file conf/texture/entity_texture.cpp
 */

#include "conf/texture/entity_texture.hpp"

#include <cstdlib>
#include <filesystem>

#include <SFML/Graphics/Texture.hpp>
#include <spdlog/spdlog.h>

#include "conf/entity/entity_config.hpp"

namespace {

/**
 * @brief 全局唯一实体贴图对象。
 */
sf::Texture player_texture_resource;
sf::Texture slime_texture_resource;

}



namespace conf::texture {

void init_player_texture()
{
    const auto& texture_path = conf::entity::player_config().texture_path;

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

void init_slime_texture()
{
    const auto& texture_path = conf::entity::slime_config().texture_path;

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

void init_all_entity_texture()
{
    init_player_texture();
    init_slime_texture();
}

}
