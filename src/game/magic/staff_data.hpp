/**
 * @file game/magic/staff_data.hpp
 */

#pragma once

/**
 * @namespace game::magic
 * @brief 法术与法杖相关类。
 */
namespace game::magic {

/**
 * @struct StaffData
 * @brief 法杖属性数据。
 */
struct StaffData
{
    int   cast_count;        ///< 施法数量。
    float cast_interval;     ///< 施法间隔，单位为秒。
    float charge_time;       ///< 充能时间，单位为秒。
    float mana;              ///< 当前法力值。
    float mana_max;          ///< 最大法力值。
    float mana_regen_speed;  ///< 法力恢复速度，单位为每秒。
    int   slot_count;        ///< 槽位数量。
    bool  ordered_cast;      ///< 是否有序施法。
    float scatter_angle;     ///< 散射角度，单位为度。
};

}
