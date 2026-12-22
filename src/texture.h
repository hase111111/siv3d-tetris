#pragma once

#include "build_config.h"

#include <memory>
#include <string>
#include <tuple>
#include <vector>

#include "render_anchor.h"

namespace mytetris {

class TextureView;

class Texture final {
 public:
  Texture() = delete;
  Texture(const std::string &file_name);

#if MYTETRIS_BUILD_DXLIB
  Texture(int raw_handle);
#endif  // MYTETRIS_BUILD_DXLIB

  Texture(const Texture &) = delete;
  Texture &operator=(const Texture &) = delete;
  Texture(Texture &&) = default;
  ~Texture();

  //! @todo friend ä÷êîÇ…Ç∑Ç◊Ç´.
#if MYTETRIS_BUILD_DXLIB
  inline int GetRawHandle() const { return handle_; }
#elif MYTETRIS_BUILD_SIV3D
  inline const std::string &GetRawHandle() const { return handle_; }
#endif  // MYTETRIS_BUILD_DXLIB

  int GetWidth() const;

  int GetHeight() const;

  void Draw(float x, float y, RenderAnchor anchor) const;

  void DrawRotated(float x, float y, RenderAnchor anchor, float ex,
                   float angle) const;

  [[nodiscard]] inline static int GetCount() { return count_; }

  TextureView GetView() const;

 private:
  std::tuple<int, int> GetRenderPos(RenderAnchor anchor) const;

#if MYTETRIS_BUILD_DXLIB
  const int handle_;
#elif MYTETRIS_BUILD_SIV3D
  const std::string handle_;
#endif  // MYTETRIS_BUILD_DXLIB

  static int count_;
};

#if MYTETRIS_BUILD_DXLIB
std::vector<std::unique_ptr<Texture>> LoadDivideGraph(const std::string path,
                                                      int x_num, int y_num,
                                                      int all_num, int x_size,
                                                      int y_size);
#endif  // MYTETRIS_BUILD_DXLIB

}  // namespace mytetris
