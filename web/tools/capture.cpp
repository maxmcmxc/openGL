// Records the geometry drawn by the original game code into scene.json (run via web/tools/build.sh).
// Defines the GL immediate-mode functions itself; real libGLU calls into them (exported with -rdynamic).
#include <GL/gl.h>
#include <GL/glu.h>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <string>
#include "declarations.h"
#include "Objects/objects.h"
#include "Field/field.h"
#include "Character/character.h"
#include "Scenario/Step-1-Flying-Saucer/saucer.h"

struct M { double m[16]; };
static M cur; static std::vector<M> stack_;
static void ident(M&a){memset(a.m,0,sizeof a.m);a.m[0]=a.m[5]=a.m[10]=a.m[15]=1;}
static void mul(M&a,const M&b){M r;for(int c=0;c<4;c++)for(int r_=0;r_<4;r_++){double s=0;for(int k=0;k<4;k++)s+=a.m[k*4+r_]*b.m[c*4+k];r.m[c*4+r_]=s;}a=r;}

struct V{float x,y,z,u,v;unsigned char c[4];};
struct Batch{int tex;bool blend;bool depthWrite;std::vector<V> v;};
static std::vector<Batch> batches;
static int boundTex=0; static bool texOn=false, blendOn=false, depthW=true;
static float cr=1,cg=1,cb=1,ca=1, tu=0,tv=0;
static GLenum prim; static std::vector<V> pv;

static Batch& batch(){int t=texOn?boundTex:0;
  if(batches.empty()||batches.back().tex!=t||batches.back().blend!=blendOn||batches.back().depthWrite!=depthW)
    batches.push_back({t,blendOn,depthW,{}});
  return batches.back();}
static void tri(const V&a,const V&b,const V&c){Batch&B=batch();B.v.push_back(a);B.v.push_back(b);B.v.push_back(c);}

extern "C" {
void glBegin(GLenum m){prim=m;pv.clear();}
void glEnd(){size_t n=pv.size();
  switch(prim){
  case GL_TRIANGLES: for(size_t i=0;i+2<n;i+=3)tri(pv[i],pv[i+1],pv[i+2]);break;
  case GL_QUADS: for(size_t i=0;i+3<n;i+=4){tri(pv[i],pv[i+1],pv[i+2]);tri(pv[i],pv[i+2],pv[i+3]);}break;
  case GL_QUAD_STRIP: for(size_t i=0;i+3<n;i+=2){tri(pv[i],pv[i+1],pv[i+3]);tri(pv[i],pv[i+3],pv[i+2]);}break;
  case GL_TRIANGLE_STRIP: for(size_t i=0;i+2<n;i++){if(i&1)tri(pv[i+1],pv[i],pv[i+2]);else tri(pv[i],pv[i+1],pv[i+2]);}break;
  case GL_TRIANGLE_FAN: case GL_POLYGON: for(size_t i=1;i+1<n;i++)tri(pv[0],pv[i],pv[i+1]);break;
  default: fprintf(stderr,"unhandled prim %x\n",prim);}
  pv.clear();}
static void vtx(double x,double y,double z){const double*m=cur.m;V v;
  v.x=m[0]*x+m[4]*y+m[8]*z+m[12];v.y=m[1]*x+m[5]*y+m[9]*z+m[13];v.z=m[2]*x+m[6]*y+m[10]*z+m[14];
  v.u=tu;v.v=tv;auto cl=[](float f){f=f<0?0:f>1?1:f;return (unsigned char)lround(f*255);};
  v.c[0]=cl(cr);v.c[1]=cl(cg);v.c[2]=cl(cb);v.c[3]=cl(ca);pv.push_back(v);}
void glVertex3f(GLfloat x,GLfloat y,GLfloat z){vtx(x,y,z);}
void glVertex3d(GLdouble x,GLdouble y,GLdouble z){vtx(x,y,z);}
void glVertex2f(GLfloat x,GLfloat y){vtx(x,y,0);}
void glVertex3fv(const GLfloat*p){vtx(p[0],p[1],p[2]);}
void glTexCoord2f(GLfloat u,GLfloat v){tu=u;tv=v;}
void glTexCoord2d(GLdouble u,GLdouble v){tu=u;tv=v;}
void glNormal3f(GLfloat,GLfloat,GLfloat){}
void glNormal3fv(const GLfloat*){}
void glColor3ub(GLubyte r,GLubyte g,GLubyte b){cr=r/255.f;cg=g/255.f;cb=b/255.f;ca=1;}
void glColor4ub(GLubyte r,GLubyte g,GLubyte b,GLubyte a){cr=r/255.f;cg=g/255.f;cb=b/255.f;ca=a/255.f;}
void glColor3f(GLfloat r,GLfloat g,GLfloat b){cr=r;cg=g;cb=b;ca=1;}
void glColor4f(GLfloat r,GLfloat g,GLfloat b,GLfloat a){cr=r;cg=g;cb=b;ca=a;}
void glBindTexture(GLenum,GLuint t){boundTex=t;}
void glEnable(GLenum c){if(c==GL_TEXTURE_2D)texOn=true;if(c==GL_BLEND)blendOn=true;}
void glDisable(GLenum c){if(c==GL_TEXTURE_2D)texOn=false;if(c==GL_BLEND)blendOn=false;}
void glBlendFunc(GLenum,GLenum){}
void glDepthMask(GLboolean f){depthW=f;}
void glPushMatrix(){stack_.push_back(cur);}
void glPopMatrix(){cur=stack_.back();stack_.pop_back();}
void glTranslated(GLdouble x,GLdouble y,GLdouble z){M t;ident(t);t.m[12]=x;t.m[13]=y;t.m[14]=z;mul(cur,t);}
void glTranslatef(GLfloat x,GLfloat y,GLfloat z){glTranslated(x,y,z);}
void glScalef(GLfloat x,GLfloat y,GLfloat z){M t;ident(t);t.m[0]=x;t.m[5]=y;t.m[10]=z;mul(cur,t);}
void glScaled(GLdouble x,GLdouble y,GLdouble z){glScalef(x,y,z);}
void glRotated(GLdouble a,GLdouble x,GLdouble y,GLdouble z){double l=sqrt(x*x+y*y+z*z);x/=l;y/=l;z/=l;
  double r=a*M_PI/180,c=cos(r),s=sin(r),C=1-c;M t;ident(t);
  t.m[0]=x*x*C+c;t.m[4]=x*y*C-z*s;t.m[8]=x*z*C+y*s;
  t.m[1]=y*x*C+z*s;t.m[5]=y*y*C+c;t.m[9]=y*z*C-x*s;
  t.m[2]=x*z*C-y*s;t.m[6]=y*z*C+x*s;t.m[10]=z*z*C+c;mul(cur,t);}
void glRotatef(GLfloat a,GLfloat x,GLfloat y,GLfloat z){glRotated(a,x,y,z);}
}

