#pragma once

#include <gtest/gtest.h>

#include "dependencies.h"

inline void expectVec(const cyclone::Vector3& v, double x, double y,
    double z, double tolerance = 1e-4)
{
    EXPECT_NEAR(v.x, x, tolerance);
    EXPECT_NEAR(v.y, y, tolerance);
    EXPECT_NEAR(v.z, z, tolerance);
}
