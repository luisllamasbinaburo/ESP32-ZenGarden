// SPDX-License-Identifier: Apache-2.0
#include "Scene.h"
namespace world {
static_assert(config::TwilightMs && config::BreezeMs,"Use positive transition durations");
bool Scene::begin(int w,int h) {
    if(!init(w,h)) return false;
    clock_=light_=gust_=0;
    paused_=night_=false;
    draw();
    return true;
}
void Scene::update(uint32_t dt) {
    if(paused_) return;
    clock_=(clock_+dt%120000)%120000;
    gust_=dt>=gust_?0:gust_-dt;
    if(night_) light_=dt>=config::TwilightMs-light_?config::TwilightMs:light_+dt;
    else light_=dt>=light_?0:light_-dt;
    shade_=int(256ull*light_/config::TwilightMs);
    draw();
}
void Scene::moss(int x,int y,int w,int h) {
    Color grass=tone(rgb(113,131,75),rgb(33,72,78));
    oval(x,y,w,h,tone(rgb(55,75,60),rgb(19,38,57)));
    oval(x-1,y-2,w-1,h-1,grass);
    for(int i=0;i<3*w;i++) {
        int u=int(hash(i+33)%unsigned(w*2))-w;
        int v=int(hash(i)%unsigned(h));
        if(u*u*h*h+v*v*w*w<=w*w*h*h)
            dot(x+u,y-v-1,mix(grass,65535,hash(i+3)%56));
    }
}
void Scene::stone(int x,int y,int r,int h) {
    oval(x+5,y+1,r+5,r/4,tone(rgb(156,139,112),rgb(39,53,76)));
    moss(x,y,r+3,r/3);
    for(int j=0;j<h;j++) {
        float v=float(j)/h;
        int width=int(r*sqrtf(1-v*v)*(.89f+.08f*sinf(v*9)));
        int cx=x+int(v*r*.32f);
        for(int i=-width;i<=width;i++) {
            int grain=hash((i+40)*173+j)%17;
            int k=grain+int(v*35)+(i<-width/3?81:i<width/3-j/6?51:20);
            if(i<-width+3 || j>h-3) k+=26;
            if(j<3) k/=2;
            if((i+j*2+30)%19==0 && i<0) k+=14;
            dot(cx+i,y-j-2,tone(rgb(k+27,k+30,k+30),rgb(k/3+9,k/3+21,k/2+39)));
        }
    }
}
void Scene::cherry() {
    Color bark=tone(rgb(60,40,52),rgb(17,19,40));
    // Tapered boughs and sprays of blossom framing the upper left corner.
    auto branch=[&](int x,int y,int a,int b,int r) {
        for(int u=0;u<=40;u++) {
            int w=r*(40-u)/40;
            oval(x+(a-x)*u/40,y+(b-y)*u/40,w,w,bark);
        }
    };
    branch(-4,76,15,37,11); branch(7,53,37,16,7);
    branch(21,34,72,15,5); branch(11,44,5,-4,5);
    branch(31,23,48,-4,4); branch(53,21,98,23,3);
    branch(6,47,45,45,3); branch(57,18,77,2,3);
    float t=.001f*clock_;
    float wind=sinf(3.14159f*gust_/config::BreezeMs);
    for(int i=0;i<260;i++) {
        int x=hash(i+42)%102;
        int y=int(hash(i+610)%34)-9;
        if(x>65 && y<12) y+=9;
        if(x<40 && i%4==0) y+=22;
        if(x>83 && y<16) continue;
        x+=int((1+3*wind)*sinf(t*1.4f+y*.12f));
        Color c=tone(rgb(199,95,119),rgb(85,57,105));
        c=mix(c,tone(rgb(255,215,203),rgb(191,147,193)),hash(i+19)%256);
        oval(x,y,2+i%4,1+i%3,c);
        dot(x+1,y-1,tone(65535,rgb(225,192,218)));
    }
}
void Scene::lantern(int x,int y) {
    Color stone=tone(rgb(86,82,72),rgb(29,40,55)),lit=tone(rgb(167,152,125),rgb(93,100,122));
    moss(x,y,21,6);
    box(x-4,y-20,9,18,stone); box(x-4,y-20,3,17,lit);
    for(int i=0;i<5;i++) box(x-10+i,y-4-i,21-2*i,1,i==4?lit:stone);
    box(x-9,y-21,19,3,stone); box(x-10,y-22,21,2,lit);
    box(x-7,y-35,15,13,stone);
    int f=int(10*sinf(clock_*.005f));
    box(x-5,y-33,11,10,rgb(255,163+f,56));
    box(x-3,y-32,7,8,rgb(255,236+f,143));
    line(x,y-33,x,y-23,stone); line(x-5,y-28,x+5,y-28,stone);
    for(int j=0;j<8;j++) {
        int half=14-j*3/2;
        box(x-half,y-35-j,2*half+1,1,j<2?stone:lit);
        box(x,y-35-j,half,1,stone);
    }
    oval(x,y-45,3,3,stone); dot(x-1,y-46,lit);
}
void Scene::draw() {
    Color sky=tone(rgb(241,146,132),rgb(20,25,66));
    Color horizon=tone(rgb(255,226,169),rgb(89,96,157));
    for(int y=0;y<70;y++) box(0,y,W,1,mix(sky,horizon,y*5));
    if(shade_>90) for(int i=0;i<42;i++)
        dot(hash(i)%W,hash(i+165)%42,mix(sky,65535,shade_-60));
    oval(162,26,13,13,tone(rgb(255,245,197),rgb(232,239,255)));
    for(int i=0;i<7;i++) {
        int x=int((clock_/130+i*76)%320)-40;
        box(x,14+i*4,20+i*3,1,mix(sky,horizon,164));
    }
    for(int x=0;x<W;x++) {
        int peak=25+int(31*(1-expf(-abs(x-115)/29.f)))+int(1.5f*sinf(x*.35f));
        box(x,peak,1,67-peak,tone(rgb(175,133,145),rgb(55,57,108)));
        if(peak<34+int(hash(x)%5)) box(x,peak,1,37-peak+int(hash(x)%4),horizon);
        int y=50+int(6*sinf(x*.052f)+2*sinf(x*.13f));
        box(x,y,1,70-y,tone(rgb(118,104,121),rgb(37,49,84)));
    }
    Color far=tone(rgb(91,74,89),rgb(24,30,61));
    for(int i=0;i<3;i++) {
        int y=40+i*7,r=9+i*2;
        box(197-r/2,y,r,7,far);
        for(int u=-r;u<=r;u++) box(197+u,y-abs(u)*abs(u)/45,1,2+abs(u)*abs(u)/45,far);
        for(int u=-3;u<=3;u+=3) box(197+u,y+3,1,2,rgb(253,184,100));
    }
    line(197,27,197,40,far); oval(197,35,3,2,far);
    for(int x=0;x<W;x++) {
        int y=59+int(3*sinf(x*.08f))-int(hash(x)%5);
        box(x,y,1,72-y,tone(rgb(67,89,80),rgb(19,41,62)));
    }
    // Perspective-compressed rake marks curve around the stone groups.
    Color sand=tone(rgb(227,204,165),rgb(88,111,143));
    Color trough=tone(rgb(190,165,134),rgb(63,80,113));
    Color ridge=tone(rgb(254,231,190),rgb(121,147,175));
    for(int y=67;y<H;y++) for(int x=0;x<W;x++) {
        int dx=x-88,dy=y-94;
        int a=(dx*dx+5*dy*dy);
        int b=(x-167)*(x-167)+5*(y-116)*(y-116);
        int r=a<3000?int(sqrtf(float(a))):b<1650?int(sqrtf(float(b))):(y-67)*2;
        int k=r%9;
        Color c=k<2?trough:k<4?ridge:sand;
        if(hash(x+W*y)%9==0) c=mix(c,trough,115);
        dot(x,y,c);
    }
    moss(11,73,44,9); moss(228,70,42,8);
    stone(88,94,17,29); stone(107,99,11,13); stone(68,96,8,9);
    stone(167,116,14,16); stone(183,118,7,8);
    lantern(34,90);
    if(shade_>0) for(int i=0;i<12;i++) {
        float a=clock_*.001f+i;
        int x=8+int(hash(48+i)%222)+int(6*cosf(a));
        int y=55+int(hash(24+i)%64)+int(4*sinf(a*1.3f));
        int glow=int((.5f+.5f*sinf(a*2))*shade_);
        if(glow>75) {
            Color c=mix(sand,rgb(255,244,125),glow);
            dot(x,y,c); dot(x+1,y,c);
            if(glow>220) { dot(x,y-1,c); dot(x,y+1,c); }
        }
    }
    moss(12,134,40,10); moss(230,133,34,11);
    cherry();
    float t=clock_*.001f;
    for(int i=0;i<26;i++) {
        if(i>=11 && !gust_) break;
        float p=i<11?fmodf(t/12+i*.618f,1.f):1-float(gust_)/config::BreezeMs;
        if(i>=11) {
            p=(p-.27f*float(hash(i+69)%100)/100.f)*1.4f;
            if(p<0 || p>1) continue;
        }
        int x=int(hash(i+1)%88+115*p+7*sinf(9*p+i));
        int y=int(8+126*p+3*cosf(i+p*19));
        Color c=tone(rgb(239,126,150),rgb(210,152,193));
        dot(x,y,c); dot(x+1,y,c); dot(x,y+1,tone(rgb(255,219,218),rgb(233,202,240)));
    }
}
}
