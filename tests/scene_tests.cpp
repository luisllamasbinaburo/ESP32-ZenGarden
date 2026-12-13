// SPDX-License-Identifier: Apache-2.0
#include "Scene.h"
#include <vector>
#include <cstdio>
#define CHECK(x) do { if(!(x)) { std::fprintf(stderr,"Failed at %d: %s\n",__LINE__,#x); return 1; } } while(0)
int main() {
    for(int w : {240,320}) {
        int h=w*world::H/world::W;
        world::Scene p,q;
        CHECK(!p.begin(0,0));
        CHECK(p.begin(w,h) && q.begin(w,h));
        for(int t=0;t<1000;t+=50) p.update(50);
        for(int t=0;t<1000;t+=20) q.update(20);
        std::vector<uint16_t> a(w*h),b(w*h),guard(w*h+2,1234);
        p.composeRows(0,h,a.data());
        q.composeRows(0,h,b.data());
        CHECK(a==b);
        for(int y=0;y<h;y+=7)
            p.composeRows(y,h-y<7?h-y:7,guard.data()+1+y*w,true);
        CHECK(guard.front()==1234 && guard.back()==1234);
        for(int i=0;i<w*h;i++) CHECK(guard[i+1]==uint16_t((a[i]<<8)|(a[i]>>8)));
        p.togglePause();
        p.update(900);
        p.composeRows(0,h,b.data());
        CHECK(a==b);
        p.togglePause();
        p.breeze(); p.update(1000);
        q.update(1000);
        p.composeRows(0,h,b.data()); q.composeRows(0,h,a.data());
        CHECK(a!=b);
        p.toggleNight();
        p.update(config::TwilightMs);
        CHECK(p.dark());
        p.toggleNight(); p.update(config::TwilightMs);
        CHECK(!p.dark());
        p.toggleNight(); p.update(config::TwilightMs);
        p.composeRows(0,h,b.data());
        CHECK(a!=b);
    }
}
