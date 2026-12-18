/**
 * @file window/window.hpp
 */

#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

/**
 * @namespace window
 * @brief 窗口相关类。
 */
namespace window
{

/**
 * @class Window
 * @brief 窗口基类。
 */
class Window
{
private:
    sf::RenderWindow m_window; ///< SFML 窗口。

public:
    /**
     * @brief 构造窗口。
     */
    Window();

    /**
     * @brief 析构窗口。
     */
    virtual ~Window() = default;

public:
    /**
     * @brief 查询窗口是否仍在运行。
     * @return true 窗口处于打开状态。
     * @return false 窗口已关闭。
     */
    [[nodiscard]] auto is_running() const -> bool;

    /**
     * @brief 处理窗口事件。
     */
    void process_events();

    /**
     * @brief 更新窗口逻辑。
     */
    virtual void update() = 0;

    /**
     * @brief 渲染窗口画面。
     */
    void render();

protected:
    /**
     * @brief 处理单个窗口事件。
     * @param event 待处理的事件。
     */
    virtual void process_event(const sf::Event& event) = 0;

    /**
     * @brief 渲染窗口内容。
     * @param window 渲染目标窗口。
     */
    virtual void render_content(sf::RenderWindow& window) = 0;

};

}
