#include "TestUtils.hpp"

#include "../src/core/map/Location.hpp"
#include "../src/core/map/map_exceptions.hpp"

#include <array>
#include <ranges>

int main()
{
    Test::Context ctx{"unit", "core.location"};
    Test::begin_run(ctx);

    Core::cubicLocation cubic(2, -1, -1);
    Core::Location location(cubic);
    Core::cubicLocation back = location.toCubic();

    TEST_EXPECT_EQ(ctx, back.q, cubic.q);
    TEST_EXPECT_EQ(ctx, back.r, cubic.r);
    TEST_EXPECT_EQ(ctx, back.s, cubic.s);
    TEST_EXPECT_TRUE(ctx, Core::Location::cubicToLocation(cubic) == location);

    bool thrown = false;
    try
    {
        Core::cubicLocation invalid(1, 1, 1);
        (void)invalid;
    }
    catch (const Core::incorrectLocation &)
    {
        thrown = true;
    }
    TEST_EXPECT_TRUE(ctx, thrown);
    TEST_EXPECT_TRUE(ctx, !Core::cubicLocation::valid(1, 1, 1));
    TEST_EXPECT_TRUE(ctx, Core::cubicLocation::valid(1, -1, 0));

    Core::Location in_bounds(3, 1);
    Core::Location x_oob(5, 1);
    Core::Location y_oob(3, 4);
    Core::Location negative(-1, 0);

    TEST_EXPECT_TRUE(ctx, in_bounds.isValid(5, 4));
    TEST_EXPECT_TRUE(ctx, !x_oob.isValid(5, 4));
    TEST_EXPECT_TRUE(ctx, !y_oob.isValid(5, 4));
    TEST_EXPECT_TRUE(ctx, !negative.isValid(5, 4));
    TEST_EXPECT_EQ(ctx, in_bounds.toInt(5), 8);

    using Direction = Core::Location::Direction;
    TEST_EXPECT_TRUE(ctx, Core::Location::rotate_direction(Direction::north, 1) == Direction::north_east);
    TEST_EXPECT_TRUE(ctx, Core::Location::rotate_direction(Direction::north, 6) == Direction::north);
    TEST_EXPECT_TRUE(ctx, Core::Location::rotate_direction(Direction::north, -1) == Direction::north_west);
    TEST_EXPECT_TRUE(ctx, Core::Location::rotate_direction(Direction::north, -7) == Direction::north_west);
    TEST_EXPECT_TRUE(ctx, Core::Location::rotate_direction(Direction::indeterminate, 4) == Direction::indeterminate);
    TEST_EXPECT_TRUE(ctx, Core::Location::get_opposite_direction(Direction::north) == Direction::south);

    auto directions = Core::Location::all_directions();
    TEST_EXPECT_EQ(ctx, directions.size(), static_cast<std::size_t>(7));
    TEST_EXPECT_TRUE(ctx, directions.back() == Direction::indeterminate);

    Core::Location origin(2, 2);
    auto neighbours = origin.neighbours();
    TEST_EXPECT_EQ(ctx, std::ranges::distance(neighbours), 6);
    for (const Core::Location &neighbour : neighbours)
    {
        TEST_EXPECT_TRUE(ctx, Core::are_neighbours(origin, neighbour));
        TEST_EXPECT_TRUE(ctx, Core::are_neighbours(neighbour, origin));
    }

    Core::Neighbours direct_neighbours;
    Core::set_neighbours(origin, direct_neighbours);
    for (std::size_t i = 0; i < 6; ++i)
    {
        TEST_EXPECT_TRUE(ctx, direct_neighbours[i] == neighbours[i]);
    }

    Core::axialLocation axial(cubic);
    Core::cubicLocation from_axial(axial);
    TEST_EXPECT_EQ(ctx, from_axial.q, cubic.q);
    TEST_EXPECT_EQ(ctx, from_axial.r, cubic.r);
    TEST_EXPECT_EQ(ctx, from_axial.s, cubic.s);

    std::array<Core::Location, 2> range{Core::Location(2, 2), Core::Location(3, 3)};
    TEST_EXPECT_TRUE(ctx, origin.inRange(range));
    TEST_EXPECT_TRUE(ctx, !Core::Location(8, 8).inRange(range));

    Core::Location far_away(5, 5);
    TEST_EXPECT_TRUE(ctx, !Core::are_neighbours(origin, far_away));

    Core::Location a(0, 0);
    Core::Location b(2, 1);
    TEST_EXPECT_EQ(ctx, Core::distance(a, a), 0);
    TEST_EXPECT_EQ(ctx, Core::distance(a, b), 2);
    TEST_EXPECT_EQ(ctx, Core::distance(a, b), Core::distance(b, a));

    Test::pass_summary(ctx);
    return 0;
}
