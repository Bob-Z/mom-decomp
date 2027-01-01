/* Overlay function reconstruction, seventh batch (see recon_ovr.c for the
 * conventions).  Same flat-memory model: NRD8/NRD16/NWR8/NWR16 are
 * DS-relative accesses, unresolved callees are only declared here. */
#include "mom.h"

/* 0x4608f - alternate entry inside OVR_17073 (0x46053, reconstructed in
 * overlay.c): it compares the running 32-bit sum kept in [bp-2]/[bp-4] with
 * the record target at +0x6B60/+0x6B5E, adds 0xA when +0x696E is set and
 * then pops di/si/bp and returns through the caller's frame.  Declared only;
 * the original calls it with a 5-word array and the count 5 on the stack. */
u16 OVR_170AF(u16 a, u16 b);

/* Scratch slot standing in for the five-word array at [bp-0x2C]. */
#define OVR14_ARR 0xbef0u

/* (s16)v * 0x4C8 - low word of the original IMUL. */
static u16 ovr14_rec(u16 v) { return (u16)((s16)v * (s16)0x4c8); }

/* (s16)(s8)v * 0x16 - low word of the original CBW/IMUL. */
static u16 ovr14_dir(u16 v) { return (u16)((s16)(s8)v * (s16)0x16); }

/* Raw width: sum of the five direction weights of record `rec`. */
static u16 ovr14_sum(u16 rec) {
    u16 w;
    w = NRD16((u16)(rec + 0x6960));
    w = (u16)(w + NRD16((u16)(rec + 0x6962)));
    w = (u16)(w + NRD16((u16)(rec + 0x695a)));
    w = (u16)(w + NRD16((u16)(rec + 0x695e)));
    w = (u16)(w + NRD16((u16)(rec + 0x695c)));
    return w;
}

/* Width with the per-flag extras: 3 for flag 9, 2 for flags 1/5/6/0xD/8,
 * 1 for every other set flag. */
static u16 ovr14_extra(u16 w, u16 flags) {
    u16 di;
    for (di = 0; (s16)di < 0x12; di++) {
        if (NRD8((u16)(flags + di)) == 0)
            continue;
        if (di == 9)
            w = (u16)(w + 3);
        else if (di == 1 || di == 5 || di == 6 || di == 0xd || di == 8)
            w = (u16)(w + 2);
        else
            w = (u16)(w + 1);
    }
    return w;
}

/* 0x43dbe (OVR_14DDE) - assign the direction and the eight direction weights
 * of every 0x4C8-byte record (count at 0x87D2, setting at 0x87CC), then place
 * flag bits at +0x6964 until a record's width reaches a setting-dependent
 * limit (0xB, or 0xD for setting 3, 0xF for setting 4), finally settling each
 * record's +0x6916 direction from its strongest weight or a random unused
 * one.  Setting 0..5 drives the first switch; 0xBD4 is the random helper.
 * The 12 bytes at 0x44671 (writes of 0xFFFF to [0x2B7E] and 7 to [0x2B7C])
 * are not reached from this function's control flow and are omitted. */
