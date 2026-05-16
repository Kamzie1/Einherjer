#include "EntityMap.hpp"
#include "../units/Formation.hpp"
namespace Einherjer::Core
{
    class FormationMap : public EntityMap<Formation>
    {
    public:
        bool tryMove(const Location &from, const Location &to);
    };
}