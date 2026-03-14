/*
 * GLAD - Multi-Language GL/GLES/EGL/GLX/WGL Loader-Generator
 * Pre-generated for OpenGL 3.3 Core Profile
 *
 * SPDX-License-Identifier: (WTFPL OR CC0-1.0) AND Apache-2.0
 */

#ifdef _WIN32
#  define WIN32_LEAN_AND_MEAN
#  define NOMINMAX
#  include <windows.h>
   static HMODULE glad_glhandle;
   static void glad_open_gl(void) {
       glad_glhandle = LoadLibraryA("opengl32.dll");
   }
   static void* glad_get_proc_from_dll(const char *name) {
       void *res = (void*)GetProcAddress(glad_glhandle, name);
       return res;
   }
   typedef void* (*GLADloadproc_internal)(const char *name);
#else
#  include <dlfcn.h>
   static void *glad_glhandle;
   static void glad_open_gl(void) {
#  ifdef __APPLE__
       glad_glhandle = dlopen("/System/Library/Frameworks/OpenGL.framework/OpenGL", RTLD_LAZY | RTLD_GLOBAL);
       if (!glad_glhandle)
           glad_glhandle = dlopen("/System/Library/Frameworks/OpenGL.framework/Versions/Current/OpenGL", RTLD_LAZY | RTLD_GLOBAL);
#  else
       glad_glhandle = dlopen("libGL.so.1", RTLD_LAZY | RTLD_GLOBAL);
       if (!glad_glhandle)
           glad_glhandle = dlopen("libGL.so", RTLD_LAZY | RTLD_GLOBAL);
#  endif
   }
   static void* glad_get_proc_from_dll(const char *name) {
       return dlsym(glad_glhandle, name);
   }
#endif

#include <glad/glad.h>

