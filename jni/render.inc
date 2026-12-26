#include <vector>
#include <cmath>
#include <ctime>
static GLuint prog=0; static GLint aPos,aCol,uMVP;
static const char* VS="attribute vec3 p;attribute vec3 c;varying vec3 v;varying vec3 wp;uniform mat4 m;void main(){v=c;wp=p;gl_Position=m*vec4(p,1.0);}";
static const char* FS=
"precision mediump float;varying vec3 v;varying vec3 wp;"
"float h(vec2 q){vec3 p=fract(vec3(q.xyx)*0.1031);p+=dot(p,p.yzx+33.33);return fract((p.x+p.y)*p.z);}"
"float nz(vec2 q){vec2 i=floor(q),f=fract(q);f=f*f*(3.0-2.0*f);return mix(mix(h(i),h(i+vec2(1.0,0.0)),f.x),mix(h(i+vec2(0.0,1.0)),h(i+vec2(1.0,1.0)),f.x),f.y);}"
"void main(){vec3 c=v;float a=nz(wp.xz*0.3),b=nz(wp.xz*1.4),d=h(floor(wp.xz*9.0));"
"bool tanah=wp.y<0.005&&v.r>0.7&&v.g<0.6&&v.b<0.4;"
"if(tanah){c*=0.86+a*0.18+b*0.10+d*0.06;"
"float tepi=smoothstep(8.0,13.0,abs(wp.z))*0.14;"
"float g=smoothstep(0.57,0.63,a*0.6+b*0.3+d*0.1+tepi);"
"c=mix(c,vec3(0.36,0.56,0.17)*(0.8+d*0.4),g);}"
"else if(wp.y<0.0&&v.g>v.r){c*=0.70+a*0.35+b*0.25+d*0.20;}"
"else if(v.r>0.95&&v.g>0.95){c=mix(c,vec3(0.85,0.62,0.40),smoothstep(0.55,0.85,b)*0.6);}"
"else{c*=0.94+d*0.10;}"
"gl_FragColor=vec4(c,1.0);}";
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
static void bx(float x,float z,float w,float d,float y0,float y1,float r,float g,float b){
float x1=x-w/2,x2=x+w/2,z1=z-d/2,z2=z+d/2;
tri(x1,y0,z2,x2,y0,z2,x2,y1,z2,r,g,b);tri(x1,y0,z2,x2,y1,z2,x1,y1,z2,r,g,b);
tri(x2,y0,z1,x1,y0,z1,x1,y1,z1,r*.8f,g*.8f,b*.8f);tri(x2,y0,z1,x1,y1,z1,x2,y1,z1,r*.8f,g*.8f,b*.8f);
tri(x1,y0,z1,x1,y0,z2,x1,y1,z2,r*.9f,g*.9f,b*.9f);tri(x1,y0,z1,x1,y1,z2,x1,y1,z1,r*.9f,g*.9f,b*.9f);
tri(x2,y0,z2,x2,y0,z1,x2,y1,z1,r*.7f,g*.7f,b*.7f);tri(x2,y0,z2,x2,y1,z1,x2,y1,z2,r*.7f,g*.7f,b*.7f);
tri(x1,y1,z1,x2,y1,z1,x2,y1,z2,r*1.1f,g*1.1f,b*1.1f);tri(x1,y1,z1,x2,y1,z2,x1,y1,z2,r*1.1f,g*1.1f,b*1.1f);}
static void roof(float x,float z,float w,float d,float y,float h,float r,float g,float b){
tri(x-w/2,y,z+d/2,x+w/2,y,z+d/2,x,y+h,z,r,g,b);tri(x+w/2,y,z-d/2,x-w/2,y,z-d/2,x,y+h,z,r*.75f,g*.75f,b*.75f);
tri(x-w/2,y,z-d/2,x-w/2,y,z+d/2,x,y+h,z,r*.85f,g*.85f,b*.85f);tri(x+w/2,y,z+d/2,x+w/2,y,z-d/2,x,y+h,z,r*.65f,g*.65f,b*.65f);}
static void bayang(float x,float z,float w,float dx,float dz){
 tri(x-w,.004f,z,x+w,.004f,z,x+dx+w,.004f,z+dz,.52f,.33f,.19f);tri(x-w,.004f,z,x+dx+w,.004f,z+dz,x+dx-w,.004f,z+dz,.52f,.33f,.19f);}
