/**
 * @file ui/inventory_ui.cpp
 */

#include "ui/inventory_ui.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <spdlog/spdlog.h>

#include "conf/font/ui_font.hpp"

namespace {

constexpr std::size_t GroupCount{ 3 }; ///< 分组数量。

/**
 * @struct GroupPalette
 * @brief 单个分组的配色。
 */
struct GroupPalette
{
    sf::Color group_border;     ///< 分组边框颜色。
    sf::Color group_top_border; ///< 分组上边框颜色。
    sf::Color group_fill;       ///< 分组底板颜色。
    sf::Color slot_fill;        ///< 槽位底色。
    sf::Color slot_dash;        ///< 槽位虚线边框亮色。
    sf::Color slot_dash_dark;   ///< 槽位虚线边框暗色。
    sf::Color label;            ///< 标签颜色。
};

/**
 * @struct GroupSpec
 * @brief 单个槽位分组的规格。
 */
struct GroupSpec
{
    const char32_t* label;          ///< 分组标签。
    std::uint32_t   slot_count;     ///< 槽位数量。
    std::uint32_t   spacing_before; ///< 与前一组的间距，基础像素。
    GroupPalette    palette;        ///< 分组配色。
};

constexpr GroupPalette StaffPalette{ ///< 法杖分组配色。
    { 64, 45, 42 },    // 分组边框
    { 106, 64, 56 },   // 分组上边框
    { 79, 50, 45 },    // 分组底板
    { 60, 47, 42 },    // 槽位底色
    { 121, 71, 56 },   // 槽位虚线亮色
    { 95, 48, 44 },    // 槽位虚线暗色
    { 230, 198, 160 }, // 标签
};

constexpr GroupPalette ItemPalette{ ///< 道具分组配色。
    { 42, 56, 44 },    // 分组边框
    { 76, 102, 68 },   // 分组上边框
    { 52, 70, 50 },    // 分组底板
    { 44, 56, 42 },    // 槽位底色
    { 92, 124, 78 },   // 槽位虚线亮色
    { 68, 90, 60 },    // 槽位虚线暗色
    { 190, 226, 176 }, // 标签
};

constexpr GroupPalette SpellPalette{ ///< 法术分组配色。
    { 42, 46, 68 },    // 分组边框
    { 80, 84, 122 },   // 分组上边框
    { 52, 56, 84 },    // 分组底板
    { 44, 48, 66 },    // 槽位底色
    { 96, 104, 156 },  // 槽位虚线亮色
    { 68, 74, 112 },   // 槽位虚线暗色
    { 186, 198, 240 }, // 标签
};

constexpr std::array<GroupSpec, GroupCount> GroupSpecs{ {
    { U"法杖", 4, 0, StaffPalette },
    { U"道具", 4, 0, ItemPalette },
    { U"法术", 16, 3, SpellPalette },
} }; ///< 各分组规格。

constexpr std::uint32_t SlotSize{ 14 };     ///< 槽位边长，基础像素。
constexpr std::uint32_t SlotGap{ 2 };       ///< 相邻槽位间距，基础像素。
constexpr std::uint32_t GroupPadding{ 3 };  ///< 分组内边距，基础像素。
constexpr std::uint32_t CornerRadius{ 2 };  ///< 圆角半径，基础像素。

constexpr std::uint32_t OriginX{ 13 };      ///< 界面左上角的水平位置，基础像素。
constexpr std::uint32_t OriginY{ 30 };      ///< 界面左上角的垂直位置，基础像素。
constexpr std::uint32_t LabelFontSize{ 7 }; ///< 标签字号，基础像素。
constexpr std::uint32_t LabelInset{ 3 };    ///< 标签相对分组左缘的水平缩进，基础像素。
constexpr std::uint32_t LabelGap{ 1 };      ///< 标签与分组上缘的间距，基础像素。

std::array<sf::Texture, 3> group_textures_resource; ///< 唯一的背包分组贴图对象。

/**
 * @brief 判断像素是否位于圆角矩形内。
 */
[[nodiscard]] auto is_inside_rounded_rect(
    int x,
    int y,
    int width,
    int height,
    int radius
) -> bool
{
    if (x < 0 || y < 0 || x >= width || y >= height)
        return false;

    const int dx{ std::min(x, width - 1 - x) };
    const int dy{ std::min(y, height - 1 - y) };
    return dx >= radius || dy >= radius || dx + dy >= radius;
}

/**
 * @brief 判断像素是否为圆角矩形的边界像素。
 */
[[nodiscard]] auto is_boundary_pixel(
    int x,
    int y,
    int width,
    int height,
    int radius
) -> bool
{
    return !is_inside_rounded_rect(x - 1, y, width, height, radius)
        || !is_inside_rounded_rect(x + 1, y, width, height, radius)
        || !is_inside_rounded_rect(x, y - 1, width, height, radius)
        || !is_inside_rounded_rect(x, y + 1, width, height, radius);
}

/**
 * @brief 计算分组底板宽度。
 * @param slot_count 槽位数量。
 * @return 分组底板宽度。
 */
[[nodiscard]] auto group_width(std::uint32_t slot_count) -> std::uint32_t
{
    return 2 * GroupPadding + slot_count * SlotSize + (slot_count - 1) * SlotGap;
}

/**
 * @brief 生成分组底板贴图。
 * @param slot_count 槽位数量。
 * @param palette 分组配色。
 * @return 分组底板贴图。
 */
[[nodiscard]] auto make_group_texture(
    std::uint32_t slot_count,
    const GroupPalette& palette
) -> sf::Texture
{
    const std::uint32_t width{ group_width(slot_count) };
    const std::uint32_t height{ 2 * GroupPadding + SlotSize };
    const int width_int{ static_cast<int>(width) };
    const int height_int{ static_cast<int>(height) };
    const int radius{ static_cast<int>(CornerRadius) };
    sf::Image image({ width, height }, sf::Color::Transparent);

    for (int y = 0; y < height_int; ++y)
    {
        for (int x = 0; x < width_int; ++x)
        {
            if (!is_inside_rounded_rect(x, y, width_int, height_int, radius))
                continue;

            sf::Color color{ palette.group_fill };
            if (is_boundary_pixel(x, y, width_int, height_int, radius))
                color = y == 0 ? palette.group_top_border : palette.group_border;
            image.setPixel(
                { static_cast<std::uint32_t>(x), static_cast<std::uint32_t>(y) },
                color
            );
        }
    }

    const int slot_size_int{ static_cast<int>(SlotSize) };
    for (std::uint32_t index = 0; index < slot_count; ++index)
    {
        const std::uint32_t slot_left{ GroupPadding + index * (SlotSize + SlotGap) };
        for (int y = 0; y < slot_size_int; ++y)
        {
            for (int x = 0; x < slot_size_int; ++x)
            {
                if (!is_inside_rounded_rect(x, y, slot_size_int, slot_size_int, static_cast<int>(CornerRadius)))
                    continue;

                sf::Color color{ palette.slot_fill };
                if (is_boundary_pixel(x, y, slot_size_int, slot_size_int, static_cast<int>(CornerRadius)))
                    color = (x + y) % 2 == 0 ? palette.slot_dash : palette.slot_dash_dark;
                image.setPixel(
                    {
                        slot_left + static_cast<std::uint32_t>(x),
                        GroupPadding + static_cast<std::uint32_t>(y)
                    },
                    color
                );
            }
        }
    }

    sf::Texture texture;
    if (!texture.loadFromImage(image))
    {
        spdlog::error("生成背包槽位贴图失败");
        std::exit(1);
    }
    texture.setSmooth(false);
    return texture;
}

}

