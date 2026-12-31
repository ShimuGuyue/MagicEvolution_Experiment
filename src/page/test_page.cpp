/**
 * @file page/test_page.cpp
 */

#include "page/test_page.hpp"

#include <algorithm>
#include <charconv>
#include <optional>
#include <string_view>
#include <system_error>
#include <utility>

#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/String.hpp>
#include <SFML/System/Vector2.hpp>

#include "game/entity/player.hpp"
#include "game/spell/spell.hpp"
#include "ui/mouse_cursor.hpp"

namespace {

constexpr sf::Vector2u BasePixelSize{ 512, 320 }; ///< 测试页面基础像素尺寸。
constexpr std::string_view CreateSpellCommandPrefix{ "create spell " }; ///< 创建法术命令前缀。

/**
 * @brief 去除字符串首尾空白。
 * @param text 待处理字符串。
 * @return 去除空白后的字符串。
 */
[[nodiscard]] auto trim(std::string_view text) -> std::string_view
{
    constexpr std::string_view Whitespace{ " \t\r\n" };
    const auto first{ text.find_first_not_of(Whitespace) };
    if (first == std::string_view::npos)
        return {};
    const auto last{ text.find_last_not_of(Whitespace) };
    return text.substr(first, last - first + 1);
}

}



namespace page {

TestPage::TestPage()
    : m_player(game::entity::create_player_data())
    , m_background()
    , m_inventory()
    , m_inventory_ui()
    , m_input_box()
    , m_clock()
    , m_spells()
    , m_window_size()
{ }

void TestPage::update()
{
    const float delta_time{ m_clock.restart().asSeconds() };
    if (!m_input_box.is_open())
        m_player.move(delta_time);
}

void TestPage::process_event(const sf::Event& event)
{
    m_input_box.process_event(event);

    const sf::String submitted_text{ m_input_box.take_submitted_text() };
    if (!submitted_text.isEmpty())
    {
        const sf::U8String utf8_text{ submitted_text.toUtf8() };
        process_input_command({
            reinterpret_cast<const char*>(utf8_text.data()),
            utf8_text.size()
        });
    }

    m_inventory.process_event(event);
}

void TestPage::resize(sf::Vector2u window_size)
{
    m_window_size = window_size;
}

auto TestPage::window_to_world(sf::Vector2f window_position) const -> sf::Vector2f
{
    const auto scale = std::min<uint32_t>(
        m_window_size.x / BasePixelSize.x,
        m_window_size.y / BasePixelSize.y
    );
    if (scale == 0)
        return m_player.data().position;

    const sf::Vector2f scale_factor{
        static_cast<float>(scale),
        static_cast<float>(scale)
    };
    const sf::Vector2f scaled_size{
        static_cast<float>(BasePixelSize.x) * scale_factor.x,
        static_cast<float>(BasePixelSize.y) * scale_factor.y
    };
    const sf::Vector2f offset{
        (static_cast<float>(m_window_size.x) - scaled_size.x) / 2.0f,
        (static_cast<float>(m_window_size.y) - scaled_size.y) / 2.0f
    };
    const sf::Vector2f base_size{
        static_cast<float>(BasePixelSize.x),
        static_cast<float>(BasePixelSize.y)
    };
    return m_player.data().position
        + (window_position - offset) / static_cast<float>(scale)
        - base_size / 2.0f;
}

void TestPage::process_input_command(std::string_view command)
{
    if (!command.starts_with(CreateSpellCommandPrefix))
        return;

    const std::string_view target{ trim(command.substr(CreateSpellCommandPrefix.size())) };
    if (target.empty())
        return;

    int id{ 0 };
    const auto [pointer, error]{
        std::from_chars(target.data(), target.data() + target.size(), id)
    };
    const bool is_id{ error == std::errc{} && pointer == target.data() + target.size() };

    std::optional<game::spell::Spell> spell;
    if (is_id)
        spell = game::spell::create_spell_by_id(id);
    else
        spell = game::spell::create_spell_by_name(target);

    if (!spell.has_value())
        return;

    game::spell::set_spell_position(*spell, window_to_world(ui::last_mouse_position()));
    m_spells.push_back(std::move(*spell));
}

void TestPage::render(sf::RenderWindow& window) const
{
    const sf::Vector2u window_size{ window.getSize() };
    // 计算不超过窗口的最大整数缩放倍数。
    const auto scale = std::min<uint32_t>(
        window_size.x / BasePixelSize.x,
        window_size.y / BasePixelSize.y
    );
    if (scale == 0)
        return;

    const sf::Vector2u scaled_size{
        BasePixelSize.x * scale,
        BasePixelSize.y * scale
    };
    const sf::Vector2u offset{
        (window_size.x - scaled_size.x) / 2,
        (window_size.y - scaled_size.y) / 2
    };
    // 将基础像素区域居中显示，窗口剩余区域保留黑边。
    const sf::FloatRect viewport{
        {
            static_cast<float>(offset.x) / static_cast<float>(window_size.x),
            static_cast<float>(offset.y) / static_cast<float>(window_size.y)
        },
        {
            static_cast<float>(scaled_size.x) / static_cast<float>(window_size.x),
            static_cast<float>(scaled_size.y) / static_cast<float>(window_size.y)
        }
    };
    const sf::Vector2f base_size{
        static_cast<float>(BasePixelSize.x),
        static_cast<float>(BasePixelSize.y)
    };

    const sf::View previous_view{ window.getView() };

    // 视野以玩家为中心，背景随镜头滚动，保持玩家居中。
    sf::View world_view{ m_player.data().position, base_size };
    world_view.setViewport(viewport);
    window.setView(world_view);
    window.draw(m_background);
    for (const auto& spell : m_spells)
        window.draw(game::spell::spell_sprite(spell));
    window.draw(m_player.sprite());
    window.setView(previous_view);

    if (m_inventory.is_open())
        m_inventory_ui.render(window, offset, scale);
    m_input_box.render(window, offset, scale);
}

}
