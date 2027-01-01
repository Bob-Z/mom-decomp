#include "mom.h"
#include <stdio.h>
void dbg_probe(void);
void dbg_probe(void) {
    printf("DBG 9ec2=%x 9ec4=%x bd92=%x bd9c=%x 9cb4=%x 9cb6=%x\n",
        WRD16(0x9ec2), WRD16(0x9ec4), WRD16(0xbd92), WRD16(0xbd9c),
        WRD16(0x9cb4), WRD16(0x9cb6));
}
