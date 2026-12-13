// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "Canvas.h"
namespace world {
class Scene:public Canvas {
public:
    bool begin(int w,int h);
    void update(uint32_t dt);
    size_t memoryBytes() const { return sizeof(*this)+2*W*H; }
    void breeze() { gust_=config::BreezeMs; }
    void togglePause() { paused_=!paused_; }
    void toggleNight() { night_=!night_; }
    bool dark() const { return light_==config::TwilightMs; }
private:
    uint32_t clock_=0,light_=0,gust_=0;
    bool paused_=false,night_=false;
    int shade_=0;
    Color tone(Color day,Color night) const { return mix(day,night,shade_); }
    void draw();
    void stone(int x,int y,int r,int h);
    void cherry();
    void lantern(int x,int y);
    void moss(int x,int y,int w,int h);
};
}
