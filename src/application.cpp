/**
 * @file application.cpp
 */

#include "application.hpp"

#include <memory>
#include <optional>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowEnums.hpp>
#include <windows.h>

#include "conf/conf.hpp"
#include "page/game_page.hpp"
#include "page/home_page.hpp"
#include "page/settings_page.hpp"
#include "page/test_page.hpp"
#include "ui/mouse_cursor.hpp"
#include "ui/ui.hpp"

namespace {

sf::RenderWindow application_window_resource; ///< 全局唯一窗口对象。

}



Application::Application()
{
    conf::init_all_conf();
    ui::init_all_ui();

    application_window_resource.create(
        sf::VideoMode::getDesktopMode(),
        "MagicEvolution_Experiment",
        sf::State::Fullscreen
    );
    ui::hide_system_mouse_cursor(application_window_resource);
    m_page = std::make_unique<page::HomePage>();
    m_page->resize(application_window_resource.getSize());
}

auto Application::is_running() const -> bool
{
    return application_window_resource.isOpen();
}

void Application::process_events()
{
    while (const std::optional<sf::Event> event{ application_window_resource.pollEvent() })
    {
        if (event->is<sf::Event::Closed>())
        {
            application_window_resource.close();
            continue;
        }

        if (const auto* resized_event = event->getIf<sf::Event::Resized>())
        {
            const sf::Vector2f window_size{
                static_cast<float>(resized_event->size.x),
                static_cast<float>(resized_event->size.y)
            };
            application_window_resource.setView(sf::View{ sf::FloatRect{ { 0.0f, 0.0f }, window_size } });
            m_page->resize(resized_event->size);
        }

        m_page->process_event(*event);
    }

    switch (m_page->take_action())
    {
    case page::PageAction::OpenGame:
        m_page = std::make_unique<page::GamePage>();
        m_page->resize(application_window_resource.getSize());
        break;

    case page::PageAction::OpenTest:
        m_page = std::make_unique<page::TestPage>();
        m_page->resize(application_window_resource.getSize());
        break;

    case page::PageAction::OpenSettings:
        m_page = std::make_unique<page::SettingsPage>();
        m_page->resize(application_window_resource.getSize());
        break;

    case page::PageAction::Quit:
        application_window_resource.close();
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
    application_window_resource.clear();
    m_page->render(application_window_resource);
    ui::render_mouse_cursor(application_window_resource);
    application_window_resource.display();
}
