
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "ChaoticChess/Board/Coordinate.h"


using namespace ::testing;

namespace Board {

    namespace Tests {

        class ACoordinateTest : public Test
        {};

        TEST_F(ACoordinateTest, WhenCoordinateDefaultInstantiated_ThenValueIsInvalid)
        {
			Coordinate defaultCoordinate;

            EXPECT_TRUE(defaultCoordinate == Coordinate::Invalid);
        }

        TEST_F(ACoordinateTest, WhenInitializingACoordinate_ThenValuesArePreserved)
        {
            Coordinate coordinate(1, 2);

            EXPECT_TRUE(coordinate.x == 1 && coordinate.y == 2);
        }

        TEST_F(ACoordinateTest, GivenTwoEqualCoordinates_WhenEqualComparing_ThenReturnsTrue)
        {
            Coordinate coordinate1(1, 2);
            Coordinate coordinate2(1, 2);

            EXPECT_TRUE(coordinate1 == coordinate2);
        }

        TEST_F(ACoordinateTest, GivenTwoNotEqualCoordinates_WhenEqualComparing_ThenReturnsFalse)
        {
            Coordinate coordinate1(1, 2);
            Coordinate coordinate2(2, 2);

            EXPECT_FALSE(coordinate1 == coordinate2);
        }

        TEST_F(ACoordinateTest, GivenTwoEqualCoordinates_WhenNotEqualComparing_ThenReturnsFalse)
        {
            Coordinate coordinate1(1, 2);
            Coordinate coordinate2(1, 2);

            EXPECT_FALSE(coordinate1 != coordinate2);
        }

        TEST_F(ACoordinateTest, GivenTwoNotEqualCoordinates_WhenNotEqualComparing_ThenReturnsTrue)
        {
            Coordinate coordinate1(1, 2);
            Coordinate coordinate2(2, 2);

            EXPECT_TRUE(coordinate1 != coordinate2);
        }

        TEST_F(ACoordinateTest, GivenOneCoordinateLesserThanAnother_WhenLessComparing_ThenReturnsTrue)
        {
            Coordinate smallCoordinate(1, 2);
            Coordinate bigCoordinate(2, 2);

            EXPECT_TRUE(smallCoordinate < bigCoordinate);
        }

        TEST_F(ACoordinateTest, GivenTwoEqualCoordinate_WhenLessComparing_ThenReturnsFalse)
        {
            Coordinate coordinate1(1, 2);
            Coordinate coordinate2(1, 2);

            EXPECT_FALSE(coordinate1 < coordinate2);
        }

        TEST_F(ACoordinateTest, GivenAnInitializedCoordinate_WhenCopyingByConstructor_ThenReturnsTheSame)
        {
            Coordinate coordinate1(1, 2);
            Coordinate coordinate2(coordinate1);

            EXPECT_TRUE(coordinate1 == coordinate2);
        }

        TEST_F(ACoordinateTest, GivenAnInitializedCoordinate_WhenCopyingByAssingment_ThenReturnsTheSame)
        {
            Coordinate coordinate1(1, 2);
            Coordinate coordinate2 = coordinate1;

            EXPECT_TRUE(coordinate1 == coordinate2);
        }

        TEST_F(ACoordinateTest, WhenCreatingHash_ThenReturnsTrue)
        {
            Coordinate coordinate(1, 2);

            std::hash<Coordinate>{}(coordinate);

            EXPECT_TRUE(true);
        }

        TEST_F(ACoordinateTest, GivenACoordinate_WhenHashingTwice_ThenReturnsTheSame)
        {
            Coordinate coordinate(1, 2);

            size_t hash1 {std::hash<Coordinate>{}(coordinate)};
            size_t hash2 {std::hash<Coordinate>{}(coordinate)};

            EXPECT_TRUE(hash1 == hash2);
        }

	}
}