/* ── Function pointer definitions ────────────────────────────────────────── */
PFNGLCULLFACEPROC              glad_glCullFace              = NULL;
PFNGLFRONTFACEPROC             glad_glFrontFace             = NULL;
PFNGLHINTPROC                  glad_glHint                  = NULL;
PFNGLLINEWIDTHPROC             glad_glLineWidth             = NULL;
PFNGLPOLYGONMODEPROC           glad_glPolygonMode           = NULL;
PFNGLSCISSORPROC               glad_glScissor               = NULL;
PFNGLTEXPARAMETERFPROC         glad_glTexParameterf         = NULL;
PFNGLTEXPARAMETERIPROC         glad_glTexParameteri         = NULL;
PFNGLTEXIMAGE2DPROC            glad_glTexImage2D            = NULL;
PFNGLCLEARPROC                 glad_glClear                 = NULL;
PFNGLCLEARCOLORPROC            glad_glClearColor            = NULL;
PFNGLCLEARDEPTHPROC            glad_glClearDepth            = NULL;
PFNGLCLEARSTENCILPROC          glad_glClearStencil          = NULL;
PFNGLCOLORMASKPROC             glad_glColorMask             = NULL;
PFNGLDEPTHMASKPROC             glad_glDepthMask             = NULL;
PFNGLDEPTHFUNCPROC             glad_glDepthFunc             = NULL;
PFNGLDEPTHRANGEPROC            glad_glDepthRange            = NULL;
PFNGLENABLEPROC                glad_glEnable                = NULL;
PFNGLDISABLEPROC               glad_glDisable               = NULL;
PFNGLFINISHPROC                glad_glFinish                = NULL;
PFNGLFLUSHPROC                 glad_glFlush                 = NULL;
PFNGLBLENDFUNCPROC             glad_glBlendFunc             = NULL;
PFNGLSTENCILFUNCPROC           glad_glStencilFunc           = NULL;
PFNGLSTENCILMASKPROC           glad_glStencilMask           = NULL;
PFNGLSTENCILOPPROC             glad_glStencilOp             = NULL;
PFNGLPIXELSTOREIPROC           glad_glPixelStorei           = NULL;
PFNGLREADBUFFERPROC            glad_glReadBuffer            = NULL;
PFNGLREADPIXELSPROC            glad_glReadPixels            = NULL;
PFNGLGETBOOLEANVPROC           glad_glGetBooleanv           = NULL;
PFNGLGETFLOATVPROC             glad_glGetFloatv             = NULL;
PFNGLGETERRORPROC              glad_glGetError              = NULL;
PFNGLGETINTEGERVPROC           glad_glGetIntegerv           = NULL;
PFNGLGETSTRINGPROC             glad_glGetString             = NULL;
PFNGLVIEWPORTPROC              glad_glViewport              = NULL;
PFNGLPOLYGONOFFSETPROC         glad_glPolygonOffset         = NULL;
PFNGLDRAWARRAYSPROC            glad_glDrawArrays            = NULL;
PFNGLDRAWELEMENTSPROC          glad_glDrawElements          = NULL;
PFNGLBINDTEXTUREPROC           glad_glBindTexture           = NULL;
PFNGLDELETETEXTURESPROC        glad_glDeleteTextures        = NULL;
PFNGLGENTEXTURESPROC           glad_glGenTextures           = NULL;
PFNGLACTIVETEXTUREPROC         glad_glActiveTexture         = NULL;
PFNGLBLENDFUNCSEPARATEPROC     glad_glBlendFuncSeparate     = NULL;
PFNGLBLENDEQUATIONPROC         glad_glBlendEquation         = NULL;
PFNGLGENBUFFERSPROC            glad_glGenBuffers            = NULL;
PFNGLBINDBUFFERPROC            glad_glBindBuffer            = NULL;
PFNGLBUFFERDATAPROC            glad_glBufferData            = NULL;
PFNGLBUFFERSUBDATAPROC         glad_glBufferSubData         = NULL;
PFNGLDELETEBUFFERSPROC         glad_glDeleteBuffers         = NULL;
PFNGLBLENDEQUATIONSEPARATEPROC glad_glBlendEquationSeparate = NULL;
PFNGLATTACHSHADERPROC          glad_glAttachShader          = NULL;
PFNGLBINDATTRIBLOCATIONPROC    glad_glBindAttribLocation    = NULL;
PFNGLCOMPILESHADERPROC         glad_glCompileShader         = NULL;
PFNGLCREATEPROGRAMPROC         glad_glCreateProgram         = NULL;
PFNGLCREATESHADERPROC          glad_glCreateShader          = NULL;
PFNGLDELETEPROGRAMPROC         glad_glDeleteProgram         = NULL;
PFNGLDELETESHADERPROC          glad_glDeleteShader          = NULL;
PFNGLDETACHSHADERPROC          glad_glDetachShader          = NULL;
PFNGLDISABLEVERTEXATTRIBARRAYPROC glad_glDisableVertexAttribArray = NULL;
PFNGLENABLEVERTEXATTRIBARRAYPROC  glad_glEnableVertexAttribArray  = NULL;
PFNGLGETATTRIBLOCATIONPROC     glad_glGetAttribLocation     = NULL;
PFNGLGETPROGRAMIVPROC          glad_glGetProgramiv          = NULL;
PFNGLGETPROGRAMINFOLOGPROC     glad_glGetProgramInfoLog     = NULL;
PFNGLGETSHADERIVPROC           glad_glGetShaderiv           = NULL;
PFNGLGETSHADERINFOLOGPROC      glad_glGetShaderInfoLog      = NULL;
PFNGLGETUNIFORMLOCATIONPROC    glad_glGetUniformLocation    = NULL;
PFNGLLINKPROGRAMPROC           glad_glLinkProgram           = NULL;
PFNGLSHADERSOURCEPROC          glad_glShaderSource          = NULL;
PFNGLUSEPROGRAMPROC            glad_glUseProgram            = NULL;
PFNGLUNIFORM1FPROC             glad_glUniform1f             = NULL;
PFNGLUNIFORM2FPROC             glad_glUniform2f             = NULL;
PFNGLUNIFORM3FPROC             glad_glUniform3f             = NULL;
PFNGLUNIFORM4FPROC             glad_glUniform4f             = NULL;
PFNGLUNIFORM1IPROC             glad_glUniform1i             = NULL;
PFNGLUNIFORM2IPROC             glad_glUniform2i             = NULL;
PFNGLUNIFORM3IPROC             glad_glUniform3i             = NULL;
PFNGLUNIFORM4IPROC             glad_glUniform4i             = NULL;
PFNGLUNIFORM1FVPROC            glad_glUniform1fv            = NULL;
PFNGLUNIFORM2FVPROC            glad_glUniform2fv            = NULL;
PFNGLUNIFORM3FVPROC            glad_glUniform3fv            = NULL;
PFNGLUNIFORM4FVPROC            glad_glUniform4fv            = NULL;
PFNGLUNIFORM1IVPROC            glad_glUniform1iv            = NULL;
PFNGLUNIFORM2IVPROC            glad_glUniform2iv            = NULL;
PFNGLUNIFORM3IVPROC            glad_glUniform3iv            = NULL;
PFNGLUNIFORM4IVPROC            glad_glUniform4iv            = NULL;
PFNGLUNIFORMMATRIX2FVPROC      glad_glUniformMatrix2fv      = NULL;
PFNGLUNIFORMMATRIX3FVPROC      glad_glUniformMatrix3fv      = NULL;
PFNGLUNIFORMMATRIX4FVPROC      glad_glUniformMatrix4fv      = NULL;
PFNGLVERTEXATTRIB1FPROC        glad_glVertexAttrib1f        = NULL;
PFNGLVERTEXATTRIB2FPROC        glad_glVertexAttrib2f        = NULL;
PFNGLVERTEXATTRIB3FPROC        glad_glVertexAttrib3f        = NULL;
PFNGLVERTEXATTRIB4FPROC        glad_glVertexAttrib4f        = NULL;
PFNGLVERTEXATTRIBPOINTERPROC   glad_glVertexAttribPointer   = NULL;
PFNGLBINDBUFFERBASEPROC        glad_glBindBufferBase        = NULL;
PFNGLBINDBUFFERRANGEPROC       glad_glBindBufferRange       = NULL;
PFNGLGETSTRINGIPROC            glad_glGetStringi            = NULL;
PFNGLBINDRENDERBUFFERPROC      glad_glBindRenderbuffer      = NULL;
PFNGLDELETERENDERBUFFERSPROC   glad_glDeleteRenderbuffers   = NULL;
PFNGLGENRENDERBUFFERSPROC      glad_glGenRenderbuffers      = NULL;
PFNGLRENDERBUFFERSTORAGEPROC   glad_glRenderbufferStorage   = NULL;
PFNGLBINDFRAMEBUFFERPROC       glad_glBindFramebuffer       = NULL;
PFNGLDELETEFRAMEBUFFERSPROC    glad_glDeleteFramebuffers    = NULL;
PFNGLGENFRAMEBUFFERSPROC       glad_glGenFramebuffers       = NULL;
PFNGLCHECKFRAMEBUFFERSTATUSPROC glad_glCheckFramebufferStatus = NULL;
PFNGLFRAMEBUFFERTEXTURE2DPROC  glad_glFramebufferTexture2D  = NULL;
PFNGLFRAMEBUFFERRENDERBUFFERPROC glad_glFramebufferRenderbuffer = NULL;
PFNGLGENERATEMIPMAPPROC        glad_glGenerateMipmap        = NULL;
PFNGLBLITFRAMEBUFFERPROC       glad_glBlitFramebuffer       = NULL;
PFNGLRENDERBUFFERSTORAGEMULTISAMPLEPROC glad_glRenderbufferStorageMultisample = NULL;
PFNGLBINDVERTEXARRAYPROC       glad_glBindVertexArray       = NULL;
PFNGLDELETEVERTEXARRAYSPROC    glad_glDeleteVertexArrays    = NULL;
PFNGLGENVERTEXARRAYSPROC       glad_glGenVertexArrays       = NULL;
PFNGLTEXIMAGE2DMULTISAMPLEPROC glad_glTexImage2DMultisample = NULL;
PFNGLGETINTEGER64VPROC         glad_glGetInteger64v         = NULL;
PFNGLDRAWARRAYSINSTANCEDPROC   glad_glDrawArraysInstanced   = NULL;
PFNGLDRAWELEMENTSINSTANCEDPROC glad_glDrawElementsInstanced = NULL;
PFNGLCOPYBUFFERSUBDATAPROC     glad_glCopyBufferSubData     = NULL;
PFNGLGETUNIFORMBLOCKINDEXPROC  glad_glGetUniformBlockIndex  = NULL;
PFNGLUNIFORMBLOCKBINDINGPROC   glad_glUniformBlockBinding   = NULL;
PFNGLVERTEXATTRIBDIVISORPROC   glad_glVertexAttribDivisor   = NULL;
PFNGLBINDSAMPLERPROC           glad_glBindSampler           = NULL;
PFNGLGENSAMPLERSPROC           glad_glGenSamplers           = NULL;
PFNGLDELETESAMPLERSPROC        glad_glDeleteSamplers        = NULL;
PFNGLSAMPLERPARAMETERIPROC     glad_glSamplerParameteri     = NULL;
PFNGLSAMPLERPARAMETERFPROC     glad_glSamplerParameterf     = NULL;

