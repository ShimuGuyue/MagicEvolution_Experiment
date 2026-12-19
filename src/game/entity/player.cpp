/**
 * @file game/entity/player.cpp
 */

#include "game/entity/player.hpp"

namespace game::entity
{

Player::Player(EntityData data) : m_data(data)
{ }

auto Player::data() const -> const EntityData&
{
    return m_data;
}

void Player::move()
{ }

void Player::attack()
{ }

}
