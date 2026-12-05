/* Host-only test of the real app audio core; no console APIs or sound. */
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../probes/native-audio/audio_probe.h"
#include "../probes/audio-diagnostic/audio_diagnostic_api.h"
static int mode, opens, outputs, closes;
static unsigned frames;
int32_t sceAudioOutInit(void) { return mode == 1 ? -1 : 0; }
int32_t sceUserServiceInitialize(void *p) { assert(p == NULL); return 0; }
int32_t sceUserServiceGetInitialUser(int32_t *u) { *u = 314159; return mode == 9 ? -1 : 0; }
int32_t sceAudioOutOpen(int32_t u,int32_t t,int32_t i,uint32_t b,uint32_t r,uint32_t f) {
    opens++; assert(t==0 && i==0 && b==256 && r==48000 && f==1);
    assert(u==314159 || u==255);
    if(mode==2 || (mode==7 && u==314159)) return -5;
    return 7;
}
int32_t sceAudioOutGetPortState(int32_t h,struct athan_audio_port_state *s) {
    assert(h==7); memset(s,0,sizeof(*s)); s->output=mode==8?0:1; return mode==6?-1:0;
}
int32_t sceAudioOutSetVolume(int32_t h,int32_t m,int32_t *v) {
    assert(h==7 && m==3); for(int i=0;i<8;i++)assert(v[i]==32768);return mode==5?-1:0;
}
int32_t sceAudioOutOutput(int32_t h,const void *p) {
    const int16_t *s=p; assert(h==7); outputs++;
    if(mode==3 && outputs==2)return -5;
    for(unsigned i=0;i<256;i++) {
        assert(s[i*2]>=-512 && s[i*2]<=512 && s[i*2]==s[i*2+1]);
        if(frames+i==0 || frames+i==47999 || frames+i>=48000)assert(s[i*2]==0);
    }
    frames+=256;return 256;
}
int32_t sceAudioOutClose(int32_t h){assert(h==7);closes++;return mode==4?-1:0;}
int main(int argc,char **argv){
    assert(argc==2);mode=atoi(argv[1]);struct native_audio_result r=native_audio_run();
    assert(opens==(mode==1?0:(mode==2||mode==7)?2:1));
    assert(closes==((mode==1||mode==2)?0:1));
    if(mode==0||mode==4||mode==7||mode==9){assert(outputs==189 && frames==48384 && r.frames==48128 && r.tone_attempted);}
    if(mode==1||mode==2||mode==5||mode==6||mode==8)assert(outputs==0 && !r.tone_attempted);
    if(mode==3)assert(outputs==2 && r.frames==256 && closes==1);
    if(mode==4)assert(r.close_rc<0);
    if(mode==7||mode==9)assert(!r.active_user);
    if(mode==0)assert(r.active_user);
    return 0;
}
