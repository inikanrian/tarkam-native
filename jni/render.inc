#include <vector>
#include <cmath>
static GLuint prog=0; static GLint aPos,aCol,uMVP;
static const char* VS="attribute vec3 p;attribute vec3 c;varying vec3 v;varying vec3 wp;uniform mat4 m;void main(){v=c;wp=p;gl_Position=m*vec4(p,1.0);}";
static const char* FS="precision mediump float;varying vec3 v;varying vec3 wp;float h(vec2 q){return fract(sin(dot(q,vec2(12.9898,78.233)))*43758.5453);}void main(){float n=h(floor(wp.xz*6.0))*0.14+h(floor(wp.xz*1.5))*0.10;gl_FragColor=vec4(v*(0.88+n),1.0);}";
static GLuint sh(GLenum t,const char*src){GLuint x=glCreateShader(t);glShaderSource(x,1,&src,0);glCompileShader(x);return x;}
static void init_shader(){prog=glCreateProgram();glAttachShader(prog,sh(GL_VERTEX_SHADER,VS));glAttachShader(prog,sh(GL_FRAGMENT_SHADER,FS));glLinkProgram(prog);aPos=glGetAttribLocation(prog,"p");aCol=glGetAttribLocation(prog,"c");uMVP=glGetUniformLocation(prog,"m");}
struct M{float a[16];};
static M mul(M x,M y){M r={};for(int i=0;i<4;i++)for(int j=0;j<4;j++){float s=0;for(int k=0;k<4;k++)s+=x.a[k*4+j]*y.a[i*4+k];r.a[i*4+j]=s;}return r;}
static M persp(float fov,float asp,float n,float f){M r={};float t=1.0f/tanf(fov*0.5f);r.a[0]=t/asp;r.a[5]=t;r.a[10]=(f+n)/(n-f);r.a[11]=-1;r.a[14]=2*f*n/(n-f);return r;}
static M look(float ex,float ey,float ez,float tx,float ty,float tz){
 float zx=ex-tx,zy=ey-ty,zz=ez-tz;float zl=sqrtf(zx*zx+zy*zy+zz*zz);zx/=zl;zy/=zl;zz/=zl;
 float xx=zz,xy=0,xz=-zx;float xl=sqrtf(xx*xx+xz*xz);xx/=xl;xz/=xl;
 float yx=zy*xz-zz*xy,yy=zz*xx-zx*xz,yz=zx*xy-zy*xx;
 M r={};r.a[0]=xx;r.a[1]=yx;r.a[2]=zx;r.a[4]=xy;r.a[5]=yy;r.a[6]=zy;r.a[8]=xz;r.a[9]=yz;r.a[10]=zz;
 r.a[12]=-(xx*ex+xy*ey+xz*ez);r.a[13]=-(yx*ex+yy*ey+yz*ez);r.a[14]=-(zx*ex+zy*ey+zz*ez);r.a[15]=1;return r;}
static std::vector<float> V;
static void tri(float x1,float y1,float z1,float x2,float y2,float z2,float x3,float y3,float z3,float r,float g,float b){
 float p[9]={x1,y1,z1,x2,y2,z2,x3,y3,z3};for(int i=0;i<3;i++){V.push_back(p[i*3]);V.push_back(p[i*3+1]);V.push_back(p[i*3+2]);V.push_back(r);V.push_back(g);V.push_back(b);}}
static void quad(float x1,float z1,float x2,float z2,float y,float r,float g,float b){
 tri(x1,y,z1,x2,y,z1,x2,y,z2,r,g,b);tri(x1,y,z1,x2,y,z2,x1,y,z2,r,g,b);}
static void draw(){eglQuerySurface(disp,surf,EGL_WIDTH,&W);eglQuerySurface(disp,surf,EGL_HEIGHT,&H);glViewport(0,0,W,H);
 glClearColor(0.55f,0.75f,0.85f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 glEnable(GL_DEPTH_TEST);V.clear();
 quad(-45,-32,45,32,-0.05f,0.25f,0.55f,0.20f);
 quad(-22,-14,22,14,0,0.76f,0.55f,0.33f);for(int i=0;i<140;i++){float x=-21+42*fabsf(sinf(i*12.9898f));float z=-13+26*fabsf(sinf(i*78.233f));float w=0.4f+0.9f*fabsf(sinf(i*3.7f));quad(x,z,x+w,z+w*0.35f,0.005f,0.42f,0.62f,0.25f);}
 float w=0.15f;
 quad(-22,-14,22,-14+w,0.01f,1,1,1);quad(-22,14-w,22,14,0.01f,1,1,1);
 quad(-22,-14,-22+w,14,0.01f,1,1,1);quad(22-w,-14,22,14,0.01f,1,1,1);
 quad(-w/2,-14,w/2,14,0.01f,1,1,1);
 quad(-22,-7,-17,-7+w,0.01f,1,1,1);quad(-22,7-w,-17,7,0.01f,1,1,1);quad(-17-w/2,-7,-17+w/2,7,0.01f,1,1,1);quad(17,-7+w,22,7,0.01f,1,1,1);quad(17,-7,22,-7+w,0.01f,1,1,1);quad(17-w/2,-7,17+w/2,7,0.01f,1,1,1);for(int i=0;i<40;i++){float a1=i*6.2831f/40,a2=(i+1)*6.2831f/40;
  tri(cosf(a1)*4.4f,0.01f,sinf(a1)*4.4f,cosf(a2)*4.4f,0.01f,sinf(a2)*4.4f,cosf(a2)*4.7f,0.01f,sinf(a2)*4.7f,1,1,1);
  tri(cosf(a1)*4.4f,0.01f,sinf(a1)*4.4f,cosf(a2)*4.7f,0.01f,sinf(a2)*4.7f,cosf(a1)*4.7f,0.01f,sinf(a1)*4.7f,1,1,1);}
 glUseProgram(prog);
 M m=mul(persp(0.96f,(float)W/H,0.1f,200),look(0,15,21,0,0,-2));
 glUniformMatrix4fv(uMVP,1,GL_FALSE,m.a);
 glEnableVertexAttribArray(aPos);glEnableVertexAttribArray(aCol);
 glVertexAttribPointer(aPos,3,GL_FLOAT,GL_FALSE,24,V.data());
 glVertexAttribPointer(aCol,3,GL_FLOAT,GL_FALSE,24,V.data()+3);
 glDrawArrays(GL_TRIANGLES,0,V.size()/6);
}
