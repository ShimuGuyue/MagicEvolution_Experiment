/**
 * @file page/game_page.cpp
 */

#include "page/game_page.hpp"

#include <SFML/Graphics/View.hpp>

#include "game/entity/entity_data.hpp"

namespace {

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

GamePage::GamePage() : m_player(create_player_data())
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
    const sf::Vector2f view_size{
        static_cast<float>(window_size.x),
        static_cast<float>(window_size.y)
    };

    const sf::View previous_view{ window.getView() };
    window.setView(sf::View{ m_player.data().position, view_size });
    window.draw(m_player.sprite());
    window.setView(previous_view);
}

}