static void gubuk(float x,float z,float s){
bx(x,z,4*s,3*s,0,1.8*s,.72f,.58f,.38f);bx(x,z+1.51f*s,1*s,0.05f,0,1.3*s,.35f,.22f,.12f);
bx(x-1.2f*s,z+1.51f*s,.7f*s,.05f,.9f*s,1.5f*s,.25f,.3f,.35f);bx(x+1.2f*s,z+1.51f*s,.7f*s,.05f,.9f*s,1.5f*s,.25f,.3f,.35f);
roof(x,z,5*s,4*s,1.8f*s,1.4f*s,.55f,.42f,.22f);}
static void pisang(float x,float z,float s){
bx(x,z,.25f*s,.25f*s,0,2.6f*s,.45f,.6f,.3f);
for(int i=0;i<7;i++){float a=i*0.9f;float dx=cosf(a)*1.6f*s,dz=sinf(a)*1.6f*s;
tri(x,2.6f*s,z,x+dx,3.1f*s,z+dz,x+dx*1.2f,2.2f*s,z+dz*1.2f,.2f,.65f,.25f);}}
static void bambu(float x,float z){
for(int i=0;i<7;i++){float dx=(i%3-1)*.5f,dz=(i/3)*.5f-.5f;float h=4.5f+(i%3);
bx(x+dx,z+dz,.14f,.14f,0,h,.55f,.7f,.35f);
tri(x+dx,h,z+dz,x+dx-.8f,h-.7f,z+dz,x+dx+.8f,h-.7f,z+dz,.25f,.6f,.25f);}}
static void orang_lama(float x,float z,float r,float g,float b,int duduk){
float y=duduk?0.45f:0;bx(x-.13f,z,.18f,.18f,0,y+.45f,.2f,.2f,.35f);bx(x+.13f,z,.18f,.18f,0,y+.45f,.2f,.2f,.35f);
bx(x,z,.5f,.3f,y+.45f,y+1.05f,r,g,b);bx(x,z,.34f,.34f,y+1.05f,y+1.42f,.85f,.62f,.45f);
bx(x,z,.36f,.36f,y+1.32f,y+1.45f,.1f,.08f,.06f);
quad(x-.45f,z-.2f,x+.7f,z+.45f,0.012f,.45f,.33f,.2f);}
static void cyl(float x,float z,float rad,float y0,float y1,float r,float g,float b){
for(int i=0;i<10;i++){float a1=i*.6283f,a2=(i+1)*.6283f;
float x1=x+cosf(a1)*rad,z1=z+sinf(a1)*rad,x2=x+cosf(a2)*rad,z2=z+sinf(a2)*rad;
float s=.82f+.18f*cosf(a1);
tri(x1,y0,z1,x2,y0,z2,x2,y1,z2,r*s,g*s,b*s);tri(x1,y0,z1,x2,y1,z2,x1,y1,z1,r*s,g*s,b*s);
tri(x,y1,z,x1,y1,z1,x2,y1,z2,r,g,b);}}
static void bola(float x,float y,float z,float rad,float r,float g,float b){
for(int i=0;i<10;i++){float a1=i*.6283f,a2=(i+1)*.6283f;
for(int j=0;j<6;j++){float t1=-1.57f+j*.523f,t2=t1+.523f;
float s=.8f+.2f*cosf(a1);
tri(x+cosf(a1)*cosf(t1)*rad,y+sinf(t1)*rad,z+sinf(a1)*cosf(t1)*rad,
x+cosf(a2)*cosf(t1)*rad,y+sinf(t1)*rad,z+sinf(a2)*cosf(t1)*rad,
x+cosf(a2)*cosf(t2)*rad,y+sinf(t2)*rad,z+sinf(a2)*cosf(t2)*rad,r*s,g*s,b*s);
tri(x+cosf(a1)*cosf(t1)*rad,y+sinf(t1)*rad,z+sinf(a1)*cosf(t1)*rad,
x+cosf(a2)*cosf(t2)*rad,y+sinf(t2)*rad,z+sinf(a2)*cosf(t2)*rad,
x+cosf(a1)*cosf(t2)*rad,y+sinf(t2)*rad,z+sinf(a1)*cosf(t2)*rad,r*s,g*s,b*s);}}}
static void orang2(float x,float z,float r,float g,float b,int duduk){
float y=duduk?.35f:0;
cyl(x-.13f,z,.09f,0,y+.5f,.85f,.62f,.45f);cyl(x+.13f,z,.09f,0,y+.5f,.85f,.62f,.45f);
cyl(x-.13f,z,.11f,y+.42f,y+.62f,.15f,.15f,.3f);cyl(x+.13f,z,.11f,y+.42f,y+.62f,.15f,.15f,.3f);
cyl(x,z,.27f,y+.58f,y+1.12f,r,g,b);
cyl(x-.34f,z,.08f,y+.62f,y+1.05f,r,g,b);cyl(x+.34f,z,.08f,y+.62f,y+1.05f,r,g,b);
bola(x,y+1.32f,z,.21f,.88f,.65f,.47f);
bola(x,y+1.40f,z-.03f,.215f,.1f,.08f,.06f);
bayang(x,z,.17f,1.3f,.6f);}
static void jemuran(float x,float z){
bx(x-2,z,.08f,.08f,0,1.8f,.4f,.3f,.2f);bx(x+2,z,.08f,.08f,0,1.8f,.4f,.3f,.2f);
bx(x,z,4,.03f,1.75f,1.8f,.9f,.9f,.9f);
float c[5][3]={{.9f,.3f,.3f},{.3f,.5f,.9f},{.95f,.85f,.3f},{.4f,.8f,.4f},{.9f,.5f,.8f}};
for(int i=0;i<5;i++)bx(x-1.6f+i*.8f,z,.6f,.04f,1.0f,1.75f,c[i][0],c[i][1],c[i][2]);}
static void bendera(float x,float z){
bx(x-3,z,.07f,.07f,0,2.4f,.4f,.3f,.2f);bx(x+3,z,.07f,.07f,0,2.4f,.4f,.3f,.2f);
for(int i=0;i<12;i++){float px=x-3+i*.5f;float py=2.35f-fabsf(i-5.5f)*-.06f;
float c[4][3]={{.9f,.25f,.25f},{.95f,.8f,.2f},{.25f,.6f,.9f},{.35f,.8f,.35f}};
tri(px,py,z,px+.45f,py,z,px+.22f,py-.55f,z,c[i%4][0],c[i%4][1],c[i%4][2]);}}
static void gawang(float x){
bx(x,-3,.12f,.12f,0,2,.95f,.95f,.95f);bx(x,3,.12f,.12f,0,2,.95f,.95f,.95f);
bx(x,0,.12f,6.1f,1.9f,2.02f,.95f,.95f,.95f);
float d=x<0?-1.2f:1.2f;
for(int i=0;i<=6;i++)bx(x+d*i/6,-3,.03f,.03f,0,2-i*.22f,.85f,.85f,.85f);
for(int i=0;i<=6;i++)bx(x+d*i/6,3,.03f,.03f,0,2-i*.22f,.85f,.85f,.85f);
for(int i=0;i<=12;i++)bx(x+d,-3+i*.5f,.03f,.03f,0,.68f,.85f,.85f,.85f);
for(int i=1;i<=3;i++)bx(x+d,0,.03f,6.0f,i*.22f,i*.22f+.03f,.85f,.85f,.85f);
for(int i=0;i<=12;i++){float z=-3+i*.5f;tri(x,1.95f,z-.02f,x,1.95f,z+.02f,x+d,.68f,z,.85f,.85f,.85f);}}
static void pohon(float x,float z,float s){
 bx(x,z,.3f*s,.3f*s,0,2.2f*s,.38f,.26f,.15f);
 bola(x,2.8f*s,z,1.5f*s,.16f,.42f,.14f);
 bola(x+.9f*s,2.4f*s,z+.5f*s,1.0f*s,.24f,.54f,.17f);
 bola(x-.8f*s,3.3f*s,z+.3f*s,1.0f*s,.30f,.60f,.19f);}
