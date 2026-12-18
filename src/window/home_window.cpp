/**
 * @file window/home_window.cpp
 */

#include "window/home_window.hpp"

#include <memory>
#include <utility>

#include <SFML/Window/Mouse.hpp>

#include "conf/font/ui_font.hpp"
#include "window/game_window.hpp"
#include "window/settings_window.hpp"

namespace window
{

HomeWindow::HomeWindow()
    : m_start_button   ({conf::font::ui_font(), U"开始游戏", 32})
    , m_settings_button({conf::font::ui_font(), U"设置",     32})
    , m_quit_button    ({conf::font::ui_font(), U"退出游戏", 32})
{
    m_start_button.   setPosition({336.0f, 220.0f});
    m_settings_button.setPosition({368.0f, 300.0f});
    m_quit_button.    setPosition({336.0f, 380.0f});
}

HomeWindow::HomeWindow(sf::RenderWindow&& window)
    : Window{std::move(window)}
    , m_start_button   ({conf::font::ui_font(), U"开始游戏", 32})
    , m_settings_button({conf::font::ui_font(), U"设置",     32})
    , m_quit_button    ({conf::font::ui_font(), U"退出游戏", 32})
{
    m_start_button.   setPosition({336.0f, 220.0f});
    m_settings_button.setPosition({368.0f, 300.0f});
    m_quit_button.    setPosition({336.0f, 380.0f});
}

void HomeWindow::update()
{ }

auto HomeWindow::handle_action() -> std::unique_ptr<Window>
{
    switch (take_action())
    {
    case WindowAction::OpenGame:
        return std::make_unique<GameWindow>(std::move(m_window));
    case WindowAction::OpenSettings:
        return std::make_unique<SettingsWindow>(std::move(m_window));
    case WindowAction::Quit:
        close();
        return nullptr;
    case WindowAction::None:
        return nullptr;
    }

    return nullptr;
}

void HomeWindow::process_event(const sf::Event& event)
{
    const auto* mouse_event = event.getIf<sf::Event::MouseButtonPressed>();
    if (mouse_event == nullptr || mouse_event->button != sf::Mouse::Button::Left)
        return;

    const sf::Vector2f mouse_position{
        static_cast<float>(mouse_event->position.x),
        static_cast<float>(mouse_event->position.y)
    };
    if (m_start_button.getGlobalBounds().contains(mouse_position))
        set_action(WindowAction::OpenGame);
    else if (m_settings_button.getGlobalBounds().contains(mouse_position))
        set_action(WindowAction::OpenSettings);
    else if (m_quit_button.getGlobalBounds().contains(mouse_position))
        set_action(WindowAction::Quit);
}

void HomeWindow::render_content(sf::RenderWindow& window)
{
    window.draw(m_start_button);
    window.draw(m_settings_button);
    window.draw(m_quit_button);
}

}