/* ── Internal loader state ────────────────────────────────────────────────── */
static GLADloadproc glad_user_loader = NULL;

static void *glad_get_proc(const char *name) {
    void *res = NULL;
    if (glad_user_loader) {
        res = glad_user_loader(name);
    }
    if (!res) {
        res = glad_get_proc_from_dll(name);
    }
    return res;
}

/* ── Load all function pointers ──────────────────────────────────────────── */
static int glad_load_gl_1_0(void) {
    glad_glCullFace      = (PFNGLCULLFACEPROC)     glad_get_proc("glCullFace");
    glad_glFrontFace     = (PFNGLFRONTFACEPROC)    glad_get_proc("glFrontFace");
    glad_glHint          = (PFNGLHINTPROC)         glad_get_proc("glHint");
    glad_glLineWidth     = (PFNGLLINEWIDTHPROC)     glad_get_proc("glLineWidth");
    glad_glPolygonMode   = (PFNGLPOLYGONMODEPROC)   glad_get_proc("glPolygonMode");
    glad_glScissor       = (PFNGLSCISSORPROC)       glad_get_proc("glScissor");
    glad_glTexParameterf = (PFNGLTEXPARAMETERFPROC) glad_get_proc("glTexParameterf");
    glad_glTexParameteri = (PFNGLTEXPARAMETERIPROC) glad_get_proc("glTexParameteri");
    glad_glTexImage2D    = (PFNGLTEXIMAGE2DPROC)    glad_get_proc("glTexImage2D");
    glad_glClear         = (PFNGLCLEARPROC)         glad_get_proc("glClear");
    glad_glClearColor    = (PFNGLCLEARCOLORPROC)    glad_get_proc("glClearColor");
    glad_glClearDepth    = (PFNGLCLEARDEPTHPROC)    glad_get_proc("glClearDepth");
    glad_glClearStencil  = (PFNGLCLEARSTENCILPROC)  glad_get_proc("glClearStencil");
    glad_glColorMask     = (PFNGLCOLORMASKPROC)     glad_get_proc("glColorMask");
    glad_glDepthMask     = (PFNGLDEPTHMASKPROC)     glad_get_proc("glDepthMask");
    glad_glDepthFunc     = (PFNGLDEPTHFUNCPROC)     glad_get_proc("glDepthFunc");
    glad_glDepthRange    = (PFNGLDEPTHRANGEPROC)    glad_get_proc("glDepthRange");
    glad_glEnable        = (PFNGLENABLEPROC)        glad_get_proc("glEnable");
    glad_glDisable       = (PFNGLDISABLEPROC)       glad_get_proc("glDisable");
    glad_glFinish        = (PFNGLFINISHPROC)        glad_get_proc("glFinish");
    glad_glFlush         = (PFNGLFLUSHPROC)         glad_get_proc("glFlush");
    glad_glBlendFunc     = (PFNGLBLENDFUNCPROC)     glad_get_proc("glBlendFunc");
    glad_glStencilFunc   = (PFNGLSTENCILFUNCPROC)   glad_get_proc("glStencilFunc");
    glad_glStencilMask   = (PFNGLSTENCILMASKPROC)   glad_get_proc("glStencilMask");
    glad_glStencilOp     = (PFNGLSTENCILOPPROC)     glad_get_proc("glStencilOp");
    glad_glPixelStorei   = (PFNGLPIXELSTOREIPROC)   glad_get_proc("glPixelStorei");
    glad_glReadBuffer    = (PFNGLREADBUFFERPROC)    glad_get_proc("glReadBuffer");
    glad_glReadPixels    = (PFNGLREADPIXELSPROC)    glad_get_proc("glReadPixels");
    glad_glGetBooleanv   = (PFNGLGETBOOLEANVPROC)   glad_get_proc("glGetBooleanv");
    glad_glGetFloatv     = (PFNGLGETFLOATVPROC)     glad_get_proc("glGetFloatv");
    glad_glGetError      = (PFNGLGETERRORPROC)      glad_get_proc("glGetError");
    glad_glGetIntegerv   = (PFNGLGETINTEGERVPROC)   glad_get_proc("glGetIntegerv");
    glad_glGetString     = (PFNGLGETSTRINGPROC)     glad_get_proc("glGetString");
    glad_glViewport      = (PFNGLVIEWPORTPROC)      glad_get_proc("glViewport");
    glad_glPolygonOffset = (PFNGLPOLYGONOFFSETPROC) glad_get_proc("glPolygonOffset");
    return glad_glClear != NULL;
}

