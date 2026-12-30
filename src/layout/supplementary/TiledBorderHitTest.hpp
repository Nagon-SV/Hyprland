#pragma once

#include "../LayoutManager.hpp"

#include <cstddef>
#include <optional>
#include <vector>

namespace Layout::Supplementary {
    struct STiledBorderHitEntry {
        CBox box;
        bool pseudo = false;
    };

    struct STiledBorderHit {
        size_t      index  = 0;
        eRectCorner corner = CORNER_NONE;
    };

    std::optional<STiledBorderHit> findTiledBorderHit(const Vector2D& pos, int grabArea, const std::vector<STiledBorderHitEntry>& entries);
}
