/**
 * @file page/game_page.cpp
 */

#include "page/game_page.hpp"

#include "application.hpp"
#include "conf/font/ui_font.hpp"

namespace page
{

GamePage::GamePage()
    : m_title_text({conf::font::ui_font(), U"游戏页面", 36})
{
    const float center_x = static_cast<float>(WindowSize.x) / 2.0f;
    const float center_y = static_cast<float>(WindowSize.y) / 2.0f;

    m_title_text.setPosition({
        center_x - m_title_text.getLocalBounds().size.x / 2.0f,
        center_y - m_title_text.getLocalBounds().size.y / 2.0f
    });
}

void GamePage::update()
{ }

void GamePage::process_event(const sf::Event& event)
{ }

void GamePage::render(sf::RenderWindow& window) const
{
    window.draw(m_title_text);
}

}
