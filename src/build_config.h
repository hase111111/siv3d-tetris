#pragma once

// Build selectors supplied by each project:
//   DXLIB_COMPILE   : DxLib desktop build
//   SIV3D_COMPILE   : Siv3D desktop build
//   VULKAN_COMPILE  : Vulkan build (reserved for the upcoming frontend)
//
// Emscripten defines __EMSCRIPTEN__ itself, so the Siv3D Web build does not
// need another project-defined selector.

#if (defined(DXLIB_COMPILE) + defined(SIV3D_COMPILE) + \
     defined(VULKAN_COMPILE)) > 1
#error "Select only one mytetris build backend."
#endif

#if defined(__EMSCRIPTEN__) && \
    (defined(DXLIB_COMPILE) || defined(SIV3D_COMPILE) || \
     defined(VULKAN_COMPILE))
#error "The Emscripten build must not define a desktop build backend."
#endif

#if !defined(DXLIB_COMPILE) && !defined(SIV3D_COMPILE) && \
    !defined(VULKAN_COMPILE) && !defined(__EMSCRIPTEN__)
#error "No mytetris build backend was selected."
#endif

#if defined(DXLIB_COMPILE)
#define MYTETRIS_BUILD_DXLIB 1
#else
#define MYTETRIS_BUILD_DXLIB 0
#endif

#if defined(SIV3D_COMPILE)
#define MYTETRIS_BUILD_SIV3D_DESKTOP 1
#else
#define MYTETRIS_BUILD_SIV3D_DESKTOP 0
#endif

#if defined(__EMSCRIPTEN__)
#define MYTETRIS_BUILD_SIV3D_WEB 1
#else
#define MYTETRIS_BUILD_SIV3D_WEB 0
#endif

#if defined(VULKAN_COMPILE)
#define MYTETRIS_BUILD_VULKAN 1
#else
#define MYTETRIS_BUILD_VULKAN 0
#endif

#define MYTETRIS_BUILD_SIV3D \
  (MYTETRIS_BUILD_SIV3D_DESKTOP || MYTETRIS_BUILD_SIV3D_WEB)

