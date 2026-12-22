#pragma once

#include "build_config.h"

#if MYTETRIS_BUILD_SIV3D

#include <Siv3D.hpp>

namespace mytetris {

class FpsAddon final : public IAddon {
  using clock = std::chrono::steady_clock;

 public:
  explicit FpsAddon(int32 target_fps);

#if MYTETRIS_BUILD_SIV3D_WEB
  bool update() override;
#else
  void postPresent() override;
#endif  // MYTETRIS_BUILD_SIV3D_WEB

  // フレームレートを変更.
  void SetTargetFPS(const int32 target_fps) {
    one_frame_duration_ = FpsToOneFrameDuration(target_fps);
  }

 private:
  // 1フレームあたりの時間を計算.
  static clock::duration FpsToOneFrameDuration(int32 target_fps);

  void InternalUpdate();

  static constexpr clock::duration max_drift_ = 10ms;
  clock::duration one_frame_duration_;
  std::chrono::time_point<clock> sleep_until_;
};

}  // namespace mytetris

#endif  // MYTETRIS_BUILD_SIV3D
