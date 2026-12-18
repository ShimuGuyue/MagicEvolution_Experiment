/**
 * @file main.cpp
 */

#include "application.hpp"
#include "conf/conf.hpp"

auto main() -> int
{
    conf::init_all_conf();

    Application app;

    while (app.is_running())
    {
        app.process_events();
        app.update();
        app.render();
    }
}
