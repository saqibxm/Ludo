/*
 * GLAD - Multi-Language GL/GLES/EGL/GLX/WGL Loader-Generator
 * Pre-generated for OpenGL 3.3 Core Profile
 * https://glad.dav1d.de/
 *
 * SPDX-License-Identifier: (WTFPL OR CC0-1.0) AND Apache-2.0
 */

#ifndef __glad_h_
#define __glad_h_

#ifdef __gl_h_
#error OpenGL header already included; remove it or include glad before it
#endif
#define __gl_h_

#ifdef __cplusplus
extern "C" {
#endif

#include <KHR/khrplatform.h>

/* ── Calling convention macros ────────────────────────────────────────────── */
#ifndef APIENTRY
#  if defined(_WIN32)
#    define APIENTRY __stdcall
#  else
#    define APIENTRY
#  endif
#endif
#ifndef APIENTRYP
#  define APIENTRYP APIENTRY *
#endif
#ifndef GLAPI
#  define GLAPI extern
#endif

/* ── GL Types ─────────────────────────────────────────────────────────────── */
typedef unsigned int   GLenum;
typedef unsigned int   GLbitfield;
typedef unsigned int   GLuint;
typedef int            GLint;
typedef int            GLsizei;
typedef unsigned char  GLboolean;
typedef signed char    GLbyte;
typedef short          GLshort;
typedef unsigned char  GLubyte;
typedef unsigned short GLushort;
typedef float          GLfloat;
typedef float          GLclampf;
typedef double         GLdouble;
typedef double         GLclampd;
typedef void           GLvoid;
typedef khronos_intptr_t  GLintptr;
typedef khronos_ssize_t   GLsizeiptr;
typedef khronos_int64_t   GLint64;
typedef khronos_uint64_t  GLuint64;
typedef struct __GLsync *GLsync;
typedef char           GLchar;

/* ── GL Constants ─────────────────────────────────────────────────────────── */
/* Boolean */
#define GL_FALSE                          0
#define GL_TRUE                           1

/* Error codes */
#define GL_NO_ERROR                       0
#define GL_INVALID_ENUM                   0x0500
#define GL_INVALID_VALUE                  0x0501
#define GL_INVALID_OPERATION              0x0502
#define GL_STACK_OVERFLOW                 0x0503
#define GL_STACK_UNDERFLOW                0x0504
#define GL_OUT_OF_MEMORY                  0x0505
#define GL_INVALID_FRAMEBUFFER_OPERATION  0x0506

/* Clear bits */
#define GL_COLOR_BUFFER_BIT               0x00004000
#define GL_DEPTH_BUFFER_BIT               0x00000100
#define GL_STENCIL_BUFFER_BIT             0x00000400

/* Draw modes */
#define GL_POINTS                         0x0000
#define GL_LINES                          0x0001
#define GL_LINE_LOOP                      0x0002
#define GL_LINE_STRIP                     0x0003
#define GL_TRIANGLES                      0x0004
#define GL_TRIANGLE_STRIP                 0x0005
#define GL_TRIANGLE_FAN                   0x0006

/* Buffer targets */
#define GL_ARRAY_BUFFER                   0x8892
#define GL_ELEMENT_ARRAY_BUFFER           0x8893
#define GL_PIXEL_PACK_BUFFER              0x88EB
#define GL_PIXEL_UNPACK_BUFFER            0x88EC
#define GL_UNIFORM_BUFFER                 0x8A11
#define GL_COPY_READ_BUFFER               0x8F36
#define GL_COPY_WRITE_BUFFER              0x8F37

/* Buffer usage */
#define GL_STREAM_DRAW                    0x88E0
#define GL_STREAM_READ                    0x88E1
#define GL_STREAM_COPY                    0x88E2
#define GL_STATIC_DRAW                    0x88B4
#define GL_STATIC_READ                    0x88B5
#define GL_STATIC_COPY                    0x88B6
#define GL_DYNAMIC_DRAW                   0x88E4
#define GL_DYNAMIC_READ                   0x88E5
#define GL_DYNAMIC_COPY                   0x88E6

/* Texture targets */
#define GL_TEXTURE_1D                     0x0DE0
#define GL_TEXTURE_2D                     0x0DE1
#define GL_TEXTURE_3D                     0x806F
#define GL_TEXTURE_CUBE_MAP               0x8513
#define GL_TEXTURE_CUBE_MAP_POSITIVE_X    0x8515
#define GL_TEXTURE_CUBE_MAP_NEGATIVE_X    0x8516
#define GL_TEXTURE_CUBE_MAP_POSITIVE_Y    0x8517
#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Y    0x8518
#define GL_TEXTURE_CUBE_MAP_POSITIVE_Z    0x8519
#define GL_TEXTURE_CUBE_MAP_NEGATIVE_Z    0x851A
#define GL_TEXTURE_2D_MULTISAMPLE         0x9100
#define GL_TEXTURE_2D_ARRAY               0x8C1A

/* Texture parameters */
#define GL_TEXTURE_WRAP_S                 0x2802
#define GL_TEXTURE_WRAP_T                 0x2803
#define GL_TEXTURE_WRAP_R                 0x8072
#define GL_TEXTURE_MIN_FILTER             0x2801
#define GL_TEXTURE_MAG_FILTER             0x2800
#define GL_TEXTURE_BASE_LEVEL             0x813C
#define GL_TEXTURE_MAX_LEVEL              0x813D
#define GL_TEXTURE_MAX_ANISOTROPY_EXT     0x84FE

/* Texture filter modes */
#define GL_NEAREST                        0x2600
#define GL_LINEAR                         0x2601
#define GL_NEAREST_MIPMAP_NEAREST         0x2700
#define GL_LINEAR_MIPMAP_NEAREST          0x2701
#define GL_NEAREST_MIPMAP_LINEAR          0x2702
#define GL_LINEAR_MIPMAP_LINEAR           0x2703

/* Texture wrap modes */
#define GL_REPEAT                         0x2901
#define GL_CLAMP_TO_EDGE                  0x812F
#define GL_CLAMP_TO_BORDER                0x812D
#define GL_MIRRORED_REPEAT                0x8370

/* Texture units */
#define GL_TEXTURE0                       0x84C0
#define GL_TEXTURE1                       0x84C1
#define GL_TEXTURE2                       0x84C2
#define GL_TEXTURE3                       0x84C3
#define GL_TEXTURE4                       0x84C4
#define GL_TEXTURE5                       0x84C5
#define GL_TEXTURE6                       0x84C6
#define GL_TEXTURE7                       0x84C7
#define GL_TEXTURE8                       0x84C8

/* Pixel formats / internal formats */
#define GL_RED                            0x1903
#define GL_RG                             0x8227
#define GL_RGB                            0x1907
#define GL_RGBA                           0x1908
#define GL_BGR                            0x80E0
#define GL_BGRA                           0x80E1
#define GL_RED_INTEGER                    0x8D94
#define GL_DEPTH_COMPONENT                0x1902
#define GL_DEPTH_STENCIL                  0x84F9
#define GL_DEPTH_COMPONENT16              0x81A5
#define GL_DEPTH_COMPONENT24              0x81A6
#define GL_DEPTH_COMPONENT32F             0x8CAC
#define GL_DEPTH24_STENCIL8               0x88F0
#define GL_DEPTH32F_STENCIL8              0x8CAD
#define GL_R8                             0x8229
#define GL_RG8                            0x822B
#define GL_RGB8                           0x8051
#define GL_RGBA8                          0x8058
#define GL_SRGB8_ALPHA8                   0x8C43

/* Pixel types */
#define GL_UNSIGNED_BYTE                  0x1401
#define GL_BYTE                           0x1400
#define GL_UNSIGNED_SHORT                 0x1403
#define GL_SHORT                          0x1402
#define GL_UNSIGNED_INT                   0x1405
#define GL_INT                            0x1404
#define GL_FLOAT                          0x1406
#define GL_HALF_FLOAT                     0x140B
#define GL_UNSIGNED_INT_24_8              0x84FA
#define GL_FLOAT_32_UNSIGNED_INT_24_8_REV 0x8DAD

/* Shader types */
#define GL_VERTEX_SHADER                  0x8B31
#define GL_FRAGMENT_SHADER                0x8B30
#define GL_GEOMETRY_SHADER                0x8DD9
#define GL_TESS_EVALUATION_SHADER         0x8E87
#define GL_TESS_CONTROL_SHADER            0x8E88
#define GL_COMPUTE_SHADER                 0x91B9

/* Shader info */
#define GL_COMPILE_STATUS                 0x8B81
#define GL_LINK_STATUS                    0x8B82
#define GL_VALIDATE_STATUS                0x8B83
#define GL_INFO_LOG_LENGTH                0x8B84
#define GL_SHADER_SOURCE_LENGTH           0x8B88
#define GL_ACTIVE_UNIFORMS                0x8B86
#define GL_ACTIVE_ATTRIBUTES              0x8B89
#define GL_ACTIVE_UNIFORM_BLOCKS          0x8A36

/* Capabilities / enables */
#define GL_DEPTH_TEST                     0x0B71
#define GL_STENCIL_TEST                   0x0B90
#define GL_BLEND                          0x0BE2
#define GL_CULL_FACE                      0x0B44
#define GL_SCISSOR_TEST                   0x0C11
#define GL_MULTISAMPLE                    0x809D
#define GL_FRAMEBUFFER_SRGB               0x8DB9
#define GL_PROGRAM_POINT_SIZE             0x8642
#define GL_POLYGON_OFFSET_FILL            0x8037
#define GL_LINE_SMOOTH                    0x0B20
#define GL_DITHER                         0x0BD0

/* Depth functions */
#define GL_NEVER                          0x0200
#define GL_LESS                           0x0201
#define GL_EQUAL                          0x0202
#define GL_LEQUAL                         0x0203
#define GL_GREATER                        0x0204
#define GL_NOTEQUAL                       0x0205
#define GL_GEQUAL                         0x0206
#define GL_ALWAYS                         0x0207

/* Blend factors */
#define GL_ZERO                           0
#define GL_ONE                            1
#define GL_SRC_COLOR                      0x0300
#define GL_ONE_MINUS_SRC_COLOR            0x0301
#define GL_SRC_ALPHA                      0x0302
#define GL_ONE_MINUS_SRC_ALPHA            0x0303
#define GL_DST_ALPHA                      0x0304
#define GL_ONE_MINUS_DST_ALPHA            0x0305
#define GL_DST_COLOR                      0x0306
#define GL_ONE_MINUS_DST_COLOR            0x0307
#define GL_SRC_ALPHA_SATURATE             0x0308

/* Blend equations */
#define GL_FUNC_ADD                       0x8006
#define GL_FUNC_SUBTRACT                  0x800A
#define GL_FUNC_REVERSE_SUBTRACT          0x800B
#define GL_MIN                            0x8007
#define GL_MAX                            0x8008

/* Face / winding */
#define GL_FRONT                          0x0404
#define GL_BACK                           0x0405
#define GL_FRONT_AND_BACK                 0x0408
#define GL_CW                             0x0900
#define GL_CCW                            0x0901

/* Polygon modes */
#define GL_POINT                          0x1B00
#define GL_LINE                           0x1B01
#define GL_FILL                           0x1B02

/* Stencil operations */
#define GL_KEEP                           0x1E00
#define GL_REPLACE                        0x1E01
#define GL_INCR                           0x1E02
#define GL_DECR                           0x1E03
#define GL_INVERT                         0x150A
#define GL_INCR_WRAP                      0x8507
#define GL_DECR_WRAP                      0x8508

/* Framebuffer */
#define GL_FRAMEBUFFER                    0x8D40
#define GL_READ_FRAMEBUFFER               0x8CA8
#define GL_DRAW_FRAMEBUFFER               0x8CA9
#define GL_RENDERBUFFER                   0x8D41
#define GL_FRAMEBUFFER_COMPLETE           0x8CD5
#define GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT 0x8CD6
#define GL_COLOR_ATTACHMENT0              0x8CE0
#define GL_COLOR_ATTACHMENT1              0x8CE1
#define GL_DEPTH_ATTACHMENT               0x8D00
#define GL_STENCIL_ATTACHMENT             0x8D20
#define GL_DEPTH_STENCIL_ATTACHMENT       0x821A

/* Queries */
#define GL_RENDERER                       0x1F01
#define GL_VERSION                        0x1F02
#define GL_VENDOR                         0x1F00
#define GL_SHADING_LANGUAGE_VERSION       0x8B8C
#define GL_EXTENSIONS                     0x1F03
#define GL_NUM_EXTENSIONS                 0x821D
#define GL_MAJOR_VERSION                  0x821B
#define GL_MINOR_VERSION                  0x821C

/* Getters */
#define GL_CURRENT_PROGRAM                0x8B8D
#define GL_VIEWPORT                       0x0BA2
#define GL_MAX_TEXTURE_SIZE               0x0D33
#define GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS 0x8B4D
#define GL_MAX_VERTEX_ATTRIBS             0x8869
#define GL_MAX_UNIFORM_BUFFER_BINDINGS    0x8A2F
#define GL_UNIFORM_BUFFER_BINDING         0x8A28

/* Primitive restart */
#define GL_PRIMITIVE_RESTART              0x8F9D

/* Misc */
#define GL_NONE                           0
#define GL_FRONT_LEFT                     0x0400
#define GL_UNPACK_ALIGNMENT               0x0CF5
#define GL_PACK_ALIGNMENT                 0x0D05
#define GL_TEXTURE_BINDING_2D             0x8069
#define GL_SAMPLE_COVERAGE                0x80A0
#define GL_SAMPLE_ALPHA_TO_COVERAGE       0x809E

/* ── Function pointer typedefs ────────────────────────────────────────────── */
/* GL 1.0 */
typedef void (APIENTRYP PFNGLCULLFACEPROC)(GLenum mode);
typedef void (APIENTRYP PFNGLFRONTFACEPROC)(GLenum mode);
typedef void (APIENTRYP PFNGLHINTPROC)(GLenum target, GLenum mode);
typedef void (APIENTRYP PFNGLLINEWIDTHPROC)(GLfloat width);
typedef void (APIENTRYP PFNGLPOINTSIZEPROC)(GLfloat size);
typedef void (APIENTRYP PFNGLPOLYGONMODEPROC)(GLenum face, GLenum mode);
typedef void (APIENTRYP PFNGLSCISSORPROC)(GLint x, GLint y, GLsizei width, GLsizei height);
typedef void (APIENTRYP PFNGLTEXPARAMETERFPROC)(GLenum target, GLenum pname, GLfloat param);
typedef void (APIENTRYP PFNGLTEXPARAMETERFVPROC)(GLenum target, GLenum pname, const GLfloat *params);
typedef void (APIENTRYP PFNGLTEXPARAMETERIPROC)(GLenum target, GLenum pname, GLint param);
typedef void (APIENTRYP PFNGLTEXPARAMETERIVPROC)(GLenum target, GLenum pname, const GLint *params);
typedef void (APIENTRYP PFNGLTEXIMAGE1DPROC)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLint border, GLenum format, GLenum type, const void *pixels);
typedef void (APIENTRYP PFNGLTEXIMAGE2DPROC)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels);
typedef void (APIENTRYP PFNGLDRAWBUFFERPROC)(GLenum buf);
typedef void (APIENTRYP PFNGLCLEARPROC)(GLbitfield mask);
typedef void (APIENTRYP PFNGLCLEARCOLORPROC)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
typedef void (APIENTRYP PFNGLCLEARDEPTHPROC)(GLdouble depth);
typedef void (APIENTRYP PFNGLCLEARSTENCILPROC)(GLint s);
typedef void (APIENTRYP PFNGLCOLORMASKPROC)(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha);
typedef void (APIENTRYP PFNGLDEPTHMASKPROC)(GLboolean flag);
typedef void (APIENTRYP PFNGLDEPTHFUNCPROC)(GLenum func);
typedef void (APIENTRYP PFNGLDEPTHRANGEPROC)(GLdouble n, GLdouble f);
typedef void (APIENTRYP PFNGLENABLEPROC)(GLenum cap);
typedef void (APIENTRYP PFNGLDISABLEPROC)(GLenum cap);
typedef void (APIENTRYP PFNGLFINISHPROC)(void);
typedef void (APIENTRYP PFNGLFLUSHPROC)(void);
typedef void (APIENTRYP PFNGLBLENDFUNCPROC)(GLenum sfactor, GLenum dfactor);
typedef void (APIENTRYP PFNGLSTENCILFUNCPROC)(GLenum func, GLint ref, GLuint mask);
typedef void (APIENTRYP PFNGLSTENCILMASKPROC)(GLuint mask);
typedef void (APIENTRYP PFNGLSTENCILOPPROC)(GLenum fail, GLenum zfail, GLenum zpass);
typedef void (APIENTRYP PFNGLPIXELSTOREIPROC)(GLenum pname, GLint param);
typedef void (APIENTRYP PFNGLREADBUFFERPROC)(GLenum src);
typedef void (APIENTRYP PFNGLREADPIXELSPROC)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *pixels);
typedef void (APIENTRYP PFNGLGETBOOLEANVPROC)(GLenum pname, GLboolean *data);
typedef void (APIENTRYP PFNGLGETDOUBLEVPROC)(GLenum pname, GLdouble *data);
typedef GLenum (APIENTRYP PFNGLGETERRORPROC)(void);
typedef void (APIENTRYP PFNGLGETFLOATVPROC)(GLenum pname, GLfloat *data);
typedef void (APIENTRYP PFNGLGETINTEGERVPROC)(GLenum pname, GLint *data);
typedef const GLubyte *(APIENTRYP PFNGLGETSTRINGPROC)(GLenum name);
typedef void (APIENTRYP PFNGLVIEWPORTPROC)(GLint x, GLint y, GLsizei width, GLsizei height);
typedef void (APIENTRYP PFNGLPOLYGONOFFSETPROC)(GLfloat factor, GLfloat units);