int main(){
  ident(cur);
  const char* names[]={"","caisse","sand40","sand41","sol","rock","grass","fence2","fence4","soucoupe","halo","grind","swayze2"};
  textureCaisse=1;textureGroundDust40=2;textureGroundDust41=3;textureGround=4;textureRock=5;textureGrass=6;
  fence=7;fenceTag=8;textureGrilleSoucoupe=9;textureHalo=10;grind=11;faceCharacter=12;
  textureLava=earth=eau=sea=transparent=0;
  // ---- same drawing sequence as the main loop in base.cpp ----
  glEnable(GL_TEXTURE_2D);
  ground(-10, 10, 0, 1, -10, 10, 2, textureGroundDust40, 1, false, 0, false);
  ground(10, 20, 0, 1, -10, 10, 2, textureGroundDust40, 1, false, 0, false);
  ground(-30, -6, 4, 9, 10, 72, 2, textureRock, 10, false, 0, false);
  ground(-30, -6, 7, 12, 0, 10, 2, textureRock, 5, false, 0, false);
  for (int k = 20; k < 60; k = k + 6) ground(-6, 0, k * 0.1, k * 0.2, k, k + 6, 2, textureRock, 1, true, k - 18, false);
  ground(-6, 0, 0, 2, 10, 14, 2, textureRock, 1, false, 0, false);
  ground(-6, 0, -2, 2, 10, 20, 2, textureGroundDust40, 1, false, 0, false);
  ground(0, 8, -1, 3, 5, 11, 2, textureRock, 1, false, 0, false);
  ground(-20, -10, 5, 10, -10, 10, 2, textureRock, 4, false, 0, false);
  ground(20, 40, 0, 0, -10, 10, 2, textureGroundDust40, 1, false, 0, false);
  ground(0, 40, 0, 1, 50, 72, 2, textureGrass, 2, false, 0, false);
  ground(40, 60, 7, 10, 40, 50, 2, textureRock, 2, false, 0, false);
  ground(0, 40, 0, -20, 10, 50, 2, textureGroundDust40, 4, false, 0, true);
  drawWater(24, 24, 19.3, 0);
  bunker(40, 0, 50, 20, 10);
  cube(10, 1, 60); cube(12.1, 1, 60); cube(11.05, 1, 62); cube(11.05, 3, 61);
  glTranslated(4, 9, 0); glRotated(-90, 1, 0, 0); soucoupe(); glRotated(90, 1, 0, 0); glTranslated(-4, -9, 0);
  character();
  cloture(-7, 0, 3, 47, 10);
  // ---- write JSON ----
  FILE*f=fopen("scene.json","w");fprintf(f,"{\"textures\":[");
  for(int i=0;i<13;i++)fprintf(f,"%s\"%s\"",i?",":"",names[i]);
  fprintf(f,"],\"batches\":[\n");size_t tot=0;
  for(size_t b=0;b<batches.size();b++){Batch&B=batches[b];if(B.v.empty())continue;tot+=B.v.size()/3;
    fprintf(f,"%s{\"tex\":%d,\"blend\":%s,\"depthWrite\":%s,\"pos\":[",b?",\n":"",B.tex,B.blend?"true":"false",B.depthWrite?"true":"false");
    for(size_t i=0;i<B.v.size();i++)fprintf(f,"%s%.3g,%.3g,%.3g",i?",":"",B.v[i].x,B.v[i].y,B.v[i].z);
    fprintf(f,"],\"uv\":[");for(size_t i=0;i<B.v.size();i++)fprintf(f,"%s%.4g,%.4g",i?",":"",B.v[i].u,B.v[i].v);
    fprintf(f,"],\"col\":[");for(size_t i=0;i<B.v.size();i++)fprintf(f,"%s%d,%d,%d,%d",i?",":"",B.v[i].c[0],B.v[i].c[1],B.v[i].c[2],B.v[i].c[3]);
    fprintf(f,"]}");}
  fprintf(f,"]}\n");fclose(f);fprintf(stderr,"batches=%zu triangles=%zu matrixDepth=%zu\n",batches.size(),tot,stack_.size());
}
