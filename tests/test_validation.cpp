#include <gtest/gtest.h>

#include "clinic/validation.hpp"

using namespace clinic;

TEST(ValidationTest, AcceptsValidDates) {
    EXPECT_TRUE(isValidDate("2026-12-01"));
    EXPECT_TRUE(isValidDate("2026-01-31"));
}

TEST(ValidationTest, RejectsBadDates) {
    EXPECT_FALSE(isValidDate("2026/12/01"));
    EXPECT_FALSE(isValidDate("26-12-01"));
    EXPECT_FALSE(isValidDate("2026-13-01"));
    EXPECT_FALSE(isValidDate("2026-00-10"));
    EXPECT_FALSE(isValidDate("2026-12-32"));
    EXPECT_FALSE(isValidDate("2026-1a-01"));
    EXPECT_FALSE(isValidDate(""));
}

TEST(ValidationTest, TimeBoundaries) {
    EXPECT_TRUE(isValidTime("00:00"));
    EXPECT_TRUE(isValidTime("23:59"));
    EXPECT_FALSE(isValidTime("24:00"));
    EXPECT_FALSE(isValidTime("12:60"));
    EXPECT_FALSE(isValidTime("1:30"));
    EXPECT_FALSE(isValidTime("ab:cd"));
}

TEST(ValidationTest, BlankDetection) {
    EXPECT_TRUE(isBlank(""));
    EXPECT_TRUE(isBlank("   \t"));
    EXPECT_FALSE(isBlank(" a "));
}
