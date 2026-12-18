#pragma once

namespace zuma::core {

struct Ball {
    char color = '?';
};

inline bool operator==(const Ball &lhs, const Ball &rhs) {
    return lhs.color == rhs.color;
}

inline bool operator!=(const Ball &lhs, const Ball &rhs) {
    return !(lhs == rhs);
}

} // namespace zuma::core
