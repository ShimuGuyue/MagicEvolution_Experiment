/**
 * @file conf/conf.cpp
 */

#include "conf/conf.hpp"

#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <vector>

#include <spdlog/spdlog.h>
#include <windows.h>

#include "conf/entity/entity_config.hpp"
#include "conf/font/ui_font.hpp"
#include "conf/spell/spell_config.hpp"
#include "conf/texture/entity_texture.hpp"
#include "conf/texture/floor_texture.hpp"
#include "conf/texture/spell_texture.hpp"

namespace {

std::filesystem::path executable_path_resource; ///< 唯一的可执行文件路径。

}



namespace conf {

void init_executable_path()
{
    std::vector<wchar_t> buffer(MAX_PATH);
    while (true)
    {
        const auto length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
        if (length == 0)
            break;
        if (static_cast<std::size_t>(length) < buffer.size())
        {
            executable_path_resource = std::filesystem::path{ buffer.data() };
            return;
        }
        buffer.resize(buffer.size() * 2);
        if (buffer.size() > 32768)
            break;
    }

    spdlog::error("获取可执行文件路径失败");
    std::exit(1);
}

auto executable_path() -> const std::filesystem::path&
{
    return executable_path_resource;
}

void init_all_conf()
{
    init_executable_path();
    conf::entity::init_all_entity_config();
    conf::spell::init_all_spell_config();
    conf::font::init_ui_font();
    conf::texture::init_all_entity_texture();
    conf::texture::init_floor_texture();
    conf::texture::init_all_spell_texture();
}

}
