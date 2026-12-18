/**
 * @file application.cpp
 */

#include "application.hpp"

#include <memory>
#include <optional>

#include <SFML/Window/Event.hpp>

#include "page/game_page.hpp"
#include "page/home_page.hpp"
#include "page/settings_page.hpp"

Application::Application()
    : m_window({sf::VideoMode{{800, 600}}, "MagicEvolution_Experiment"})
    , m_page(std::make_unique<page::HomePage>())
{ }

auto Application::is_running() const -> bool
{
    return m_window.isOpen();
}

void Application::process_events()
{
    while (const std::optional<sf::Event> event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            m_window.close();
            continue;
        }
        m_page->process_event(*event);
    }

    switch (m_page->take_action())
    {
    case page::PageAction::OpenGame:
        m_page = std::make_unique<page::GamePage>();
        break;
    case page::PageAction::OpenSettings:
        m_page = std::make_unique<page::SettingsPage>();
        break;
    case page::PageAction::Quit:
        m_window.close();
        break;
    case page::PageAction::None:
        break;
    }
}

void Application::update()
{
    m_page->update();
}

void Application::render()
{
    m_window.clear();
    m_page->render(m_window);
    m_window.display();
}