/* GL 1.1 */
typedef void (APIENTRYP PFNGLDRAWARRAYSPROC)(GLenum mode, GLint first, GLsizei count);
typedef void (APIENTRYP PFNGLDRAWELEMENTSPROC)(GLenum mode, GLsizei count, GLenum type, const void *indices);
typedef void (APIENTRYP PFNGLBINDTEXTUREPROC)(GLenum target, GLuint texture);
typedef void (APIENTRYP PFNGLDELETETEXTURESPROC)(GLsizei n, const GLuint *textures);
typedef void (APIENTRYP PFNGLGENTEXTURESPROC)(GLsizei n, GLuint *textures);

/* GL 1.2 */
typedef void (APIENTRYP PFNGLTEXIMAGE3DPROC)(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const void *pixels);
typedef void (APIENTRYP PFNGLTEXSUBIMAGE3DPROC)(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *pixels);
typedef void (APIENTRYP PFNGLDRAWRANGEELEMENTSPROC)(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const void *indices);

/* GL 1.3 */
typedef void (APIENTRYP PFNGLACTIVETEXTUREPROC)(GLenum texture);
typedef void (APIENTRYP PFNGLCOMPRESSEDTEXIMAGE2DPROC)(GLenum target, GLint level, GLenum internalformat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const void *data);

