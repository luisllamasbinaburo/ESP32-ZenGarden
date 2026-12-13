// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "Config.h"
#include <memory>
#include <new>
#include <initializer_list>
#include <math.h>
#include <stdio.h>
#include <string.h>
namespace world {
using Color=uint16_t;
constexpr int W=240,H=135;
inline int limit(int x,int a,int b) { return x<a?a:x>b?b:x; }
inline float bound(float x,float a,float b) { return x<a?a:x>b?b:x; }
inline Color rgb(int r,int g,int b) {
    return Color((limit(r,0,255)>>3)<<11 | (limit(g,0,255)>>2)<<5 | (limit(b,0,255)>>3));
}
inline Color mix(Color a,Color b,int t) {
    t=limit(t,0,256);
    int s=256-t;
    return Color(((((a&0xf800)*s+(b&0xf800)*t)>>8)&0xf800) |
                 ((((a&0x07e0)*s+(b&0x07e0)*t)>>8)&0x07e0) |
                 (((a&31)*s+(b&31)*t)>>8));
}
inline uint32_t hash(uint32_t x) {
    x^=x>>16; x*=0x7feb352du; x^=x>>15; x*=0x846ca68bu; return x^(x>>16);
}
class Canvas {
    int w_=0,h_=0;
    std::unique_ptr<Color[]> buf;
protected:
    bool init(int w,int h) {
        if(w<W || h<H || w>2*W || h>2*H) return false;
        w_=w; h_=h;
        buf.reset(new(std::nothrow) Color[W*H]());
        return bool(buf);
    }
    void dot(int x,int y,Color c) {
        if(unsigned(x)<W && unsigned(y)<H) buf[y*W+x]=c;
    }
    void box(int x,int y,int w,int h,Color c) {
        int left=limit(x,0,W),right=limit(x+w,0,W);
        for(int j=limit(y,0,H);j<y+h && j<H;j++)
            for(int i=left;i<right;i++) buf[j*W+i]=c;
    }
    void line(int x,int y,int u,int v,Color c) {
        int dx=abs(u-x),dy=-abs(v-y),sx=x<u?1:-1,sy=y<v?1:-1,err=dx+dy;
        while(true) {
            dot(x,y,c);
            if(x==u && y==v) break;
            int e=err*2;
            if(e>=dy) { err+=dy; x+=sx; }
            if(e<=dx) { err+=dx; y+=sy; }
        }
    }
    void oval(int x,int y,int a,int b,Color c) {
        if(b<1) { box(x-a,y,2*a+1,1,c); return; }
        for(int j=-b;j<=b;j++) {
            int r=int(a*sqrtf(1-float(j*j)/(b*b))+.45f);
            box(x-r,y+j,2*r+1,1,c);
        }
    }
    void text(int x,int y,const char* s,Color c,int scale=1) {
        static const char keys[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ-:";
        static const uint16_t bits[]={
            075557,026227,071747,071717,055711,074717,074757,071111,075757,075717,
            027575,065656,074447,065556,074647,074644,074557,055755,072227,011157,
            055655,044447,057755,057775,075557,075744,075573,075765,074717,072222,
            055557,055552,055775,055255,055222,071247,000700,002020
        };
        for(;*s;s++,x+=4*scale) {
            const char* p=strchr(keys,*s);
            if(!p) continue;
            for(int j=0;j<5;j++) for(int i=0;i<3;i++)
                if(bits[p-keys]&(1<<(14-3*j-i))) box(x+i*scale,y+j*scale,scale,scale,c);
        }
    }
public:
    int width() const { return w_; }
    int height() const { return h_; }
    void composeRows(int y,int count,Color* out,bool swap=false) const {
        if(!out || y<0 || y>=h_ || count<1 || count>h_-y) return;
        for(int j=y;j<y+count;j++) {
            const Color* row=buf.get()+(j*H/h_)*W;
            for(int i=0;i<w_;i++) {
                Color c=row[i*W/w_];
                *out++=swap?Color((c<<8)|(c>>8)):c;
            }
        }
    }
};
}
