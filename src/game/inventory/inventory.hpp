/**
 * @file game/inventory/inventory.hpp
 */

#pragma once

#include <SFML/Window/Event.hpp>

/**
 * @namespace game::inventory
 * @brief 背包相关类。
 */
namespace game::inventory {

/**
 * @class Inventory
 * @brief 背包。
 * @details 控制背包的打开与关闭。
 */
class Inventory
{
private:
    bool m_is_open; ///< 背包是否处于打开状态。

public:
    /**
     * @brief 构造背包。
     */
    Inventory();

public:
    /**
     * @brief 查询背包是否处于打开状态。
     * @return true 背包已打开。
     * @return false 背包已关闭。
     */
    [[nodiscard]] auto is_open() const -> bool;

    /**
     * @brief 切换背包的打开与关闭。
     */
    void toggle();

    /**
     * @brief 处理事件。
     * @param event 待处理的事件。
     */
    void process_event(const sf::Event& event);

};

}
