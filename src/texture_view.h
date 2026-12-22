#pragma once

#include "build_config.h"

#include <tuple>

#include "texture.h"

namespace mytetris {

class TextureView final {
 public:
  TextureView() = delete;
  TextureView(const Texture& texture);
  TextureView(const TextureView&) = default;
  TextureView(TextureView&&) noexcept = default;

  bool IsValid() const;

#if MYTETRIS_BUILD_DXLIB
  inline int GetRawHandle() const { return handle_; }
#elif MYTETRIS_BUILD_SIV3D
  inline const std::string& GetRawHandle() const { return handle_; }
#endif  // MYTETRIS_BUILD_DXLIB

  int GetWidth() const;

  int GetHeight() const;

  void Draw(float x, float y, RenderAnchor anchor) const;

  void DrawAlpha(float x, float y, RenderAnchor anchor, float alpha) const;

  void DrawRotated(float x, float y, RenderAnchor anchor, float ex,
                   float angle) const;

  void DrawRotatedAlpha(float x, float y, RenderAnchor anchor, float ex,
                        float angle, float alpha) const;

 private:
  std::tuple<int, int> GetRenderPos(RenderAnchor anchor) const;

#if MYTETRIS_BUILD_DXLIB
  const int handle_;
#elif MYTETRIS_BUILD_SIV3D
  const std::string handle_;
#endif  // MYTETRIS_BUILD_DXLIB
};

}  // namespace mytetris
