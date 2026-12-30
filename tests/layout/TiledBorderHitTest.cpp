#include <layout/supplementary/TiledBorderHitTest.hpp>

#include <gtest/gtest.h>

using namespace Layout;
using namespace Layout::Supplementary;

TEST(TiledBorderHitTest, FindsVerticalSharedBorder) {
    const std::vector<STiledBorderHitEntry> ENTRIES = {
        {.box = CBox{0, 0, 500, 1000}, .pseudo = false},
        {.box = CBox{500, 0, 500, 1000}, .pseudo = false},
    };

    const auto HIT = findTiledBorderHit({493, 500}, 8, ENTRIES);
    ASSERT_TRUE(HIT.has_value());
    EXPECT_EQ(HIT->index, 0u);
    EXPECT_EQ(HIT->corner, CORNER_RIGHT);

    EXPECT_FALSE(findTiledBorderHit({491, 500}, 8, ENTRIES).has_value());
    EXPECT_FALSE(findTiledBorderHit({493, -1}, 8, ENTRIES).has_value());
}

TEST(TiledBorderHitTest, FindsHorizontalSharedBorder) {
    const std::vector<STiledBorderHitEntry> ENTRIES = {
        {.box = CBox{0, 0, 1000, 500}, .pseudo = false},
        {.box = CBox{0, 500, 1000, 500}, .pseudo = false},
    };

    const auto HIT = findTiledBorderHit({500, 507}, 8, ENTRIES);
    ASSERT_TRUE(HIT.has_value());
    EXPECT_EQ(HIT->index, 0u);
    EXPECT_EQ(HIT->corner, CORNER_BOTTOM);
}

TEST(TiledBorderHitTest, SkipsPseudoTargets) {
    const std::vector<STiledBorderHitEntry> ENTRIES = {
        {.box = CBox{0, 0, 500, 1000}, .pseudo = true},
        {.box = CBox{500, 0, 500, 1000}, .pseudo = false},
    };

    const auto HIT = findTiledBorderHit({500, 500}, 8, ENTRIES);
    ASSERT_TRUE(HIT.has_value());
    EXPECT_EQ(HIT->index, 1u);
    EXPECT_EQ(HIT->corner, CORNER_LEFT);
}

TEST(TiledBorderHitTest, PrefersVerticalBorderAtTJunction) {
    const std::vector<STiledBorderHitEntry> ENTRIES = {
        {.box = CBox{0, 0, 500, 1000}, .pseudo = false},
        {.box = CBox{500, 0, 500, 500}, .pseudo = false},
        {.box = CBox{500, 500, 500, 500}, .pseudo = false},
    };

    const auto HIT = findTiledBorderHit({500, 500}, 8, ENTRIES);
    ASSERT_TRUE(HIT.has_value());
    EXPECT_TRUE(edgeLeft(HIT->corner) || edgeRight(HIT->corner));
}

TEST(TiledBorderHitTest, IgnoresGapsAndNonOverlappingBorders) {
    const std::vector<STiledBorderHitEntry> GAPPED = {
        {.box = CBox{0, 0, 495, 1000}},
        {.box = CBox{500, 0, 500, 1000}},
    };
    EXPECT_FALSE(findTiledBorderHit({500, 500}, 8, GAPPED).has_value());

    const std::vector<STiledBorderHitEntry> OFFSET = {
        {.box = CBox{0, 0, 500, 100}},
        {.box = CBox{500, 200, 500, 100}},
    };
    EXPECT_FALSE(findTiledBorderHit({500, 150}, 8, OFFSET).has_value());
}