/* GL 1.4 */
typedef void (APIENTRYP PFNGLBLENDFUNCSEPARATEPROC)(GLenum sfactorRGB, GLenum dfactorRGB, GLenum sfactorAlpha, GLenum dfactorAlpha);
typedef void (APIENTRYP PFNGLBLENDEQUATIONPROC)(GLenum mode);
typedef void (APIENTRYP PFNGLBLENDCOLORPROC)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);

/* GL 1.5 */
typedef void (APIENTRYP PFNGLGENBUFFERSPROC)(GLsizei n, GLuint *buffers);
typedef void (APIENTRYP PFNGLBINDBUFFERPROC)(GLenum target, GLuint buffer);
typedef void (APIENTRYP PFNGLBUFFERDATAPROC)(GLenum target, GLsizeiptr size, const void *data, GLenum usage);
typedef void (APIENTRYP PFNGLBUFFERSUBDATAPROC)(GLenum target, GLintptr offset, GLsizeiptr size, const void *data);
typedef void (APIENTRYP PFNGLDELETEBUFFERSPROC)(GLsizei n, const GLuint *buffers);
typedef void *(APIENTRYP PFNGLMAPBUFFERPROC)(GLenum target, GLenum access);
typedef GLboolean (APIENTRYP PFNGLUNMAPBUFFERPROC)(GLenum target);
typedef void (APIENTRYP PFNGLGETBUFFERPARAMETERIVPROC)(GLenum target, GLenum pname, GLint *params);
typedef void (APIENTRYP PFNGLGENQUERIESPROC)(GLsizei n, GLuint *ids);
typedef void (APIENTRYP PFNGLDELETEQUERIESPROC)(GLsizei n, const GLuint *ids);
typedef void (APIENTRYP PFNGLBEGINQUERYPROC)(GLenum target, GLuint id);
typedef void (APIENTRYP PFNGLENDQUERYPROC)(GLenum target);
typedef void (APIENTRYP PFNGLGETQUERYIVPROC)(GLenum target, GLenum pname, GLint *params);
typedef void (APIENTRYP PFNGLGETQUERYOBJECTUIVPROC)(GLuint id, GLenum pname, GLuint *params);

