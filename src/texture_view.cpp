#include "build_config.h"

#include "texture_view.h"

#if MYTETRIS_BUILD_DXLIB
#include <DxLib.h>
#elif MYTETRIS_BUILD_SIV3D
#include <Siv3D.hpp>
#endif  // MYTETRIS_BUILD_DXLIB

#include "my_assert.h"

namespace mytetris {

TextureView::TextureView(const Texture& texture)
    : handle_(texture.GetRawHandle()) {}

bool TextureView::IsValid() const {
#if MYTETRIS_BUILD_DXLIB
  return handle_ >= 0;
#elif MYTETRIS_BUILD_SIV3D
  return true;
#endif  // MYTETRIS_BUILD_DXLIB
}

#if MYTETRIS_BUILD_DXLIB
int TextureView::GetWidth() const {
  int width = 0, height = 0;
  if (DxLib::GetGraphSize(handle_, &width, &height) >= 0) {
    return width;
  }
  return 0;
}

int TextureView::GetHeight() const {
  int width = 0, height = 0;
  if (DxLib::GetGraphSize(handle_, &width, &height) >= 0) {
    return height;
  }
  return 0;
}

#elif MYTETRIS_BUILD_SIV3D

int TextureView::GetWidth() const {
  s3d::String path{handle_.begin(), handle_.end()};
  return s3d::TextureAsset(path).width();
}

int TextureView::GetHeight() const {
  s3d::String path{handle_.begin(), handle_.end()};
  return s3d::TextureAsset(path).height();
}

#endif  // MYTETRIS_BUILD_DXLIB

void TextureView::Draw(const float x, const float y,
                       const RenderAnchor anchor) const {
  DrawRotated(x, y, anchor, 1.0f, 0.0f);
}

void TextureView::DrawAlpha(const float x, const float y,
                            const RenderAnchor anchor,
                            const float alpha) const {
#if MYTETRIS_BUILD_DXLIB
  const int alpha_ = static_cast<int>(alpha * 255);
  DxLib::SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);
  Draw(x, y, anchor);
  DxLib::SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
#elif MYTETRIS_BUILD_SIV3D
  const s3d::String path{handle_.begin(), handle_.end()};
  const auto [render_x, render_y] = GetRenderPos(anchor);

  s3d::TextureAsset(path).drawAt(s3d::Vec2(x + render_x, y + render_y),
                                 ColorF{1.0, static_cast<double>(alpha)});
#endif  // MYTETRIS_BUILD_DXLIB
}

void TextureView::DrawRotated(const float x, const float y,
                              const RenderAnchor anchor, const float ex,
                              const float angle) const {
  if (!IsValid()) {
    return;
  }
  const auto [render_x, render_y] = GetRenderPos(anchor);

#if MYTETRIS_BUILD_DXLIB
  DxLib::DrawRotaGraphF(x + render_x * ex, y + render_y * ex, ex, angle,
                        handle_, TRUE);
#elif MYTETRIS_BUILD_SIV3D
  s3d::String path{handle_.begin(), handle_.end()};
  s3d::TextureAsset(path)
      .resized(GetWidth() * ex, GetHeight() * ex)
      .rotated(s3d::Math::ToRadians(angle))
      .drawAt(s3d::Vec2(x + render_x * ex, y + render_y * ex));
#endif  // MYTETRIS_BUILD_DXLIB
}

void TextureView::DrawRotatedAlpha(const float x, const float y,
                                   const RenderAnchor anchor, const float ex,
                                   const float angle, const float alpha) const {
#if MYTETRIS_BUILD_DXLIB
  const int alpha_ = static_cast<int>(alpha * 255);
  DxLib::SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);
  DrawRotated(x, y, anchor, ex, angle);
  DxLib::SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
#elif MYTETRIS_BUILD_SIV3D
  const s3d::String path{handle_.begin(), handle_.end()};
  const auto [render_x, render_y] = GetRenderPos(anchor);

  s3d::TextureAsset(path)
      .resized(GetWidth() * ex, GetHeight() * ex)
      .rotated(s3d::Math::ToRadians(angle))
      .drawAt(s3d::Vec2(x + render_x * ex, y + render_y * ex),
              ColorF{1.0, static_cast<double>(alpha)});
#endif
}

std::tuple<int, int> TextureView::GetRenderPos(
    const RenderAnchor anchor) const {
  const int width = GetWidth();
  const int height = GetHeight();
  switch (anchor) {
    case RenderAnchor::TopLeft: {
      return {width / 2, height / 2};
    }
    case RenderAnchor::TopRight: {
      return {-width / 2, height / 2};
    }
    case RenderAnchor::BottomLeft: {
      return {width / 2, -height / 2};
    }
    case RenderAnchor::BottomRight: {
      return {-width / 2, -height / 2};
    }
    case RenderAnchor::Center: {
      return {0, 0};
    }
    default: {
      DEBUG_ASSERT_MUST_NOT_REACH_HERE();
      return {0, 0};
    }
  }
}
}  // namespace mytetris
