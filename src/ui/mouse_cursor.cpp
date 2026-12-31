/**
 * @file ui/mouse_cursor.cpp
 */

#include "ui/mouse_cursor.hpp"

#include <cstdint>
#include <cstdlib>

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Image.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Mouse.hpp>
#include <spdlog/spdlog.h>

namespace {

constexpr std::uint32_t CursorSize{ 35 };     ///< 鼠标指针贴图边长。
constexpr std::uint32_t CursorHotspot{ 17 };  ///< 鼠标指针热点坐标。

sf::Texture mouse_cursor_texture_resource; ///< 唯一的鼠标指针贴图对象。
sf::Vector2f last_mouse_position_resource{ 0.0f, 0.0f }; ///< 最近一次记录的鼠标指针位置。

/**
 * @brief 在图片上填充矩形。
 */
void fill_rect(
    sf::Image& image,
    std::uint32_t left,
    std::uint32_t top,
    std::uint32_t width,
    std::uint32_t height,
    sf::Color color
)
{
    for (std::uint32_t y{ top }; y < top + height; ++y)
    {
        for (std::uint32_t x{ left }; x < left + width; ++x)
            image.setPixel({ x, y }, color);
    }
}

/**
 * @brief 生成十字准星鼠标指针贴图。
 * @return 鼠标指针贴图。
 */
[[nodiscard]] auto make_mouse_cursor_texture() -> sf::Texture
{
    sf::Image image({ CursorSize, CursorSize }, sf::Color::Transparent);
    const sf::Color outline{ 0, 0, 0, 255 };
    const sf::Color fill{ 255, 255, 255, 255 };

    // 四段指针臂，每段由白色填充与 1 像素黑色描边组成。
    fill_rect(image, 15,  0,  5, 14, outline);
    fill_rect(image, 16,  1,  3, 12, fill);
    fill_rect(image, 15, 21,  5, 14, outline);
    fill_rect(image, 16, 22,  3, 12, fill);
    fill_rect(image,  0, 15, 14,  5, outline);
    fill_rect(image,  1, 16, 12,  3, fill);
    fill_rect(image, 21, 15, 14,  5, outline);
    fill_rect(image, 22, 16, 12,  3, fill);

    sf::Texture texture;
    if (!texture.loadFromImage(image))
    {
        spdlog::error("生成鼠标指针贴图失败");
        std::exit(1);
    }
    texture.setSmooth(false);
    return texture;
}

}

namespace ui {

void init_mouse_cursor()
{
    mouse_cursor_texture_resource = make_mouse_cursor_texture();
}

auto mouse_position(const sf::RenderWindow& window) -> sf::Vector2f
{
    const sf::Vector2i position{ sf::Mouse::getPosition(window) };
    last_mouse_position_resource = {
        static_cast<float>(position.x),
        static_cast<float>(position.y)
    };
    return last_mouse_position_resource;
}

auto last_mouse_position() -> sf::Vector2f
{
    return last_mouse_position_resource;
}

void hide_system_mouse_cursor(sf::RenderWindow& window)
{
    window.setMouseCursorVisible(false);
}

void render_mouse_cursor(sf::RenderWindow& window)
{
    const sf::Vector2f position{ mouse_position(window) };
    const sf::Vector2u window_size{ window.getSize() };
    if (position.x < 0.0f || position.y < 0.0f
        || position.x >= static_cast<float>(window_size.x)
        || position.y >= static_cast<float>(window_size.y))
    {
        return;
    }

    sf::Sprite sprite{ mouse_cursor_texture_resource };
    sprite.setPosition({
        position.x - static_cast<float>(CursorHotspot),
        position.y - static_cast<float>(CursorHotspot)
    });

    const sf::View previous_view{ window.getView() };
    window.setView(window.getDefaultView());
    window.draw(sprite);
    window.setView(previous_view);
}

}
