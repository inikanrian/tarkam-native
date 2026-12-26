#include <vector>
#include <cmath>
#include <ctime>
#include <cstdlib>
static GLuint prog=0; static GLint aPos,aCol,uMVP,uDunia; static GLuint vboTetap=0; static GLsizei nTetap=0;
static const char* VS="attribute vec3 p;attribute vec3 c;varying vec3 v;varying vec3 wp;uniform mat4 m;void main(){v=c;wp=p;gl_Position=m*vec4(p,1.0);}";
static const char* FS=
"precision highp float;varying vec3 v;varying vec3 wp;"
"float h(vec2 q){vec3 p=fract(vec3(q.xyx)*0.1031);p+=dot(p,p.yzx+33.33);return fract((p.x+p.y)*p.z);}"
"float nz(vec2 q){vec2 i=floor(q),f=fract(q);f=f*f*(3.0-2.0*f);return mix(mix(h(i),h(i+vec2(1.0,0.0)),f.x),mix(h(i+vec2(0.0,1.0)),h(i+vec2(1.0,1.0)),f.x),f.y);}"
"uniform float dunia;"
"float fb(vec2 q){return nz(q)*0.5+nz(q*2.1)*0.28+nz(q*4.3)*0.14+nz(q*8.7)*0.08;}"
"void main(){vec3 c=v;"
"if(dunia>0.5){"
"vec2 q=wp.xz+vec2(wp.y*0.7,wp.y*0.3);"
"float a=fb(wp.xz*0.35),b=fb(wp.xz*1.6),d=fb(wp.xz*6.0),e=h(floor(wp.xz*28.0)+floor(wp.y*28.0));"
"if(wp.y<0.02&&v.r>0.5&&v.g<0.68&&v.b<0.45){"
"c*=0.68+a*0.34+b*0.22+d*0.16+e*0.10;"
"float batu=step(0.93,h(floor(wp.xz*9.0)));c=mix(c,vec3(0.62,0.55,0.45),batu*0.5);"
"float tepi=smoothstep(7.0,13.0,abs(wp.z))*0.16+smoothstep(26.0,34.0,abs(wp.x))*0.10;"
"float g=smoothstep(0.60,0.68,a*0.55+b*0.32+d*0.13+tepi);"
"c=mix(c,vec3(0.26,0.46,0.14)*(0.65+d*0.55+e*0.25),g);}"
"else if(v.g>v.r&&v.g>v.b){c*=0.62+fb(q*2.2)*0.55+d*0.25+e*0.18;"
"c=mix(c,vec3(0.45,0.66,0.20),smoothstep(0.62,0.85,fb(q*3.1))*0.45);}"
"else if(v.r>0.6&&v.g<0.45&&v.b<0.3&&wp.y>1.0){"
"float genteng=0.78+0.22*sin(wp.z*14.0+sin(wp.x*2.0));c*=genteng*(0.85+b*0.3);}"
"else if(v.r>0.8&&v.g>0.75&&v.b>0.65&&wp.y>0.1){c*=0.88+fb(q*3.0)*0.18;}"
"else if(v.r>0.95&&v.g>0.95&&wp.y<0.05){c=mix(c,vec3(0.85,0.62,0.40),smoothstep(0.5,0.85,b)*0.65);}"
"else{c*=0.90+fb(q*4.0)*0.16+e*0.05;}"
"c*=vec3(1.07,1.01,0.91);}"
"gl_FragColor=vec4(c,1.0);}";
static GLuint sh(GLenum t,const char*src){GLuint x=glCreateShader(t);glShaderSource(x,1,&src,0);glCompileShader(x);return x;}
static void init_shader(){prog=glCreateProgram();glAttachShader(prog,sh(GL_VERTEX_SHADER,VS));glAttachShader(prog,sh(GL_FRAGMENT_SHADER,FS));glLinkProgram(prog);aPos=glGetAttribLocation(prog,"p");aCol=glGetAttribLocation(prog,"c");uMVP=glGetUniformLocation(prog,"m");uDunia=glGetUniformLocation(prog,"dunia");vboTetap=0;}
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
 float cx=x+dx*.3f,cz=z+dz*.3f;for(int i=0;i<10;i++){float a=i*.6283f,b=a+.6283f;
 tri(cx,.004f,cz,cx+cosf(a)*(w+.6f),.004f,cz+sinf(a)*(w+.15f)+cosf(a)*.25f,cx+cosf(b)*(w+.6f),.004f,cz+sinf(b)*(w+.15f)+cosf(b)*.25f,.55f,.34f,.19f);}}
static void cyl(float,float,float,float,float,float,float,float);
static void gubuk(float x,float z,float s){
bx(x,z,4.4f*s,3*s,0,2.0f*s,.88f,.86f,.80f);bx(x,z+1.51f*s,.9f*s,0.05f,0,1.45f*s,.35f,.22f,.12f);
bx(x-1.35f*s,z+1.51f*s,.75f*s,.05f,.95f*s,1.6f*s,.20f,.28f,.34f);
bx(x+1.35f*s,z+1.51f*s,.75f*s,.05f,.95f*s,1.6f*s,.20f,.28f,.34f);
roof(x,z,5.4f*s,4.2f*s,2.0f*s,1.5f*s,.78f,.30f,.16f);}
static void pisang(float x,float z,float s){
cyl(x,z,.14f*s,0,2.6f*s,.45f,.6f,.3f);
for(int i=0;i<7;i++){float a=i*0.9f;float dx=cosf(a)*1.6f*s,dz=sinf(a)*1.6f*s;
tri(x,2.6f*s,z,x+dx,3.1f*s,z+dz,x+dx*1.2f,2.2f*s,z+dz*1.2f,.2f,.65f,.25f);}}
static void bambu(float x,float z){
for(int i=0;i<7;i++){float dx=(i%3-1)*.5f,dz=(i/3)*.5f-.5f;float h=4.5f+(i%3);
cyl(x+dx,z+dz,.07f,0,h,.55f,.7f,.35f);
tri(x+dx,h,z+dz,x+dx-.8f,h-.7f,z+dz,x+dx+.8f,h-.7f,z+dz,.25f,.6f,.25f);}}
static void orang_lama(float x,float z,float r,float g,float b,int duduk){
float y=duduk?0.45f:0;bx(x-.13f,z,.18f,.18f,0,y+.45f,.2f,.2f,.35f);bx(x+.13f,z,.18f,.18f,0,y+.45f,.2f,.2f,.35f);
bx(x,z,.5f,.3f,y+.45f,y+1.05f,r,g,b);bx(x,z,.34f,.34f,y+1.05f,y+1.42f,.85f,.62f,.45f);
bx(x,z,.36f,.36f,y+1.32f,y+1.45f,.1f,.08f,.06f);
quad(x-.45f,z-.2f,x+.7f,z+.45f,0.012f,.45f,.33f,.2f);}
static void cyl(float x,float z,float rad,float y0,float y1,float r,float g,float b){
for(int i=0;i<16;i++){float a1=i*.3927f,a2=(i+1)*.3927f;
float x1=x+cosf(a1)*rad,z1=z+sinf(a1)*rad,x2=x+cosf(a2)*rad,z2=z+sinf(a2)*rad;
float s=.82f+.18f*cosf(a1);
tri(x1,y0,z1,x2,y0,z2,x2,y1,z2,r*s,g*s,b*s);tri(x1,y0,z1,x2,y1,z2,x1,y1,z1,r*s,g*s,b*s);
tri(x,y1,z,x1,y1,z1,x2,y1,z2,r,g,b);}}
static void vt(float x,float y,float z,float r,float g,float b,float t){
 V.push_back(x);V.push_back(y);V.push_back(z);V.push_back(r*t);V.push_back(g*t);V.push_back(b*t);}