static float plx=-3,plz=3,fx=1,fz=0,blx=0,blz=0,vx=0,vz=0,camx=0,camz=0,jeda=0;
static int joyId=-1,tendang=0;static float ox=0,oy=0,jx=0,jy=0;
static int32_t on_input(android_app*,AInputEvent* e){
 if(AInputEvent_getType(e)!=AINPUT_EVENT_TYPE_MOTION)return 0;
 int act=AMotionEvent_getAction(e),m=act&AMOTION_EVENT_ACTION_MASK;
 int idx=(act&AMOTION_EVENT_ACTION_POINTER_INDEX_MASK)>>AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;
 if(m==AMOTION_EVENT_ACTION_DOWN||m==AMOTION_EVENT_ACTION_POINTER_DOWN){
  float x=AMotionEvent_getX(e,idx),y=AMotionEvent_getY(e,idx);
  if(x<W*0.5f){if(joyId<0){joyId=AMotionEvent_getPointerId(e,idx);ox=x;oy=y;jx=jy=0;}}else tendang=1;}
 else if(m==AMOTION_EVENT_ACTION_MOVE){
  for(int i=0;i<(int)AMotionEvent_getPointerCount(e);i++)if(AMotionEvent_getPointerId(e,i)==joyId){
   float r=H*0.14f;jx=(AMotionEvent_getX(e,i)-ox)/r;jy=(AMotionEvent_getY(e,i)-oy)/r;
   float l=sqrtf(jx*jx+jy*jy);if(l>1){jx/=l;jy/=l;}}}
 else if(m==AMOTION_EVENT_ACTION_UP||m==AMOTION_EVENT_ACTION_CANCEL){joyId=-1;jx=jy=0;}
 else if(m==AMOTION_EVENT_ACTION_POINTER_UP&&AMotionEvent_getPointerId(e,idx)==joyId){joyId=-1;jx=jy=0;}
 return 1;}
