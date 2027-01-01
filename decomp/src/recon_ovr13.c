/* Overlay function reconstruction: OVR_0FA31 (0x3EA11).
 *
 * Draws one page of the spell-book style list panel.  The index returned by
 * FUNC_03E5B is revalidated against the entry count [0x9078] and the visible
 * count [0x908A] and, when positive, stored minus one at [0x907C] (the
 * selected entry).  The frame and the two title lines are drawn with
 * FUNC_008CC / FUNC_016D3; then one row per entry is drawn, [0x9088]
 * selecting the wide variant whose x positions also add the [0x90FE]
 * width, followed by the border decorations.  Finally the string table at
 * [0x9076] is walked and every entry drawn through FUNC_00F9F.
 */
#include "mom.h"

/* 0x19FE - alternate entry of the 0x19EC9 record builder (a shared code
 * fragment entered with registers already set up); not declared in mom.h. */
void FUNC_019FE(u16 a, u16 b);

/* 8086 `imul r16`: signed 16 x 16 keeping the low word. */
static u16 ovr13_imul(u16 a, u16 b) {
    return (u16)((s16)a * (s16)b);
}

/* The original's `cdq; sub ax,dx; sar ax,1`: signed halving truncated
 * toward zero. */
static u16 ovr13_half(u16 v) {
    return (u16)(s16)((s16)v / 2);
}

