#include "TestUtils.hpp"

#include "../src/core/units/Formation.hpp"

int main()
{
    Test::Context ctx{"unit", "core.formation"};
    Test::begin_run(ctx);

    Core::Formation formation;
    TEST_EXPECT_TRUE(ctx, formation.location() == Core::Location(0, 0));
    TEST_EXPECT_EQ(ctx, formation.vision(), 10);
    TEST_EXPECT_EQ(ctx, formation.getVisibilityCost(3), 2);
    TEST_EXPECT_TRUE(ctx, formation.isOwned(0));
    TEST_EXPECT_TRUE(ctx, !formation.isOwned(1));
    TEST_EXPECT_TRUE(ctx, formation.inTeam(0));
    TEST_EXPECT_TRUE(ctx, !formation.inTeam(1));
    TEST_EXPECT_TRUE(ctx, formation.canAdd(formation));
    TEST_EXPECT_TRUE(ctx, !formation.canSplit({}));
    TEST_EXPECT_TRUE(ctx, !formation.canSplit({-1}));
    TEST_EXPECT_TRUE(ctx, !formation.canSplit({7}));
    TEST_EXPECT_TRUE(ctx, !formation.canSplit({0, 1, 2, 3, 4, 5, 6, 0}));
    TEST_EXPECT_TRUE(ctx, !formation.trySplitUnit({0}, formation));

    formation.setLocation(Core::Location(1, 2));
    TEST_EXPECT_TRUE(ctx, formation.atLocation(Core::Location(1, 2)));

    Core::Formation copied = formation;
    TEST_EXPECT_TRUE(ctx, copied.atLocation(Core::Location(1, 2)));

    Core::Formation other;
    Core::Formation merged = formation + other;
    TEST_EXPECT_TRUE(ctx, merged.atLocation(Core::Location(1, 2)));

    formation += other;
    TEST_EXPECT_TRUE(ctx, formation.atLocation(Core::Location(1, 2)));

    Test::pass_summary(ctx);
    return 0;
}