/* GL 2.0 */
typedef void (APIENTRYP PFNGLBLENDEQUATIONSEPARATEPROC)(GLenum modeRGB, GLenum modeAlpha);
typedef void (APIENTRYP PFNGLDRAWBUFFERSPROC)(GLsizei n, const GLenum *bufs);
typedef void (APIENTRYP PFNGLSTENCILOPSEPARATEPROC)(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass);
typedef void (APIENTRYP PFNGLSTENCILFUNCSEPARATEPROC)(GLenum face, GLenum func, GLint ref, GLuint mask);
typedef void (APIENTRYP PFNGLSTENCILMASKSEPARATEPROC)(GLenum face, GLuint mask);
typedef void (APIENTRYP PFNGLATTACHSHADERPROC)(GLuint program, GLuint shader);
typedef void (APIENTRYP PFNGLBINDATTRIBLOCATIONPROC)(GLuint program, GLuint index, const GLchar *name);
typedef void (APIENTRYP PFNGLCOMPILESHADERPROC)(GLuint shader);
typedef GLuint (APIENTRYP PFNGLCREATEPROGRAMPROC)(void);
typedef GLuint (APIENTRYP PFNGLCREATESHADERPROC)(GLenum type);
typedef void (APIENTRYP PFNGLDELETEPROGRAMPROC)(GLuint program);
typedef void (APIENTRYP PFNGLDELETESHADERPROC)(GLuint shader);
typedef void (APIENTRYP PFNGLDETACHSHADERPROC)(GLuint program, GLuint shader);
typedef void (APIENTRYP PFNGLDISABLEVERTEXATTRIBARRAYPROC)(GLuint index);
typedef void (APIENTRYP PFNGLENABLEVERTEXATTRIBARRAYPROC)(GLuint index);
typedef void (APIENTRYP PFNGLGETACTIVEATTRIBPROC)(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name);
typedef void (APIENTRYP PFNGLGETACTIVEUNIFORMPROC)(GLuint program, GLuint index, GLsizei bufSize, GLsizei *length, GLint *size, GLenum *type, GLchar *name);
typedef void (APIENTRYP PFNGLGETATTACHEDSHADERSPROC)(GLuint program, GLsizei maxCount, GLsizei *count, GLuint *shaders);
typedef GLint (APIENTRYP PFNGLGETATTRIBLOCATIONPROC)(GLuint program, const GLchar *name);
typedef void (APIENTRYP PFNGLGETPROGRAMIVPROC)(GLuint program, GLenum pname, GLint *params);
typedef void (APIENTRYP PFNGLGETPROGRAMINFOLOGPROC)(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
typedef void (APIENTRYP PFNGLGETSHADERIVPROC)(GLuint shader, GLenum pname, GLint *params);
typedef void (APIENTRYP PFNGLGETSHADERINFOLOGPROC)(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog);
typedef void (APIENTRYP PFNGLGETSHADERSOURCEPROC)(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *source);
typedef GLint (APIENTRYP PFNGLGETUNIFORMLOCATIONPROC)(GLuint program, const GLchar *name);
typedef void (APIENTRYP PFNGLGETUNIFORMFVPROC)(GLuint program, GLint location, GLfloat *params);
typedef void (APIENTRYP PFNGLGETUNIFORMIVPROC)(GLuint program, GLint location, GLint *params);
typedef GLboolean (APIENTRYP PFNGLISPROGRAMPROC)(GLuint program);
typedef GLboolean (APIENTRYP PFNGLISSHADERPROC)(GLuint shader);
typedef void (APIENTRYP PFNGLLINKPROGRAMPROC)(GLuint program);
typedef void (APIENTRYP PFNGLSHADERSOURCEPROC)(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length);
typedef void (APIENTRYP PFNGLUSEPROGRAMPROC)(GLuint program);
typedef void (APIENTRYP PFNGLUNIFORM1FPROC)(GLint location, GLfloat v0);
typedef void (APIENTRYP PFNGLUNIFORM2FPROC)(GLint location, GLfloat v0, GLfloat v1);
typedef void (APIENTRYP PFNGLUNIFORM3FPROC)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2);
typedef void (APIENTRYP PFNGLUNIFORM4FPROC)(GLint location, GLfloat v0, GLfloat v1, GLfloat v2, GLfloat v3);
typedef void (APIENTRYP PFNGLUNIFORM1IPROC)(GLint location, GLint v0);
typedef void (APIENTRYP PFNGLUNIFORM2IPROC)(GLint location, GLint v0, GLint v1);
typedef void (APIENTRYP PFNGLUNIFORM3IPROC)(GLint location, GLint v0, GLint v1, GLint v2);
typedef void (APIENTRYP PFNGLUNIFORM4IPROC)(GLint location, GLint v0, GLint v1, GLint v2, GLint v3);
typedef void (APIENTRYP PFNGLUNIFORM1FVPROC)(GLint location, GLsizei count, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORM2FVPROC)(GLint location, GLsizei count, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORM3FVPROC)(GLint location, GLsizei count, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORM4FVPROC)(GLint location, GLsizei count, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORM1IVPROC)(GLint location, GLsizei count, const GLint *value);
typedef void (APIENTRYP PFNGLUNIFORM2IVPROC)(GLint location, GLsizei count, const GLint *value);
typedef void (APIENTRYP PFNGLUNIFORM3IVPROC)(GLint location, GLsizei count, const GLint *value);
typedef void (APIENTRYP PFNGLUNIFORM4IVPROC)(GLint location, GLsizei count, const GLint *value);
typedef void (APIENTRYP PFNGLUNIFORMMATRIX2FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORMMATRIX3FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORMMATRIX4FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
typedef void (APIENTRYP PFNGLVALIDATEPROGRAMPROC)(GLuint program);
typedef void (APIENTRYP PFNGLVERTEXATTRIB1FPROC)(GLuint index, GLfloat x);
typedef void (APIENTRYP PFNGLVERTEXATTRIB2FPROC)(GLuint index, GLfloat x, GLfloat y);
typedef void (APIENTRYP PFNGLVERTEXATTRIB3FPROC)(GLuint index, GLfloat x, GLfloat y, GLfloat z);
typedef void (APIENTRYP PFNGLVERTEXATTRIB4FPROC)(GLuint index, GLfloat x, GLfloat y, GLfloat z, GLfloat w);
typedef void (APIENTRYP PFNGLVERTEXATTRIB1FVPROC)(GLuint index, const GLfloat *v);
typedef void (APIENTRYP PFNGLVERTEXATTRIB2FVPROC)(GLuint index, const GLfloat *v);
typedef void (APIENTRYP PFNGLVERTEXATTRIB3FVPROC)(GLuint index, const GLfloat *v);
typedef void (APIENTRYP PFNGLVERTEXATTRIB4FVPROC)(GLuint index, const GLfloat *v);
typedef void (APIENTRYP PFNGLVERTEXATTRIBPOINTERPROC)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer);

