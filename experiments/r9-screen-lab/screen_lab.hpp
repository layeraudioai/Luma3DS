// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace r9 {
enum class Layout { Both, Top, Bottom, Hidden, Video };
enum class Role { BrowserMock, AppMock, VideoMock };
struct State {
    Layout layout=Layout::Both;
    uint32_t ticks=0;
    bool paused=false;
    void next() { layout=static_cast<Layout>((static_cast<unsigned>(layout)+1)%5); }
    void step() { if(!paused) ++ticks; }
    void reset() { *this=State{}; }
    Role role(bool top) const {
        switch(layout) {
        case Layout::Both: return Role::BrowserMock;
        case Layout::Top: return top?Role::BrowserMock:Role::AppMock;
        case Layout::Bottom: return top?Role::AppMock:Role::BrowserMock;
        case Layout::Hidden: return Role::AppMock;
        case Layout::Video: return Role::VideoMock;
        }
        return Role::AppMock;
    }
};
inline const char* layoutName(Layout layout) {
    switch(layout) {
    case Layout::Both:return "BOTH";
    case Layout::Top:return "TOP ONLY";
    case Layout::Bottom:return "BOTTOM ONLY";
    case Layout::Hidden:return "HIDDEN";
    case Layout::Video:return "DUAL VIDEO";
    }
    return "UNKNOWN";
}
struct Color { uint8_t r,g,b; };
// BGR8 buffers from gfxGetFramebuffer are column-major with bottom-up rows.
struct Surface {
    uint8_t* data;
    size_t size;
    unsigned width,height;
    bool valid() const {
        return data && (width==320||width==400) && height==240 &&
               size>=static_cast<size_t>(width)*height*3;
    }
    void pixel(int x,int y,Color c) const {
        if(!valid()||x<0||y<0||static_cast<unsigned>(x)>=width||static_cast<unsigned>(y)>=height)return;
        const size_t i=(static_cast<size_t>(x)*height+(height-1-static_cast<unsigned>(y)))*3;
        data[i]=c.b;data[i+1]=c.g;data[i+2]=c.r;
    }
    void rect(int x,int y,int w,int h,Color c) const {
        for(int j=y;j<y+h;++j)for(int i=x;i<x+w;++i)pixel(i,j,c);
    }
};
// Original 5x7 bitmap glyphs, diagnostic labels only.
inline const uint8_t* glyph(char ch) {
    static const uint8_t letters[26][7]={
      {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},
      {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
      {14,17,16,23,17,17,14},{17,17,17,31,17,17,17},{31,4,4,4,4,4,31},
      {7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
      {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},
      {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
      {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
      {17,17,17,17,17,10,4},{17,17,17,21,21,27,17},{17,17,10,4,10,17,17},
      {17,17,10,4,4,4,4},{31,1,2,4,8,16,31}
    };
    static const uint8_t digits[10][7]={
      {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
      {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
      {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
      {14,17,17,15,1,1,14}
    };
    static const uint8_t blank[7]={0};
    if(ch>='A'&&ch<='Z')return letters[ch-'A'];
    if(ch>='0'&&ch<='9')return digits[ch-'0'];
    return blank;
}
inline void text(const Surface& s,int x,int y,const char* p,Color c,unsigned scale=1) {
    for(;*p&&x+5*static_cast<int>(scale)<=static_cast<int>(s.width);++p,x+=6*scale) {
        const uint8_t* rows=glyph(*p);
        for(int r=0;r<7;++r)for(int col=0;col<5;++col)
            if(rows[r]&(1u<<(4-col)))s.rect(x+col*scale,y+r*scale,scale,scale,c);
    }
}
inline void render(const Surface& s,const State& state,bool top) {
    if(!s.valid())return;
    constexpr Color white{232,242,250}, weak{149,182,204}, border{61,87,107};
    const Role role=state.role(top);
    const Color background=role==Role::AppMock?Color{45,31,62}:Color{15,33,49};
    const Color accent=role==Role::AppMock?Color{205,150,248}:Color{100,218,239};
    s.rect(0,0,s.width,s.height,background);
    text(s,12,10,top?"TOP SCREEN":"BOTTOM SCREEN",weak);
    text(s,12,28,layoutName(state.layout),accent,2);
    text(s,12,52,role==Role::BrowserMock?"BROWSER MOCK":role==Role::AppMock?"APP MOCK":"VIDEO MOCK",white,2);
    s.rect(12,76,s.width-24,88,border);
    s.rect(15,79,s.width-30,82,background);
    if(role==Role::AppMock) {
        text(s,23,92,"OTHER APP PLACEHOLDER",white);
        text(s,23,117,"NO REAL APP IS RUNNING",weak);
    } else {
        // A synthetic moving bar stands in for a browser surface or video.
        unsigned span=s.width-64;
        unsigned x=state.ticks%span;
        s.rect(24+x,90,16,62,accent);
        text(s,23,141,role==Role::VideoMock?"SYNTHETIC VIDEO MOTION":"SYNTHETIC PAGE MOTION",white);
    }
    // Counter advances even when the synthetic browser has no visible pane.
    s.rect(12,173,s.width-24,5,border);
    s.rect(12,173,state.ticks%(s.width-24),5,accent);
    text(s,12,183,state.paused?"MOCK CLOCK PAUSED":"MOCK CLOCK RUNNING",weak);
    text(s,12,199,"A NEXT MODE   X PAUSE",white);
    text(s,12,212,"B RESET       START EXIT",white);
}
}