void OVR_14DDE(void) {
    u16 used[5];
    u16 v2 = 0, v4 = 0, v6 = 0, v8 = 0, vA = 0, vE = 0, v10 = 0;
    u16 flags = 0, w0 = 0, w = 0, lim = 0, ndirs = 0, sum = 0;
    u16 si, di, idx, rec;

    /* 0x43dc6: clear the five direction tags, mark the current one. */
    for (di = 0; (s16)di < 5; di++)
        used[di] = 0;
    used[(s16)(s8)NRD8(0x6916)] = 1;

restart:
    /* 0x43dee: give each record a direction no earlier record uses. */
    si = 1;
    while ((s16)si < (s16)NRD16(0x87d2)) {
        do {
            v4 = 0;
            v6 = (u16)(OVR_ALT_00BD4(0xe) - 1);
            for (v2 = 0; (s16)v2 < (s16)si; v2++)
                if ((s16)(s8)NRD8((u16)(ovr14_rec(v2) + 0x6900)) == (s16)v6)
                    v4 = 1;
        } while (v4 == 1);
        NWR8((u16)(ovr14_rec(si) + 0x6900), (u8)v6);
        si++;
    }

    /* 0x43e4d: copy the direction name into the record's string. */
    si = 1;
    while ((s16)si < (s16)NRD16(0x87d2)) {
        (void)FUNC_02F79(
            (u16)(0x6901 + ovr14_rec(si)),
            (u16)(0x2ad0 + ovr14_dir(NRD8((u16)(ovr14_rec(si) + 0x6900)))));
        si++;
    }

    /* 0x43e82: load the weights and the flag array of each record. */
    si = 1;
    while ((s16)si < (s16)NRD16(0x87d2)) {
        u16 d;
        rec = ovr14_rec(si);
        d = ovr14_dir(NRD8((u16)(rec + 0x6900)));
        NWR16((u16)(rec + 0x6960), NRD16((u16)(d + 0x2ada)));
        NWR16((u16)(rec + 0x6962), NRD16((u16)(d + 0x2ae0)));
        NWR16((u16)(rec + 0x695e), NRD16((u16)(d + 0x2ae2)));
        NWR16((u16)(rec + 0x695a), NRD16((u16)(d + 0x2ade)));
        NWR16((u16)(rec + 0x695c), NRD16((u16)(d + 0x2adc)));
        if (OVR_ALT_00BD4(5) == 1 && (s16)NRD16(0x87cc) > 2)
            OVR_16C31(si);
        flags = (u16)(rec + 0x6964);
        for (di = 0; (s16)di < 0x12; di++)
            NWR8((u16)(flags + di), 0);
        if (NRD16((u16)(d + 0x2ae4)) != 0xffff)
            NWR8((u16)(flags + NRD16((u16)(d + 0x2ae4))), 1);
        si++;
    }

    /* 0x43fd3: randomly weaken the direction weights. */
    si = 1;
    while ((s16)si < (s16)NRD16(0x87d2)) {
        rec = ovr14_rec(si);
        switch (NRD16(0x87cc)) {
        case 0:
        case 1:
            v8 = 0;
            break;
        case 2:
            v8 = OVR_ALT_00BD4(3);
            break;
        case 3: {
            u16 t = OVR_ALT_00BD4(3);
            v8 = (u16)(t + OVR_ALT_00BD4(3));
            break;
        }
        case 4: {
            u16 t = OVR_ALT_00BD4(5);
            v8 = (u16)(t + OVR_ALT_00BD4(5));
            break;
        }
        case 5: {
            u16 t = OVR_ALT_00BD4(8);
            v8 = (u16)(t + OVR_ALT_00BD4(8));
            break;
        }
        default:
            /* [bp-8] keeps its previous value in the original */
            break;
        }
        flags = (u16)(rec + 0x6964);
        di = 0;
        while ((s16)di < (s16)v8) {
            vA = OVR_ALT_00BD4(6);
            switch ((u16)(vA - 1)) {
            case 0:
                if ((s16)NRD16((u16)(rec + 0x6960)) > 1)
                    NWR16((u16)(rec + 0x6960),
                          (u16)(NRD16((u16)(rec + 0x6960)) - 1));
                break;
            case 1:
                if ((s16)NRD16((u16)(rec + 0x6962)) > 1)
                    NWR16((u16)(rec + 0x6962),
                          (u16)(NRD16((u16)(rec + 0x6962)) - 1));
                break;
            case 2:
                if ((s16)NRD16((u16)(rec + 0x695e)) > 1)
                    NWR16((u16)(rec + 0x695e),
                          (u16)(NRD16((u16)(rec + 0x695e)) - 1));
                break;
            case 3:
                if ((s16)NRD16((u16)(rec + 0x695a)) > 1)
                    NWR16((u16)(rec + 0x695a),
                          (u16)(NRD16((u16)(rec + 0x695a)) - 1));
                break;
            case 4:
                if ((s16)NRD16((u16)(rec + 0x695c)) > 1)
                    NWR16((u16)(rec + 0x695c),
                          (u16)(NRD16((u16)(rec + 0x695c)) - 1));
                break;
            case 5:
                flags = (u16)(rec + 0x6964);
                for (v2 = 0; (s16)v2 < 0x12; v2++)
                    NWR8((u16)(flags + di), 0);
                break;
            default:
                break;
            }
            di++;
        }
        si++;
    }

    /* 0x44147: place flags until the record's width reaches the limit. */
    si = 1;
    while ((s16)si < (s16)NRD16(0x87d2)) {
        rec = ovr14_rec(si);
        flags = (u16)(rec + 0x6964);
        w = ovr14_sum(rec);
        w0 = w;
        w = ovr14_extra(w, flags);
        lim = 0xb;
        if (NRD16(0x87cc) == 3) lim = 0xd;
        if (NRD16(0x87cc) == 4) lim = 0xf;
        while ((s16)w < (s16)lim) {
            vA = OVR_ALT_00BD4(8);
            vE = (u16)(OVR_ALT_00BD4(4) + 1);
            if ((s16)(u16)(vE + w) > (s16)lim)
                vE = (u16)(lim - w);
            if ((s16)(u16)(vE + w0) > 0xc)
                vE = (u16)(0xc - w0);
            if ((s16)vE <= 0)
                vA = 6;
            if (vA == 6)
                vE = 1;
            switch ((u16)(vA - 1)) {
            case 0:
                if ((s16)NRD16((u16)(rec + 0x6960)) < 0xb &&
                    NRD16((u16)(rec + 0x6962)) == 0)
                    NWR16((u16)(rec + 0x6960),
                          (u16)(NRD16((u16)(rec + 0x6960)) + vE));
                if ((s16)NRD16((u16)(rec + 0x6960)) > 0xb)
                    NWR16((u16)(rec + 0x6960), 0xb);
                break;
            case 1:
                if ((s16)NRD16((u16)(rec + 0x6962)) < 0xb &&
                    NRD16((u16)(rec + 0x6960)) == 0)
                    NWR16((u16)(rec + 0x6962),
                          (u16)(NRD16((u16)(rec + 0x6962)) + vE));
                if ((s16)NRD16((u16)(rec + 0x6962)) > 0xb)
                    NWR16((u16)(rec + 0x6962), 0xb);
                break;
            case 2:
                if ((s16)NRD16((u16)(rec + 0x695a)) < 0xb)
                    NWR16((u16)(rec + 0x695a),
                          (u16)(NRD16((u16)(rec + 0x695a)) + vE));
                if ((s16)NRD16((u16)(rec + 0x695a)) > 0xb)
                    NWR16((u16)(rec + 0x695a), 0xb);
                break;
            case 3:
                if ((s16)NRD16((u16)(rec + 0x695c)) < 0xb)
                    NWR16((u16)(rec + 0x695c),
                          (u16)(NRD16((u16)(rec + 0x695c)) + vE));
                if ((s16)NRD16((u16)(rec + 0x695c)) > 0xb)
                    NWR16((u16)(rec + 0x695c), 0xb);
                break;
            case 4:
                if ((s16)NRD16((u16)(rec + 0x695e)) < 0xb)
                    NWR16((u16)(rec + 0x695e),
                          (u16)(NRD16((u16)(rec + 0x695e)) + vE));
                if ((s16)NRD16((u16)(rec + 0x695e)) > 0xb)
                    NWR16((u16)(rec + 0x695e), 0xb);
                break;
            case 5:
            case 6:
            case 7: {
                if ((s16)vE >= 2 && (s16)vE <= 6) {
                    for (idx = 0; (s16)idx <= 4; idx++)
                        NWR16((u16)(OVR14_ARR + idx * 2),
                              NRD16((u16)(rec + 0x695a + idx * 2)));
                    if ((s8)NRD8((u16)(rec + 0x6966)) > 0)
                        NWR16((u16)(OVR14_ARR + 4), 0);
                    if ((s8)NRD8((u16)(rec + 0x6967)) > 0)
                        NWR16((u16)(OVR14_ARR + 0), 0);
                    if ((s8)NRD8((u16)(rec + 0x6968)) > 0)
                        NWR16((u16)(OVR14_ARR + 2), 0);
                    if ((s8)NRD8((u16)(rec + 0x696a)) <= 0 &&
                        (s16)(u16)(lim - 2) < (s16)w)
                        NWR16((u16)(OVR14_ARR + 6), 0);
                    if ((s8)NRD8((u16)(rec + 0x6969)) <= 0 &&
                        (s16)(u16)(lim - 2) < (s16)w)
                        NWR16((u16)(OVR14_ARR + 8), 0);
                    sum = 0;
                    for (idx = 0; (s16)idx <= 4; idx++)
                        sum = (u16)(sum + NRD16((u16)(OVR14_ARR + idx * 2)));
                    if ((s16)sum > 0) {
                        vE = (u16)(OVR_170AF(OVR14_ARR, 5) + 2);
                        switch (vE) {
                        case 2: vE = 3; break;
                        case 3: vE = 4; break;
                        case 4: vE = 2; break;
                        case 5: vE = 6; break;
                        case 6: vE = 5; break;
                        default: break;
                        }
                        NWR8((u16)(flags + vE), 1);
                    } else if (vE == 1 || vE == 8 || vE == 0xd) {
                        if ((s16)(u16)(lim - 1) > (s16)w)
                            NWR8((u16)(flags + vE), 1);
                    } else if (vE == 9) {
                        if ((s16)(u16)(lim - 2) > (s16)w)
                            NWR8((u16)(flags + vE), 1);
                    } else {
                        NWR8((u16)(flags + vE), 1);
                    }
                }
                break;
            }
            default:
                break;
            }
            w = ovr14_sum(rec);
            w0 = w;
            w = ovr14_extra(w, flags);
        }
        si++;
    }

    /* 0x44630: settle the final +0x6916 direction of each record. */
    ndirs = 0;
    for (di = 1; (s16)di < (s16)NRD16(0x87d2); di++)
        if (NRD8((u16)(ovr14_rec(di) + 0x696d)) != 0)
            ndirs++;
    if (((s16)ndirs >= 1 && (s16)ndirs <= 2) ||
        (s16)NRD16(0x87cc) <= 2 || (s16)NRD16(0x87d2) <= 3) {
        si = 1;
        while ((s16)si < (s16)NRD16(0x87d2)) {
            rec = ovr14_rec(si);
            if ((s16)NRD16((u16)(rec + 0x695a)) > 3 && used[1] == 0) {
                NWR8((u16)(rec + 0x6916), 1);
                used[1] = 1;
            } else if ((s16)NRD16((u16)(rec + 0x695e)) > 3 && used[3] == 0) {
                NWR8((u16)(rec + 0x6916), 3);
                used[3] = 1;
            } else if ((s16)NRD16((u16)(rec + 0x695c)) > 3 && used[0] == 0) {
                NWR8((u16)(rec + 0x6916), 0);
                used[0] = 1;
            } else if ((s16)NRD16((u16)(rec + 0x6962)) > 3 && used[2] == 0) {
                NWR8((u16)(rec + 0x6916), 2);
                used[2] = 1;
            } else {
                do {
                    v10 = (u16)(OVR_ALT_00BD4(5) - 1);
                } while (used[v10] == 1);
                used[v10] = 1;
                NWR8((u16)(rec + 0x6916), (u8)v10);
            }
            si++;
        }
    } else {
        goto restart;
    }
}