static float batas(float v,float a,float b){return v<a?a:v>b?b:v;}
static void update(){
 static double lalu=0;timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);
 double kini=ts.tv_sec+ts.tv_nsec*1e-9;float dt=lalu>0?(float)(kini-lalu):0;lalu=kini;if(dt>0.05f)dt=0.05f;
 float l=sqrtf(jx*jx+jy*jy);if(l>0.15f){fx=jx/l;fz=jy/l;plx=batas(plx+jx*9*dt,-35,35);plz=batas(plz+jy*9*dt,-13.5f,13.5f);}
 jeda-=dt;float dx=blx-plx,dz=blz-plz,d=sqrtf(dx*dx+dz*dz);
 if(tendang){if(d<1.8f){vx=fx*24;vz=fz*24;jeda=0.35f;}tendang=0;}
 if(jeda<=0&&d<0.9f&&l>0.15f){vx=(plx+fx*1.0f-blx)*6+jx*9;vz=(plz+fz*1.0f-blz)*6+jy*9;}
 blx+=vx*dt;blz+=vz*dt;float g=1.0f-1.6f*dt;vx*=g;vz*=g;
 if(fabsf(blz)>12.8f){blz=batas(blz,-12.8f,12.8f);vz=-vz*0.6f;}
 if(fabsf(blx)>33.8f){if(fabsf(blz)<3){if(fabsf(blx)>35.0f){blx=blz=vx=vz=0;plx=-3;plz=0;fx=1;fz=0;}}
  else{blx=batas(blx,-33.8f,33.8f);vx=-vx*0.6f;}}
 float k=batas(dt*4,0,1);camx+=(batas(blx,-20,20)-camx)*k;camz+=(blz*0.4f-camz)*k;}
