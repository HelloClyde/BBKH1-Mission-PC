#ifndef PLATFORM_H
#define PLATFORM_H
#include <stdint.h>
#include <stdio.h>
#include <setjmp.h>
#include "h1_pc.h"
typedef struct PcRuntime {
 H1Pc *host; FILE *files[64], *trace; uint32_t seen[5][1024];
 uint64_t limit_ms; int quit,failed; uint32_t timer_ms,next_timer;
 uint32_t *screen,*frames[64],ctx_fg[64],ctx_bg[64],ctx_font[64],rng;
 uint32_t fg,bg,font,events[64][3],event_read,event_write;
 FILE *script;unsigned script_ms,script_down,script_code;
 uint32_t audio_device,volume;struct MissionVoice *voices[8];
 uint64_t audio_samples,audio_nonzero; const uint32_t *arguments;
 jmp_buf exit_point;
} PcRuntime;
extern PcRuntime platform;
uint32_t platform_call(unsigned table,unsigned offset,const uint32_t *arguments);
uint32_t platform_invoke(PcRuntime *,unsigned,unsigned,const uint32_t *);
uint8_t *mission_ptr(PcRuntime *,uint32_t,uint32_t);
uint8_t mission_ld8(PcRuntime *,uint32_t);uint16_t mission_ld16(PcRuntime *,uint32_t);uint32_t mission_ld32(PcRuntime *,uint32_t);
void mission_st8(PcRuntime *,uint32_t,uint32_t);void mission_st16(PcRuntime *,uint32_t,uint32_t);void mission_st32(PcRuntime *,uint32_t,uint32_t);
uint32_t mission_alloc(PcRuntime *,uint32_t);void mission_free(PcRuntime *,uint32_t);
uint32_t mission_fault(PcRuntime *,uint32_t,const char *);
void mission_pump(PcRuntime *);int mission_graphics(PcRuntime *,unsigned,uint32_t *);void mission_present(PcRuntime *);
uint32_t mission_text_dialog(PcRuntime *,uint32_t,uint32_t,uint32_t);char *mission_to_gbk(const char *);
int mission_audio(PcRuntime *,unsigned,uint32_t *);void mission_audio_close(PcRuntime *);
#endif
