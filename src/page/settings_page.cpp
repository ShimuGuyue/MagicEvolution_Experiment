/**
 * @file page/settings_page.cpp
 */

#include "page/settings_page.hpp"

#include "conf/font/ui_font.hpp"

namespace page
{

SettingsPage::SettingsPage()
    : m_title_text({conf::font::ui_font(), U"设置页面", 36})
{
    m_title_text.setPosition({328.0f, 280.0f});
}

void SettingsPage::update()
{ }

void SettingsPage::process_event(const sf::Event& event)
{ }

void SettingsPage::render(sf::RenderWindow& window) const
{
    window.draw(m_title_text);
}

}
