#include <android_native_app_glue.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <cstring>

static EGLDisplay disp=EGL_NO_DISPLAY;
static EGLSurface surf=EGL_NO_SURFACE;
static EGLContext ctx=EGL_NO_CONTEXT;
static int W=0,H=0;

static int init_gl(android_app* app){
    disp=eglGetDisplay(EGL_DEFAULT_DISPLAY);
    eglInitialize(disp,0,0);
    EGLint cfg_attr[]={EGL_RENDERABLE_TYPE,EGL_OPENGL_ES2_BIT,
        EGL_SURFACE_TYPE,EGL_WINDOW_BIT,EGL_BLUE_SIZE,8,EGL_GREEN_SIZE,8,
        EGL_RED_SIZE,8,EGL_DEPTH_SIZE,16,EGL_SAMPLE_BUFFERS,1,EGL_SAMPLES,4,EGL_NONE};
    EGLConfig cfg; EGLint n=0;
    eglChooseConfig(disp,cfg_attr,&cfg,1,&n);
    EGLint fmt; eglGetConfigAttrib(disp,cfg,EGL_NATIVE_VISUAL_ID,&fmt);
    ANativeWindow_setBuffersGeometry(app->window,0,0,fmt);
    surf=eglCreateWindowSurface(disp,cfg,app->window,0);
    EGLint ctx_attr[]={EGL_CONTEXT_CLIENT_VERSION,2,EGL_NONE};
    ctx=eglCreateContext(disp,cfg,0,ctx_attr);
    if(eglMakeCurrent(disp,surf,surf,ctx)==EGL_FALSE) return 0;
    eglQuerySurface(disp,surf,EGL_WIDTH,&W);
    eglQuerySurface(disp,surf,EGL_HEIGHT,&H);
    glViewport(0,0,W,H);
    return 1;
}

#include "render.inc"
static int ready=0;
static void on_cmd(android_app* app,int32_t cmd){
    if(cmd==APP_CMD_INIT_WINDOW && app->window){
        ready=init_gl(app);
        if(ready) init_shader();
    }
    if(cmd==APP_CMD_TERM_WINDOW && ready){
        ready=0;
        eglMakeCurrent(disp,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
        eglDestroyContext(disp,ctx);
        eglDestroySurface(disp,surf);
        eglTerminate(disp);
    }
}
void android_main(android_app* app){
    app->onAppCmd=on_cmd; app->onInputEvent=on_input;
    while(1){
        int ev; android_poll_source* src;
        while(ALooper_pollOnce(ready?0:-1,0,&ev,(void**)&src)>=0){
            if(src) src->process(app,src);
            if(app->destroyRequested) return;
        }
        if(!ready) continue;
        draw();
        
        eglSwapBuffers(disp,surf);
    }
}
