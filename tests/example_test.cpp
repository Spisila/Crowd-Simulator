#include <gtest/gtest.h>
#include "app/example.hpp"

#include <iostream>
#include <sstream>

TEST(App, Example) {
    auto result = app::test("Are you testing me?");
    EXPECT_EQ(result, 42);
}
