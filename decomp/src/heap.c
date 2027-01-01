/* Borland near-heap allocator (MAGIC.EXE 0x1956 - 0x1AEE).
 *
 * The heap lives in the near data segment and grows upward from the program
 * break DS:0x9c toward the stack.
 *
 * Block layout (B = block start, user pointer = B + 4):
 *   B[0]  size in bytes, bit0 set while allocated
 *   B[2]  previous physical block
 *   B[4]  free-list prev  } only meaningful while the block is free
 *   B[6]  free-list next  }
 *
 * Globals: DS:0x5274 first block, DS:0x5276 last block, DS:0x5278 circular
 * free-list head.  Errors go to DS:0x94 (errno).
 */
#include "mom.h"

#define HEAP_FIRST 0x5274u
#define HEAP_LAST  0x5276u
#define HEAP_FREE  0x5278u
#define HEAP_BREAK 0x9cu
#define HEAP_ERRNO 0x94u

/* The helpers below are reconstructed bodies that the original reaches at
 * these entry addresses; the semantic names stay as aliases. */
u16  FUNC_01A85(u16 need);
u16  FUNC_01AC5(u16 need);
u16  FUNC_01B07(u16 block, u16 size);
void FUNC_01973(u16 block);
void FUNC_019AD(u16 block);
#define heap_init   FUNC_01A85
#define grow_heap   FUNC_01AC5
#define free_top    FUNC_01973
#define free_block  FUNC_019AD
#define realloc_grow FUNC_01B07

void FUNC_019E6(u16 block);
void FUNC_01A02(u16 block);

/* ------------------------------------------------------------------ */
/* 0xf2a - set the heap break (seg:bytes added), return the old break */
/*   or 0xffff when it would run into the stack.                       */
/* ------------------------------------------------------------------ */
u16 FUNC_00F2A(u16 lo, u16 hi) {
    u32 want = (u32)lo + ((u32)hi << 16) + NRD16(HEAP_BREAK);
    if ((want >> 16) == 0) {
        u16 limit = (u16)((u16)want + 0x200);
        if (limit >= 0x200 && limit < mom_stack_pointer) {
            u16 old = NRD16(HEAP_BREAK);
            NWR16(HEAP_BREAK, (u16)want);
            return old;
        }
    }
    NWR16(HEAP_ERRNO, 8);
    return 0xffff;
}

/* ------------------------------------------------------------------ */
/* 0x19e6 - remove a free block from the circular free list           */
/* ------------------------------------------------------------------ */
void FUNC_019E6(u16 block) {
    u16 next = NRD16((u16)(block + 6));
    if (next == block) {
        NWR16(HEAP_FREE, 0);
        return;
    }
    NWR16(HEAP_FREE, next);
    {
        u16 prev = NRD16((u16)(block + 4));
        NWR16((u16)(next + 4), prev);
        NWR16((u16)(prev + 6), next);
    }
}

/* ------------------------------------------------------------------ */
/* 0x1a02 - insert a free block at the tail of the free list          */
/* ------------------------------------------------------------------ */
void FUNC_01A02(u16 block) {
    u16 head = NRD16(HEAP_FREE);
    if (head == 0) {
        NWR16(HEAP_FREE, block);
        NWR16((u16)(block + 4), block);
        NWR16((u16)(block + 6), block);
        return;
    }
    {
        u16 tail = NRD16((u16)(head + 6));
        NWR16((u16)(head + 6), block);
        NWR16((u16)(tail + 4), block);
        NWR16((u16)(block + 6), tail);
        NWR16((u16)(block + 4), head);
    }
}

/* ------------------------------------------------------------------ */
/* 0x1aee - carve `need` bytes off the high end of free block `block`  */
/* ------------------------------------------------------------------ */
static u16 split_block(u16 block, u16 need) {
    NWR16(block, (u16)(NRD16(block) - need));
    {
        u16 hi = (u16)(block + NRD16(block));
        u16 next = (u16)(hi + need);
        NWR16(hi, (u16)(need + 1));          /* allocated */
        NWR16((u16)(hi + 2), block);
        NWR16((u16)(next + 2), hi);
        return (u16)(hi + 4);
    }
}

/* 0x1aee - public entry for the split above (called from 0x1a25). */
u16 FUNC_01AEE(u16 block, u16 need) {
    return split_block(block, need);
}

/* ------------------------------------------------------------------ */
/* 0x1ac5 - extend the heap by `need` bytes at the break              */
/* ------------------------------------------------------------------ */
u16 FUNC_01AC5(u16 need) {
    u16 block = FUNC_00F2A(need, 0);
    if (block == 0xffff) return 0;
    NWR16((u16)(block + 2), NRD16(HEAP_LAST));
    NWR16(HEAP_LAST, block);
    NWR16(block, (u16)(need + 1));
    return (u16)(block + 4);
}

