/**
 * @file application.cpp
 */

#include "application.hpp"

#include <memory>
#include <optional>

#include <SFML/Graphics/View.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowEnums.hpp>
#include <windows.h>

#include "conf/conf.hpp"
#include "page/game_page.hpp"
#include "page/home_page.hpp"
#include "page/settings_page.hpp"

Application::Application()
    : m_window(
        sf::VideoMode::getDesktopMode(),
        "MagicEvolution_Experiment",
        sf::State::Fullscreen
      )
{
    conf::init_all_conf();

    m_page = std::make_unique<page::HomePage>();
    m_page->resize(m_window.getSize());
}

auto Application::is_running() const -> bool
{
    return m_window.isOpen();
}

void Application::process_events()
{
    while (const std::optional<sf::Event> event{ m_window.pollEvent() })
    {
        if (event->is<sf::Event::Closed>())
        {
            m_window.close();
            continue;
        }

        if (const auto* resized_event = event->getIf<sf::Event::Resized>())
        {
            const sf::Vector2f window_size{
                static_cast<float>(resized_event->size.x),
                static_cast<float>(resized_event->size.y)
            };
            m_window.setView(sf::View{ sf::FloatRect{ { 0.0f, 0.0f }, window_size } });
            m_page->resize(resized_event->size);
        }

        m_page->process_event(*event);
    }

    switch (m_page->take_action())
    {
    case page::PageAction::OpenGame:
        m_page = std::make_unique<page::GamePage>();
        m_page->resize(m_window.getSize());
        break;

    case page::PageAction::OpenSettings:
        m_page = std::make_unique<page::SettingsPage>();
        m_page->resize(m_window.getSize());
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
