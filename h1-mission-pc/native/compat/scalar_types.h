#ifndef RECOVERED_TYPES_H
#define RECOVERED_TYPES_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "platform/api_tables.h"
typedef uint8_t undefined,undefined1,byte,uchar; typedef uint16_t undefined2,ushort; typedef uint32_t undefined3,undefined4,uint,ulong; typedef uint64_t undefined8,ulonglong; typedef int64_t longlong; typedef uint32_t code();
typedef struct __attribute__((packed)) { unsigned value:24; } packed24;
#define FIELD1(v,n) (*(uint8_t *)((uint8_t *)&(v)+(n)))
#define FIELD2(v,n) (*(uint16_t *)((uint8_t *)&(v)+(n)))
#define FIELD3(v,n) (((packed24 *)((uint8_t *)&(v)+(n)))->value)
#define FIELD4(v,n) (*(uint32_t *)((uint8_t *)&(v)+(n)))
#define FIELD8(v,n) (*(uint64_t *)((uint8_t *)&(v)+(n)))
void native_trap(unsigned reason);
#define trap(n) native_trap(n)
#define CONCAT22(a,b) (((uint32_t)(a)<<16) | ((uint32_t)(b)&0xffffu))
#define CONCAT31(a,b) (((uint32_t)(a)<<8) | ((uint32_t)(b)&0xffu))
#define CONCAT44(a,b) (((uint64_t)(a)<<32) | ((uint64_t)(b)&0xffffffffu))
#endif