/* GL 2.1 */
typedef void (APIENTRYP PFNGLUNIFORMMATRIX2X3FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORMMATRIX3X2FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORMMATRIX2X4FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORMMATRIX4X2FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORMMATRIX3X4FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);
typedef void (APIENTRYP PFNGLUNIFORMMATRIX4X3FVPROC)(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value);

/* GL 3.0 */
typedef void (APIENTRYP PFNGLCOLORMASKIPROC)(GLuint index, GLboolean r, GLboolean g, GLboolean b, GLboolean a);
typedef void (APIENTRYP PFNGLENABLEIPROC)(GLenum target, GLuint index);
typedef void (APIENTRYP PFNGLDISABLEIPROC)(GLenum target, GLuint index);
typedef void (APIENTRYP PFNGLBINDBUFFERRANGEPROC)(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size);
typedef void (APIENTRYP PFNGLBINDBUFFERBASEPROC)(GLenum target, GLuint index, GLuint buffer);
typedef void (APIENTRYP PFNGLVERTEXATTRIBIPOINTERPROC)(GLuint index, GLint size, GLenum type, GLsizei stride, const void *pointer);
typedef void (APIENTRYP PFNGLUNIFORM1UIPROC)(GLint location, GLuint v0);
typedef void (APIENTRYP PFNGLUNIFORM2UIPROC)(GLint location, GLuint v0, GLuint v1);
typedef void (APIENTRYP PFNGLUNIFORM3UIPROC)(GLint location, GLuint v0, GLuint v1, GLuint v2);
typedef void (APIENTRYP PFNGLUNIFORM4UIPROC)(GLint location, GLuint v0, GLuint v1, GLuint v2, GLuint v3);
typedef void (APIENTRYP PFNGLUNIFORM1UIVPROC)(GLint location, GLsizei count, const GLuint *value);
typedef void (APIENTRYP PFNGLUNIFORM2UIVPROC)(GLint location, GLsizei count, const GLuint *value);
typedef void (APIENTRYP PFNGLUNIFORM3UIVPROC)(GLint location, GLsizei count, const GLuint *value);
typedef void (APIENTRYP PFNGLUNIFORM4UIVPROC)(GLint location, GLsizei count, const GLuint *value);
typedef void (APIENTRYP PFNGLCLEARBUFFERIVPROC)(GLenum buffer, GLint drawbuffer, const GLint *value);
typedef void (APIENTRYP PFNGLCLEARBUFFERFVPROC)(GLenum buffer, GLint drawbuffer, const GLfloat *value);
typedef void (APIENTRYP PFNGLCLEARBUFFERFIPROC)(GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil);
typedef const GLubyte *(APIENTRYP PFNGLGETSTRINGIPROC)(GLenum name, GLuint index);
typedef GLboolean (APIENTRYP PFNGLISRENDERBUFFERPROC)(GLuint renderbuffer);
typedef void (APIENTRYP PFNGLBINDRENDERBUFFERPROC)(GLenum target, GLuint renderbuffer);
typedef void (APIENTRYP PFNGLDELETERENDERBUFFERSPROC)(GLsizei n, const GLuint *renderbuffers);
typedef void (APIENTRYP PFNGLGENRENDERBUFFERSPROC)(GLsizei n, GLuint *renderbuffers);
typedef void (APIENTRYP PFNGLRENDERBUFFERSTORAGEPROC)(GLenum target, GLenum internalformat, GLsizei width, GLsizei height);
typedef void (APIENTRYP PFNGLGETRENDERBUFFERPARAMETERIVPROC)(GLenum target, GLenum pname, GLint *params);
typedef GLboolean (APIENTRYP PFNGLISFRAMEBUFFERPROC)(GLuint framebuffer);
typedef void (APIENTRYP PFNGLBINDFRAMEBUFFERPROC)(GLenum target, GLuint framebuffer);
typedef void (APIENTRYP PFNGLDELETEFRAMEBUFFERSPROC)(GLsizei n, const GLuint *framebuffers);
typedef void (APIENTRYP PFNGLGENFRAMEBUFFERSPROC)(GLsizei n, GLuint *framebuffers);
typedef GLenum (APIENTRYP PFNGLCHECKFRAMEBUFFERSTATUSPROC)(GLenum target);
typedef void (APIENTRYP PFNGLFRAMEBUFFERTEXTURE1DPROC)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
typedef void (APIENTRYP PFNGLFRAMEBUFFERTEXTURE2DPROC)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level);
typedef void (APIENTRYP PFNGLFRAMEBUFFERTEXTURE3DPROC)(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint zoffset);
typedef void (APIENTRYP PFNGLFRAMEBUFFERRENDERBUFFERPROC)(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer);
typedef void (APIENTRYP PFNGLGETFRAMEBUFFERATTACHMENTPARAMETERIVPROC)(GLenum target, GLenum attachment, GLenum pname, GLint *params);
typedef void (APIENTRYP PFNGLGENERATEMIPMAPPROC)(GLenum target);
typedef void (APIENTRYP PFNGLBLITFRAMEBUFFERPROC)(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter);
typedef void (APIENTRYP PFNGLRENDERBUFFERSTORAGEMULTISAMPLEPROC)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height);
typedef void (APIENTRYP PFNGLFRAMEBUFFERTEXTURELAYERPROC)(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer);
typedef void (APIENTRYP PFNGLBINDVERTEXARRAYPROC)(GLuint array);
typedef void (APIENTRYP PFNGLDELETEVERTEXARRAYSPROC)(GLsizei n, const GLuint *arrays);
typedef void (APIENTRYP PFNGLGENVERTEXARRAYSPROC)(GLsizei n, GLuint *arrays);
typedef GLboolean (APIENTRYP PFNGLISVERTEXARRAYPROC)(GLuint array);
typedef void (APIENTRYP PFNGLGETINTEGER64VPROC)(GLenum pname, GLint64 *data);
typedef void (APIENTRYP PFNGLTEXIMAGE2DMULTISAMPLEPROC)(GLenum target, GLsizei samples, GLenum internalformat, GLsizei width, GLsizei height, GLboolean fixedsamplelocations);

