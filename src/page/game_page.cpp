/**
 * @file page/game_page.cpp
 */

#include "page/game_page.hpp"

#include <algorithm>

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>

#include "game/entity/entity_data.hpp"

namespace {

inline constexpr sf::Vector2u BasePixelSize{ 512, 320 }; ///< 游戏页面基础像素尺寸。

/**
 * @brief 创建玩家实体属性数据。
 * @return 玩家实体属性数据。
 */
[[nodiscard]] auto create_player_data() -> game::entity::EntityData
{
    return {
        { 0.0f, 0.0f },
        100.0f,
        100.0f,
        game::entity::Faction::Human
    };
}

}



namespace page {

GamePage::GamePage()
    : m_player(create_player_data())
    , m_background(BasePixelSize)
{ }

void GamePage::update()
{ }

void GamePage::process_event(const sf::Event& event)
{ }

void GamePage::resize(sf::Vector2u window_size)
{ }

void GamePage::render(sf::RenderWindow& window) const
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

    // 背景按基础像素坐标系铺满游戏区域。
    sf::View background_view{ sf::FloatRect{ { 0.0f, 0.0f }, base_size } };
    background_view.setViewport(viewport);
    window.setView(background_view);
    window.draw(m_background);

    // 玩家按世界坐标绘制。
    sf::View world_view{ m_player.data().position, base_size };
    world_view.setViewport(viewport);
    window.setView(world_view);
    window.draw(m_player.sprite());
    window.setView(previous_view);
}

}
