/**
 * @file application.cpp
 */

#include "application.hpp"

#include <memory>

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
}

void Application::update()
{
    m_window->update();
}

void Application::render()
{
    m_window->render();
}
