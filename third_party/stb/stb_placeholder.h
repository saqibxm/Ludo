/* stb_image.h wrapper – FetchContent will populate stb_SOURCE_DIR;
 * this local shim ensures the include path resolves even if stb is
 * already available as a system package.
 *
 * The actual implementation is compiled in src/render/Texture.cpp which
 * defines STB_IMAGE_IMPLEMENTATION before including stb_image.h.
 */
#pragma once
