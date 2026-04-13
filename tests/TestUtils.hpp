#pragma once

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

namespace Test
{
    struct Context
    {
        std::string run_type;
        std::string suite_name;
        int assertions = 0;
    };

    inline void begin_run(const Context &ctx)
    {
        std::cout << "[TEST-RUN] type=" << ctx.run_type << " suite=" << ctx.suite_name << "\n";
    }

    inline void pass_summary(const Context &ctx)
    {
        std::cout << "[PASS] type=" << ctx.run_type << " suite=" << ctx.suite_name
                  << " assertions=" << ctx.assertions << "\n";
    }

    [[noreturn]] inline void fail(
        const Context &ctx,
        const char *file,
        int line,
        const std::string &kind,
        const std::string &details)
    {
        std::cerr << "[FAIL] type=" << ctx.run_type << " suite=" << ctx.suite_name
                  << " kind=" << kind << "\n"
                  << "  at " << file << ":" << line << "\n"
                  << "  details: " << details << "\n";
        std::exit(1);
    }

    template <typename T>
    std::string to_string(const T &value)
    {
        std::ostringstream oss;
        oss << value;
        return oss.str();
    }

    inline std::string to_string(const bool value)
    {
        return value ? "true" : "false";
    }

    template <typename T>
    inline void expect_true(Context &ctx, const T &condition, const char *expr, const char *file, int line)
    {
        ++ctx.assertions;
        if (!condition)
        {
            fail(ctx, file, line, "expect_true", std::string("expression '") + expr + "' evaluated to false");
        }
    }

    template <typename A, typename B>
    inline void expect_eq(Context &ctx, const A &actual, const B &expected, const char *actual_expr, const char *expected_expr, const char *file, int line)
    {
        ++ctx.assertions;
        if (!(actual == expected))
        {
            fail(ctx,
                 file,
                 line,
                 "expect_eq",
                 std::string("expected ") + actual_expr + " == " + expected_expr +
                     ", got " + to_string(actual) + " vs " + to_string(expected));
        }
    }
}

#define TEST_EXPECT_TRUE(ctx, expr) Test::expect_true((ctx), (expr), #expr, __FILE__, __LINE__)
#define TEST_EXPECT_EQ(ctx, actual, expected) Test::expect_eq((ctx), (actual), (expected), #actual, #expected, __FILE__, __LINE__)