static void bola(float x,float y,float z,float rad,float r,float g,float b){
 int ns=rad>=0.25f?16:10,nt=rad>=0.25f?10:6;float da=6.2832f/ns,dt=3.1416f/nt;
 for(int i=0;i<ns;i++)for(int j=0;j<nt;j++){
  static const int U[6]={0,1,1,0,1,0},W_[6]={0,0,1,0,1,1};
  for(int k=0;k<6;k++){float a=(i+U[k])*da,t=-1.5708f+(j+W_[k])*dt;
   float nx=cosf(a)*cosf(t),ny=sinf(t),nz=sinf(a)*cosf(t);
   vt(x+nx*rad,y+ny*rad,z+nz*rad,r,g,b,.82f+.2f*ny+.08f*nz);}}}
static void tungkai(float x0,float y0,float z0,float x1,float y1,float z1,float rad,float r,float g,float b){
 float dx=x1-x0,dy=y1-y0,dz=z1-z0,l=sqrtf(dx*dx+dy*dy+dz*dz)+1e-5f;dx/=l;dy/=l;dz/=l;
 float ux=dz,uy=0,uz=-dx,n=sqrtf(ux*ux+uz*uz);if(n<0.05f){ux=1;uz=0;n=1;}ux/=n;uz/=n;
 float wx=dy*uz-dz*uy,wy=dz*ux-dx*uz,wz=dx*uy-dy*ux;
 for(int i=0;i<6;i++){static const int U[6]={0,1,1,0,1,0},E[6]={0,0,1,0,1,1};
  for(int k=0;k<6;k++){float a=(i+U[k])*1.0472f,c=cosf(a),q=sinf(a);
   float nx=ux*c+wx*q,ny=uy*c+wy*q,nz=uz*c+wz*q;
   vt((E[k]?x1:x0)+nx*rad,(E[k]?y1:y0)+ny*rad,(E[k]?z1:z0)+nz*rad,r,g,b,.82f+.18f*ny+.1f*nz);}}}
static void orang2(float x,float z,float r,float g,float b,int tonton){
 float fx=0,fz=1;if(fabsf(x)>30){fx=x<0?1:-1;fz=0;}
 int duduk=tonton&&((int)(fabsf(x*3+z*7)))%3!=0;
 float h=duduk?.62f:.95f;
 if(duduk)bx(x,z,fz!=0?1.1f:.5f,fz!=0?.5f:1.1f,.45f,.58f,.45f,.30f,.16f);
 for(int s=-1;s<=1;s+=2){float px=x-fz*s*.17f,pz=z+fx*s*.17f;
  float kx=px+fx*(duduk?.55f:.03f),kz=pz+fz*(duduk?.55f:.03f),ky=duduk?.66f:.52f;
  tungkai(px,h,pz,kx,ky,kz,.13f,.12f,.14f,.28f);
  tungkai(kx,ky,kz,kx,.08f,kz,.095f,.80f,.56f,.40f);
  bola(kx+fx*.08f,.08f,kz+fz*.08f,.12f,.2f,.2f,.22f);
  float ax=x-fz*s*.42f,az=z+fx*s*.42f;
  tungkai(ax,h+.68f,az,ax+fx*.12f,h+.25f,az+fz*.12f,.09f,r,g,b);
  bola(ax+fx*.14f,h+.18f,az+fz*.14f,.09f,.80f,.56f,.40f);}
 tungkai(x,h,z,x,h+.78f,z,.31f,r,g,b);bola(x,h+.76f,z,.33f,r,g,b);
 bola(x,h+1.22f,z,.27f,.86f,.62f,.45f);bola(x-fx*.05f,h+1.32f,z-fz*.05f,.28f,.09f,.07f,.05f);}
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
 cyl(x,z,.16f*s,0,2.6f*s,.36f,.25f,.15f);cyl(x+.25f*s,z,.10f*s,1.6f*s,3.0f*s,.36f,.25f,.15f);
 for(int i=0;i<9;i++){float a=i*2.399f,r=(i%3)*.75f*s;
  bola(x+cosf(a)*r,(3.0f+(i%4)*.42f)*s,z+sinf(a)*r*.7f,(1.05f-(i%3)*.16f)*s,.15f+(i%4)*.05f,.40f+(i%4)*.07f,.13f+(i%3)*.03f);}
 for(int i=0;i<12;i++){float a=i*.5236f,b=a+.5236f;
  tri(x+.8f,-.03f,z+.8f,x+.8f+cosf(a)*2.4f*s,-.03f,z+.8f+sinf(a)*1.7f*s,x+.8f+cosf(b)*2.4f*s,-.03f,z+.8f+sinf(b)*1.7f*s,.16f,.34f,.10f);}}
static void warung(float x,float z){
 bx(x,z,5,2.5f,0,2.4f,.55f,.75f,.78f);bx(x,z+1.6f,5,.5f,0,.9f,.55f,.35f,.18f);roof(x,z,6,3.6f,2.4f,1.3f,.85f,.38f,.18f);
 for(int i=0;i<10;i++){float a=x-2.5f+i*.5f,c=i%2?.95f:.1f,g=i%2?.95f:.55f;
  tri(a,2.3f,z+1.3f,a+.5f,2.3f,z+1.3f,a+.5f,1.8f,z+2.4f,c,g,c*.9f);tri(a,2.3f,z+1.3f,a+.5f,1.8f,z+2.4f,a,1.8f,z+2.4f,c,g,c*.9f);}
 for(int i=0;i<8;i++)bola(x-2+i*.57f,1.05f,z+1.7f,.16f,i%3==0?.9f:.3f,i%3==1?.8f:.4f,.2f);}
static void rumput(){unsigned h=7;for(int i=0;i<900;i++){h=h*1103515245u+12345u;float x=((h>>8)%9000)*.01f-45;h=h*1103515245u+12345u;float z=((h>>8)%4600)*.01f-23;
 if(fabsf(x)<34.5f&&fabsf(z)<13.5f)continue;
 for(int k=-1;k<=1;k++)tri(x+k*.15f-.07f,-.04f,z,x+k*.15f+.07f,-.04f,z,x+k*.32f,.35f+(k?0:.15f),z,.28f,.52f+(i%3)*.06f,.14f);}}