static void lingkar(float cx,float cy,float r0,float r1,float c){
 float a=(float)H/W;for(int i=0;i<24;i++){float p=i*6.2831f/24,q=(i+1)*6.2831f/24;
 float x1=cosf(p),y1=sinf(p),x2=cosf(q),y2=sinf(q);
 tri(cx+x1*r0*a,cy+y1*r0,0,cx+x1*r1*a,cy+y1*r1,0,cx+x2*r1*a,cy+y2*r1,0,c,c,c*.9f);
 tri(cx+x1*r0*a,cy+y1*r0,0,cx+x2*r1*a,cy+y2*r1,0,cx+x2*r0*a,cy+y2*r0,0,c,c,c*.9f);}}
static void scene(){
for(int i=0;i<24;i++)pohon(-46+i*4.0f,-24.0f-(i%3)*2.2f,1.1f+(i%4)*.15f);
for(int i=0;i<10;i++){float z=-20+i*4.2f;pohon(-38.0f-(i%3)*2,z,1.0f+(i%3)*.2f);pohon(38.0f+(i%3)*2,z,1.0f+(i%2)*.3f);pohon(-45.0f,z+2,1.3f);pohon(45.0f,z+2,1.3f);}
gubuk(-16,-19,1);gubuk(-6,-20,1.15f);gubuk(5,-19,1);gubuk(15,-20,1.1f);gubuk(-25,-17,.9f);gubuk(25,-17,.9f);
pisang(-21,-16,1.7f);pisang(-11,-17,1.9f);pisang(0,-17,1.7f);pisang(10,-16,1.9f);pisang(20,-16,1.7f);
pisang(-37,-8,1);pisang(37,-8,1);pisang(-37,9,1);pisang(37,9,1);
bambu(-35,-15);bambu(35,-15);bambu(-13,-18);bambu(13,-18);bambu(-38,2);bambu(38,2);
jemuran(-9,-16.5f);jemuran(9,-16.5f);bendera(-18,-15.5f);bendera(0,-15.5f);bendera(18,-15.5f);
gawang(-34);gawang(34);
for(int i=0;i<18;i++){float x=-20+i*2.35f;float c[5][3]={{.9f,.3f,.3f},{.3f,.5f,.9f},{.95f,.85f,.3f},{.4f,.8f,.4f},{.95f,.95f,.95f}};
orang2(x,-15.2f-(i%2)*.7f,c[i%5][0],c[i%5][1],c[i%5][2],1);}
for(int i=0;i<10;i++){float c[5][3]={{.9f,.3f,.3f},{.3f,.5f,.9f},{.95f,.85f,.3f},{.4f,.8f,.4f},{.95f,.95f,.95f}};
orang2(-36.0f,-10+i*2.1f,c[i%5][0],c[i%5][1],c[i%5][2],1);
orang2(36.0f,-10+i*2.1f,c[(i+2)%5][0],c[(i+2)%5][1],c[(i+2)%5][2],1);}
orang2(-20,0,.2f,.6f,.9f,0);orang2(-8,-4,.95f,.8f,.15f,0);orang2(plx,plz,.95f,.8f,.15f,0);
orang2(4,-3,.95f,.8f,.15f,0);orang2(10,4,.95f,.8f,.15f,0);orang2(-1,-1,.55f,.3f,.85f,0);
orang2(6,1,.55f,.3f,.85f,0);orang2(12,-4,.55f,.3f,.85f,0);orang2(18,2,.55f,.3f,.85f,0);orang2(20,0,.9f,.4f,.2f,0);
bola(blx,.25f,blz,.25f,.94f,.94f,.94f);
for(int i=0;i<20;i++){float a=i*.31416f,b=(i+1)*.31416f;
tri(plx+cosf(a)*.6f,.02f,plz+sinf(a)*.6f,plx+cosf(a)*.8f,.02f,plz+sinf(a)*.8f,plx+cosf(b)*.8f,.02f,plz+sinf(b)*.8f,.94f,.85f,.1f);}}
static void draw(){eglQuerySurface(disp,surf,EGL_WIDTH,&W);eglQuerySurface(disp,surf,EGL_HEIGHT,&H);glViewport(0,0,W,H);
 glClearColor(0.25f,0.45f,0.18f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 glEnable(GL_DEPTH_TEST);V.clear();
 quad(-60,-40,60,32,-0.05f,0.30f,0.58f,0.18f);
 quad(-34,-13,34,13,0,0.82f,0.50f,0.25f);
 float w=0.15f;for(int s=-1;s<=1;s+=2){float a=s*34.0f,b=s*29.5f;quad(fminf(a,b),-4.5f,fmaxf(a,b),-4.5f+w,0.01f,1,1,1);quad(fminf(a,b),4.5f-w,fmaxf(a,b),4.5f,0.01f,1,1,1);quad(b-w/2,-4.5f,b+w/2,4.5f,0.01f,1,1,1);}
 quad(-34,-13,34,-13+w,0.01f,1,1,1);quad(-34,13-w,34,13,0.01f,1,1,1);
 quad(-34,-13,-34+w,13,0.01f,1,1,1);quad(34-w,-13,34,13,0.01f,1,1,1);
 quad(-w/2,-13,w/2,13,0.01f,1,1,1);
 quad(-34,-7.5f,-24,-7.5f+w,0.01f,1,1,1);quad(-34,7.5f-w,-24,7.5f,0.01f,1,1,1);quad(-24-w/2,-7.5f,-24+w/2,7.5f,0.01f,1,1,1);quad(24,7.5f-w,34,7.5f,0.01f,1,1,1);quad(24,-7.5f,34,-7.5f+w,0.01f,1,1,1);quad(24-w/2,-7.5f,24+w/2,7.5f,0.01f,1,1,1);for(int i=0;i<40;i++){float a1=i*6.2831f/40,a2=(i+1)*6.2831f/40;
  tri(cosf(a1)*7.5f,0.01f,sinf(a1)*7.5f,cosf(a2)*7.5f,0.01f,sinf(a2)*7.5f,cosf(a2)*7.8f,0.01f,sinf(a2)*7.8f,1,1,1);
  tri(cosf(a1)*7.5f,0.01f,sinf(a1)*7.5f,cosf(a2)*7.8f,0.01f,sinf(a2)*7.8f,cosf(a1)*7.8f,0.01f,sinf(a1)*7.8f,1,1,1);}
 update();scene();glUseProgram(prog);

 M m=mul(persp(0.55f,(float)W/H,3.0f,150),look(camx*0.75f,16,27+camz,camx,0,-1+camz));
 glUniformMatrix4fv(uMVP,1,GL_FALSE,m.a);
 glEnableVertexAttribArray(aPos);glEnableVertexAttribArray(aCol);
 glVertexAttribPointer(aPos,3,GL_FLOAT,GL_FALSE,24,V.data());
 glVertexAttribPointer(aCol,3,GL_FLOAT,GL_FALSE,24,V.data()+3);
 glDrawArrays(GL_TRIANGLES,0,V.size()/6);
 V.clear();glDisable(GL_DEPTH_TEST);
 float cx=joyId<0?-0.75f:ox/W*2-1,cy=joyId<0?-0.55f:1-oy/H*2;
 lingkar(cx,cy,.27f,.29f,.9f);lingkar(cx+jx*.28f*H/W,cy-jy*.28f,0,.11f,.9f);
 lingkar(0.78f,-0.55f,0,.15f,.85f);
 M I={};I.a[0]=I.a[5]=I.a[10]=I.a[15]=1;glUniformMatrix4fv(uMVP,1,GL_FALSE,I.a);
 glVertexAttribPointer(aPos,3,GL_FLOAT,GL_FALSE,24,V.data());
 glVertexAttribPointer(aCol,3,GL_FLOAT,GL_FALSE,24,V.data()+3);
 glDrawArrays(GL_TRIANGLES,0,V.size()/6);
}
