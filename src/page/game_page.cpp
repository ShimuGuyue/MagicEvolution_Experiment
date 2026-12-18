/**
 * @file page/game_page.cpp
 */

#include "page/game_page.hpp"

#include "conf/font/ui_font.hpp"

namespace page
{

GamePage::GamePage()
    : m_title_text({conf::font::ui_font(), U"游戏页面", 36})
{
    m_title_text.setPosition({328.0f, 280.0f});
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
