// SPDX-License-Identifier: GPL-3.0-or-later
#include "screen_lab.hpp"
#include <cassert>
#include <vector>
#include <iostream>
int main(){
    using namespace r9;
    State s;
    assert(s.role(true)==Role::BrowserMock&&s.role(false)==Role::BrowserMock);
    s.next();assert(s.role(true)==Role::BrowserMock&&s.role(false)==Role::AppMock);
    s.next();assert(s.role(true)==Role::AppMock&&s.role(false)==Role::BrowserMock);
    s.next();assert(s.role(true)==Role::AppMock&&s.role(false)==Role::AppMock);
    s.step();assert(s.ticks==1);
    s.paused=true;s.step();assert(s.ticks==1);
    s.paused=false;s.step();assert(s.ticks==2);
    s.next();assert(s.role(true)==Role::VideoMock&&s.role(false)==Role::VideoMock);
    s.next();assert(s.layout==Layout::Both&&s.ticks==2);
    s.reset();assert(s.ticks==0&&!s.paused);
    for(unsigned w:{320u,400u}){
        const size_t size=w*240*3;
        std::vector<uint8_t> b(size+16,0xA5);
        Surface f{b.data()+8,size,w,240};
        f.pixel(0,0,{1,2,3});
        assert(b[8+239*3]==3&&b[8+239*3+1]==2&&b[8+239*3+2]==1);
        f.pixel(w-1,239,{4,5,6});
        assert(b[8+(w-1)*240*3]==6);
        f.pixel(-1,0,{0,0,0});f.pixel(w,240,{0,0,0});
        for(int mode=0;mode<5;++mode){
            render(f,s,w==400);s.next();s.step();
            for(unsigned i=0;i<8;++i)assert(b[i]==0xA5&&b[size+8+i]==0xA5);
        }
        Surface wrong{b.data()+8,size-1,w,240};
        assert(!wrong.valid());
    }
    std::cout<<"PASS: role mapping, wraparound, hidden clock, pause/reset, rotated BGR and guard bytes\n";
}