static int glad_load_gl_1_1(void) {
    glad_glDrawArrays    = (PFNGLDRAWARRAYSPROC)     glad_get_proc("glDrawArrays");
    glad_glDrawElements  = (PFNGLDRAWELEMENTSPROC)   glad_get_proc("glDrawElements");
    glad_glBindTexture   = (PFNGLBINDTEXTUREPROC)    glad_get_proc("glBindTexture");
    glad_glDeleteTextures= (PFNGLDELETETEXTURESPROC) glad_get_proc("glDeleteTextures");
    glad_glGenTextures   = (PFNGLGENTEXTURESPROC)    glad_get_proc("glGenTextures");
    return glad_glDrawArrays != NULL;
}

static int glad_load_gl_1_3(void) {
    glad_glActiveTexture = (PFNGLACTIVETEXTUREPROC) glad_get_proc("glActiveTexture");
    return glad_glActiveTexture != NULL;
}

static int glad_load_gl_1_4(void) {
    glad_glBlendFuncSeparate = (PFNGLBLENDFUNCSEPARATEPROC) glad_get_proc("glBlendFuncSeparate");
    glad_glBlendEquation     = (PFNGLBLENDEQUATIONPROC)     glad_get_proc("glBlendEquation");
    return glad_glBlendEquation != NULL;
}

