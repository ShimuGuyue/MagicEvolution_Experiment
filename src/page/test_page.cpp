/**
 * @file page/test_page.cpp
 */

#include "page/test_page.hpp"

#include <algorithm>

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>

#include "game/entity/player.hpp"

namespace {

constexpr sf::Vector2u BasePixelSize{ 512, 320 }; ///< 测试页面基础像素尺寸。

}



namespace page {

TestPage::TestPage()
    : m_player(game::entity::create_player_data())
    , m_background()
    , m_inventory()
    , m_inventory_ui()
    , m_input_box()
    , m_clock()
{ }

void TestPage::update()
{
    const float delta_time{ m_clock.restart().asSeconds() };
    if (!m_input_box.is_open())
        m_player.move(delta_time);
}

void TestPage::process_event(const sf::Event& event)
{
    m_input_box.process_event(event);
    m_inventory.process_event(event);
}

void TestPage::resize(sf::Vector2u window_size)
{ }

void TestPage::render(sf::RenderWindow& window) const
{
    const sf::Vector2u window_size{ window.getSize() };
    // 计算不超过窗口的最大整数缩放倍数。
    const auto scale = std::min<uint32_t>(
        window_size.x / BasePixelSize.x,
        window_size.y / BasePixelSize.y
    );
    if (scale == 0)
        return;

    const sf::Vector2u scaled_size{
        BasePixelSize.x * scale,
        BasePixelSize.y * scale
    };
    const sf::Vector2u offset{
        (window_size.x - scaled_size.x) / 2,
        (window_size.y - scaled_size.y) / 2
    };
    // 将基础像素区域居中显示，窗口剩余区域保留黑边。
    const sf::FloatRect viewport{
        {
            static_cast<float>(offset.x) / static_cast<float>(window_size.x),
            static_cast<float>(offset.y) / static_cast<float>(window_size.y)
        },
        {
            static_cast<float>(scaled_size.x) / static_cast<float>(window_size.x),
            static_cast<float>(scaled_size.y) / static_cast<float>(window_size.y)
        }
    };
    const sf::Vector2f base_size{
        static_cast<float>(BasePixelSize.x),
        static_cast<float>(BasePixelSize.y)
    };

    const sf::View previous_view{ window.getView() };

    // 视野以玩家为中心，背景随镜头滚动，保持玩家居中。
    sf::View world_view{ m_player.data().position, base_size };
    world_view.setViewport(viewport);
    window.setView(world_view);
    window.draw(m_background);
    window.draw(m_player.sprite());
    window.setView(previous_view);

    if (m_inventory.is_open())
        m_inventory_ui.render(window, offset, scale);
    m_input_box.render(window, offset, scale);
}

}
