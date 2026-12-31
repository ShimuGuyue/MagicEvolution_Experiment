/**
 * @file game/inventory/inventory.cpp
 */

#include "game/inventory/inventory.hpp"

#include <SFML/Window/Keyboard.hpp>

namespace game::inventory {

Inventory::Inventory() : m_is_open(false)
{ }

auto Inventory::is_open() const -> bool
{
    return m_is_open;
}

void Inventory::toggle()
{
    m_is_open = !m_is_open;
}

void Inventory::process_event(const sf::Event& event)
{
    // 使用按键释放事件，避免按住 Tab 时由按键重复触发连续切换。
    const auto* key_released = event.getIf<sf::Event::KeyReleased>();
    if (key_released != nullptr && key_released->code == sf::Keyboard::Key::Tab)
        toggle();
}

}
