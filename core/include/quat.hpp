#pragma once
#include <array>


namespace stateforge::core {

/**
 * @brief Unit quaternion (4d vector).
 *
 * Notes:
 * - Always normalized.
 * - Elements of SE(3).
 */

class Quat {
public:
    Quat() = delete;

private:
    std::array<double, 4> data_ = {0, 0, 0, 0};
};

}