namespace ui {

void init_inventory_ui()
{
    for (std::size_t index = 0; index < GroupCount; ++index)
    {
        group_textures_resource[index] = make_group_texture(
            GroupSpecs[index].slot_count,
            GroupSpecs[index].palette
        );
    }
}

void InventoryUI::render(
    sf::RenderTarget& target,
    sf::Vector2u offset,
    std::uint32_t scale
) const
{
    const float scale_factor{ static_cast<float>(scale) };
    std::uint32_t group_left{ OriginX };

    for (std::size_t index = 0; index < GroupCount; ++index)
    {
        const GroupSpec& group{ GroupSpecs[index] };
        const sf::Vector2f group_position{
            static_cast<float>(offset.x) + static_cast<float>(group_left) * scale_factor,
            static_cast<float>(offset.y) + static_cast<float>(OriginY) * scale_factor
        };

        sf::Sprite frame{ group_textures_resource[index] };
        frame.setScale({ scale_factor, scale_factor });
        frame.setPosition(group_position);
        target.draw(frame);

        sf::Text label{
            conf::font::ui_font(),
            group.label,
            LabelFontSize * scale
        };
        label.setFillColor(group.palette.label);
        const sf::FloatRect bounds{ label.getLocalBounds() };
        const float label_left{
            group_position.x + static_cast<float>(LabelInset) * scale_factor - bounds.position.x
        };
        const float label_bottom{
            group_position.y - static_cast<float>(LabelGap) * scale_factor
        };
        label.setPosition({ label_left, label_bottom - bounds.position.y - bounds.size.y });
        target.draw(label);

        if (index + 1 < GroupCount)
            group_left += group_width(group.slot_count) + GroupSpecs[index + 1].spacing_before;
    }
}

}