/* ------------------------------------------------------------------ */
/* 0x1a85 - first allocation: claim `need` bytes at the break         */
/*   (an odd break is aligned by adding it to itself)                  */
/* ------------------------------------------------------------------ */
u16 FUNC_01A85(u16 need) {
    u16 base = FUNC_00F2A(0, 0);
    if (base & 1) (void)FUNC_00F2A(base, 0);   /* odd break: add itself */
    base = FUNC_00F2A(need, 0);
    if (base == 0xffff) return 0;
    NWR16(HEAP_FIRST, base);
    NWR16(HEAP_LAST, base);
    NWR16(base, (u16)(need + 1));
    return (u16)(base + 4);
}

/* ------------------------------------------------------------------ */
/* 0x1a25 - malloc(size)                                              */
/*   need = (size + 5) & ~1, at least 8 ; search the free list ;       */
/*   split when the remainder can still hold a block (+8), else       */
/*   unlink and mark used ; grow the heap when nothing fits.           */
/* ------------------------------------------------------------------ */
u16 heap_alloc(u16 size) {
    u16 need;
    if (size == 0) return 0;
    need = (u16)(size + 5);
    if (need < size) return 0;              /* carry */
    need &= 0xfffe;
    if (need < 8) need = 8;
    if (NRD16(HEAP_FIRST) == 0) return heap_init(need);
    {
        u16 block = NRD16(HEAP_FREE);
        if (block != 0) {
            u16 start = block;
            do {
                if (NRD16(block) >= need) {
                    if (NRD16(block) >= (u16)(need + 8))
                        return split_block(block, need);
                    FUNC_019E6(block);
                    NWR16(block, (u16)(NRD16(block) + 1));
                    return (u16)(block + 4);
                }
                block = NRD16((u16)(block + 6));
            } while (block != start);
        }
    }
    return grow_heap(need);
}

/* ------------------------------------------------------------------ */
/* 0x19ad - release a block and coalesce with free neighbours         */
/*   (falls through into FUNC_019E6 for the following block)         */
/* ------------------------------------------------------------------ */
void FUNC_019AD(u16 block) {
    NWR16(block, (u16)(NRD16(block) - 1));  /* clear allocated bit */
    if (block != NRD16(HEAP_FIRST)) {
        u16 prev = NRD16((u16)(block + 2));
        u16 psize = NRD16(prev);
        if (!(psize & 1)) {
            NWR16(prev, (u16)(psize + NRD16(block)));
            NWR16((u16)((u16)(block + NRD16(block)) + 2), prev);
            block = prev;
        } else {
            FUNC_01A02(block);
        }
    } else {
        FUNC_01A02(block);
    }
    {
        u16 next = (u16)(block + NRD16(block));
        u16 nsize = NRD16(next);
        if (nsize & 1) return;
        NWR16(block, (u16)(NRD16(block) + nsize));
        NWR16((u16)((u16)(next + nsize) + 2), block);
        FUNC_019E6(next);                 /* tail call in the original */
    }
}

/* ------------------------------------------------------------------ */
/* 0x1973 - release the topmost block by lowering the break           */
/* ------------------------------------------------------------------ */
void FUNC_01973(u16 block) {
    if (block == NRD16(HEAP_FIRST)) {
        NWR16(HEAP_FIRST, 0);
        NWR16(HEAP_LAST, 0);
        NWR16(HEAP_FREE, 0);
    } else {
        u16 prev = NRD16((u16)(block + 2));
        if (NRD16(prev) & 1) {
            NWR16(HEAP_LAST, prev);
        } else if (prev == NRD16(HEAP_FIRST)) {
            block = prev;
            NWR16(HEAP_FIRST, 0);
            NWR16(HEAP_LAST, 0);
            NWR16(HEAP_FREE, 0);
        } else {
            FUNC_019E6(prev);
            NWR16(HEAP_LAST, NRD16((u16)(prev + 2)));
            block = prev;
        }
    }
    (void)FUNC_00F08(block);
}