/* GL 3.1 */
typedef void (APIENTRYP PFNGLDRAWARRAYSINSTANCEDPROC)(GLenum mode, GLint first, GLsizei count, GLsizei instancecount);
typedef void (APIENTRYP PFNGLDRAWELEMENTSINSTANCEDPROC)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei instancecount);
typedef void (APIENTRYP PFNGLCOPYBUFFERSUBDATAPROC)(GLenum readTarget, GLenum writeTarget, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size);
typedef GLuint (APIENTRYP PFNGLGETUNIFORMBLOCKINDEXPROC)(GLuint program, const GLchar *uniformBlockName);
typedef void (APIENTRYP PFNGLGETACTIVEUNIFORMBLOCKIVPROC)(GLuint program, GLuint uniformBlockIndex, GLenum pname, GLint *params);
typedef void (APIENTRYP PFNGLGETACTIVEUNIFORMBLOCKNAMEPROC)(GLuint program, GLuint uniformBlockIndex, GLsizei bufSize, GLsizei *length, GLchar *uniformBlockName);
typedef void (APIENTRYP PFNGLUNIFORMBLOCKBINDINGPROC)(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding);

/* GL 3.2 */
typedef void (APIENTRYP PFNGLDRAWELEMENTSBASEVERTEXPROC)(GLenum mode, GLsizei count, GLenum type, const void *indices, GLint basevertex);
typedef void (APIENTRYP PFNGLFRAMEBUFFERTEXTUREPROC)(GLenum target, GLenum attachment, GLuint texture, GLint level);

/* GL 3.3 */
typedef void (APIENTRYP PFNGLVERTEXATTRIBDIVISORPROC)(GLuint index, GLuint divisor);
typedef void (APIENTRYP PFNGLBINDSAMPLERPROC)(GLuint unit, GLuint sampler);
typedef void (APIENTRYP PFNGLGENSAMPLERSPROC)(GLsizei count, GLuint *samplers);
typedef void (APIENTRYP PFNGLDELETESAMPLERSPROC)(GLsizei count, const GLuint *samplers);
typedef void (APIENTRYP PFNGLSAMPLERPARAMETERIPROC)(GLuint sampler, GLenum pname, GLint param);
typedef void (APIENTRYP PFNGLSAMPLERPARAMETERFPROC)(GLuint sampler, GLenum pname, GLfloat param);

