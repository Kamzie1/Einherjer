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
    Test::pass_summary(ctx);
    return 0;
}
