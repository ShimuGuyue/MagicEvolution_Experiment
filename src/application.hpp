/**
 * @file application.hpp
 */

#pragma once

#include <memory>

#include "window/window.hpp"

/**
 * @class Application
 * @brief 应用程序主类。
 */
class Application
{
private:
    std::unique_ptr<window::Window> m_window; ///< 当前窗口。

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
