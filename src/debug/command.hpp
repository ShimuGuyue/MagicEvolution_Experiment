/**
 * @file debug/command.hpp
 */

#pragma once

#include <optional>
#include <string_view>
#include <vector>

#include <SFML/System/Vector2.hpp>

#include "game/spell/spell.hpp"

/**
 * @namespace debug
 * @brief 调试功能。
 */
namespace debug {

/**
 * @brief 按 id 或名称创建法术。
 * @param identifier 法术 id 或名称。
 * @return 法术对象；未找到时为空。
 */
[[nodiscard]] auto create_spell(std::string_view identifier) -> std::optional<game::spell::Spell>;

/**
 * @brief 执行调试指令。
 * @param command 指令文本。
 * @param spawn_position 指令创建对象的生成位置。
 * @param spells 法术列表，指令创建的法术会加入该列表。
 */
void execute_command(
    std::string_view command,
    sf::Vector2f spawn_position,
    std::vector<game::spell::Spell>& spells
);

}