void OVR_0FA31(void) {
    u16 di, si;
    u16 t1, t2, t3;
    u16 x, y, row;

    di = FUNC_03E5B();
    if ((s16)di > (s16)NRD16(0x908a) || (s16)di > (s16)NRD16(0x9078))
        di = 0;
    if ((s16)di > 0)
        NWR16(0x907c, (u16)(di - 1));

    FUNC_00EEF();
    FUNC_008CC(NRD16(0x9086), NRD16(0x9084), NRD16(0x9082), NRD16(0x9080));
    FUNC_016D3(NRD16(0x9086), NRD16(0x9084), NRD16(0x910a));
    t1 = FUNC_01AA5(NRD16(0x910a));
    FUNC_016D3((u16)(NRD16(0x9086) + t1), NRD16(0x9084), NRD16(0x9106));
    FUNC_008CC(NRD16(0x9086), NRD16(0x9084),
               (u16)(NRD16(0x9082) - 5), NRD16(0x9080));

    if (NRD16(0x9088) == 0) {
        for (si = 0; (s16)si < (s16)(u16)(NRD16(0x9078) - 1); si++) {
            u16 sel = (u16)(si == NRD16(0x907c) ? 1 : 0);
            FUNC_019FE(NRD16((u16)(0x90ea + si * 2)), sel);
            FUNC_019FE(NRD16((u16)(0x90d6 + si * 2)), sel);
            t3 = NRD16((u16)(0x90ea + si * 2));
            t1 = FUNC_01AB9(NRD16(0x9106));
            t2 = FUNC_01AB9(NRD16(0x90ea));
            y = (u16)(NRD16(0x9084) + t1 + ovr13_imul(t2, si));
            x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)));
            FUNC_016D3(x, y, t3);
        }
        {
            u16 sel = (u16)((u16)(NRD16(0x9078) - 1) == NRD16(0x907c) ? 1 : 0);
            FUNC_019FE(NRD16(0x90fc), sel);
            FUNC_019FE(NRD16(0x90e8), sel);
        }
        t2 = FUNC_01AB9(NRD16(0x90ea));
        row = (u16)(NRD16(0x9078) - 1);
        t1 = FUNC_01AB9(NRD16(0x9106));
        y = (u16)(NRD16(0x9084) + t1 + ovr13_imul(t2, row));
        x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)));
        FUNC_016D3(x, y, NRD16(0x90fc));

        t2 = FUNC_01AB9(NRD16(0x90ea));
        row = (u16)(NRD16(0x9078) - 1);
        t1 = FUNC_01AB9(NRD16(0x9106));
        y = (u16)(NRD16(0x9084) + t1 + ovr13_imul(t2, row));
        x = (u16)(NRD16(0x9082) - FUNC_01AA5(NRD16(0x9102)) + 1);
        FUNC_016D3(x, y, NRD16(0x90e8));
    } else {
        for (si = 0; (s16)si < (s16)(u16)(NRD16(0x9078) - 1); si++) {
            u16 sel = (u16)(si == NRD16(0x907c) ? 1 : 0);
            FUNC_019FE(NRD16((u16)(0x90ea + si * 2)), sel);
            FUNC_019FE(NRD16((u16)(0x90d6 + si * 2)), sel);

            t3 = NRD16((u16)(0x90ea + si * 2));
            t1 = FUNC_01AB9(NRD16(0x9106));
            t2 = FUNC_01AB9(NRD16(0x90ea));
            y = (u16)(NRD16(0x9084) + t1 + ovr13_imul(t2, si));
            x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)));
            x = (u16)(x + FUNC_01AA5(NRD16(0x90fe)));
            FUNC_016D3(x, y, t3);

            t3 = NRD16((u16)(0x90d6 + si * 2));
            t1 = FUNC_01AB9(NRD16(0x9106));
            t2 = FUNC_01AB9(NRD16(0x90ea));
            y = (u16)(NRD16(0x9084) + t1 + ovr13_imul(t2, si));
            x = (u16)(NRD16(0x9082) - FUNC_01AA5(NRD16(0x9102)) + 1);
            FUNC_016D3(x, y, t3);
        }
        {
            u16 sel = (u16)((u16)(NRD16(0x9078) - 1) == NRD16(0x907c) ? 1 : 0);
            FUNC_019FE(NRD16(0x90fc), sel);
            FUNC_019FE(NRD16(0x90e8), sel);
        }
        t2 = FUNC_01AB9(NRD16(0x90ea));
        row = (u16)(NRD16(0x9078) - 1);
        t1 = FUNC_01AB9(NRD16(0x9106));
        y = (u16)(NRD16(0x9084) + t1 + ovr13_imul(t2, row));
        x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)));
        x = (u16)(x + FUNC_01AA5(NRD16(0x90fe)));
        FUNC_016D3(x, y, NRD16(0x90fc));

        t2 = FUNC_01AB9(NRD16(0x90ea));
        row = (u16)(NRD16(0x9078) - 1);
        t1 = FUNC_01AB9(NRD16(0x9106));
        y = (u16)(NRD16(0x9084) + t1 + ovr13_imul(t2, row));
        x = (u16)(NRD16(0x9082) - FUNC_01AA5(NRD16(0x9102)) + 1);
        FUNC_016D3(x, y, NRD16(0x90e8));

        /* Border decorations of the wide variant. */
        t3 = NRD16(0x90fe);
        t1 = FUNC_01AB9(NRD16(0x9106));
        t2 = FUNC_01AB9(NRD16(0x90d0));
        y = (u16)(NRD16(0x9084) + t1 + t2);
        x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)));
        FUNC_016D3(x, y, t3);

        t3 = NRD16(0x90cc);
        t1 = FUNC_01AB9(NRD16(0x9106));
        y = (u16)(NRD16(0x9084) + t1 + 3);
        x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)) + 4);
        FUNC_016D3(x, y, t3);

        t3 = NRD16(0x90ca);
        t1 = FUNC_01AB9(NRD16(0x9104));
        t2 = FUNC_01AB9(NRD16(0x90ca));
        y = (u16)((u16)(NRD16(0x9080) - t1 - 2) - t2);
        x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)) + 4);
        FUNC_016D3(x, y, t3);

        t3 = NRD16(0x90d0);
        t1 = FUNC_01AB9(NRD16(0x9106));
        y = (u16)(NRD16(0x9084) + t1);
        x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)));
        FUNC_016D3(x, y, t3);

        t3 = NRD16(0x90ce);
        t1 = FUNC_01AB9(NRD16(0x9104));
        y = (u16)(NRD16(0x9080) - t1);
        x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)));
        FUNC_016D3(x, y, t3);
    }

    FUNC_008CC(NRD16(0x9086), NRD16(0x9084), NRD16(0x9082), NRD16(0x9080));

    t3 = NRD16(0x9104);
    t1 = FUNC_01AB9(NRD16(0x9104));
    y = (u16)(NRD16(0x9080) - t1 + 1);
    x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)));
    FUNC_016D3(x, y, t3);

    t3 = NRD16(0x9108);
    t1 = FUNC_01AB9(NRD16(0x9108));
    y = (u16)(NRD16(0x9080) - t1 + 1);
    FUNC_016D3(NRD16(0x9086), y, t3);

    t3 = NRD16(0x9102);
    t2 = NRD16(0x9084);
    t1 = FUNC_01AA5(NRD16(0x9102));
    x = (u16)(NRD16(0x9082) - t1 + 1);
    FUNC_016D3(x, t2, t3);

    t3 = NRD16(0x9100);
    t1 = FUNC_01AB9(NRD16(0x9100));
    y = (u16)(NRD16(0x9080) - t1 + 1);
    t2 = FUNC_01AA5(NRD16(0x9100));
    x = (u16)(NRD16(0x9082) - t2 + 1);
    FUNC_016D3(x, y, t3);

    FUNC_009F9(4, 0x34d3);
    FUNC_00A3D(0xfb);
    FUNC_00D4D((u16)(ovr13_half((u16)(NRD16(0x9086) + NRD16(0x9082))) + 1),
               (u16)(NRD16(0x9084) + 5), NRD16(0x9074));
    FUNC_009F9(4, 0x34ce);
    FUNC_00A3D(0x14);
    FUNC_00D4D(ovr13_half((u16)(NRD16(0x9086) + NRD16(0x9082))),
               (u16)(NRD16(0x9084) + 4), NRD16(0x9074));
    FUNC_00923();
    FUNC_0088A(4, 1, 0, 0);   /* only two words pushed */

    for (si = 0; (s16)si < (s16)NRD16(0x9078) &&
                  (s16)si < (s16)NRD16(0x908a); si++) {
        if (si == NRD16(0x907c)) {
            FUNC_0096B(0xb2);
            FUNC_00A3D(0xb6);
        } else {
            FUNC_0096B(0xb6);
            FUNC_00A3D(0x35);
        }
        t3 = NRD16((u16)(NRD16(0x9076) +
                         (u16)((u16)(si + NRD16(0x907a)) << 1)));
        t1 = FUNC_01AB9(NRD16(0x9106));
        t2 = FUNC_01AB9(NRD16(0x90ea));
        y = (u16)(NRD16(0x9084) + t1 + ovr13_imul(t2, si) + 2);
        x = (u16)(NRD16(0x9086) + FUNC_01AA5(NRD16(0x910a)));
        if (NRD16(0x9088) == 1)
            x = (u16)(x + FUNC_01AA5(NRD16(0x90fe)));
        FUNC_00F9F((u16)(x + 4), y, t3);
    }
}
