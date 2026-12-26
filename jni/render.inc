#include <vector>
#include <cmath>
static GLuint prog=0; static GLint aPos,aCol,uMVP;
static const char* VS="attribute vec3 p;attribute vec3 c;varying vec3 v;varying vec3 wp;uniform mat4 m;void main(){v=c;wp=p;gl_Position=m*vec4(p,1.0);}";
static const char* FS="precision mediump float;varying vec3 v;varying vec3 wp;float h(vec2 q){return fract(sin(dot(q,vec2(12.9898,78.233)))*43758.5453);}void main(){vec3 c=v;float n=h(floor(wp.xz*6.0))*0.16+h(floor(wp.xz*1.5))*0.12+h(floor(wp.xz*0.35))*0.10;c*=0.82+n;
float sp=h(floor(wp.xz*14.0));
if(wp.y<0.02&&abs(wp.x)<22.0&&abs(wp.z)<14.0&&v.r>0.6&&v.g<0.7&&sp>0.86)c=mix(c,vec3(0.30,0.52,0.20),0.75);
if(wp.y<0.02&&v.g>v.r&&sp>0.90)c=mix(c,vec3(0.55,0.42,0.25),0.6);
if(v.r>0.95&&v.g>0.95)c*=0.92+sp*0.08;
gl_FragColor=vec4(c,1.0);}";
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
static void orang2(float x,float z,float r,float g,float b,int duduk){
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
quad(x-.45f,z-.2f,x+.7f,z+.45f,0.012f,.45f,.33f,.2f);}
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
for(int i=0;i<=6;i++)bx(x+d*i/6,3,.03f,.03f,0,2-i*.22f,.85f,.85f,.85f);}
static void scene(){
gubuk(-16,-19,1);gubuk(-6,-20,1.15f);gubuk(5,-19,1);gubuk(15,-20,1.1f);gubuk(-25,-17,.9f);gubuk(25,-17,.9f);
pisang(-21,-16,1);pisang(-11,-17,1.2f);pisang(0,-17,1);pisang(10,-16,1.2f);pisang(20,-16,1);
pisang(-26,-6,1);pisang(26,-6,1);pisang(-26,8,1);pisang(26,8,1);
bambu(-24,-14);bambu(24,-14);bambu(-13,-18);bambu(13,-18);bambu(-27,2);bambu(27,2);
jemuran(-9,-16.5f);jemuran(9,-16.5f);bendera(-18,-15.5f);bendera(0,-15.5f);bendera(18,-15.5f);
gawang(-22);gawang(22);
for(int i=0;i<18;i++){float x=-20+i*2.35f;float c[5][3]={{.9f,.3f,.3f},{.3f,.5f,.9f},{.95f,.85f,.3f},{.4f,.8f,.4f},{.95f,.95f,.95f}};
orang2(x,-15.2f-(i%2)*.7f,c[i%5][0],c[i%5][1],c[i%5][2],1);}
for(int i=0;i<10;i++){float c[5][3]={{.9f,.3f,.3f},{.3f,.5f,.9f},{.95f,.85f,.3f},{.4f,.8f,.4f},{.95f,.95f,.95f}};
orang2(-24.5f,-10+i*2.1f,c[i%5][0],c[i%5][1],c[i%5][2],1);
orang2(24.5f,-10+i*2.1f,c[(i+2)%5][0],c[(i+2)%5][1],c[(i+2)%5][2],1);}
orang2(-20,0,.2f,.6f,.9f,0);orang2(-8,-4,.95f,.8f,.15f,0);orang2(-3,3,.95f,.8f,.15f,0);
orang2(4,-3,.95f,.8f,.15f,0);orang2(10,4,.95f,.8f,.15f,0);orang2(-1,-1,.55f,.3f,.85f,0);
orang2(6,1,.55f,.3f,.85f,0);orang2(12,-4,.55f,.3f,.85f,0);orang2(18,2,.55f,.3f,.85f,0);orang2(20,0,.9f,.4f,.2f,0);
bx(0,0,.32f,.32f,0,.32f,.95f,.95f,.95f);}
static void draw(){eglQuerySurface(disp,surf,EGL_WIDTH,&W);eglQuerySurface(disp,surf,EGL_HEIGHT,&H);glViewport(0,0,W,H);
 glClearColor(0.55f,0.75f,0.85f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 glEnable(GL_DEPTH_TEST);V.clear();
 quad(-45,-32,45,32,-0.05f,0.25f,0.55f,0.20f);
 quad(-22,-14,22,14,0,0.76f,0.55f,0.33f);for(int i=0;i<140;i++){float x=-21+42*fabsf(sinf(i*12.9898f));float z=-13+26*fabsf(sinf(i*78.233f));float w=0.4f+0.9f*fabsf(sinf(i*3.7f));quad(x,z,x+w,z+w*0.35f,0.005f,0.42f,0.62f,0.25f);}
 float w=0.15f;
 quad(-22,-14,22,-14+w,0.01f,1,1,1);quad(-22,14-w,22,14,0.01f,1,1,1);
 quad(-22,-14,-22+w,14,0.01f,1,1,1);quad(22-w,-14,22,14,0.01f,1,1,1);
 quad(-w/2,-14,w/2,14,0.01f,1,1,1);
 quad(-22,-7,-17,-7+w,0.01f,1,1,1);quad(-22,7-w,-17,7,0.01f,1,1,1);quad(-17-w/2,-7,-17+w/2,7,0.01f,1,1,1);quad(17,7-w,22,7,0.01f,1,1,1);quad(17,-7,22,-7+w,0.01f,1,1,1);quad(17-w/2,-7,17+w/2,7,0.01f,1,1,1);for(int i=0;i<40;i++){float a1=i*6.2831f/40,a2=(i+1)*6.2831f/40;
  tri(cosf(a1)*4.4f,0.01f,sinf(a1)*4.4f,cosf(a2)*4.4f,0.01f,sinf(a2)*4.4f,cosf(a2)*4.7f,0.01f,sinf(a2)*4.7f,1,1,1);
  tri(cosf(a1)*4.4f,0.01f,sinf(a1)*4.4f,cosf(a2)*4.7f,0.01f,sinf(a2)*4.7f,cosf(a1)*4.7f,0.01f,sinf(a1)*4.7f,1,1,1);}
 scene();glUseProgram(prog);
 M m=mul(persp(0.96f,(float)W/H,0.1f,200),look(0,13,26,0,0,-2));
 glUniformMatrix4fv(uMVP,1,GL_FALSE,m.a);
 glEnableVertexAttribArray(aPos);glEnableVertexAttribArray(aCol);
 glVertexAttribPointer(aPos,3,GL_FLOAT,GL_FALSE,24,V.data());
 glVertexAttribPointer(aCol,3,GL_FLOAT,GL_FALSE,24,V.data()+3);
 glDrawArrays(GL_TRIANGLES,0,V.size()/6);
}
