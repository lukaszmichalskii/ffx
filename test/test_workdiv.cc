// Copyright 2026 Lukasz Michalski

#include <gtest/gtest.h>

#include "ffx/ffx.h"

namespace ffx_runtime {

  TEST(test_workdiv, divide_up_by_rounds_up_to_next_integer) {
    ASSERT_EQ(ffx::divide_up_by(10, 3), 4u);
    ASSERT_EQ(ffx::divide_up_by(9, 3), 3u);
    ASSERT_EQ(ffx::divide_up_by(0, 3), 0u);
  }

  TEST(test_workdiv, round_up_by_rounds_to_next_multiple) {
    ASSERT_EQ(ffx::round_up_by(10, 3), 12u);
    ASSERT_EQ(ffx::round_up_by(9, 3), 9u);
    ASSERT_EQ(ffx::round_up_by(1, 3), 3u);
  }

  TEST(test_workdiv, make_workdiv_1d_covers_requested_extent) {
    constexpr std::uint32_t threads_per_block_or_elements_per_thread = 64;
    const auto blocks_per_grid = ffx::divide_up_by(1000, threads_per_block_or_elements_per_thread);

    const auto workdiv = ffx::make_workdiv<Acc1D>(blocks_per_grid, threads_per_block_or_elements_per_thread);

    const auto grid_blocks = alpaka::getWorkDiv<alpaka::Grid, alpaka::Blocks>(workdiv)[0];
    const auto threads_per_block = alpaka::getWorkDiv<alpaka::Block, alpaka::Threads>(workdiv)[0];
    const auto elements_per_thread = alpaka::getWorkDiv<alpaka::Thread, alpaka::Elems>(workdiv)[0];

    ASSERT_EQ(grid_blocks, blocks_per_grid);
    ASSERT_EQ(threads_per_block * elements_per_thread, threads_per_block_or_elements_per_thread);
  }

  TEST(test_workdiv, make_workdiv_2d_covers_requested_extent) {
    const auto blocks_per_grid = ffx::Vec2D{ffx::Idx{4}, ffx::Idx{8}};
    const auto threads_per_block_or_elements_per_thread = ffx::Vec2D{ffx::Idx{2}, ffx::Idx{16}};

    const auto workdiv = ffx::make_workdiv<Acc2D>(blocks_per_grid, threads_per_block_or_elements_per_thread);

    const auto grid_blocks = alpaka::getWorkDiv<alpaka::Grid, alpaka::Blocks>(workdiv);
    const auto threads_per_block = alpaka::getWorkDiv<alpaka::Block, alpaka::Threads>(workdiv);
    const auto elements_per_thread = alpaka::getWorkDiv<alpaka::Thread, alpaka::Elems>(workdiv);

    ASSERT_EQ(grid_blocks, blocks_per_grid);
    ASSERT_EQ(threads_per_block[0] * elements_per_thread[0], threads_per_block_or_elements_per_thread[0]);
    ASSERT_EQ(threads_per_block[1] * elements_per_thread[1], threads_per_block_or_elements_per_thread[1]);
  }

}  // namespace ffx_runtime
