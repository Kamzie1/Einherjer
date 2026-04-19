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

    // Test: EntityMap stores values as std::unique_ptr
    // ================================================

    Core::EntityMap<Core::Formation> formation_map;
    std::unique_ptr<Core::Formation> first = std::make_unique<Core::Formation>();
    std::unique_ptr<Core::Formation> second = std::make_unique<Core::Formation>();

    // Store raw pointers for verification (before they are moved into the map)
    Core::Formation *first_ptr = first.get();
    Core::Formation *second_ptr = second.get();

    formation_map.try_emplace(Core::Location(0, 0), std::move(first));
    formation_map.try_emplace(Core::Location(1, 0), std::move(second));

    // Verify that ownership has been transferred to the map
    TEST_EXPECT_TRUE(ctx, formation_map.contains(Core::Location(0, 0)));
    TEST_EXPECT_TRUE(ctx, formation_map.contains(Core::Location(1, 0)));

    // Verify that at() returns a raw pointer to the managed object
    TEST_EXPECT_TRUE(ctx, formation_map.at(Core::Location(0, 0)) == first_ptr);
    TEST_EXPECT_TRUE(ctx, formation_map.at(Core::Location(1, 0)) == second_ptr);
    TEST_EXPECT_TRUE(ctx, formation_map.at(Core::Location(0, 0))->location() == Core::Location(0, 0));

    // Verify that accessing via [] returns a valid pointer
    Core::Formation *third_ptr = formation_map[Core::Location(1, 0)];
    TEST_EXPECT_TRUE(ctx, third_ptr != nullptr);

    // Test: Iterators work correctly with unique_ptr storage
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterMine(0)), 2);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterTeam(0)), 2);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterEnemy(1)), 2);

    std::array<Core::Location, 1> one_location{Core::Location(1, 0)};
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterInLocationsFormations(one_location)), 1);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterInLocations(one_location)), 1);

    const Core::EntityMap<Core::Formation> &const_formation_map = formation_map;
    TEST_EXPECT_EQ(ctx, std::ranges::distance(const_formation_map.iterMine(0)), 2);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(const_formation_map.iterTeam(0)), 2);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(const_formation_map.iterEnemy(1)), 2);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(const_formation_map.iterInLocationsFormations(one_location)), 1);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(const_formation_map.iterInLocations(one_location)), 1);

    std::array<Core::Location, 0> no_locations{};
    TEST_EXPECT_EQ(ctx, std::ranges::distance(formation_map.iterInLocationsFormations(no_locations)), 0);

    // Test: Const access returns const pointer to managed object
    const Core::Formation *const_third = const_formation_map.at(Core::Location(1, 0));
    TEST_EXPECT_TRUE(ctx, const_third == third_ptr);
    TEST_EXPECT_TRUE(ctx, const_third->location() == Core::Location(1, 0));

    // Test: Missing key throws exception (unique_ptr map behavior)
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

    // Test: Erase properly deletes the managed object (unique_ptr destructor called)
    formation_map.erase(Core::Location(1, 0));
    TEST_EXPECT_TRUE(ctx, !formation_map.contains(Core::Location(1, 0)));

    Core::EntityMap<Core::Building> building_map;
    std::unique_ptr<Core::Building> bldg1 = std::make_unique<Core::Building>();
    std::unique_ptr<Core::Building> bldg2 = std::make_unique<Core::Building>();

    Core::Building *bldg1_ptr = bldg1.get();
    Core::Building *bldg2_ptr = bldg2.get();

    building_map.try_emplace(Core::Location(2, 2), std::move(bldg1));
    building_map.try_emplace(Core::Location(0, 1), std::move(bldg2));

    // Verify unique_ptr ownership for buildings
    TEST_EXPECT_TRUE(ctx, building_map.contains(Core::Location(2, 2)));
    TEST_EXPECT_TRUE(ctx, building_map.at(Core::Location(2, 2)) == bldg1_ptr);
    TEST_EXPECT_TRUE(ctx, building_map.at(Core::Location(0, 1)) == bldg2_ptr);

    TEST_EXPECT_EQ(ctx, std::ranges::distance(building_map.iterMine(0)), 2);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(building_map.iterTeam(0)), 2);
    TEST_EXPECT_EQ(ctx, std::ranges::distance(building_map.iterEnemy(1)), 2);

    std::array<Core::Location, 1> no_building_locations{Core::Location(9, 9)};
    TEST_EXPECT_EQ(ctx, std::ranges::distance(building_map.iterInLocationsFormations(no_building_locations)), 0);

    Test::pass_summary(ctx);
    return 0;
}