/* ── Extern declarations ──────────────────────────────────────────────────── */
/* GL 1.0 */
extern PFNGLCULLFACEPROC              glad_glCullFace;
extern PFNGLFRONTFACEPROC             glad_glFrontFace;
extern PFNGLHINTPROC                  glad_glHint;
extern PFNGLLINEWIDTHPROC             glad_glLineWidth;
extern PFNGLPOLYGONMODEPROC           glad_glPolygonMode;
extern PFNGLSCISSORPROC               glad_glScissor;
extern PFNGLTEXPARAMETERFPROC         glad_glTexParameterf;
extern PFNGLTEXPARAMETERIPROC         glad_glTexParameteri;
extern PFNGLTEXIMAGE2DPROC            glad_glTexImage2D;
extern PFNGLCLEARPROC                 glad_glClear;
extern PFNGLCLEARCOLORPROC            glad_glClearColor;
extern PFNGLCLEARDEPTHPROC            glad_glClearDepth;
extern PFNGLCLEARSTENCILPROC          glad_glClearStencil;
extern PFNGLCOLORMASKPROC             glad_glColorMask;
extern PFNGLDEPTHMASKPROC             glad_glDepthMask;
extern PFNGLDEPTHFUNCPROC             glad_glDepthFunc;
extern PFNGLDEPTHRANGEPROC            glad_glDepthRange;
extern PFNGLENABLEPROC                glad_glEnable;
extern PFNGLDISABLEPROC               glad_glDisable;
extern PFNGLFINISHPROC                glad_glFinish;
extern PFNGLFLUSHPROC                 glad_glFlush;
extern PFNGLBLENDFUNCPROC             glad_glBlendFunc;
extern PFNGLSTENCILFUNCPROC           glad_glStencilFunc;
extern PFNGLSTENCILMASKPROC           glad_glStencilMask;
extern PFNGLSTENCILOPPROC             glad_glStencilOp;
extern PFNGLPIXELSTOREIPROC           glad_glPixelStorei;
extern PFNGLREADBUFFERPROC            glad_glReadBuffer;
extern PFNGLREADPIXELSPROC            glad_glReadPixels;
extern PFNGLGETBOOLEANVPROC           glad_glGetBooleanv;
extern PFNGLGETFLOATVPROC             glad_glGetFloatv;
extern PFNGLGETERRORPROC              glad_glGetError;
extern PFNGLGETINTEGERVPROC           glad_glGetIntegerv;
extern PFNGLGETSTRINGPROC             glad_glGetString;
extern PFNGLVIEWPORTPROC              glad_glViewport;
extern PFNGLPOLYGONOFFSETPROC         glad_glPolygonOffset;
/* GL 1.1 */
extern PFNGLDRAWARRAYSPROC            glad_glDrawArrays;
extern PFNGLDRAWELEMENTSPROC          glad_glDrawElements;
extern PFNGLBINDTEXTUREPROC           glad_glBindTexture;
extern PFNGLDELETETEXTURESPROC        glad_glDeleteTextures;
extern PFNGLGENTEXTURESPROC           glad_glGenTextures;
/* GL 1.3 */
extern PFNGLACTIVETEXTUREPROC         glad_glActiveTexture;
/* GL 1.4 */
extern PFNGLBLENDFUNCSEPARATEPROC     glad_glBlendFuncSeparate;
extern PFNGLBLENDEQUATIONPROC         glad_glBlendEquation;
/* GL 1.5 */
extern PFNGLGENBUFFERSPROC            glad_glGenBuffers;
extern PFNGLBINDBUFFERPROC            glad_glBindBuffer;
extern PFNGLBUFFERDATAPROC            glad_glBufferData;
extern PFNGLBUFFERSUBDATAPROC         glad_glBufferSubData;
extern PFNGLDELETEBUFFERSPROC         glad_glDeleteBuffers;
/* GL 2.0 */
extern PFNGLBLENDEQUATIONSEPARATEPROC glad_glBlendEquationSeparate;
extern PFNGLATTACHSHADERPROC          glad_glAttachShader;
extern PFNGLBINDATTRIBLOCATIONPROC    glad_glBindAttribLocation;
extern PFNGLCOMPILESHADERPROC         glad_glCompileShader;
extern PFNGLCREATEPROGRAMPROC         glad_glCreateProgram;
extern PFNGLCREATESHADERPROC          glad_glCreateShader;
extern PFNGLDELETEPROGRAMPROC         glad_glDeleteProgram;
extern PFNGLDELETESHADERPROC          glad_glDeleteShader;
extern PFNGLDETACHSHADERPROC          glad_glDetachShader;
extern PFNGLDISABLEVERTEXATTRIBARRAYPROC glad_glDisableVertexAttribArray;
extern PFNGLENABLEVERTEXATTRIBARRAYPROC  glad_glEnableVertexAttribArray;
extern PFNGLGETATTRIBLOCATIONPROC     glad_glGetAttribLocation;
extern PFNGLGETPROGRAMIVPROC          glad_glGetProgramiv;
extern PFNGLGETPROGRAMINFOLOGPROC     glad_glGetProgramInfoLog;
extern PFNGLGETSHADERIVPROC           glad_glGetShaderiv;
extern PFNGLGETSHADERINFOLOGPROC      glad_glGetShaderInfoLog;
extern PFNGLGETUNIFORMLOCATIONPROC    glad_glGetUniformLocation;
extern PFNGLLINKPROGRAMPROC           glad_glLinkProgram;
extern PFNGLSHADERSOURCEPROC          glad_glShaderSource;
extern PFNGLUSEPROGRAMPROC            glad_glUseProgram;
extern PFNGLUNIFORM1FPROC             glad_glUniform1f;
extern PFNGLUNIFORM2FPROC             glad_glUniform2f;
extern PFNGLUNIFORM3FPROC             glad_glUniform3f;
extern PFNGLUNIFORM4FPROC             glad_glUniform4f;
extern PFNGLUNIFORM1IPROC             glad_glUniform1i;
extern PFNGLUNIFORM2IPROC             glad_glUniform2i;
extern PFNGLUNIFORM3IPROC             glad_glUniform3i;
extern PFNGLUNIFORM4IPROC             glad_glUniform4i;
extern PFNGLUNIFORM1FVPROC            glad_glUniform1fv;
extern PFNGLUNIFORM2FVPROC            glad_glUniform2fv;
extern PFNGLUNIFORM3FVPROC            glad_glUniform3fv;
extern PFNGLUNIFORM4FVPROC            glad_glUniform4fv;
extern PFNGLUNIFORM1IVPROC            glad_glUniform1iv;
extern PFNGLUNIFORM2IVPROC            glad_glUniform2iv;
extern PFNGLUNIFORM3IVPROC            glad_glUniform3iv;
extern PFNGLUNIFORM4IVPROC            glad_glUniform4iv;
extern PFNGLUNIFORMMATRIX2FVPROC      glad_glUniformMatrix2fv;
extern PFNGLUNIFORMMATRIX3FVPROC      glad_glUniformMatrix3fv;
extern PFNGLUNIFORMMATRIX4FVPROC      glad_glUniformMatrix4fv;
extern PFNGLVERTEXATTRIB1FPROC        glad_glVertexAttrib1f;
extern PFNGLVERTEXATTRIB2FPROC        glad_glVertexAttrib2f;
extern PFNGLVERTEXATTRIB3FPROC        glad_glVertexAttrib3f;
extern PFNGLVERTEXATTRIB4FPROC        glad_glVertexAttrib4f;
extern PFNGLVERTEXATTRIBPOINTERPROC   glad_glVertexAttribPointer;
/* GL 3.0 */
extern PFNGLBINDBUFFERBASEPROC        glad_glBindBufferBase;
extern PFNGLBINDBUFFERRANGEPROC       glad_glBindBufferRange;
extern PFNGLGETSTRINGIPROC            glad_glGetStringi;
extern PFNGLBINDRENDERBUFFERPROC      glad_glBindRenderbuffer;
extern PFNGLDELETERENDERBUFFERSPROC   glad_glDeleteRenderbuffers;
extern PFNGLGENRENDERBUFFERSPROC      glad_glGenRenderbuffers;
extern PFNGLRENDERBUFFERSTORAGEPROC   glad_glRenderbufferStorage;
extern PFNGLBINDFRAMEBUFFERPROC       glad_glBindFramebuffer;
extern PFNGLDELETEFRAMEBUFFERSPROC    glad_glDeleteFramebuffers;
extern PFNGLGENFRAMEBUFFERSPROC       glad_glGenFramebuffers;
extern PFNGLCHECKFRAMEBUFFERSTATUSPROC glad_glCheckFramebufferStatus;
extern PFNGLFRAMEBUFFERTEXTURE2DPROC  glad_glFramebufferTexture2D;
extern PFNGLFRAMEBUFFERRENDERBUFFERPROC glad_glFramebufferRenderbuffer;
extern PFNGLGENERATEMIPMAPPROC        glad_glGenerateMipmap;
extern PFNGLBLITFRAMEBUFFERPROC       glad_glBlitFramebuffer;
extern PFNGLRENDERBUFFERSTORAGEMULTISAMPLEPROC glad_glRenderbufferStorageMultisample;
extern PFNGLBINDVERTEXARRAYPROC       glad_glBindVertexArray;
extern PFNGLDELETEVERTEXARRAYSPROC    glad_glDeleteVertexArrays;
extern PFNGLGENVERTEXARRAYSPROC       glad_glGenVertexArrays;
extern PFNGLTEXIMAGE2DMULTISAMPLEPROC glad_glTexImage2DMultisample;
extern PFNGLGETINTEGER64VPROC         glad_glGetInteger64v;
/* GL 3.1 */
extern PFNGLDRAWARRAYSINSTANCEDPROC   glad_glDrawArraysInstanced;
extern PFNGLDRAWELEMENTSINSTANCEDPROC glad_glDrawElementsInstanced;
extern PFNGLCOPYBUFFERSUBDATAPROC     glad_glCopyBufferSubData;
extern PFNGLGETUNIFORMBLOCKINDEXPROC  glad_glGetUniformBlockIndex;
extern PFNGLUNIFORMBLOCKBINDINGPROC   glad_glUniformBlockBinding;
/* GL 3.3 */
extern PFNGLVERTEXATTRIBDIVISORPROC   glad_glVertexAttribDivisor;
extern PFNGLBINDSAMPLERPROC           glad_glBindSampler;
extern PFNGLGENSAMPLERSPROC           glad_glGenSamplers;
extern PFNGLDELETESAMPLERSPROC        glad_glDeleteSamplers;
extern PFNGLSAMPLERPARAMETERIPROC     glad_glSamplerParameteri;
extern PFNGLSAMPLERPARAMETERFPROC     glad_glSamplerParameterf;

