#ifndef MISSION_PORTABLE_ADDRESS_H
#define MISSION_PORTABLE_ADDRESS_H
#include <stdint.h>

/** Backing storage for the recovered address window; all other offsets remain unchanged. */
extern uint32_t portable_data_storage;

/** Lower a complete recovered-data span to its reserved backing block before bounds checks. */
static inline uint64_t mission_data_address(uint64_t address, uint64_t bytes)
{
    if (portable_data_storage && address >= 0x83c00000u && address <= 0x83ce0000u &&
        bytes <= 0x83ce0000u - address)
        return portable_data_storage + address - 0x83c00000u;
    return address;
}
#endif
