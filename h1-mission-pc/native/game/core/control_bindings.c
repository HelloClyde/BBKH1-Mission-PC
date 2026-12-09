#include "game/core/control_bindings.h"
#include <string.h>

/** Apply the new preset only to untouched factory controls, including old installs. */
int controls_upgrade_defaults(uint16_t bindings[MISSION_CONTROL_COUNT])
{
    static const uint16_t original[] = {
        21,23,25,30,31,35,36,32,33,44,45,16,17,18,19,20,46
    };
    /* Y/I/P panels, J/K attacks, H/L map/quests, Q/E potions, Z/X loot/HUD,
     * R/T/F/G/C/V skill shortcuts. WASD remains exclusively movement. */
    static const uint16_t modern[] = {
        21,23,25,36,37,35,38,16,18,44,45,19,20,33,34,46,47
    };
    if (memcmp(bindings, original, sizeof(original))) return 0;
    memcpy(bindings, modern, sizeof(modern));
    return 1;
}

/** A custom shortcut must keep its action rather than also moving the character. */
int controls_wasd_available(const uint16_t bindings[MISSION_CONTROL_COUNT])
{
    for (unsigned i = 0; i < MISSION_CONTROL_COUNT; ++i)
        if (bindings[i] == 17 || bindings[i] == 30 || bindings[i] == 31 || bindings[i] == 32)
            return 0;
    return 1;
}
