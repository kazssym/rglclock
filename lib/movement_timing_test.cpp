// movement_timing_test.cpp
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
// FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
// more details.
//
// You should have received a copy of the GNU General Public License along with
// this program.  If not, see <http://www.gnu.org/licenses/>.
//
// SPDX-License-Identifier: GPL-3.0-or-later

#if HAVE_CONFIG_H
#include <config.h>
#endif

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#endif

#include "clock.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <time.h>

namespace {

void expect_near(double actual, double expected, double eps, const char *label)
{
    if (std::fabs(actual - expected) > eps)
    {
        std::cerr << "FAIL [" << label << "]: expected " << expected
                  << ", got " << actual << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void expect_true(bool cond, const char *label)
{
    if (!cond)
    {
        std::cerr << "FAIL [" << label << "]\n";
        std::exit(EXIT_FAILURE);
    }
}

} // namespace

int main()
{
    // Zero elapsed time.
    const struct timespec t0 {100, 500000000L};
    expect_near(movement::elapsed_seconds(t0, t0), 0.0, 1e-12, "zero delta");

    // Sub-second positive delta with nanosecond precision.
    const struct timespec t1 {100, 250000000L};
    const struct timespec t2 {100, 750000000L};
    expect_near(movement::elapsed_seconds(t1, t2), 0.5, 1e-12, "half second");

    const struct timespec t3 {100, 1000L};
    const struct timespec t4 {100, 1250L};
    expect_near(movement::elapsed_seconds(t3, t4), 250e-9, 1e-15, "nanoseconds");

    // Borrow across a second boundary (to.tv_nsec < from.tv_nsec).
    const struct timespec t5 {100, 900000000L};
    const struct timespec t6 {101, 100000000L};
    expect_near(movement::elapsed_seconds(t5, t6), 0.2, 1e-12, "second borrow");

    // Large multi-second delta (must not overflow 32-bit nanosecond math).
    const struct timespec t7 {1000, 250000000L};
    const struct timespec t8 {4600, 750000000L};
    expect_near(movement::elapsed_seconds(t7, t8), 3600.5, 1e-9, "one hour plus half second");

    // Negative delta (e.g. backward wall-clock adjustment).
    expect_near(movement::elapsed_seconds(t6, t5), -0.2, 1e-12, "negative delta");

    // Live timespec_get sanity check.
    struct timespec now {};
    expect_true(timespec_get(&now, TIME_UTC) == TIME_UTC, "timespec_get TIME_UTC");
    expect_true(now.tv_nsec >= 0 && now.tv_nsec < 1000000000L, "tv_nsec in range");
    expect_near(movement::elapsed_seconds(now, now), 0.0, 1e-12, "live zero delta");

    return EXIT_SUCCESS;
}
