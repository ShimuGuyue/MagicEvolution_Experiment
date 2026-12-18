/**
 * @file window/settings_window.cpp
 */

#include "window/settings_window.hpp"

#include <memory>
#include <utility>

#include "conf/font/ui_font.hpp"

namespace window
{

SettingsWindow::SettingsWindow()
    : m_title_text(conf::font::ui_font(), U"设置页面", 36)
{
    m_title_text.setPosition({328.0f, 280.0f});
}

SettingsWindow::SettingsWindow(sf::RenderWindow&& window)
    : Window(std::move(window))
    , m_title_text(conf::font::ui_font(), U"设置页面", 36)
{
    m_title_text.setPosition({328.0f, 280.0f});
}

void SettingsWindow::update()
{ }

auto SettingsWindow::handle_action() -> std::unique_ptr<Window>
{
    return nullptr;
}

void SettingsWindow::process_event(const sf::Event& event)
{ }

void SettingsWindow::render_content(sf::RenderWindow& window)
{
    window.draw(m_title_text);
}

}
