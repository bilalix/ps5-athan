#include "native-ui-mock/demo_renderer.hpp"
#include "../probes/native-audio/audio_probe.h"
#include <cassert>
#include <cstdlib>
#include <ctime>
int app_probe_main();
namespace { int mode=0,calls=0; std::time_t fake_time=100; }
extern "C" int probe_test_clock_gettime(clockid_t,struct timespec *t) noexcept {
    t->tv_sec=fake_time;t->tv_nsec=0;return mode==1?-1:0;
}
extern "C" struct native_audio_result native_audio_run(void){
    ++calls;assert(calls==1);native_audio_result r{};r.handle=7;r.route_after=1;r.tone_attempted=1;r.frames=48128;return r;
}
void ps5::demo::Canvas::clear(Color) noexcept {}
void ps5::demo::Canvas::text(unsigned x,unsigned y,std::string_view s,unsigned scale,Color) noexcept {
    assert(x+s.size()*6*scale<=1920 && y+8*scale<=1080);
}
[[noreturn]] void ps5::demo::run_frames(DrawScene draw,std::string_view) noexcept {
    Canvas canvas;
    for(auto t:{100,100,101,102,103,104,90,300,1000}) { fake_time=t;draw(canvas); }
    assert(calls==(mode==1?0:1));std::exit(0);
}
int main(int argc,char **argv){assert(argc==2);mode=std::atoi(argv[1]);app_probe_main();}
