/** Check preset migration without modifying any player's configuration or save. */
#include "game/core/control_bindings.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"FAIL controls line %d: %s\n",__LINE__,#x); return 1; } } while(0)
int main(void)
{
    const uint16_t original[] = {21,23,25,30,31,35,36,32,33,44,45,16,17,18,19,20,46};
    uint16_t bindings[MISSION_CONTROL_COUNT], before[MISSION_CONTROL_COUNT];
    memcpy(bindings,original,sizeof(bindings));CHECK(!controls_wasd_available(bindings));
    CHECK(controls_upgrade_defaults(bindings));CHECK(controls_wasd_available(bindings));
    CHECK(bindings[3]==36 && bindings[4]==37 && bindings[7]==16 && bindings[8]==18);
    for(unsigned i=0;i<MISSION_CONTROL_COUNT;++i)
        for(unsigned j=i+1;j<MISSION_CONTROL_COUNT;++j)CHECK(bindings[i]!=bindings[j]);
    memcpy(before,bindings,sizeof(before));CHECK(!controls_upgrade_defaults(bindings));
    CHECK(!memcmp(before,bindings,sizeof(before)));
    for(unsigned edited=0;edited<MISSION_CONTROL_COUNT;++edited) {
        memcpy(bindings,original,sizeof(bindings));bindings[edited]=50;
        memcpy(before,bindings,sizeof(before));CHECK(!controls_upgrade_defaults(bindings));
        CHECK(!memcmp(before,bindings,sizeof(before)));
    }
    const uint16_t movement[]={17,30,31,32};
    for(unsigned i=0;i<4;++i) {
        memcpy(bindings,original,sizeof(bindings));CHECK(controls_upgrade_defaults(bindings));
        bindings[3]=movement[i];CHECK(!controls_wasd_available(bindings));
    }
    puts("PASS untouched legacy preset -> WASD/J/K; unique shortcuts, idempotence, 17 custom layouts preserved, movement conflicts");
    return 0;
}
