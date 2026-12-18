/**
 * @file page/page.cpp
 */

#include "page/page.hpp"

namespace page
{

Page::Page() : m_action(PageAction::None)
{ }

auto Page::take_action() -> PageAction
{
    const auto action = m_action;
    m_action = PageAction::None;
    return action;
}

void Page::set_action(PageAction action)
{
    m_action = action;
}

}