/* ── Friendly macros ──────────────────────────────────────────────────────── */
#define glCullFace                    glad_glCullFace
#define glFrontFace                   glad_glFrontFace
#define glHint                        glad_glHint
#define glLineWidth                   glad_glLineWidth
#define glPolygonMode                 glad_glPolygonMode
#define glScissor                     glad_glScissor
#define glTexParameterf               glad_glTexParameterf
#define glTexParameteri               glad_glTexParameteri
#define glTexImage2D                  glad_glTexImage2D
#define glClear                       glad_glClear
#define glClearColor                  glad_glClearColor
#define glClearDepth                  glad_glClearDepth
#define glClearStencil                glad_glClearStencil
#define glColorMask                   glad_glColorMask
#define glDepthMask                   glad_glDepthMask
#define glDepthFunc                   glad_glDepthFunc
#define glDepthRange                  glad_glDepthRange
#define glEnable                      glad_glEnable
#define glDisable                     glad_glDisable
#define glFinish                      glad_glFinish
#define glFlush                       glad_glFlush
#define glBlendFunc                   glad_glBlendFunc
#define glStencilFunc                 glad_glStencilFunc
#define glStencilMask                 glad_glStencilMask
#define glStencilOp                   glad_glStencilOp
#define glPixelStorei                 glad_glPixelStorei
#define glReadBuffer                  glad_glReadBuffer
#define glReadPixels                  glad_glReadPixels
#define glGetBooleanv                 glad_glGetBooleanv
#define glGetFloatv                   glad_glGetFloatv
#define glGetError                    glad_glGetError
#define glGetIntegerv                 glad_glGetIntegerv
#define glGetString                   glad_glGetString
#define glViewport                    glad_glViewport
#define glPolygonOffset               glad_glPolygonOffset
#define glDrawArrays                  glad_glDrawArrays
#define glDrawElements                glad_glDrawElements
#define glBindTexture                 glad_glBindTexture
#define glDeleteTextures              glad_glDeleteTextures
#define glGenTextures                 glad_glGenTextures
#define glActiveTexture               glad_glActiveTexture
#define glBlendFuncSeparate           glad_glBlendFuncSeparate
#define glBlendEquation               glad_glBlendEquation
#define glGenBuffers                  glad_glGenBuffers
#define glBindBuffer                  glad_glBindBuffer
#define glBufferData                  glad_glBufferData
#define glBufferSubData               glad_glBufferSubData
#define glDeleteBuffers               glad_glDeleteBuffers
#define glBlendEquationSeparate       glad_glBlendEquationSeparate
#define glAttachShader                glad_glAttachShader
#define glBindAttribLocation          glad_glBindAttribLocation
#define glCompileShader               glad_glCompileShader
#define glCreateProgram               glad_glCreateProgram
#define glCreateShader                glad_glCreateShader
#define glDeleteProgram               glad_glDeleteProgram
#define glDeleteShader                glad_glDeleteShader
#define glDetachShader                glad_glDetachShader
#define glDisableVertexAttribArray    glad_glDisableVertexAttribArray
#define glEnableVertexAttribArray     glad_glEnableVertexAttribArray
#define glGetAttribLocation           glad_glGetAttribLocation
#define glGetProgramiv                glad_glGetProgramiv
#define glGetProgramInfoLog           glad_glGetProgramInfoLog
#define glGetShaderiv                 glad_glGetShaderiv
#define glGetShaderInfoLog            glad_glGetShaderInfoLog
#define glGetUniformLocation          glad_glGetUniformLocation
#define glLinkProgram                 glad_glLinkProgram
#define glShaderSource                glad_glShaderSource
#define glUseProgram                  glad_glUseProgram
#define glUniform1f                   glad_glUniform1f
#define glUniform2f                   glad_glUniform2f
#define glUniform3f                   glad_glUniform3f
#define glUniform4f                   glad_glUniform4f
#define glUniform1i                   glad_glUniform1i
#define glUniform2i                   glad_glUniform2i
#define glUniform3i                   glad_glUniform3i
#define glUniform4i                   glad_glUniform4i
#define glUniform1fv                  glad_glUniform1fv
#define glUniform2fv                  glad_glUniform2fv
#define glUniform3fv                  glad_glUniform3fv
#define glUniform4fv                  glad_glUniform4fv
#define glUniform1iv                  glad_glUniform1iv
#define glUniform2iv                  glad_glUniform2iv
#define glUniform3iv                  glad_glUniform3iv
#define glUniform4iv                  glad_glUniform4iv
#define glUniformMatrix2fv            glad_glUniformMatrix2fv
#define glUniformMatrix3fv            glad_glUniformMatrix3fv
#define glUniformMatrix4fv            glad_glUniformMatrix4fv
#define glVertexAttrib1f              glad_glVertexAttrib1f
#define glVertexAttrib2f              glad_glVertexAttrib2f
#define glVertexAttrib3f              glad_glVertexAttrib3f
#define glVertexAttrib4f              glad_glVertexAttrib4f
#define glVertexAttribPointer         glad_glVertexAttribPointer
#define glBindBufferBase              glad_glBindBufferBase
#define glBindBufferRange             glad_glBindBufferRange
#define glGetStringi                  glad_glGetStringi
#define glBindRenderbuffer            glad_glBindRenderbuffer
#define glDeleteRenderbuffers         glad_glDeleteRenderbuffers
#define glGenRenderbuffers            glad_glGenRenderbuffers
#define glRenderbufferStorage         glad_glRenderbufferStorage
#define glBindFramebuffer             glad_glBindFramebuffer
#define glDeleteFramebuffers          glad_glDeleteFramebuffers
#define glGenFramebuffers             glad_glGenFramebuffers
#define glCheckFramebufferStatus      glad_glCheckFramebufferStatus
#define glFramebufferTexture2D        glad_glFramebufferTexture2D
#define glFramebufferRenderbuffer     glad_glFramebufferRenderbuffer
#define glGenerateMipmap              glad_glGenerateMipmap
#define glBlitFramebuffer             glad_glBlitFramebuffer
#define glRenderbufferStorageMultisample glad_glRenderbufferStorageMultisample
#define glBindVertexArray             glad_glBindVertexArray
#define glDeleteVertexArrays          glad_glDeleteVertexArrays
#define glGenVertexArrays             glad_glGenVertexArrays
#define glTexImage2DMultisample       glad_glTexImage2DMultisample
#define glGetInteger64v               glad_glGetInteger64v
#define glDrawArraysInstanced         glad_glDrawArraysInstanced
#define glDrawElementsInstanced       glad_glDrawElementsInstanced
#define glCopyBufferSubData           glad_glCopyBufferSubData
#define glGetUniformBlockIndex        glad_glGetUniformBlockIndex
#define glUniformBlockBinding         glad_glUniformBlockBinding
#define glVertexAttribDivisor         glad_glVertexAttribDivisor
#define glBindSampler                 glad_glBindSampler
#define glGenSamplers                 glad_glGenSamplers
#define glDeleteSamplers              glad_glDeleteSamplers
#define glSamplerParameteri           glad_glSamplerParameteri
#define glSamplerParameterf           glad_glSamplerParameterf

/* ── Loader ───────────────────────────────────────────────────────────────── */
typedef void *(*GLADloadproc)(const char *name);
int gladLoadGL(void);
int gladLoadGLLoader(GLADloadproc);

#ifdef __cplusplus
}
#endif

#endif /* __glad_h_ */
