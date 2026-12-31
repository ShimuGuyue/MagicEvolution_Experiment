/**
 * @file ui/input_box.cpp
 */

#include "ui/input_box.hpp"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Window/Keyboard.hpp>

#include "conf/font/ui_font.hpp"

namespace {

constexpr std::uint32_t BaseHeight{ 320 };      ///< 游戏画面基础高度。
constexpr std::uint32_t BoxWidth{ 200 };        ///< 输入框宽度，基础像素。
constexpr std::uint32_t BoxHeight{ 16 };        ///< 输入框高度，基础像素。
constexpr std::uint32_t MarginLeft{ 8 };        ///< 输入框距画面左缘的距离，基础像素。
constexpr std::uint32_t MarginBottom{ 8 };      ///< 输入框距画面下缘的距离，基础像素。
constexpr std::uint32_t TextPaddingX{ 4 };      ///< 文本距输入框左缘的距离，基础像素。
constexpr std::uint32_t FontSize{ 8 };          ///< 文本字号，基础像素。
constexpr std::uint32_t CaretWidth{ 1 };        ///< 光标宽度，基础像素。
constexpr std::uint32_t CaretHeight{ 10 };      ///< 光标高度，基础像素。
constexpr std::uint32_t CaretGap{ 1 };          ///< 光标距文本末端的距离，基础像素。

}

namespace ui {

InputBox::InputBox()
    : m_text()
    , m_submitted_text()
    , m_is_open(false)
{ }

auto InputBox::is_open() const -> bool
{
    return m_is_open;
}

auto InputBox::take_submitted_text() -> sf::String
{
    sf::String submitted_text{ m_submitted_text };
    m_submitted_text.clear();
    return submitted_text;
}

void InputBox::process_event(const sf::Event& event)
{
    if (const auto* key_released = event.getIf<sf::Event::KeyReleased>())
    {
        if (key_released->code == sf::Keyboard::Key::Enter
            || key_released->scancode == sf::Keyboard::Scancode::NumpadEnter)
        {
            m_is_open = !m_is_open;
            if (!m_is_open)
            {
                m_submitted_text = m_text;
                m_text.clear();
            }
            return;
        }
        if (key_released->code == sf::Keyboard::Key::Escape)
        {
            if (m_is_open)
            {
                m_is_open = false;
                m_text.clear();
            }
            return;
        }
    }

    if (!m_is_open)
        return;

    if (const auto* key_pressed = event.getIf<sf::Event::KeyPressed>())
    {
        if (key_pressed->code == sf::Keyboard::Key::Backspace && !m_text.isEmpty())
        {
            m_text.erase(m_text.getSize() - 1);
            return;
        }
    }

    if (const auto* text_entered = event.getIf<sf::Event::TextEntered>())
    {
        const char32_t character{ text_entered->unicode };
        if (character >= 32 && character != 127)
            m_text += character;
    }
}

void InputBox::render(
    sf::RenderTarget& target,
    sf::Vector2u offset,
    std::uint32_t scale
) const
{
    if (!m_is_open)
        return;

    const float scale_factor{ static_cast<float>(scale) };
    const sf::Vector2f box_position{
        static_cast<float>(offset.x) + static_cast<float>(MarginLeft) * scale_factor,
        static_cast<float>(offset.y)
            + static_cast<float>(BaseHeight - BoxHeight - MarginBottom) * scale_factor
    };
    const sf::Vector2f box_size{
        static_cast<float>(BoxWidth) * scale_factor,
        static_cast<float>(BoxHeight) * scale_factor
    };

    sf::RectangleShape background{ box_size };
    background.setPosition(box_position);
    background.setFillColor({ 15, 18, 28, 230 });
    background.setOutlineColor({ 120, 130, 160 });
    background.setOutlineThickness(scale_factor);
    target.draw(background);

    const float box_center_y{ box_position.y + box_size.y / 2.0f };
    const float text_left{ box_position.x + static_cast<float>(TextPaddingX) * scale_factor };

    // 用固定参考字形计算文本的垂直位置，避免输入 f、g 等字符时文字上下跳动。
    const sf::Text reference_text{ conf::font::ui_font(), U"Ag", FontSize * scale };
    const sf::FloatRect reference_bounds{ reference_text.getLocalBounds() };
    const float text_y{
        box_center_y - reference_bounds.size.y / 2.0f - reference_bounds.position.y
    };

    sf::Text text{ conf::font::ui_font(), m_text, FontSize * scale };
    text.setFillColor(sf::Color::White);
    text.setPosition({ text_left, text_y });
    target.draw(text);

    const float caret_x{ text.findCharacterPos(m_text.getSize()).x };
    sf::RectangleShape caret{ {
        static_cast<float>(CaretWidth) * scale_factor,
        static_cast<float>(CaretHeight) * scale_factor
    } };
    caret.setPosition({
        caret_x + static_cast<float>(CaretGap) * scale_factor,
        box_center_y - static_cast<float>(CaretHeight) * scale_factor / 2.0f
    });
    caret.setFillColor(sf::Color::White);
    target.draw(caret);
}

}
