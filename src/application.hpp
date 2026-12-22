/**
 * @file application.hpp
 */

#pragma once

#include <memory>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>

#include "page/page.hpp"

inline constexpr sf::Vector2u WindowSize{ 2560, 1440 }; ///< 窗口大小。

/**
 * @class Application
 * @brief 应用程序主类。
 */
class Application
{
private:
    sf::RenderWindow m_window;          ///< 应用程序唯一的窗口。
    std::unique_ptr<page::Page> m_page; ///< 当前页面。

public:
    /**
     * @brief 构造应用程序并创建窗口。
     */
    Application();

public:
    /**
     * @brief 查询应用程序是否仍在运行。
     * @return true 窗口处于打开状态。
     * @return false 窗口已关闭。
     */
    [[nodiscard]] auto is_running() const -> bool;

    /**
     * @brief 处理窗口事件。
     */
    void process_events();

    /**
     * @brief 更新应用程序逻辑。
     */
    void update();

    /**
     * @brief 渲染画面。
     */
    void render();

};
