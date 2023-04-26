#include <gtest/gtest.h>
#include <gmock/gmock.h>

//#include "bestshaft_sparse_solver.h"

//unsigned long long  nodes_count;
//
//Eigen::VectorXd nodes_x;
//Eigen::VectorXd nodes_y;
//Eigen::VectorXd nodes_z;
//
//Eigen::VectorXd loads;
//
//std::vector< Element >      elements;
//std::vector< Constraint >   constraints;

TEST( TestForTest, test_my_test )
{
    const int a = 2, b = 2, expected = 4;
    //const int result = ::test(a, b);

    ASSERT_THAT( 4, expected );
}

int main( int argc, char **argv )
{
    ::testing::InitGoogleTest( &argc, argv );
    ::testing::InitGoogleMock( &argc, argv );

    return RUN_ALL_TESTS();
}
