#include "matrix.hpp"

#include <ostream>
#include <cmath>

bool Matrix2x2::operator==(const Matrix2x2& other) const {
    constexpr double EPS = 1e-9;

    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            if (!(std::abs(data[i][j] - other.data[i][j]) < EPS)) {
                return false;
            }
        }
    }

    return true;
}

std::ostream& operator<<(std::ostream& os, const Matrix2x2& m) {
    os << "[[" << m.data[0][0] << ", " << m.data[0][1] << "], "
        << "[" << m.data[1][0] << ", " << m.data[1][1] << "]]";

    return os;
}