struct P{float x,z,hx,hz,fx,fz,ph,cd;int tim,gk;float sx,sz,loncat,sisi,luncur,jatuh,tendang;};
static int cetak=0;
static P pm[12];static int aktif=4,pemilik=-1,skor[2]={0,0},siap=0;
static float blx=0,blz=0,vx=0,vz=0,camx=0,camz=0,sisa=180,pesta=0,pegang=0;
static int joyId=-1,lariId=-1,mauOper=0,mauTembak=0,mauTekel=0;static float bly=.32f;static float ox=0,oy=0,jx=0,jy=0;
static const float TB[4][2]={{0.72f,-0.68f},{0.58f,-0.34f},{0.40f,-0.84f},{0.88f,-0.40f}};
static float batas(float v,float a,float b){return v<a?a:v>b?b:v;}
static float jarak(float a,float b){return sqrtf(a*a+b*b);}
static void kickoff(){
 static const float F[6][2]={{-32.5f,0},{-20,-6},{-20,6},{-9,-8},{-2,0},{-9,8}};
 for(int i=0;i<12;i++){P&p=pm[i];int t=i/6,k=i%6;float s=t?-1.0f:1.0f;
  p.tim=t;p.gk=k==0;p.hx=F[k][0]*s;p.hz=F[k][1];p.x=p.hx+(t&&k==4?4:0);p.z=p.hz;p.fx=s;p.fz=0;p.ph=0;p.cd=0;p.sx=p.sz=0;p.loncat=p.luncur=p.jatuh=p.tendang=0;p.sisi=1;}
 blx=blz=vx=vz=0;pemilik=-1;aktif=4;}
static int32_t on_input(android_app*,AInputEvent* e){
 if(AInputEvent_getType(e)!=AINPUT_EVENT_TYPE_MOTION)return 0;
 int act=AMotionEvent_getAction(e),m=act&AMOTION_EVENT_ACTION_MASK;
 int idx=(act&AMOTION_EVENT_ACTION_POINTER_INDEX_MASK)>>AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;
 int id=AMotionEvent_getPointerId(e,idx);
 if(m==AMOTION_EVENT_ACTION_DOWN||m==AMOTION_EVENT_ACTION_POINTER_DOWN){
  float x=AMotionEvent_getX(e,idx),y=AMotionEvent_getY(e,idx);
  if(x<W*0.5f){if(joyId<0){joyId=id;ox=x;oy=y;jx=jy=0;}}
  else for(int b=0;b<4;b++){float dx=(x/W*2-1-TB[b][0])*W/H,dy=1-y/H*2-TB[b][1];
   if(jarak(dx,dy)<0.2f){if(b==0)mauTembak=1;else if(b==1)mauOper=1;else if(b==2)lariId=id;else mauTekel=1;}}}
 else if(m==AMOTION_EVENT_ACTION_MOVE){
  for(int i=0;i<(int)AMotionEvent_getPointerCount(e);i++)if(AMotionEvent_getPointerId(e,i)==joyId){
   float r=H*0.13f;jx=(AMotionEvent_getX(e,i)-ox)/r;jy=(AMotionEvent_getY(e,i)-oy)/r;
   float l=jarak(jx,jy);if(l>1){jx/=l;jy/=l;}}}
 else if(m==AMOTION_EVENT_ACTION_UP||m==AMOTION_EVENT_ACTION_CANCEL){joyId=lariId=-1;jx=jy=0;}
 else if(m==AMOTION_EVENT_ACTION_POINTER_UP){if(id==joyId){joyId=-1;jx=jy=0;}if(id==lariId)lariId=-1;}
 return 1;}
static void gerak(P&p,float dx,float dz,float laju,float dt){
 float l=jarak(dx,dz),tx=0,tz=0;
 if(l>0.15f){float v=laju*batas(l/1.2f,0.25f,1.0f);tx=dx/l*v;tz=dz/l*v;
  float k=batas(dt*12,0,1);p.fx+=(dx/l-p.fx)*k;p.fz+=(dz/l-p.fz)*k;
  float n=jarak(p.fx,p.fz);if(n<0.1f){p.fx=dx/l;p.fz=dz/l;}else{p.fx/=n;p.fz/=n;}}
 float k=batas(dt*8,0,1);p.sx+=(tx-p.sx)*k;p.sz+=(tz-p.sz)*k;
 p.x=batas(p.x+p.sx*dt,-35,35);p.z=batas(p.z+p.sz*dt,-13.2f,13.2f);
 p.ph+=(jarak(p.sx,p.sz)*1.7f+1.5f)*dt;}
static void lepas(int i,float tx,float tz,float laju){
 float dx=tx-blx,dz=tz-blz,l=jarak(dx,dz)+0.001f;vx=dx/l*laju;vz=dz/l*laju;
 pm[i].cd=0.45f;pm[i].tendang=.3f;if(pm[i].gk)for(int k=0;k<12;k++)if(pm[k].tim!=pm[i].tim)pm[k].cd=0.7f;pm[i].fx=dx/l;pm[i].fz=dz/l;pemilik=-1;}
// jarak lawan terdekat dari sebuah titik
static float lawan(int tim,float x,float z,float*ox_=0,float*oz_=0){float m=1e9f;
 for(int k=0;k<12;k++)if(pm[k].tim!=tim){float d=jarak(pm[k].x-x,pm[k].z-z);if(d<m){m=d;if(ox_){*ox_=pm[k].x;*oz_=pm[k].z;}}}return m;}
static void oper(int i){
 P&p=pm[i];int best=-1;float nilai=-1e9f;
 for(int k=p.tim*6+1;k<p.tim*6+6;k++){if(k==i)continue;
  float dx=pm[k].x-p.x,dz=pm[k].z-p.z,d=jarak(dx,dz)+0.001f;
  float n=(dx*p.fx+dz*p.fz)/d*(p.tim?6:20)-d*0.4f;
  if(p.tim)n-=dx*.5f;
  for(int j=1;j<4;j++)n+=batas(lawan(p.tim,p.x+dx*j/4,p.z+dz*j/4),0,3)*2;if(n>nilai){nilai=n;best=k;}}
 if(best<0)return;
 float d=jarak(pm[best].x-blx,pm[best].z-blz);lepas(i,pm[best].x,pm[best].z,batas(d*1.6f+6,10,30));
 if(p.tim==0)aktif=best;}
static int terdekat(int t,int kecuali){
 int b=-1;float m=1e9f;for(int k=t*6+1;k<t*6+6;k++){float d=jarak(pm[k].x-blx,pm[k].z-blz);
  if(k!=kecuali&&d<m){m=d;b=k;}}return b;}
