#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "bestshaft_sparse_solver.h"

TEST(TestForTest, test_my_test)
{
    const int a = 2, b = 2, expected = 4;
    const int result = ::test(a, b);

    ASSERT_THAT(result, expected);
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}