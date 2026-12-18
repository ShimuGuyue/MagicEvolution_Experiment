/**
 * @file window/window.cpp
 */

#include "window/window.hpp"

#include <optional>
#include <utility>

namespace window
{

Window::Window()
    : m_window({sf::VideoMode{{800, 600}}, "MagicEvolution_Experiment"})
    , m_action(WindowAction::None)
{ }

Window::Window(sf::RenderWindow&& window)
    : m_window(std::move(window))
    , m_action(WindowAction::None)
{ }

auto Window::is_running() const -> bool
{
    return m_window.isOpen();
}

void Window::process_events()
{
    while (const std::optional<sf::Event> event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            m_window.close();
        process_event(*event);
    }
}

void Window::render()
{
    m_window.clear();
    render_content(m_window);
    m_window.display();
}

void Window::close()
{
    m_window.close();
}

auto Window::take_action() -> WindowAction
{
    const auto action = m_action;
    m_action = WindowAction::None;
    return action;
}

void Window::set_action(WindowAction action)
{
    m_action = action;
}

}