static int glad_load_gl_1_5(void) {
    glad_glGenBuffers    = (PFNGLGENBUFFERSPROC)    glad_get_proc("glGenBuffers");
    glad_glBindBuffer    = (PFNGLBINDBUFFERPROC)    glad_get_proc("glBindBuffer");
    glad_glBufferData    = (PFNGLBUFFERDATAPROC)    glad_get_proc("glBufferData");
    glad_glBufferSubData = (PFNGLBUFFERSUBDATAPROC) glad_get_proc("glBufferSubData");
    glad_glDeleteBuffers = (PFNGLDELETEBUFFERSPROC) glad_get_proc("glDeleteBuffers");
    return glad_glGenBuffers != NULL;
}

static int glad_load_gl_2_0(void) {
    glad_glBlendEquationSeparate      = (PFNGLBLENDEQUATIONSEPARATEPROC)     glad_get_proc("glBlendEquationSeparate");
    glad_glAttachShader               = (PFNGLATTACHSHADERPROC)              glad_get_proc("glAttachShader");
    glad_glBindAttribLocation         = (PFNGLBINDATTRIBLOCATIONPROC)        glad_get_proc("glBindAttribLocation");
    glad_glCompileShader              = (PFNGLCOMPILESHADERPROC)             glad_get_proc("glCompileShader");
    glad_glCreateProgram              = (PFNGLCREATEPROGRAMPROC)             glad_get_proc("glCreateProgram");
    glad_glCreateShader               = (PFNGLCREATESHADERPROC)              glad_get_proc("glCreateShader");
    glad_glDeleteProgram              = (PFNGLDELETEPROGRAMPROC)             glad_get_proc("glDeleteProgram");
    glad_glDeleteShader               = (PFNGLDELETESHADERPROC)              glad_get_proc("glDeleteShader");
    glad_glDetachShader               = (PFNGLDETACHSHADERPROC)              glad_get_proc("glDetachShader");
    glad_glDisableVertexAttribArray   = (PFNGLDISABLEVERTEXATTRIBARRAYPROC)  glad_get_proc("glDisableVertexAttribArray");
    glad_glEnableVertexAttribArray    = (PFNGLENABLEVERTEXATTRIBARRAYPROC)   glad_get_proc("glEnableVertexAttribArray");
    glad_glGetAttribLocation          = (PFNGLGETATTRIBLOCATIONPROC)         glad_get_proc("glGetAttribLocation");
    glad_glGetProgramiv               = (PFNGLGETPROGRAMIVPROC)             glad_get_proc("glGetProgramiv");
    glad_glGetProgramInfoLog          = (PFNGLGETPROGRAMINFOLOGPROC)        glad_get_proc("glGetProgramInfoLog");
    glad_glGetShaderiv                = (PFNGLGETSHADERIVPROC)              glad_get_proc("glGetShaderiv");
    glad_glGetShaderInfoLog           = (PFNGLGETSHADERINFOLOGPROC)         glad_get_proc("glGetShaderInfoLog");
    glad_glGetUniformLocation         = (PFNGLGETUNIFORMLOCATIONPROC)        glad_get_proc("glGetUniformLocation");
    glad_glLinkProgram                = (PFNGLLINKPROGRAMPROC)              glad_get_proc("glLinkProgram");
    glad_glShaderSource               = (PFNGLSHADERSOURCEPROC)             glad_get_proc("glShaderSource");
    glad_glUseProgram                 = (PFNGLUSEPROGRAMPROC)               glad_get_proc("glUseProgram");
    glad_glUniform1f                  = (PFNGLUNIFORM1FPROC)                glad_get_proc("glUniform1f");
    glad_glUniform2f                  = (PFNGLUNIFORM2FPROC)                glad_get_proc("glUniform2f");
    glad_glUniform3f                  = (PFNGLUNIFORM3FPROC)                glad_get_proc("glUniform3f");
    glad_glUniform4f                  = (PFNGLUNIFORM4FPROC)                glad_get_proc("glUniform4f");
    glad_glUniform1i                  = (PFNGLUNIFORM1IPROC)                glad_get_proc("glUniform1i");
    glad_glUniform2i                  = (PFNGLUNIFORM2IPROC)                glad_get_proc("glUniform2i");
    glad_glUniform3i                  = (PFNGLUNIFORM3IPROC)                glad_get_proc("glUniform3i");
    glad_glUniform4i                  = (PFNGLUNIFORM4IPROC)                glad_get_proc("glUniform4i");
    glad_glUniform1fv                 = (PFNGLUNIFORM1FVPROC)               glad_get_proc("glUniform1fv");
    glad_glUniform2fv                 = (PFNGLUNIFORM2FVPROC)               glad_get_proc("glUniform2fv");
    glad_glUniform3fv                 = (PFNGLUNIFORM3FVPROC)               glad_get_proc("glUniform3fv");
    glad_glUniform4fv                 = (PFNGLUNIFORM4FVPROC)               glad_get_proc("glUniform4fv");
    glad_glUniform1iv                 = (PFNGLUNIFORM1IVPROC)               glad_get_proc("glUniform1iv");
    glad_glUniform2iv                 = (PFNGLUNIFORM2IVPROC)               glad_get_proc("glUniform2iv");
    glad_glUniform3iv                 = (PFNGLUNIFORM3IVPROC)               glad_get_proc("glUniform3iv");
    glad_glUniform4iv                 = (PFNGLUNIFORM4IVPROC)               glad_get_proc("glUniform4iv");
    glad_glUniformMatrix2fv           = (PFNGLUNIFORMMATRIX2FVPROC)         glad_get_proc("glUniformMatrix2fv");
    glad_glUniformMatrix3fv           = (PFNGLUNIFORMMATRIX3FVPROC)         glad_get_proc("glUniformMatrix3fv");
    glad_glUniformMatrix4fv           = (PFNGLUNIFORMMATRIX4FVPROC)         glad_get_proc("glUniformMatrix4fv");
    glad_glVertexAttrib1f             = (PFNGLVERTEXATTRIB1FPROC)           glad_get_proc("glVertexAttrib1f");
    glad_glVertexAttrib2f             = (PFNGLVERTEXATTRIB2FPROC)           glad_get_proc("glVertexAttrib2f");
    glad_glVertexAttrib3f             = (PFNGLVERTEXATTRIB3FPROC)           glad_get_proc("glVertexAttrib3f");
    glad_glVertexAttrib4f             = (PFNGLVERTEXATTRIB4FPROC)           glad_get_proc("glVertexAttrib4f");
    glad_glVertexAttribPointer        = (PFNGLVERTEXATTRIBPOINTERPROC)       glad_get_proc("glVertexAttribPointer");
    return glad_glCreateProgram != NULL;
}

