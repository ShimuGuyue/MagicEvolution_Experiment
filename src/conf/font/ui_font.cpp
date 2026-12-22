/**
 * @file conf/font/ui_font.cpp
 */

#include "conf/font/ui_font.hpp"

#include <cstdlib>
#include <filesystem>

#include <SFML/Graphics/Font.hpp>
#include <spdlog/spdlog.h>

#include "conf/conf.hpp"

namespace {

sf::Font ui_font_resource; ///< 唯一的 UI 字体对象。

}



namespace conf::font {

void init_ui_font()
{
    const auto& path = conf::executable_path();
    const auto font_path = path.parent_path() / "assets" / "font" / "UI_font.ttf";

    if (!ui_font_resource.openFromFile(font_path))
    {
        spdlog::error("加载 UI 字体失败：{}", font_path.string());
        std::exit(1);
    }
}

auto ui_font() -> const sf::Font&
{
    return ui_font_resource;
}

}
