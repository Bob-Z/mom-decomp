/* Auto-generated C skeletons for MAGIC.EXE.
 * Reference only - reconstruct real bodies in decomp/src/.
 * argN = [bp+N] stack argument, locN = [bp-N] local (16-bit).
 */

/* FUNC_00031  0x000031  near  size=12  callers=0 */
u16 FUNC_00031(void) {
    /* 6 instructions:
     * 000031: e81100         call     0x45    ; call -> FUNC_00045
     * 000034: fa             cli      
     * 000035: 8ed0           mov      ss, ax
     * 000037: 8be2           mov      sp, dx
     * 000039: fb             sti      
     * 00003a: ff6e00         ljmp     [bp]
     */
    /* TODO: translate to C */
    return 0;
}

/* FUNC_00045  0x000045  near  size=83  callers=1 */
u16 FUNC_00045(void) {
    /* 32 instructions:
     * 000045: 8ccb           mov      bx, cs
     * 000047: 8edb           mov      ds, bx
     * 000049: 8c061a00       mov      word ptr [0x1a], es
     * 00004d: a31c00         mov      word ptr [0x1c], ax
     * 000050: 8cc0           mov      ax, es
     * 000052: 01061e00       add      word ptr [0x1e], ax
     * 000056: 01062600       add      word ptr [0x26], ax
     * 00005a: fd             std      
     * 00005b: 26a10200       mov      ax, word ptr es:[2]
     * 00005f: bb8a7b         mov      bx, 0x7b8a
     * 000062: b104           mov      cl, 4
     * 000064: d3eb           shr      bx, cl
     * 000066: 2bc3           sub      ax, bx
     * 000068: 8ec0           mov      es, ax
     * 00006a: bf7711         mov      di, 0x1177
     * 00006d: 83e7fe         and      di, 0xfffe
     * 000070: 8bf7           mov      si, di
     * 000072: b97911         mov      cx, 0x1179
     * 000075: d1e9           shr      cx, 1
     * 000077: f3a5           rep movsw word ptr es:[di], word ptr [si]
     * 000079: fc             cld      
     * 00007a: 8ed8           mov      ds, ax
     * 00007c: ba7b7b         mov      dx, 0x7b7b
     * 00007f: 83e2fe         and      dx, 0xfffe
     * 000082: 83ea02         sub      dx, 2
     * 000085: 8bea           mov      bp, dx
     * 000087: 3e894600       mov      word ptr ds:[bp], ax
     * 00008b: 83ed02         sub      bp, 2
     * 00008e: b93d00         mov      cx, 0x3d
     * 000091: 3e894e00       mov      word ptr ds:[bp], cx
     * 000095: 8bd5           mov      dx, bp
     * 000097: c3             ret      
     */
    /* TODO: translate to C */
    return 0;
}

/* FUNC_002E3  0x0002e3  far  size=57  callers=0 */
u16 FUNC_002E3(u16 a6, u16 a10) {
    /* 30 instructions:
     * 0002e3: 55             push     bp
     * 0002e4: 8bec           mov      bp, sp
     * 0002e6: 57             push     di
     * 0002e7: 56             push     si
     * 0002e8: 1e             push     ds
     * 0002e9: 06             push     es
     * 0002ea: 8b1e1e00       mov      bx, word ptr [0x1e]
     * 0002ee: c57606         lds      si, ptr [bp + 6]
     * 0002f1: 8b04           mov      ax, word ptr [si]
     * 0002f3: 8b5402         mov      dx, word ptr [si + 2]
     * 0002f6: 8eda           mov      ds, dx
     * 0002f8: 8bf0           mov      si, ax
     * 0002fa: 8b4e0a         mov      cx, word ptr [bp + 0xa]
     * 0002fd: d1e9           shr      cx, 1
     * 0002ff: d1e9           shr      cx, 1
     * 000301: 8b3c           mov      di, word ptr [si]
     * 000303: 8b5402         mov      dx, word ptr [si + 2]
     * 000306: 03d3           add      dx, bx
     * 000308: 8ec2           mov      es, dx
     * 00030a: 26011d         add      word ptr es:[di], bx
     * 00030d: 83c604         add      si, 4
     * 000310: e2ef           loop     0x301
     * 000312: 33c0           xor      ax, ax
     * 000314: 8bd0           mov      dx, ax
     * 000316: 07             pop      es
     * 000317: 1f             pop      ds
     * 000318: 5e             pop      si
     * 000319: 5f             pop      di
     * 00031a: 5d             pop      bp
     * 00031b: cb             retf     
     */
    /* TODO: translate to C */
    return 0;
}

/* FUNC_0031C  0x00031c  far  size=42  callers=0 */
u16 FUNC_0031C(u16 a6) {
    /* 19 instructions:
     * 00031c: 55             push     bp
     * 00031d: 8bec           mov      bp, sp
     * 00031f: 1e             push     ds
     * 000320: c45e06         les      bx, ptr [bp + 6]
     * 000323: 8cc8           mov      ax, cs
     * 000325: 8ed8           mov      ds, ax
     * 000327: ba7b75         mov      dx, 0x757b
     * 00032a: 268917         mov      word ptr es:[bx], dx
     * 00032d: 268c5f02       mov      word ptr es:[bx + 2], ds
     * 000331: 2e8b1e2000     mov      bx, word ptr cs:[0x20]
     * 000336: b90001         mov      cx, 0x100
     * 000339: b43f           mov      ah, 0x3f
     * 00033b: cd21           int      0x21
     * 00033d: 7302           jae      0x341    ; -> 0x341
     * 00033f: 33c0           xor      ax, ax
     * 000341: 33d2           xor      dx, dx
     * 000343: 1f             pop      ds
     * 000344: 5d             pop      bp
     * 000345: cb             retf     
     */
    /* TODO: translate to C */
    return 0;
}

