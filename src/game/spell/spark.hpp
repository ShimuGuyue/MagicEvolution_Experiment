/**
 * @file game/spell/spark.hpp
 */

#pragma once

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Vector2.hpp>

#include "game/spell/spell_data.hpp"

/**
 * @namespace game::spell
 * @brief 法术相关类。
 */
namespace game::spell {

/**
 * @class Spark
 * @brief 火花弹法术。
 */
class Spark
{
private:
    SpellData m_data;    ///< 法术属性数据。
    sf::Sprite m_sprite; ///< 法术贴图精灵。

public:
    /**
     * @brief 构造火花弹法术。
     * @param data 法术属性数据。
     */
    explicit Spark(SpellData data);

public:
    /**
     * @brief 获取法术属性数据。
     * @return 法术属性数据的只读引用。
     */
    [[nodiscard]] auto data() const -> const SpellData&;

    /**
     * @brief 获取法术贴图。
     * @return 法术贴图的只读引用。
     */
    [[nodiscard]] auto texture() const -> const sf::Texture&;

    /**
     * @brief 获取法术贴图精灵。
     * @return 法术贴图精灵的只读引用。
     */
    [[nodiscard]] auto sprite() const -> const sf::Sprite&;

    /**
     * @brief 设置法术位置。
     * @param position 法术位置。
     */
    void set_position(sf::Vector2f position);

    /**
     * @brief 施法。
     */
    void cast();

};

/**
 * @brief 创建火花弹法术。
 * @details 使用火花弹配置与贴图创建法术对象。
 * @return 火花弹法术对象。
 */
[[nodiscard]] auto create_spark() -> Spark;

}