static void seluncur(P&p){if(p.luncur<=0&&p.jatuh<=0&&p.cd<=0){p.luncur=.6f;p.sx=p.fx*14;p.sz=p.fz*14;}}
static bool khusus(int i,float dt){
 P&p=pm[i];
 if(p.jatuh>0){p.jatuh-=dt;p.sx=p.sz=0;return true;}
 if(p.loncat>0){p.loncat-=dt;p.z=batas(p.z+(p.loncat>.35f?p.sz:0)*dt,-4,4);
  if(p.loncat<=0)p.sz=0;return true;}
 if(p.luncur>0){p.luncur-=dt;float g=batas(1-2.8f*dt,0,1);p.sx*=g;p.sz*=g;
  p.x=batas(p.x+p.sx*dt,-35,35);p.z=batas(p.z+p.sz*dt,-13.2f,13.2f);
  if(jarak(p.x+p.fx*.8f-blx,p.z+p.fz*.8f-blz)<1.2f&&!(pemilik>=0&&(pm[pemilik].gk||pm[pemilik].tim==p.tim))){
   if(pemilik>=0){pm[pemilik].jatuh=.9f;pm[pemilik].cd=1.1f;}
   if(pemilik!=-1||jarak(vx,vz)<8){pemilik=-1;vx=p.fx*15;vz=p.fz*15;}}
  if(p.luncur<=0)p.cd=.5f;return true;}
 return false;}
static void update(){
 static double lalu=0;timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);
 double kini=ts.tv_sec+ts.tv_nsec*1e-9;float dt=lalu>0?(float)(kini-lalu):0;lalu=kini;if(dt>0.05f)dt=0.05f;
 if(!siap){kickoff();siap=1;}
 if(pesta>0){pesta-=dt;mauOper=mauTembak=mauTekel=0;for(int i=0;i<12;i++){pm[i].ph+=dt*9;pm[i].sx=pm[i].sz=pm[i].tendang=0;}if(pesta<=0)kickoff();return;}
 sisa-=dt;if(sisa<=0){sisa=180;skor[0]=skor[1]=0;kickoff();}
 for(int i=0;i<12;i++){pm[i].cd-=dt;pm[i].tendang-=dt;}
 // perebutan bola
 if(pemilik>=0&&jarak(pm[pemilik].x-blx,pm[pemilik].z-blz)>2.0f)pemilik=-1;
 for(int i=0;i<12;i++){P&p=pm[i];if(p.cd>0||i==pemilik||p.jatuh>0||p.luncur>0)continue;
  if(jarak(p.x-blx,p.z-blz)<(p.gk?(p.loncat>0?1.1f:jarak(vx,vz)>15?0.7f:1.6f):0.95f)||(pemilik>=0&&pm[pemilik].tim!=p.tim&&!pm[pemilik].gk&&pegang>0.5f&&jarak(p.x-pm[pemilik].x,p.z-pm[pemilik].z)<1.1f)){
   if(pemilik>=0){if(pm[pemilik].tim==p.tim||pm[pemilik].gk)continue;pm[pemilik].cd=0.9f;}
   pemilik=i;pegang=0;p.cd=0;if(p.tim==0&&!p.gk)aktif=i;break;}}
 pegang+=dt;
 int kejar0=terdekat(0,aktif),kejar1=terdekat(1,-1);unsigned dijaga=0;
 for(int i=0;i<12;i++){P&p=pm[i];float arah=p.tim?-1.0f:1.0f;
  if(khusus(i,dt))continue;
  if(p.gk&&pemilik<0){float gx=p.x-blx;
   if(vx*-arah>10&&fabsf(gx)<8&&gx*vx>0){float tz=blz+vz*(gx/vx),beda=tz-p.z;
    if(fabsf(beda)>0.6f&&fabsf(beda)<2.3f&&fabsf(tz)<3.4f){p.loncat=.75f;p.sz=batas(beda/.4f,-6,6);p.sisi=beda>0?1.0f:-1.0f;p.fx=arah;p.fz=0;continue;}}}
  if(p.tim==1&&pemilik>=0&&pm[pemilik].tim==0&&!pm[pemilik].gk&&jarak(pm[pemilik].x-p.x,pm[pemilik].z-p.z)<2.4f&&rand()%1000<(int)(dt*450)){
   float ex=blx-p.x,ez=blz-p.z,l=jarak(ex,ez)+.01f;p.fx=ex/l;p.fz=ez/l;seluncur(p);continue;}
  if(i==aktif){float l=jarak(jx,jy);gerak(p,jx*4,jy*4,lariId>=0?12.0f:8.5f,dt);continue;}
  if(p.gk){gerak(p,p.hx-p.x,batas(blz,-2.6f,2.6f)-p.z,4.0f,dt);
   if(pemilik==i&&pegang>0.7f)oper(i);continue;}
  if(pemilik==i){float lx=0,lz=0,hindar=0;if(lawan(p.tim,p.x+arah*2,p.z,&lx,&lz)<3)hindar=p.z>=lz?7.0f:-7.0f;
   gerak(p,arah*8,hindar-p.z*(hindar?0.1f:0.4f),p.tim?6.8f:7.0f,dt);
   if(fabsf(arah*34-p.x)<11&&pegang>0.3f)lepas(i,arah*36,(pm[p.tim?0:6].z>0?-1:1)*(1.2f+(rand()%14)*0.1f),27);
   else if(pegang>1.6f+(i%3)*0.5f)oper(i);continue;}
  bool punya=pemilik>=0&&pm[pemilik].tim==p.tim;
  if(!punya&&i==(p.tim?kejar1:kejar0)){float t=batas(jarak(blx-p.x,blz-p.z)/12,0,.7f);
   gerak(p,blx+vx*t-p.x,blz+vz*t-p.z,p.tim?7.1f:7.2f,dt);}
  else if(punya){ // membuka ruang: maju, melebar, menjauhi lawan
   float tx=batas(p.hx*.5f+blx+arah*(i%6>2?11:-3),-29,29),tz=batas(p.hz*1.25f,-11,11),lx=0,lz=0;
   if(lawan(p.tim,tx,tz,&lx,&lz)<4){tx+=(tx-lx)*.8f;tz+=(tz-lz)*.8f;}
   gerak(p,batas(tx,-31,31)-p.x,batas(tz,-12,12)-p.z,6.0f,dt);}
  else{ // bertahan: kawal lawan dari sisi gawang sendiri
   int j=-1;float m=1e9f;for(int k=(1-p.tim)*6+1;k<(1-p.tim)*6+6;k++){if(k==pemilik||(dijaga>>k&1))continue;
    float d=jarak(pm[k].x-p.hx-blx*.6f,pm[k].z-p.hz);if(d<m){m=d;j=k;}}
   float tx=p.hx+blx*.6f,tz=p.hz+blz*.3f;
   if(j>=0){dijaga|=1u<<j;tx=pm[j].x*.8f-arah*34*.2f;tz=pm[j].z*.85f+blz*.15f;}
   gerak(p,batas(tx,-31,31)-p.x,batas(tz,-12,12)-p.z,6.0f,dt);}}
 // pemain tidak saling menumpuk
 for(int i=0;i<12;i++)for(int j=i+1;j<12;j++){P&p=pm[i];P&q=pm[j];
  if(p.luncur>0||q.luncur>0||p.loncat>0||q.loncat>0)continue;
  float dx=q.x-p.x,dz=q.z-p.z,d=jarak(dx,dz);if(d>=0.9f||d<0.001f)continue;
  float g=(0.9f-d)*0.5f/d;p.x-=dx*g;p.z-=dz*g;q.x+=dx*g;q.z+=dz*g;}
 // tombol
 if(mauTekel){seluncur(pm[aktif]);mauTekel=0;}
 P&a=pm[aktif];bool dekat=jarak(a.x-blx,a.z-blz)<2.0f;
 if(mauTembak){if(dekat)lepas(aktif,36,fabsf(jy)>0.3f?batas(jy*3,-2.6f,2.6f):(pm[6].z>0?-2.3f:2.3f),32);mauTembak=0;}
 if(mauOper){if(dekat)oper(aktif);else aktif=terdekat(0,aktif);mauOper=0;}
 if(pemilik>=0){P&p=pm[pemilik];float k=batas(dt*14,0,1);
  float maju=p.gk?0.45f:0.9f;float tx=p.x+p.fx*maju,tz=p.z+p.fz*maju;vx=vz=0;blx+=(tx-blx)*k;blz+=(tz-blz)*k;}
 else{blx+=vx*dt;blz+=vz*dt;float g=1.0f-1.6f*dt;vx*=g;vz*=g;}
 bly=(pemilik>=0&&pm[pemilik].gk)?1.35f:.32f;
 if(fabsf(blz)>12.8f){blz=batas(blz,-12.8f,12.8f);vz=-vz*0.6f;}
 if(fabsf(blx)>33.9f){if(fabsf(blz)<2.9f){if(fabsf(blx)>34.5f){cetak=blx>0?0:1;skor[cetak]++;pesta=2.0f;pemilik=-1;vx=vz=0;}}
  else{blx=batas(blx,-33.9f,33.9f);vx=-vx*0.6f;}}
 float k=batas(dt*4,0,1);camx+=(batas(blx,-21,21)-camx)*k;camz+=(blz*0.4f-camz)*k;}
