/**
 * @file window/game_window.cpp
 */

#include "window/game_window.hpp"

#include <memory>
#include <utility>

#include "conf/font/ui_font.hpp"

namespace window
{

GameWindow::GameWindow()
    : m_title_text{conf::font::ui_font(), U"游戏页面", 36}
{
    m_title_text.setPosition({328.0f, 280.0f});
}

GameWindow::GameWindow(sf::RenderWindow&& window)
    : Window({std::move(window)})
    , m_title_text({conf::font::ui_font(), U"游戏页面", 36})
{
    m_title_text.setPosition({328.0f, 280.0f});
}

void GameWindow::update()
{ }

auto GameWindow::handle_action() -> std::unique_ptr<Window>
{
    return nullptr;
}

void GameWindow::process_event(const sf::Event& event)
{ }

void GameWindow::render_content(sf::RenderWindow& window)
{
    window.draw(m_title_text);
}

}
