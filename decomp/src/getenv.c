/* 0x25B3 - getenv-like lookup in the DS:0x5288 environment pointer table.
 *
 * DS:0x5288 points to a table of near pointers (word each). Each pointer
 * references a NUL-terminated "NAME=value" string. The function returns a
 * near pointer to the value (the char after '=') or 0 if not found.
 *
 * Confidence: high - direct translation of the 26-instruction routine.
 */
#include "mom.h"

u16 FUNC_025B3(u16 name_off) {
    u16 p = name_off;
    u16 first;
    u16 len = 0;
    u16 slot;
    u16 ent;

    if (p == 0) return 0;
    first = NRD8(p);
    /* strlen */
    while (NRD8((u16)(p + len)) != 0) len++;
    if (len == 0) return 0;

    slot = NRD16(0x5288);
    if (slot == 0) return 0;

    for (;;) {
        u16 i;
        ent = NRD16(slot);
        if (ent == 0) return 0;
        if (NRD8(ent) == 0) return 0;
        if (NRD8(ent) != (u8)first) { slot = (u16)(slot + 2); continue; }
        if (NRD8((u16)(ent + len)) != (u8)'=') { slot = (u16)(slot + 2); continue; }
        for (i = 0; i < len && NRD8((u16)(ent + i)) == NRD8((u16)(name_off + i)); ++i)
            ;
        if (i == len)
            return (u16)(ent + len + 1); /* point past '=' */
        slot = (u16)(slot + 2);
    }
}
