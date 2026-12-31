/**
 * @file debug/command.cpp
 */

#include "debug/command.hpp"

#include <charconv>
#include <optional>
#include <string_view>
#include <system_error>
#include <utility>

#include "game/spell/spell.hpp"

namespace {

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

namespace debug {

auto create_spell(std::string_view identifier) -> std::optional<game::spell::Spell>
{
    const std::string_view target{ trim(identifier) };
    if (target.empty())
        return std::nullopt;

    int id{ 0 };
    const auto [pointer, error]{
        std::from_chars(target.data(), target.data() + target.size(), id)
    };
    if (error == std::errc{} && pointer == target.data() + target.size())
        return game::spell::create_spell_by_id(id);

    return game::spell::create_spell_by_name(target);
}

void execute_command(
    std::string_view command,
    sf::Vector2f spawn_position,
    std::vector<game::spell::Spell>& spells
)
{
    if (!command.starts_with(CreateSpellCommandPrefix))
        return;

    std::optional<game::spell::Spell> spell{
        create_spell(command.substr(CreateSpellCommandPrefix.size()))
    };
    if (!spell.has_value())
        return;

    game::spell::set_spell_position(*spell, spawn_position);
    spells.push_back(std::move(*spell));
}

}