/* ------------------------------------------------------------------ */
/* 0x1b07 - grow/move a block: allocate `size`, copy the old payload   */
/*   and free the old block.  block = header, returns the user ptr.    */
/* ------------------------------------------------------------------ */
u16 FUNC_01B07(u16 block, u16 size) {
    u16 newptr = heap_alloc(size);
    if (newptr != 0) {
        u16 olduser = (u16)(block + 4);
        u16 words = (u16)((NRD16(block) - 5) >> 1);
        u16 i;
        for (i = 0; i < words; ++i)
            mom_wr16(NEAR_ADDR((u16)(newptr + (u16)(i * 2))),
                     mom_rd16(NEAR_ADDR((u16)(olduser + (u16)(i * 2)))));
        heap_free(olduser);
    }
    return newptr;
}

/* ------------------------------------------------------------------ */
/* 0x1b3c - shrink a block in place.  block, need, capacity.           */
/*   Leaves it alone when the remainder would be < 8 bytes.            */
/* ------------------------------------------------------------------ */
static u16 realloc_shrink(u16 block, u16 need, u16 capacity) {
    if ((u16)(need + 8) > capacity) return (u16)(block + 4);
    if (block == NRD16(HEAP_LAST)) {
        NWR16(block, need);
        NWR16(block, (u16)(NRD16(block) + 1));
        (void)FUNC_00F08((u16)(block + need));
    } else {
        u16 rem = (u16)(capacity - need);
        u16 mid = (u16)(block + need);
        NWR16((u16)(mid + 2), block);
        NWR16(block, (u16)(NRD16(block) - rem));
        NWR16((u16)(mid + rem + 2), mid);
        NWR16(mid, (u16)(rem + 1));   /* free_block clears the bit */
        free_block(mid);
    }
    return (u16)(block + 4);
}

/* ------------------------------------------------------------------ */
/* 0x1b7e - realloc(ptr, size)                                         */
/*   size 0 frees, ptr 0 allocates; otherwise compare the block        */
/*   capacity with the rounded request and grow, shrink or keep it.    */
/* ------------------------------------------------------------------ */
u16 heap_realloc(u16 ptr, u16 size) {
    if (size == 0) {
        if (ptr != 0) heap_free(ptr);
        return 0;
    }
    if (ptr == 0) return heap_alloc(size);
    {
        u16 block = (u16)(ptr - 4);
        u16 capacity = (u16)(NRD16(block) - 1);
        u16 need = (u16)((size + 5) & 0xfffe);
        if (need < 8) need = 8;
        if (capacity < need) return realloc_grow(block, size);
        if (capacity > need) return realloc_shrink(block, need, capacity);
        return ptr;
    }
}

/* ------------------------------------------------------------------ */
/* 0x1956 - free(ptr)                                                 */
/* ------------------------------------------------------------------ */
void heap_free(u16 ptr) {
    u16 block;
    if (ptr < 4) return;
    block = (u16)(ptr - 4);
    if (block == NRD16(HEAP_LAST))
        free_top(block);
    else
        free_block(block);
}

/* ------------------------------------------------------------------ */
/* test helper: forget the heap and start again at `break_base`       */
/* ------------------------------------------------------------------ */
void heap_reset(u16 break_base) {
    NWR16(HEAP_FIRST, 0);
    NWR16(HEAP_LAST, 0);
    NWR16(HEAP_FREE, 0);
    NWR16(HEAP_BREAK, break_base);
    NWR16(HEAP_ERRNO, 0);
}

/* ------------------------------------------------------------------ */
/* 0x1b3c - split a heap block.  BX = block, DX = requested payload,    */
/*   CX = limit.  When DX+8 exceeds CX nothing is split.  The block at  */
/*   DS:5276 is handled specially: its size word is set to DX+1 and the */
/*   stack limit checked.  Otherwise a new free block is carved at      */
/*   BX+DX, sizes and back-pointers are fixed up, the remainder is      */
/*   released (0x19ad) and the new block is returned.  Always returns   */
/*   BX+4 (the payload pointer).                                        */
/* ------------------------------------------------------------------ */
u16 FUNC_01B3C(u16 bx, u16 dx, u16 cx)
{
    u16 ax = dx, di, si;
    dx = (u16)(dx + 8);
    if (dx > cx) goto done;
    dx = cx;
    if (bx != NRD16(0x5276)) {
        di = (u16)(bx + ax);
        NWR16((u16)(di + 2), bx);
        dx = (u16)(dx - ax);
        NWR16(bx, (u16)(NRD16(bx) - dx));
        si = (u16)(di + dx);
        NWR16((u16)(si + 2), di);
        dx++;
        NWR16(di, dx);
        cx = bx;
        FUNC_019AD(di);
        bx = cx;
    } else {
        NWR16(bx, ax);
        NWR16(bx, (u16)(NRD16(bx) + 1));
        (void)FUNC_00F08((u16)(ax + bx));
    }
done:
    return (u16)(bx + 4);
}