static int glad_load_gl_3_0(void) {
    glad_glBindBufferBase               = (PFNGLBINDBUFFERBASEPROC)              glad_get_proc("glBindBufferBase");
    glad_glBindBufferRange              = (PFNGLBINDBUFFERRANGEPROC)             glad_get_proc("glBindBufferRange");
    glad_glGetStringi                   = (PFNGLGETSTRINGIPROC)                  glad_get_proc("glGetStringi");
    glad_glBindRenderbuffer             = (PFNGLBINDRENDERBUFFERPROC)            glad_get_proc("glBindRenderbuffer");
    glad_glDeleteRenderbuffers          = (PFNGLDELETERENDERBUFFERSPROC)         glad_get_proc("glDeleteRenderbuffers");
    glad_glGenRenderbuffers             = (PFNGLGENRENDERBUFFERSPROC)            glad_get_proc("glGenRenderbuffers");
    glad_glRenderbufferStorage          = (PFNGLRENDERBUFFERSTORAGEPROC)         glad_get_proc("glRenderbufferStorage");
    glad_glBindFramebuffer              = (PFNGLBINDFRAMEBUFFERPROC)             glad_get_proc("glBindFramebuffer");
    glad_glDeleteFramebuffers           = (PFNGLDELETEFRAMEBUFFERSPROC)          glad_get_proc("glDeleteFramebuffers");
    glad_glGenFramebuffers              = (PFNGLGENFRAMEBUFFERSPROC)             glad_get_proc("glGenFramebuffers");
    glad_glCheckFramebufferStatus       = (PFNGLCHECKFRAMEBUFFERSTATUSPROC)      glad_get_proc("glCheckFramebufferStatus");
    glad_glFramebufferTexture2D         = (PFNGLFRAMEBUFFERTEXTURE2DPROC)        glad_get_proc("glFramebufferTexture2D");
    glad_glFramebufferRenderbuffer      = (PFNGLFRAMEBUFFERRENDERBUFFERPROC)     glad_get_proc("glFramebufferRenderbuffer");
    glad_glGenerateMipmap               = (PFNGLGENERATEMIPMAPPROC)              glad_get_proc("glGenerateMipmap");
    glad_glBlitFramebuffer              = (PFNGLBLITFRAMEBUFFERPROC)             glad_get_proc("glBlitFramebuffer");
    glad_glRenderbufferStorageMultisample = (PFNGLRENDERBUFFERSTORAGEMULTISAMPLEPROC) glad_get_proc("glRenderbufferStorageMultisample");
    glad_glBindVertexArray              = (PFNGLBINDVERTEXARRAYPROC)             glad_get_proc("glBindVertexArray");
    glad_glDeleteVertexArrays           = (PFNGLDELETEVERTEXARRAYSPROC)          glad_get_proc("glDeleteVertexArrays");
    glad_glGenVertexArrays              = (PFNGLGENVERTEXARRAYSPROC)             glad_get_proc("glGenVertexArrays");
    glad_glTexImage2DMultisample        = (PFNGLTEXIMAGE2DMULTISAMPLEPROC)       glad_get_proc("glTexImage2DMultisample");
    glad_glGetInteger64v                = (PFNGLGETINTEGER64VPROC)               glad_get_proc("glGetInteger64v");
    return glad_glBindVertexArray != NULL;
}

