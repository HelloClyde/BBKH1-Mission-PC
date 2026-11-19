#ifndef MISSION_H
#define MISSION_H
#include <stdint.h>
#include <stdio.h>
#include "h1_pc.h"
typedef struct Mission {
    uint32_t r[32], hi, lo, pc, heap;
    uint8_t *ram;
    H1Pc *host;
    FILE *files[64], *trace;
    uint32_t seen[5][1024];
    uint64_t blocks, limit_ms;
    int quit, failed;
    uint32_t timer_ms, next_timer;
    uint32_t *screen;
    uint32_t *frames[64], ctx_fg[64], ctx_bg[64], ctx_font[64], rng;
    uint32_t fg, bg, font;
    uint32_t events[64][3], event_read, event_write;
    FILE *script;
    unsigned script_ms, script_down, script_code;
    uint32_t audio_device, volume;
    struct MissionVoice *voices[8];
    uint64_t audio_samples, audio_nonzero;
} Mission;
int mission_audio(Mission *m,unsigned off,uint32_t *result);
void mission_audio_close(Mission *m);
void mission_pump(Mission *m);
int mission_graphics(Mission *m, unsigned off, uint32_t *result);
void mission_present(Mission *m);
uint32_t mission_text_dialog(Mission *m,uint32_t title,uint32_t destination,uint32_t capacity);
char *mission_to_gbk(const char *utf8);
uint32_t mission_alloc(Mission *m, uint32_t size);
void mission_free(Mission *m, uint32_t ptr);
uint8_t *mission_ptr(Mission *m, uint32_t a, uint32_t n);
uint8_t mission_ld8(Mission *m, uint32_t a);
uint16_t mission_ld16(Mission *m, uint32_t a);
uint32_t mission_ld32(Mission *m, uint32_t a);
void mission_st8(Mission *m, uint32_t a, uint32_t v);
void mission_st16(Mission *m, uint32_t a, uint32_t v);
void mission_st32(Mission *m, uint32_t a, uint32_t v);
uint32_t mission_lwlr(Mission *m, uint32_t a, uint32_t v, int left);
void mission_swlr(Mission *m, uint32_t a, uint32_t v, int left);
void mission_div(Mission *m, uint32_t a, uint32_t b, int sign);
uint32_t mission_clz(uint32_t v);
uint32_t mission_fault(Mission *m, uint32_t pc, const char *why);
uint32_t mission_dispatch(Mission *m, uint32_t pc);
uint32_t mission_service(Mission *m, uint32_t pc);
#endif
