/**
 * @file main.cpp
 */

#include "application.hpp"

auto main() -> int
{
    Application app;

    while (app.is_running())
    {
        app.process_events();
        app.update();
        app.render();
    }
}
