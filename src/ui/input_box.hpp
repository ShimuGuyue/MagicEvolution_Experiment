/**
 * @file ui/input_box.hpp
 */

#pragma once

#include <cstdint>

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/System/String.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>

/**
 * @namespace ui
 * @brief 界面相关类。
 */
namespace ui {

/**
 * @class InputBox
 * @brief 输入框。
 * @details 按下 Enter 打开或关闭，支持字符输入与退格删除，Esc 关闭。
 */
class InputBox
{
private:
    sf::String m_text;           ///< 输入内容。
    sf::String m_submitted_text; ///< 待处理的提交内容。
    bool m_is_open;              ///< 输入框是否处于打开状态。

public:
    /**
     * @brief 构造输入框。
     */
    InputBox();

public:
    /**
     * @brief 查询输入框是否处于打开状态。
     * @return true 输入框已打开。
     * @return false 输入框已关闭。
     */
    [[nodiscard]] auto is_open() const -> bool;

    /**
     * @brief 获取并清除待处理的提交内容。
     * @return 按 Enter 关闭输入框时提交的内容；没有提交时为空。
     */
    [[nodiscard]] auto take_submitted_text() -> sf::String;

    /**
     * @brief 处理事件。
     * @param event 待处理的事件。
     */
    void process_event(const sf::Event& event);

    /**
     * @brief 渲染输入框。
     * @param target 渲染目标。
     * @param offset 游戏画面在渲染目标中的偏移。
     * @param scale 基础像素到渲染目标像素的缩放倍数。
     */
    void render(sf::RenderTarget& target, sf::Vector2u offset, std::uint32_t scale) const;

};

}
