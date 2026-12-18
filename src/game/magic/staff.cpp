/**
 * @file game/magic/staff.cpp
 */

#include "game/magic/staff.hpp"

namespace game::magic
{

Staff::Staff(StaffData data) : m_data(data)
{ }

auto Staff::data() const -> const StaffData&
{
    return m_data;
}

void Staff::cast()
{ }

}
