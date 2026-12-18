/**
 * @file window/window.hpp
 */

#pragma once

#include <memory>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

/**
 * @namespace window
 * @brief 窗口相关类。
 */
namespace window
{

/**
 * @enum WindowAction
 * @brief 窗口请求执行的动作。
 */
enum class WindowAction
{
    None,
    OpenGame,
    OpenSettings,
    Quit,
};

/**
 * @class Window
 * @brief 窗口基类。
 */
class Window
{
protected:
    sf::RenderWindow m_window; ///< SFML 窗口。

private:
    WindowAction m_action; ///< 待处理动作。

public:
    /**
     * @brief 构造窗口。
     */
    Window();

    /**
     * @brief 使用已有窗口构造。
     * @param window 已有的 SFML 窗口。
     */
    explicit Window(sf::RenderWindow&& window);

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

    /**
     * @brief 处理窗口请求的动作。
     * @return 下一个要显示的窗口，无窗口切换时返回 nullptr。
     */
    [[nodiscard]] virtual auto handle_action() -> std::unique_ptr<Window> = 0;

    /**
     * @brief 关闭窗口。
     */
    void close();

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

    /**
     * @brief 获取并清除待处理动作。
     * @return 待处理动作，无动作时为 WindowAction::None。
     */
    auto take_action() -> WindowAction;

    /**
     * @brief 设置待处理动作。
     * @param action 请求执行的动作。
     */
    void set_action(WindowAction action);

};

}
