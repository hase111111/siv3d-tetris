#include "build_config.h"

#if MYTETRIS_BUILD_DXLIB
#include <Dxlib.h>
#elif MYTETRIS_BUILD_SIV3D
#include <Siv3D.hpp>
#endif  // MYTETRIS_BUILD_SIV3D

#include "log_print.h"

namespace mytetris::internal {

void LogPrintInternal::PrintString(const std::string str) {
#if MYTETRIS_BUILD_DXLIB
  setPrintColorDx(GetColor(255, 0, 0), GetColor(0, 255, 0));
  printfDx("%s", str.c_str());
#elif MYTETRIS_BUILD_SIV3D_DESKTOP
  s3d::String s3d_str = s3d::String{str.begin(), str.end()};
  s3d::Print << s3d_str;
#endif  //! MYTETRIS_BUILD_DXLIB
}

}  // namespace mytetris::internal
