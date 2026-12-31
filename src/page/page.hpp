/**
 * @file page/page.hpp
 */

#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>

/**
 * @namespace page
 * @brief 页面相关类。
 */
namespace page {

/**
 * @enum PageAction
 * @brief 页面请求执行的动作。
 */
enum class PageAction
{
    None,
    OpenGame,
    OpenTest,
    OpenSettings,
    Quit,
};

/**
 * @class Page
 * @brief 页面基类。
 * @details 页面只负责处理事件、更新逻辑与绘制内容，不拥有窗口。
 */
class Page
{
private:
    PageAction m_action; ///< 待处理动作。

public:
    /**
     * @brief 构造页面。
     */
    Page();

    /**
     * @brief 析构页面。
     */
    virtual ~Page() = default;

protected:
    /**
     * @brief 设置待处理动作。
     * @param action 请求执行的动作。
     */
    void set_action(PageAction action);

public:
    /**
     * @brief 更新页面逻辑。
     */
    virtual void update() = 0;

    /**
     * @brief 处理单个页面事件。
     * @param event 待处理的事件。
     */
    virtual void process_event(const sf::Event& event) = 0;

    /**
     * @brief 根据窗口大小重新布局页面内容。
     * @param window_size 窗口大小。
     */
    virtual void resize(sf::Vector2u window_size) = 0;

    /**
     * @brief 渲染页面内容。
     * @param window 渲染目标窗口。
     */
    virtual void render(sf::RenderWindow& window) const = 0;

    /**
     * @brief 获取并清除待处理动作。
     * @return 待处理动作，无动作时为 PageAction::None。
     */
    [[nodiscard]] auto take_action() -> PageAction;

};

}
