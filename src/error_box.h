#pragma once

#include "build_config.h"

#if MYTETRIS_BUILD_DXLIB

#include <string>

namespace mytetris {

//! @brief DXライブラリを使用してエラーメッセージボックスを表示する.
//! @param message 表示するエラーメッセージ.
void ShowErrorBox(const std::string& message);

}  // namespace mytetris

#endif  // MYTETRIS_BUILD_DXLIB
