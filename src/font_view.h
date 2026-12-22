#pragma once

#include "build_config.h"

#include <tuple>

#include "font.h"

namespace mytetris {

class FontView final {
 public:
  FontView() = delete;

#if MYTETRIS_BUILD_DXLIB
  FontView(const Font& font);
#elif MYTETRIS_BUILD_SIV3D
  FontView(const Font& font, int font_size);
#endif  // MYTETRIS_BUILD_DXLIB

  FontView(const FontView&) = default;
  FontView(FontView&&) noexcept = default;

  bool IsValid() const;

#if MYTETRIS_BUILD_DXLIB
  inline int GetRawHandle() const { return handle_; }
#elif MYTETRIS_BUILD_SIV3D
  inline const std::string& GetRawHandle() const { return handle_; }
#endif  // MYTETRIS_BUILD_DXLIB

  void Draw(float x, float y, RenderAnchor anchor, const std::string& str,
            float ex) const;

  void DrawAlpha(float x, float y, RenderAnchor anchor, const std::string& str,
                 float ex, float alpha) const;

 private:
  std::tuple<int, int> GetRenderPos(RenderAnchor anchor, int width,
                                    int height) const;

#if MYTETRIS_BUILD_DXLIB
  const int handle_;
#elif MYTETRIS_BUILD_SIV3D
  const std::string handle_;
#endif  // MYTETRIS_BUILD_DXLIB

  const int font_size_;
};

}  // namespace mytetris