static int glad_load_gl_3_1(void) {
    glad_glDrawArraysInstanced  = (PFNGLDRAWARRAYSINSTANCEDPROC)  glad_get_proc("glDrawArraysInstanced");
    glad_glDrawElementsInstanced= (PFNGLDRAWELEMENTSINSTANCEDPROC)glad_get_proc("glDrawElementsInstanced");
    glad_glCopyBufferSubData    = (PFNGLCOPYBUFFERSUBDATAPROC)    glad_get_proc("glCopyBufferSubData");
    glad_glGetUniformBlockIndex = (PFNGLGETUNIFORMBLOCKINDEXPROC) glad_get_proc("glGetUniformBlockIndex");
    glad_glUniformBlockBinding  = (PFNGLUNIFORMBLOCKBINDINGPROC)  glad_get_proc("glUniformBlockBinding");
    return glad_glGetUniformBlockIndex != NULL;
}

static int glad_load_gl_3_3(void) {
    glad_glVertexAttribDivisor = (PFNGLVERTEXATTRIBDIVISORPROC) glad_get_proc("glVertexAttribDivisor");
    glad_glBindSampler         = (PFNGLBINDSAMPLERPROC)         glad_get_proc("glBindSampler");
    glad_glGenSamplers         = (PFNGLGENSAMPLERSPROC)         glad_get_proc("glGenSamplers");
    glad_glDeleteSamplers      = (PFNGLDELETESAMPLERSPROC)       glad_get_proc("glDeleteSamplers");
    glad_glSamplerParameteri   = (PFNGLSAMPLERPARAMETERIPROC)   glad_get_proc("glSamplerParameteri");
    glad_glSamplerParameterf   = (PFNGLSAMPLERPARAMETERFPROC)   glad_get_proc("glSamplerParameterf");
    return glad_glVertexAttribDivisor != NULL;
}

int gladLoadGLLoader(GLADloadproc load) {
    glad_user_loader = load;
    glad_open_gl();
    if (!glad_load_gl_1_0()) return 0;
    if (!glad_load_gl_1_1()) return 0;
    glad_load_gl_1_3();
    glad_load_gl_1_4();
    if (!glad_load_gl_1_5()) return 0;
    if (!glad_load_gl_2_0()) return 0;
    if (!glad_load_gl_3_0()) return 0;
    glad_load_gl_3_1();
    glad_load_gl_3_3();
    return 1;
}

int gladLoadGL(void) {
    return gladLoadGLLoader(NULL);
}