static void pemain(const P&p){
 float r=.96f,g=.78f,b=.10f;if(p.tim){r=.52f;g=.20f;b=.80f;}
 if(p.gk){r=p.tim?.90f:.15f;g=p.tim?.25f:.60f;b=p.tim?.25f:.92f;}
 int no=(int)(&p-pm);
 static const float KU[3][3]={{.90f,.67f,.48f},{.76f,.52f,.34f},{.60f,.39f,.25f}},SP[4][3]={{.92f,.15f,.12f},{.95f,.95f,.95f},{.05f,.75f,.80f},{.10f,.10f,.10f}};
 const float*k=KU[(no*5)%3],*sp=SP[(no*3)%4];
 float tr=p.tim?.98f:.06f,tg=p.tim?.80f:.38f,tb=p.tim?.25f:.20f; // warna garis
 float cr=p.tim?.93f:.08f,cg=p.tim?.93f:.22f,cb=p.tim?.95f:.20f; // celana
 float m=batas(jarak(p.sx,p.sz)/8.0f,0,1),naik=fabsf(cosf(p.ph))*.12f*m+sinf(p.ph)*.015f*(1-m);
 bool raya=pesta>0&&p.tim==cetak;if(raya)naik=fabsf(sinf(p.ph))*.55f;
 float x=p.x,z=p.z,fx=p.fx,fz=p.fz,cx=x+fx*.28f*m,cz=z+fz*.28f*m;
 for(int s=-1;s<=1;s+=2){float sx=-fz*s,sz=fx*s,a=sinf(p.ph+(s>0?3.1416f:0)),c=cosf(p.ph+(s>0?3.1416f:0));
  float maju=a*.62f*m,angkat=(c>0?c:0)*.45f*m;
  if(p.tendang>0){float t=1-p.tendang/.3f;if(s>0){maju=-.45f+1.45f*t;angkat=.55f*sinf(t*3.14f);}else{maju=-.1f;angkat=0;}}
  float px=x+sx*.17f,pz=z+sz*.17f,py=.98f+naik;
  float ax=px+fx*maju,az=pz+fz*maju,ay=.1f+angkat;
  float lx=(px+ax)*.5f+fx*(.12f+angkat*.6f),lz=(pz+az)*.5f+fz*(.12f+angkat*.6f),ly=(py+ay)*.5f+.03f;
  tungkai(lx,ly,lz,px,py,pz,.13f,k[0],k[1],k[2]);
  tungkai(ax,ay,az,lx,ly,lz,.095f,k[0],k[1],k[2]);
  float kx=ax+(lx-ax)*.65f,ky=ay+(ly-ay)*.65f,kz=az+(lz-az)*.65f;
  tungkai(ax,ay,az,kx,ky,kz,.115f,r,g,b);tungkai(ax+(lx-ax)*.55f,ay+(ly-ay)*.55f,az+(lz-az)*.55f,kx,ky,kz,.125f,tr,tg,tb);
  tungkai((px+lx)*.5f,(py+ly)*.5f+.04f,(pz+lz)*.5f,px,py+.08f,pz,.18f,cr,cg,cb);
  tungkai(ax-fx*.04f,ay-.02f,az-fz*.04f,ax+fx*.2f,ay-.03f,az+fz*.2f,.11f,sp[0],sp[1],sp[2]);
  bola(ax+fx*.2f,ay-.03f,az+fz*.2f,.12f,sp[0],sp[1],sp[2]);
  float bx0=cx+sx*.4f,bz0=cz+sz*.4f,by=1.68f+naik,ay2=-a*.5f*m;
  float ex=x+sx*.55f+fx*ay2*.7f,ez=z+sz*.55f+fz*ay2*.7f,ey=1.3f+naik;
  float tx=ex+fx*(.1f+.28f*m),tz=ez+fz*(.1f+.28f*m),ty=1.0f+naik+.25f*m;
  if(raya){ex=x+sx*.7f;ez=z+sz*.7f;ey=2.15f+naik;tx=x+sx*.85f;tz=z+sz*.85f;ty=2.7f+naik;}
  tungkai(ex,ey,ez,bx0,by,bz0,.11f,r,g,b);
  tungkai(tx,ty,tz,ex,ey,ez,.08f,k[0],k[1],k[2]);
  tungkai((ex+bx0)*.5f,(ey+by)*.5f,(ez+bz0)*.5f,ex*.3f+bx0*.7f,ey*.3f+by*.7f,ez*.3f+bz0*.7f,.125f,tr,tg,tb);
  bola(tx,ty,tz,.11f,k[0],k[1],k[2]);bola(bx0,by,bz0,.13f,r,g,b);bola(lx,ly,lz,.1f,k[0],k[1],k[2]);}
 tungkai(x,.95f+naik,z,x+fx*.1f*m,1.3f+naik,z+fz*.1f*m,.29f,r*.9f,g*.9f,b*.9f);
 tungkai(x+fx*.1f*m,1.3f+naik,z+fz*.1f*m,cx,1.76f+naik,cz,.35f,r,g,b);
 bola(cx,1.76f+naik,cz,.34f,r,g,b);
 // garis dada dan kerah
 tungkai(x+fx*.1f*m,1.42f+naik,z+fz*.1f*m,x*.6f+cx*.4f+fx*.06f*m,1.55f+naik,z*.6f+cz*.4f+fz*.06f*m,.365f,tr,tg,tb);
 tungkai(cx,1.99f+naik,cz,cx,2.07f+naik,cz,.17f,tr,tg,tb);
 float hx=cx+fx*.05f,hz=cz+fz*.05f,hy=2.34f+naik,sx=-fz,sz=fx;
 bola(hx,hy,hz,.37f,k[0],k[1],k[2]);
 for(int e=-1;e<=1;e+=2){
  bola(hx+fx*.33f+sx*e*.14f,hy,hz+fz*.33f+sz*e*.14f,.075f,.97f,.97f,.97f);
  bola(hx+fx*.39f+sx*e*.135f,hy,hz+fz*.39f+sz*e*.135f,.045f,.06f,.04f,.03f);
  bola(hx+sx*e*.36f,hy-.03f,hz+sz*e*.36f,.08f,k[0],k[1],k[2]);}
 float ox_=hx-fx*.07f,oz_=hz-fz*.07f;int gaya=(no+no/6)%4;
 bola(ox_,hy+.12f,oz_,.36f,.08f,.06f,.04f);
 if(gaya==1)for(int i=0;i<4;i++){float o=.2f-i*.13f; // jambul
  bola(hx+fx*o,hy+.45f-i*i*.02f,hz+fz*o,.16f,.08f,.06f,.04f);}
 else if(gaya==2)for(int i=0;i<6;i++){float q=i*1.047f; // keriting
  bola(ox_+cosf(q)*.27f,hy+.3f,oz_+sinf(q)*.27f,.18f,.10f,.07f,.04f);}
 else if(gaya==3){tungkai(hx-fx*.03f,hy+.15f,hz-fz*.03f,hx-fx*.03f,hy+.26f,hz-fz*.03f,.385f,.90f,.12f,.10f); // ikat kepala
  tungkai(hx-fx*.38f,hy+.2f,hz-fz*.38f,hx-fx*.65f,hy-.05f,hz-fz*.65f,.05f,.90f,.12f,.10f);}
 bayang(x,z,.25f,1.9f,.9f);}
