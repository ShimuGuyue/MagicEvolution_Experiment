/**
 * @file ui/ui.cpp
 */

#include "ui/ui.hpp"

#include "ui/inventory_ui.hpp"
#include "ui/mouse_cursor.hpp"

namespace ui {

void init_all_ui()
{
    init_inventory_ui();
    init_mouse_cursor();
}

}
