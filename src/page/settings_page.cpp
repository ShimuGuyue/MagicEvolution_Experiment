/**
 * @file page/settings_page.cpp
 */

#include "page/settings_page.hpp"

#include "application.hpp"
#include "conf/font/ui_font.hpp"

namespace page {

SettingsPage::SettingsPage()
    : m_title_text({ conf::font::ui_font(), U"设置页面", 36 })
{
    resize(WindowSize);
}

void SettingsPage::update()
{ }

void SettingsPage::process_event(const sf::Event& event)
{ }

void SettingsPage::resize(sf::Vector2u window_size)
{
    const auto center_x = static_cast<float>(window_size.x) / 2.0f;
    const auto center_y = static_cast<float>(window_size.y) / 2.0f;

    m_title_text.setPosition({
        center_x - m_title_text.getLocalBounds().size.x / 2.0f,
        center_y - m_title_text.getLocalBounds().size.y / 2.0f
    });
}

void SettingsPage::render(sf::RenderWindow& window) const
{
    window.draw(m_title_text);
}

}
