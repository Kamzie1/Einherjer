#include "TestUtils.hpp"

#include "../src/core/map/EntityMap.hpp"
#include "../src/core/units/Building.hpp"
#include "../src/core/units/Formation.hpp"

#include <array>
#include <stdexcept>
#include <ranges>

static_assert(Core::Entity<Core::Formation>);
static_assert(Core::Entity<Core::Building>);

int main()
{
    Test::Context ctx{"unit", "core.entity_map"};
    Test::begin_run(ctx);

    Core::EntityMap<Core::Formation> formation_map;
    Core::Formation first;
    Core::Formation second;
    first.move(Core::Location(0, 0));
    second.move(Core::Location(1, 0));

    formation_map.emplace(Core::Location(0, 0), first);
    formation_map.emplace(Core::Location(1, 0), second);

    TEST_EXPECT_TRUE(ctx, formation_map.contains(Core::Location(0, 0)));
    TEST_EXPECT_TRUE(ctx, formation_map.contains(Core::Location(1, 0)));
    TEST_EXPECT_TRUE(ctx, formation_map.at(Core::Location(0, 0)).location() == Core::Location(0, 0));

    formation_map[Core::Location(2, 0)] = Core::Formation{};
    TEST_EXPECT_TRUE(ctx, formation_map.contains(Core::Location(2, 0)));

    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterMine(0)), 3);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterTeam(0)), 3);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterEnemy(1)), 3);

    std::array<Core::Location, 1> one_location{Core::Location(1, 0)};
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterInLocationsFormations(one_location)), 1);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterInLocations(one_location)), 1);

    const Core::EntityMap<Core::Formation> &const_formation_map = formation_map;
    TEST_EXPECT_EQ(ctx, std::ranges::distance(const_formation_map.iterMine(0)), 3);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(const_formation_map.iterTeam(0)), 3);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(const_formation_map.iterEnemy(1)), 3);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(const_formation_map.iterInLocationsFormations(one_location)), 1);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(const_formation_map.iterInLocations(one_location)), 1);

    std::array<Core::Location, 0> no_locations{};
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterInLocationsFormations(no_locations)), 0);

    bool missing_key_thrown = false;
    try
    {
        (void)formation_map.at(Core::Location(9, 9));
    }
    catch (const std::out_of_range &)
    {
        missing_key_thrown = true;
    }
    TEST_EXPECT_TRUE(ctx, missing_key_thrown);

    formation_map.erase(Core::Location(2, 0));
    TEST_EXPECT_TRUE(ctx, !formation_map.contains(Core::Location(2, 0)));

    Core::EntityMap<Core::Building> building_map;
    building_map.emplace(Core::Location(2, 2), Core::Building{});
    building_map.emplace(Core::Location(0, 1), Core::Building{});

    TEST_EXPECT_TRUE(ctx, building_map.contains(Core::Location(2, 2)));
    TEST_EXPECT_EQ(ctx, std::ranges::distance(building_map.iterMine(0)), 2);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(building_map.iterTeam(0)), 2);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(building_map.iterEnemy(1)), 2);

    std::array<Core::Location, 1> no_building_locations{Core::Location(9, 9)};
    TEST_EXPECT_EQ(ctx, std::ranges::distance(building_map.iterInLocationsFormations(no_building_locations)), 0);

    Test::pass_summary(ctx);
    return 0;
}
