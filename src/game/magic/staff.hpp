/**
 * @file game/magic/staff.hpp
 */

#pragma once

#include "game/magic/staff_data.hpp"

/**
 * @namespace game::magic
 * @brief 法术与法杖相关类。
 */
namespace game::magic {

/**
 * @class Staff
 * @brief 法杖类。
 */
class Staff
{
private:
    StaffData m_data; ///< 法杖属性数据。

public:
    /**
     * @brief 构造法杖。
     * @param data 法杖属性数据。
     */
    explicit Staff(StaffData data);

public:
    /**
     * @brief 获取法杖属性数据。
     * @return 法杖属性数据的只读引用。
     */
    [[nodiscard]] auto data() const -> const StaffData&;

    /**
     * @brief 施法。
     */
    void cast();

};

}
