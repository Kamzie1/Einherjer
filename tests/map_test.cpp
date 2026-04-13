#include "TestUtils.hpp"

#include "../src/core/map/Map.hpp"
#include "../src/core/units/Formation.hpp"

int main()
{
    Test::Context ctx{"unit", "core.map"};
    Test::begin_run(ctx);

    Core::Map empty_map(2, 3);
    TEST_EXPECT_EQ(ctx, empty_map.getTile(Core::Location(0, 0)), 0);
    TEST_EXPECT_EQ(ctx, empty_map.getTile(Core::Location(2, 1)), 0);

    Core::Map init_list_map(2, 2, {{5, 6}, {7, 8}});
    TEST_EXPECT_EQ(ctx, init_list_map.getTile(Core::Location(0, 0)), 5);
    TEST_EXPECT_EQ(ctx, init_list_map.getTile(Core::Location(1, 0)), 6);
    TEST_EXPECT_EQ(ctx, init_list_map.getTile(Core::Location(0, 1)), 7);
    TEST_EXPECT_EQ(ctx, init_list_map.getTile(Core::Location(1, 1)), 8);

    Core::Map matrix_map(2, 2, std::vector<std::vector<Core::tile_t>>{{9, 10}, {11, 12}});
    TEST_EXPECT_EQ(ctx, matrix_map.getTile(Core::Location(0, 0)), 9);
    TEST_EXPECT_EQ(ctx, matrix_map.getTile(Core::Location(1, 0)), 10);
    TEST_EXPECT_EQ(ctx, matrix_map.getTile(Core::Location(0, 1)), 11);
    TEST_EXPECT_EQ(ctx, matrix_map.getTile(Core::Location(1, 1)), 12);

    Core::Map map(2, 2, std::vector<Core::tile_t>{1, 2, 3, 4});
    TEST_EXPECT_EQ(ctx, map.getTile(Core::Location(0, 0)), 1);
    TEST_EXPECT_EQ(ctx, map.getTile(Core::Location(1, 0)), 2);
    TEST_EXPECT_EQ(ctx, map.getTile(Core::Location(0, 1)), 3);
    TEST_EXPECT_EQ(ctx, map.getTile(Core::Location(1, 1)), 4);

    TEST_EXPECT_TRUE(ctx, !map.getFormation(Core::Location(0, 0)).has_value());
    TEST_EXPECT_TRUE(ctx, !map.getBuilding(Core::Location(0, 0)).has_value());

    Core::Formation formation;
    TEST_EXPECT_TRUE(ctx, map.tryMoveFormation(formation, Core::Location(1, 0)));
    TEST_EXPECT_TRUE(ctx, formation.location() == Core::Location(1, 0));
    TEST_EXPECT_TRUE(ctx, !map.tryMoveFormation(formation, Core::Location(-1, 0)));
    TEST_EXPECT_TRUE(ctx, !map.tryMoveFormation(formation, Core::Location(2, 2)));

    auto visible = map.getVisibleMap(0);
    TEST_EXPECT_EQ(ctx, visible.getTile(Core::Location(0, 0)), 0);
    TEST_EXPECT_EQ(ctx, visible.getTile(Core::Location(1, 1)), 0);

    auto only_start = map.dijikstra(
        Core::Location(0, 0),
        0,
        [](Core::tile_t)
        { return 1; },
        [](Core::Location)
        { return true; });
    TEST_EXPECT_EQ(ctx, only_start.size(), static_cast<std::size_t>(1));
    TEST_EXPECT_TRUE(ctx, only_start.front().location == Core::Location(0, 0));

    auto blocked_by_cost = map.dijikstra(
        Core::Location(0, 0),
        1,
        [](Core::tile_t)
        { return 2; },
        [](Core::Location)
        { return true; });
    TEST_EXPECT_EQ(ctx, blocked_by_cost.size(), static_cast<std::size_t>(1));

    auto blocked_by_movement = map.dijikstra(
        Core::Location(0, 0),
        3,
        [](Core::tile_t)
        { return 1; },
        [](Core::Location)
        { return false; });
    TEST_EXPECT_EQ(ctx, blocked_by_movement.size(), static_cast<std::size_t>(1));

    auto reachable = map.dijikstra(
        Core::Location(0, 0),
        1,
        [](Core::tile_t)
        { return 1; },
        [](Core::Location)
        { return true; });

    TEST_EXPECT_EQ(ctx, reachable.size(), static_cast<std::size_t>(3));
    TEST_EXPECT_TRUE(ctx, reachable.front().location == Core::Location(0, 0));

    bool saw_right = false;
    bool saw_down = false;
    for (const auto &entry : reachable)
    {
        if (entry.location == Core::Location(1, 0))
            saw_right = true;
        if (entry.location == Core::Location(0, 1))
            saw_down = true;
    }
    TEST_EXPECT_TRUE(ctx, saw_right);
    TEST_EXPECT_TRUE(ctx, saw_down);

    Core::location_and_point high{Core::Location(0, 0), 2};
    Core::location_and_point low{Core::Location(1, 0), 1};
    TEST_EXPECT_TRUE(ctx, low < high);

    Core::location_and_point same_points_left{Core::Location(0, 0), 1};
    Core::location_and_point same_points_right{Core::Location(1, 0), 1};
    TEST_EXPECT_TRUE(ctx, same_points_left < same_points_right);

    Test::pass_summary(ctx);
    return 0;
}
