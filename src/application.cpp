/**
 * @file application.cpp
 */

#include "application.hpp"

#include <memory>
#include <utility>

#include "window/home_window.hpp"

Application::Application() : m_window{std::make_unique<window::HomeWindow>()}
{ }

auto Application::is_running() const -> bool
{
    return m_window->is_running();
}

void Application::process_events()
{
    m_window->process_events();

    auto next_window = m_window->handle_action();
    if (next_window != nullptr)
        m_window = std::move(next_window);
}

void Application::update()
{
    m_window->update();
}

void Application::render()
{
    m_window->render();
}
