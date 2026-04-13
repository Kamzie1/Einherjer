#include "TestUtils.hpp"

#include "../src/core/units/Building.hpp"

int main()
{
    Test::Context ctx{"unit", "core.building"};
    Test::begin_run(ctx);

    Core::Building building;
    TEST_EXPECT_TRUE(ctx, building.location() == Core::Location(0, 0));
    TEST_EXPECT_EQ(ctx, building.owner(), 0);
    TEST_EXPECT_EQ(ctx, building.team(), 0);
    TEST_EXPECT_TRUE(ctx, building.isOwned(0));
    TEST_EXPECT_TRUE(ctx, !building.isOwned(1));
    TEST_EXPECT_TRUE(ctx, building.inTeam(0));
    TEST_EXPECT_TRUE(ctx, !building.inTeam(1));

    Test::pass_summary(ctx);
    return 0;
}
