#include "TiledBorderHitTest.hpp"

#include <algorithm>
#include <cmath>

using namespace Layout;
using namespace Layout::Supplementary;

// Tolerance when comparing borders of adjacent targets (pixels).
static constexpr double        EDGE_EPS = 1.5;

std::optional<STiledBorderHit> Layout::Supplementary::findTiledBorderHit(const Vector2D& pos, int grabArea, const std::vector<STiledBorderHitEntry>& entries) {
    if (grabArea <= 0)
        return std::nullopt;

    const double                   GRAB = grabArea;

    std::optional<STiledBorderHit> best;
    double                         bestScore = 1e9;

    // Of two adjacent targets pick the one that is not in pseudo mode: otherwise
    // the stock resizeTarget would only change the pseudo size, not the layout.
    auto pickTarget = [&](size_t primary, eRectCorner primaryCorner, size_t secondary, eRectCorner secondaryCorner) {
        if (!entries[primary].pseudo)
            return STiledBorderHit{.index = primary, .corner = primaryCorner};
        if (!entries[secondary].pseudo)
            return STiledBorderHit{.index = secondary, .corner = secondaryCorner};
        return STiledBorderHit{.index = primary, .corner = primaryCorner};
    };

    auto consider = [&](const STiledBorderHit& hit, double distance, bool horizontal) {
        if (distance > GRAB)
            return;

        // On an exact T-junction hit slightly prefer the vertical border.
        const double SCORE = distance + (horizontal ? 0.001 : 0.0);
        if (SCORE >= bestScore)
            return;

        bestScore = SCORE;
        best      = hit;
    };

    for (size_t i = 0; i < entries.size(); ++i) {
        for (size_t j = i + 1; j < entries.size(); ++j) {
            const auto& A = entries[i];
            const auto& B = entries[j];

            auto        checkVertical = [&](size_t leftIndex, size_t rightIndex) {
                const auto&  LEFT       = entries[leftIndex];
                const auto&  RIGHT      = entries[rightIndex];
                const double LEFT_EDGE  = LEFT.box.x + LEFT.box.width;
                const double RIGHT_EDGE = RIGHT.box.x;
                if (std::abs(LEFT_EDGE - RIGHT_EDGE) > EDGE_EPS)
                    return;

                const double TOP    = std::max(LEFT.box.y, RIGHT.box.y);
                const double BOTTOM = std::min(LEFT.box.y + LEFT.box.height, RIGHT.box.y + RIGHT.box.height);
                if (BOTTOM - TOP <= 1.0)
                    return;

                if (pos.y < TOP || pos.y > BOTTOM)
                    return;

                const double BOUNDARY = (LEFT_EDGE + RIGHT_EDGE) / 2.0;
                const double DIST     = std::abs(pos.x - BOUNDARY);
                consider(pickTarget(leftIndex, CORNER_RIGHT, rightIndex, CORNER_LEFT), DIST, false);
            };

            if (A.box.x <= B.box.x)
                checkVertical(i, j);
            else
                checkVertical(j, i);

            auto checkHorizontal = [&](size_t topIndex, size_t bottomIndex) {
                const auto&  TOP         = entries[topIndex];
                const auto&  BOTTOM_BOX  = entries[bottomIndex];
                const double TOP_EDGE    = TOP.box.y + TOP.box.height;
                const double BOTTOM_EDGE = BOTTOM_BOX.box.y;
                if (std::abs(TOP_EDGE - BOTTOM_EDGE) > EDGE_EPS)
                    return;

                const double LEFT  = std::max(TOP.box.x, BOTTOM_BOX.box.x);
                const double RIGHT = std::min(TOP.box.x + TOP.box.width, BOTTOM_BOX.box.x + BOTTOM_BOX.box.width);
                if (RIGHT - LEFT <= 1.0)
                    return;

                if (pos.x < LEFT || pos.x > RIGHT)
                    return;

                const double BOUNDARY = (TOP_EDGE + BOTTOM_EDGE) / 2.0;
                const double DIST     = std::abs(pos.y - BOUNDARY);
                consider(pickTarget(topIndex, CORNER_BOTTOM, bottomIndex, CORNER_TOP), DIST, true);
            };

            if (A.box.y <= B.box.y)
                checkHorizontal(i, j);
            else
                checkHorizontal(j, i);
        }
    }

    return best;
}
