/**
 * @file application.cpp
 */

#include "application.hpp"

#include <optional>

#include <SFML/Window/Event.hpp>

Application::Application() : m_window({sf::VideoMode{{800, 600}}, "MagicEvolution_Experiment"})
{ }

auto Application::is_running() const -> bool
{
    return m_window.isOpen();
}

void Application::process_events()
{
    while (const std::optional event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            m_window.close();
    }
}

void Application::update()
{ }

void Application::render()
{
    m_window.clear();
    m_window.display();
}
