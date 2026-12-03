#pragma once

#include <algorithm>
#include <vector>

namespace ui {

inline int resolveFocus(const std::vector<int>& ids, int current, int preferred = -1) {
    if (ids.empty())
        return -1;

    if (std::find(ids.begin(), ids.end(), current) != ids.end())
        return current;

    if (std::find(ids.begin(), ids.end(), preferred) != ids.end())
        return preferred;

    return ids.front();
}

inline int stepFocus(const std::vector<int>& ids, int current, int direction, int preferred = -1) {
    if (ids.empty())
        return -1;

    const auto it = std::find(ids.begin(), ids.end(), current);

    if (it == ids.end()) {
        if (std::find(ids.begin(), ids.end(), preferred) != ids.end())
            return preferred;

        return direction >= 0 ? ids.front() : ids.back();
    }

    const int count = static_cast<int>(ids.size());
    const int position = static_cast<int>(it - ids.begin());
    const int next = ((position + (direction >= 0 ? 1 : -1)) % count + count) % count;

    return ids[static_cast<std::size_t>(next)];
}

}  // namespace ui
