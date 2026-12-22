#pragma once

#include "build_config.h"

#include <cassert>
#if !MYTETRIS_BUILD_SIV3D_WEB
#include <source_location>
#endif  // SIV3D_WEB_COMPILE
#include <stdexcept>
#include <string>

namespace mytetris {

namespace internal {

bool IsInitialized();

void ErrorAssert(const std::string& conditional_expression,
                 const std::string& error_mes, const std::string& file,
                 const std::string& func, int line);

}  // namespace internal

}  // namespace mytetris

#if !MYTETRIS_BUILD_SIV3D_WEB

//! @brief エラーが発生したときにエラーメッセージを表示する．
//! @param expression エラーが発生条件の式(文字列)
//! @param error_mes エラーメッセージ．
#define MYTETRIS_INTERNAL_ERROR_MESSAGE(expression, error_mes)               \
  const std::source_location location = std::source_location::current();     \
  ::mytetris::internal::ErrorAssert(                                         \
      expression, error_mes, location.file_name(), location.function_name(), \
      location.line());

#else

//! @brief エラーが発生したときにエラーメッセージを表示する．
//! @param expression エラーが発生条件の式(文字列).
//! @param error_mes エラーメッセージ．
#define MYTETRIS_INTERNAL_ERROR_MESSAGE(expression, error_mes)             \
  ::mytetris::internal::ErrorAssert(expression, error_mes, "unknown_file", \
                                    "unknown_function", -1);

#endif

#define ASSERT(expr, error_mes)                             \
  do {                                                      \
    if (!(!!(expr))) {                                      \
      if (!::mytetris::internal::IsInitialized()) {         \
        assert(false && "Engine is not initialized.");      \
      } else {                                              \
        const std::string expr_str = #expr;                 \
        const std::string message = error_mes;              \
        MYTETRIS_INTERNAL_ERROR_MESSAGE(expr_str, message); \
      }                                                     \
    }                                                       \
  } while (0)

#define ASSERT_NOT_NULL_PTR(ptr) ASSERT((ptr) != nullptr, "nullptr passed.")

#define ASSERT_MUST_NOT_REACH_HERE() \
  ASSERT(false, "This part is never reached.")

#ifdef _DEBUG

//! @brief エラーが発生したときにエラーメッセージを表示する．
//! DxLib の動作を止め，独自のエラーメッセージを表示する．
//! DxLib が初期化されていない場合は，例外を投げるが，そもそも呼び出さないこと．
//! @param expr TRUE であることが期待される条件.
//! @param error_mes エラーメッセージ.
#define DEBUG_ASSERT(expr, error_mes) ASSERT(expr, error_mes)

#define DEBUG_ASSERT_NOT_NULL_PTR(ptr) \
  DEBUG_ASSERT((ptr) != nullptr, "nullptr passed.")

#define DEBUG_ASSERT_MUST_NOT_REACH_HERE() \
  DEBUG_ASSERT(false, "This part is never reached.")

#else

#define DEBUG_ASSERT(expr, error_mes) ((void)0)

#define DEBUG_ASSERT_NOT_NULL_PTR(ptr) ((void)0)

#define DEBUG_ASSERT_MUST_NOT_REACH_HERE() ((void)0)

#endif  // _DEBUG