static void pose(size_t n0,const P&p){
 float th=0,roll=0,naik=0;
 if(p.luncur>0){th=1.25f;naik=.2f;}
 else if(p.jatuh>0){th=-1.35f;naik=.3f;}
 else if(p.loncat>0){float t=(.75f-p.loncat)/.75f;roll=1.45f*batas(t*3,0,1)*p.sisi*(p.fx>0?1:-1);naik=sinf(t*3.14f)*.8f+.15f;}
 else return;
 float rx=-p.fz,rz=p.fx;
 for(size_t i=n0;i<V.size();i+=6){float x=V[i]-p.x,y=V[i+1],z=V[i+2]-p.z;if(y<0.01f)continue;
  float f=x*p.fx+z*p.fz,l=x*rx+z*rz;y-=.7f;
  if(th!=0){float nf=f*cosf(th)-y*sinf(th);y=f*sinf(th)+y*cosf(th);f=nf;}
  if(roll!=0){float nl=l*cosf(roll)+y*sinf(roll);y=-l*sinf(roll)+y*cosf(roll);l=nl;}
  y=y+.7f*(th!=0?.45f:1.0f)+naik;if(y<0.06f)y=0.06f;
  V[i]=p.x+f*p.fx+l*rx;V[i+1]=y;V[i+2]=p.z+f*p.fz+l*rz;}}
static void kotak(float x1,float y1,float x2,float y2,float r,float g,float b){
 tri(x1,y1,0,x2,y1,0,x2,y2,0,r,g,b);tri(x1,y1,0,x2,y2,0,x1,y2,0,r,g,b);}
static void tulis(const char*s,float cx,float y,float u,float r,float g,float b){
 static const char*K="0123456789ABEGIKLMNOPRTU:-!CDFHJSVWYX. ";
 static const char*F[]={"111101101101111","010110010010111","111001111100111","111001111001111","101101111001001",
 "111100111001111","111100111101111","111001001001001","111101111101111","111101111001111","010101111101101",
 "110101110101110","111100111100111","111100101101111","111010010010111","101101110101101","100100100100111",
 "101111111101101","110101101101101","111101101101111","111101111100100","110101110101101","111010010010010",
 "101101101101111","000010000010000","000000111000000","010010010000010","011100100100011","110101101101110","111100110100100","101101111101101","001001001101010","011100010001110","101101101101010","101101101111101","101101010010010","101101010101101","000000000000010","000000000000000"};
 int n=0;while(s[n])n++;float a=(float)H/W,x=cx-(n*4-1)*u*a*0.5f;
 for(int i=0;i<n;i++,x+=4*u*a){int k=0;while(K[k]&&K[k]!=s[i])k++;if(!K[k])continue;
  for(int q=0;q<15;q++)if(F[k][q]=='1'){float px=x+(q%3)*u*a,py=y-(q/3)*u;kotak(px,py-u,px+u*a,py,r,g,b);}}}
static void angka(char*o,int v){int n=0;if(v>9)o[n++]='0'+v/10%10;o[n++]='0'+v%10;o[n]=0;}
static void lingkar(float cx,float cy,float r0,float r1,float c){
 float a=(float)H/W;for(int i=0;i<24;i++){float p=i*6.2831f/24,q=(i+1)*6.2831f/24;
 float x1=cosf(p),y1=sinf(p),x2=cosf(q),y2=sinf(q);
 tri(cx+x1*r0*a,cy+y1*r0,0,cx+x1*r1*a,cy+y1*r1,0,cx+x2*r1*a,cy+y2*r1,0,c,c,c*.9f);
 tri(cx+x1*r0*a,cy+y1*r0,0,cx+x2*r1*a,cy+y2*r1,0,cx+x2*r0*a,cy+y2*r0,0,c,c,c*.9f);}}
static void bulat(float cx,float cy,float r0,float r1,float r,float g,float b){
 float a=(float)H/W;for(int i=0;i<28;i++){float p=i*6.2831f/28,q=(i+1)*6.2831f/28;
 float x1=cosf(p),y1=sinf(p),x2=cosf(q),y2=sinf(q);
 tri(cx+x1*r0*a,cy+y1*r0,0,cx+x1*r1*a,cy+y1*r1,0,cx+x2*r1*a,cy+y2*r1,0,r,g,b);
 tri(cx+x1*r0*a,cy+y1*r0,0,cx+x2*r1*a,cy+y2*r1,0,cx+x2*r0*a,cy+y2*r0,0,r,g,b);}}
