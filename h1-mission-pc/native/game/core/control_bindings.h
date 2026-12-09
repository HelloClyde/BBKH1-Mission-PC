#ifndef MISSION_CONTROL_BINDINGS_H
#define MISSION_CONTROL_BINDINGS_H
#include <stdint.h>

enum { MISSION_CONTROL_COUNT = 17 };
/** Upgrade only the complete original preset; leave custom bindings untouched. */
int controls_upgrade_defaults(uint16_t bindings[MISSION_CONTROL_COUNT]);
/** Enable WASD only when none of those keys is assigned to another action. */
int controls_wasd_available(const uint16_t bindings[MISSION_CONTROL_COUNT]);
#endif
