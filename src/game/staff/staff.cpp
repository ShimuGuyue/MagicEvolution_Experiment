/**
 * @file game/staff/staff.cpp
 */

#include "game/staff/staff.hpp"

namespace game::staff {

Staff::Staff(StaffData data) : m_data(data)
{ }

auto Staff::data() const -> const StaffData&
{
    return m_data;
}

void Staff::cast()
{ }

}