// Dibuat sekali saja lalu disimpan di memori GPU
static void buat_tetap(){V.clear();
 quad(-60,-40,60,32,-0.05f,0.30f,0.58f,0.18f);
 quad(-34,-13,34,13,0,0.74f,0.54f,0.34f);
 for(int k=0;k<40;k++){float a=k*.1571f,b=a+.1571f;
  tri(cosf(a)*5.6f,.012f,sinf(a)*5.6f,cosf(a)*5.85f,.012f,sinf(a)*5.85f,cosf(b)*5.85f,.012f,sinf(b)*5.85f,1,1,1);
  tri(cosf(a)*5.6f,.012f,sinf(a)*5.6f,cosf(b)*5.85f,.012f,sinf(b)*5.85f,cosf(b)*5.6f,.012f,sinf(b)*5.6f,1,1,1);}
 float w=0.15f;for(int s=-1;s<=1;s+=2){float a=s*34.0f,b=s*29.5f;quad(fminf(a,b),-4.5f,fmaxf(a,b),-4.5f+w,0.01f,1,1,1);quad(fminf(a,b),4.5f-w,fmaxf(a,b),4.5f,0.01f,1,1,1);quad(b-w/2,-4.5f,b+w/2,4.5f,0.01f,1,1,1);}
 quad(-34,-13,34,-13+w,0.01f,1,1,1);quad(-34,13-w,34,13,0.01f,1,1,1);
 quad(-34,-13,-34+w,13,0.01f,1,1,1);quad(34-w,-13,34,13,0.01f,1,1,1);
 quad(-w/2,-13,w/2,13,0.01f,1,1,1);
 quad(-34,-7.5f,-24,-7.5f+w,0.01f,1,1,1);quad(-34,7.5f-w,-24,7.5f,0.01f,1,1,1);quad(-24-w/2,-7.5f,-24+w/2,7.5f,0.01f,1,1,1);quad(24,7.5f-w,34,7.5f,0.01f,1,1,1);quad(24,-7.5f,34,-7.5f+w,0.01f,1,1,1);quad(24-w/2,-7.5f,24+w/2,7.5f,0.01f,1,1,1);for(int i=0;i<40;i++){float a1=i*6.2831f/40,a2=(i+1)*6.2831f/40;
  tri(cosf(a1)*5.5f,0.01f,sinf(a1)*5.5f,cosf(a2)*5.5f,0.01f,sinf(a2)*5.5f,cosf(a2)*5.8f,0.01f,sinf(a2)*5.8f,1,1,1);
  tri(cosf(a1)*5.5f,0.01f,sinf(a1)*5.5f,cosf(a2)*5.8f,0.01f,sinf(a2)*5.8f,cosf(a1)*5.8f,0.01f,sinf(a1)*5.8f,1,1,1);}
for(int i=0;i<24;i++)pohon(-46+i*4.0f,-24.0f-(i%3)*2.2f,1.1f+(i%4)*.15f);
for(int i=0;i<10;i++){float z=-20+i*4.2f;pohon(-38.0f-(i%3)*2,z,1.0f+(i%3)*.2f);pohon(38.0f+(i%3)*2,z,1.0f+(i%2)*.3f);pohon(-45.0f,z+2,1.3f);pohon(45.0f,z+2,1.3f);}
gubuk(-16,-19,1);gubuk(-6,-20,1.15f);gubuk(5,-19,1);gubuk(15,-20,1.1f);gubuk(-25,-17,.9f);gubuk(25,-17,.9f);
pisang(-21,-16,1.7f);pisang(-11,-17,1.9f);pisang(0,-17,1.7f);pisang(10,-16,1.9f);pisang(20,-16,1.7f);
pisang(-37,-8,1);pisang(37,-8,1);pisang(-37,9,1);pisang(37,9,1);
bambu(-35,-15);bambu(35,-15);bambu(-13,-18);bambu(13,-18);bambu(-38,2);bambu(38,2);
jemuran(-9,-16.5f);jemuran(9,-16.5f);bendera(-18,-15.5f);bendera(0,-15.5f);bendera(18,-15.5f);
warung(27,-21);rumput();
gawang(-34);gawang(34);
for(int i=0;i<18;i++){float x=-20+i*2.35f;float c[5][3]={{.9f,.3f,.3f},{.3f,.5f,.9f},{.95f,.85f,.3f},{.4f,.8f,.4f},{.95f,.95f,.95f}};
orang2(x,-15.2f-(i%2)*.7f,c[i%5][0],c[i%5][1],c[i%5][2],1);}
for(int i=0;i<10;i++){float c[5][3]={{.9f,.3f,.3f},{.3f,.5f,.9f},{.95f,.85f,.3f},{.4f,.8f,.4f},{.95f,.95f,.95f}};
orang2(-36.0f,-10+i*2.1f,c[i%5][0],c[i%5][1],c[i%5][2],1);
orang2(36.0f,-10+i*2.1f,c[(i+2)%5][0],c[(i+2)%5][1],c[(i+2)%5][2],1);}
nTetap=(GLsizei)(V.size()/6);
glGenBuffers(1,&vboTetap);glBindBuffer(GL_ARRAY_BUFFER,vboTetap);
glBufferData(GL_ARRAY_BUFFER,V.size()*sizeof(float),V.data(),GL_STATIC_DRAW);
glBindBuffer(GL_ARRAY_BUFFER,0);V.clear();}
static void scene(){
for(int i=0;i<12;i++){size_t n0=V.size();pemain(pm[i]);
 float t=0.60f+((i*7)%3)*.03f;for(size_t j=n0;j<V.size();j+=6){if(V[j+1]<.01f)continue;V[j]=pm[i].x+(V[j]-pm[i].x)*t;V[j+1]*=t;V[j+2]=pm[i].z+(V[j+2]-pm[i].z)*t;}
 pose(n0,pm[i]);if(jarak(pm[i].sx,pm[i].sz)>2.5f)bola(pm[i].x-pm[i].fx*.4f,.16f,pm[i].z-pm[i].fz*.4f,.22f,.80f,.63f,.42f);}
for(int i=0;i<16;i++){float q=i*.3927f,w=(i+1)*.3927f;
 tri(blx,.015f,blz,blx+cosf(q)*.55f,.015f,blz+sinf(q)*.55f,blx+cosf(w)*.55f,.015f,blz+sinf(w)*.55f,.16f,.11f,.07f);}
bola(blx,bly+.06f,blz,.34f,.94f,.94f,.94f);
{P&a=pm[aktif];for(int i=0;i<20;i++){float q=i*.31416f,w=(i+1)*.31416f;
tri(a.x+cosf(q)*.50f,.02f,a.z+sinf(q)*.50f,a.x+cosf(q)*.68f,.02f,a.z+sinf(q)*.68f,a.x+cosf(w)*.68f,.02f,a.z+sinf(w)*.68f,.94f,.85f,.1f);}
tri(a.x-.22f,2.35f,a.z,a.x+.22f,2.35f,a.z,a.x,2.0f,a.z,.94f,.85f,.1f);}
}
static void draw(){eglQuerySurface(disp,surf,EGL_WIDTH,&W);eglQuerySurface(disp,surf,EGL_HEIGHT,&H);glViewport(0,0,W,H);
 glClearColor(0.25f,0.45f,0.18f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
 glEnable(GL_DEPTH_TEST);V.clear();
 if(!vboTetap)buat_tetap();
 V.clear();update();scene();glUseProgram(prog);glUniform1f(uDunia,1);

 M m=mul(persp(0.70f,(float)W/H,1.0f,150),look(camx*0.85f,15.5f,31+camz,camx,0,-2.0f+camz));
 glUniformMatrix4fv(uMVP,1,GL_FALSE,m.a);
 glEnableVertexAttribArray(aPos);glEnableVertexAttribArray(aCol);
 glBindBuffer(GL_ARRAY_BUFFER,vboTetap);
 glVertexAttribPointer(aPos,3,GL_FLOAT,GL_FALSE,24,(const void*)0);
 glVertexAttribPointer(aCol,3,GL_FLOAT,GL_FALSE,24,(const void*)12);
 glDrawArrays(GL_TRIANGLES,0,nTetap);
 glBindBuffer(GL_ARRAY_BUFFER,0);
 glVertexAttribPointer(aPos,3,GL_FLOAT,GL_FALSE,24,V.data());
 glVertexAttribPointer(aCol,3,GL_FLOAT,GL_FALSE,24,V.data()+3);
 glDrawArrays(GL_TRIANGLES,0,V.size()/6);
 V.clear();glDisable(GL_DEPTH_TEST);
 float cx=joyId<0?-0.78f:ox/W*2-1,cy=joyId<0?-0.55f:1-oy/H*2;
 bulat(cx,cy,0,.27f,.45f,.33f,.22f);bulat(cx,cy,.26f,.285f,.85f,.80f,.72f);
 bulat(cx+jx*.26f*H/W,cy-jy*.26f,0,.10f,.78f,.72f,.64f);
 {const float B[7][2]={{.58f,-.02f},{.78f,-.06f},{.58f,-.34f},{.88f,-.40f},{.40f,-.56f},{.72f,-.68f},{.40f,-.84f}};
  for(int i=0;i<7;i++){bulat(B[i][0],B[i][1],0,.145f,.32f,.20f,.13f);bulat(B[i][0],B[i][1],.14f,.15f,.55f,.38f,.25f);}
  tulis("L1",.58f,.045f,.020f,.94f,.94f,.94f);tulis("SATU-DUA",.58f,-.045f,.009f,.94f,.94f,.94f);
  tri(.78f,.015f,0,.735f,-.075f,0,.825f,-.075f,0,.35f,.85f,.75f);tulis("TEROBOSAN",.78f,-.115f,.009f,.94f,.94f,.94f);
  kotak(.545f,-.305f,.615f,-.295f,.85f,.45f,.75f);kotak(.545f,-.375f,.615f,-.365f,.85f,.45f,.75f);
  kotak(.545f,-.375f,.553f,-.295f,.85f,.45f,.75f);kotak(.607f,-.375f,.615f,-.295f,.85f,.45f,.75f);
  tulis("TEMBAK",.58f,-.415f,.010f,.94f,.94f,.94f);
  bulat(.88f,-.40f,.045f,.06f,.94f,.45f,.40f);tulis("LUMBUNG",.88f,-.475f,.010f,.94f,.94f,.94f);
  tulis("R2",.40f,-.495f,.020f,.94f,.94f,.94f);tulis("GOCEK",.40f,-.585f,.010f,.94f,.94f,.94f);
  tulis("X",.72f,-.625f,.028f,.45f,.75f,.94f);tulis("OPER",.72f,-.755f,.010f,.94f,.94f,.94f);
  tulis("R1",.40f,-.775f,.020f,.94f,.94f,.94f);tulis("LARI",.40f,-.865f,.010f,.94f,.94f,.94f);}
 kotak(-.98f,.70f,-.72f,.98f,.16f,.28f,.12f);kotak(-.855f,.70f,-.845f,.98f,.85f,.85f,.80f);
 for(int i=0;i<12;i++){float mx=-.85f+pm[i].x/34*.12f,my=.84f-pm[i].z/13*.12f;
  if(pm[i].tim)kotak(mx-.006f,my-.01f,mx+.006f,my+.01f,.65f,.30f,.85f);
  else kotak(mx-.006f,my-.01f,mx+.006f,my+.01f,.95f,.80f,.15f);}
 kotak(-.36f,.865f,-.075f,.97f,.95f,.72f,.12f);kotak(-.075f,.855f,.075f,.98f,.96f,.95f,.92f);
 kotak(.075f,.865f,.36f,.97f,.52f,.22f,.78f);
 tulis("KP. DUKU",-.215f,.945f,.016f,.10f,.08f,.05f);tulis("KP. MANGGIS",.215f,.945f,.014f,.96f,.95f,.92f);
 char a0[3],a1[3],sk[8];angka(a0,skor[0]);angka(a1,skor[1]);
 {int n=0;for(char*p=a0;*p;)sk[n++]=*p++;sk[n++]=' ';sk[n++]='-';sk[n++]=' ';for(char*p=a1;*p;)sk[n++]=*p++;sk[n]=0;}
 tulis(sk,0,.955f,.024f,.10f,.08f,.05f);
 int d=(int)sisa;char jam[6]={(char)('0'+d/600%10),(char)('0'+d/60%10),':',(char)('0'+d%60/10),(char)('0'+d%10),0};
 kotak(-.36f,.795f,.36f,.855f,.18f,.14f,.10f);tulis(jam,-.24f,.845f,.013f,.96f,.95f,.92f);
 tulis("SIANG",.24f,.845f,.013f,.96f,.95f,.92f);kotak(-.10f,.815f,.10f,.835f,.95f,.72f,.12f);
 kotak(.60f,.875f,.88f,.97f,.18f,.14f,.10f);tulis("UCUP",.68f,.95f,.016f,.95f,.80f,.15f);
 kotak(.62f,.885f,.86f,.905f,.35f,.85f,.45f);
 bulat(.945f,.915f,0,.065f,.18f,.14f,.10f);
 kotak(.932f,.885f,.940f,.945f,.96f,.95f,.92f);kotak(.952f,.885f,.960f,.945f,.96f,.95f,.92f);
 {const char*NM[3]={"UCUP","RAFAEL","DARMA"};int ID[3]={aktif,(aktif+5)%12,(aktif+7)%12};
  for(int i=0;i<3;i++){P&p=pm[ID[i]];float X=p.x,Y=2.1f,Z=p.z;
   float cw=m.a[3]*X+m.a[7]*Y+m.a[11]*Z+m.a[15];if(cw<0.1f)continue;
   float sx=(m.a[0]*X+m.a[4]*Y+m.a[8]*Z+m.a[12])/cw;
   float sy=(m.a[1]*X+m.a[5]*Y+m.a[9]*Z+m.a[13])/cw;
   if(sx<-1||sx>1||sy<-1||sy>1)continue;
   tulis(NM[i],sx,sy+.035f,.013f,.96f,.85f,.25f);}}
 if(pesta>0)tulis("GOL!",0,.3f,.09f,.94f,.8f,.1f);
 M I={};I.a[0]=I.a[5]=I.a[10]=I.a[15]=1;glUniformMatrix4fv(uMVP,1,GL_FALSE,I.a);glUniform1f(uDunia,0);
 glVertexAttribPointer(aPos,3,GL_FLOAT,GL_FALSE,24,V.data());
 glVertexAttribPointer(aCol,3,GL_FLOAT,GL_FALSE,24,V.data()+3);
 glDrawArrays(GL_TRIANGLES,0,V.size()/6);
}
