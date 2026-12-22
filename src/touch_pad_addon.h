#pragma once

#include "build_config.h"

#if MYTETRIS_BUILD_SIV3D

#include <Siv3D.hpp>

#include "key_group.h"

namespace mytetris {

class TouchPadAddon final : public IAddon {
  struct Button final {
    RectF rect;
    String label;
    int pressed_cnt{0};
  };

 public:
  TouchPadAddon() { Init(); };

#if MYTETRIS_BUILD_SIV3D_WEB
  bool update() override;
#else
  void postPresent() override;
#endif  // MYTETRIS_BUILD_SIV3D_WEB

  void draw() const override;

  static int pressedCount(KeyGroup key);

 private:
  void Init();
  void updateInput();

  static HashTable<KeyGroup, Button> buttons_;

  static bool is_active_;

  Array<double> touch_times_;

  RectF deactivate_rect_{};
};

}  // namespace mytetris

#endif  // MYTETRIS_BUILD_SIV3D
