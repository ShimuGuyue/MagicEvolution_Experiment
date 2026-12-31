/**
 * @file page/home_page.cpp
 */

#include "page/home_page.hpp"

#include <SFML/Window/Mouse.hpp>

#include "conf/font/ui_font.hpp"

namespace page {

HomePage::HomePage()
    : m_start_button   ({ conf::font::ui_font(), U"开始游戏", 32 })
    , m_test_button    ({ conf::font::ui_font(), U"开发调试", 32 })
    , m_settings_button({ conf::font::ui_font(), U"设置",     32 })
    , m_quit_button    ({ conf::font::ui_font(), U"退出游戏", 32 })
{ }

void HomePage::update()
{ }

void HomePage::process_event(const sf::Event& event)
{
    const auto* mouse_event = event.getIf<sf::Event::MouseButtonPressed>();
    if (mouse_event == nullptr || mouse_event->button != sf::Mouse::Button::Left)
    {
        return;
    }

    const sf::Vector2f mouse_position{
        static_cast<float>(mouse_event->position.x),
        static_cast<float>(mouse_event->position.y)
    };
    if (m_start_button.getGlobalBounds().contains(mouse_position))
        set_action(PageAction::OpenGame);
    else if (m_test_button.getGlobalBounds().contains(mouse_position))
        set_action(PageAction::OpenTest);
    else if (m_settings_button.getGlobalBounds().contains(mouse_position))
        set_action(PageAction::OpenSettings);
    else if (m_quit_button.getGlobalBounds().contains(mouse_position))
        set_action(PageAction::Quit);
}

void HomePage::resize(sf::Vector2u window_size)
{
    const auto center_x = static_cast<float>(window_size.x) / 2.0f;
    const auto center_y = static_cast<float>(window_size.y) / 2.0f;
    const float button_spacing{ 80.0f };

    m_start_button.setPosition({
        center_x - m_start_button.getLocalBounds().size.x / 2.0f,
        center_y - button_spacing * 1.5f
    });
    m_test_button.setPosition({
        center_x - m_test_button.getLocalBounds().size.x / 2.0f,
        center_y - button_spacing * 0.5f
    });
    m_settings_button.setPosition({
        center_x - m_settings_button.getLocalBounds().size.x / 2.0f,
        center_y + button_spacing * 0.5f
    });
    m_quit_button.setPosition({
        center_x - m_quit_button.getLocalBounds().size.x / 2.0f,
        center_y + button_spacing * 1.5f
    });
}

void HomePage::render(sf::RenderWindow& window) const
{
    window.draw(m_start_button);
    window.draw(m_test_button);
    window.draw(m_settings_button);
    window.draw(m_quit_button);
}

}
