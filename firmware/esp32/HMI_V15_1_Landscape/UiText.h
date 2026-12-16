#pragma once
#include "UiGlyphs.h"
namespace fontui {
inline uint16_t next(const char*& p){uint8_t c=uint8_t(*p++);if(c<128)return c;int n=(c&0xe0)==0xc0?1:(c&0xf0)==0xe0?2:0;if(!n)return '?';uint16_t v=c&((1<<(6-n))-1);while(n--){if(!*p||(uint8_t(*p)&0xc0)!=0x80)return '?';v=(v<<6)|(uint8_t(*p++)&63);}return v;}
inline const Glyph& glyph(const Font& f,uint16_t cp){int lo=0,hi=f.count-1;while(lo<=hi){int m=(lo+hi)/2;if(f.glyphs[m].cp==cp)return f.glyphs[m];if(f.glyphs[m].cp<cp)lo=m+1;else hi=m-1;}return f.glyphs['?'-32];}
inline int width(const Font& f,const char* s){int w=0;while(*s)w+=glyph(f,next(s)).advance;return w;}
template<class Canvas> void draw(Canvas& c,const Font& f,int x,int y,const char* s,uint16_t col,int maxWidth=320){int end=x+maxWidth;while(*s){auto& g=glyph(f,next(s));if(x+g.advance>end)break;for(int j=0;j<g.h;j++)for(int i=0;i<g.w;i++){int k=j*g.w+i;if(f.bits[g.offset+k/8]&(128>>(k%8)))c.drawPixel(x+g.left+i,y+g.top+j,col);}x+=g.advance;}}
}
