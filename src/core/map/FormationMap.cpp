#include "FormationMap.hpp"
#include <iostream>
namespace Einherjer::Core
{
    bool FormationMap::tryMove(const Location &from, const Location &to)
    {
        if (from == to)
            return true;

        auto node = mmap_.extract(from);

        if (node.empty())
        {
            return false;
        }

        node.key() = to;
        node.mapped()->setLocation(to);

        auto insert_result = mmap_.insert(std::move(node));

        if (!insert_result.inserted)
        {
            insert_result.node.key() = from;
            mmap_.insert(std::move(insert_result.node));

            return false;
        }

        return true;
    }
}