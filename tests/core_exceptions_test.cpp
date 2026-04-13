#include "TestUtils.hpp"

#include "../src/core/exceptions.hpp"
#include "../src/core/map/map_exceptions.hpp"

#include <string>

int main()
{
    Test::Context ctx{"unit", "core.exceptions"};
    Test::begin_run(ctx);

    Core::error empty_error;
    TEST_EXPECT_EQ(ctx, std::string(empty_error.what()), std::string(""));

    Core::error base_error("core error");
    TEST_EXPECT_EQ(ctx, std::string(base_error.what()), std::string("core error"));

    Core::incorrectLocation location_error("bad location");
    TEST_EXPECT_EQ(ctx, std::string(location_error.what()), std::string("bad location"));

    Test::pass_summary(ctx);
    return 0;
}
