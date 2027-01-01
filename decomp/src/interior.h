/* Interior labels of already-reconstructed routines.
 *
 * The prologue scan that seeds the disassembler reports many addresses that
 * are not independent function entries: mid-instruction bytes of the
 * compiler's `push cs; call iret` popf idiom, stack-patching fragments of a
 * larger routine, or plain data.  They still appear as functions in
 * out/MAGIC.functions.json, so each one is mapped here to the reconstructed
 * routine that contains it (or, for the driver area that is only loaded at
 * run time, to the data/stub that lives at that address in the file image).
 *
 * No code calls these names as functions; the aliases keep the symbol table
 * complete without inventing separate bodies.
 */
#ifndef MOM_INTERIOR_H
#define MOM_INTERIOR_H

/* --- 0x0e00a: interior of the rectangle capture 0x0dff3 --- */
#define FUNC_0E00A FUNC_0DFF3

/* --- 0x0e2b7: interior of the EMS page map 0x0e2a1 --- */
#define FUNC_0E2B7 FUNC_0E2A1

/* --- 0x0e26d / 0x0e27d: interiors of the EMS sprite blit 0x0e0da
 * (0xe26d is the `cmp dx,1 / jns` label, 0xe27d the repeat-run loop) --- */
#define FUNC_0E26D FUNC_0E0DA
#define FUNC_0E27D FUNC_0E0DA

/* --- 0x01820: mid-instruction inside the EMS reservation 0x0180d --- */
#define FUNC_01820 FUNC_0180D

/* --- 0x00efb: mid-instruction entry inside 0x00edf (the second byte of the
 * `call 0x2679` operand).  It is also used as a stack-patching alternate
 * entry that pops di/si/bp and returns di+si; 0x2dab3 uses it to restore
 * registers before reading through 0xaf3). --- */
#define FUNC_00EFB FUNC_00EDF

/* --- 0x00bd4: interior of the full-path builder 0x00b5f (entry one byte
 * after the `cmp [si-1],0x2f` instruction) --- */
#define FUNC_00BD4 FUNC_00B5F

/* --- 0x00436: interior of the environment-block builder 0x003ac --- */
#define FUNC_00436 FUNC_003AC

/* --- 0x01825: interior of the EMS reservation 0x0180d --- */
#define FUNC_01825 FUNC_0180D

/* --- 0x021d2: interior of the FILE read loop 0x02169 --- */
#define FUNC_021D2 FUNC_02169

/* --- 0x01de1 / 0x01e5e: interiors of the FILE handle routines --- */
#define FUNC_01DE1 FUNC_01DC4
#define FUNC_01E5E FUNC_01E16

/* --- 0x1e85f..0x1eb8f: epilogue gadgets (`push cs; call iret` = popf)
 * inside the timer/vector routines --- */
#define FUNC_1E85F FUNC_1E82D
#define FUNC_1E8B2 FUNC_1E870
#define FUNC_1E8E2 FUNC_1E8BC
#define FUNC_1E90A FUNC_1E8EC
#define FUNC_1EA15 FUNC_1EA1F
#define FUNC_1EA60 FUNC_1EA1F
#define FUNC_1EAC4 FUNC_1EA6A
#define FUNC_1EB3D FUNC_1EACF
#define FUNC_1EB47 FUNC_1EACF
#define FUNC_1EB51 FUNC_1EACF
#define FUNC_1EB62 FUNC_1EACF
#define FUNC_1EB8F FUNC_1EACF
#define FUNC_1EBD8 FUNC_1EBC3
#define FUNC_1EBF7 FUNC_1EBE3

/* --- 0x1ec1e..0x1ed69: stack-patching fragments of the slot API --- */
#define FUNC_1EC1E FUNC_1EC01
#define FUNC_1EC64 FUNC_1EC47
#define FUNC_1ECD7 FUNC_1EC8D
#define FUNC_1ECE2 FUNC_1EC8D
#define FUNC_1ECF1 FUNC_1EC8D
#define FUNC_1ECFB FUNC_1EC8D
#define FUNC_1ED18 FUNC_1ED23
#define FUNC_1ED54 FUNC_1ED23
#define FUNC_1ED69 FUNC_1ED5F
#define FUNC_1EF24 FUNC_1EEC9
#define FUNC_1EF70 FUNC_1EEC9

/* --- 0x1ee0a..0x1eeab: interiors of the driver registration 0x1ed73 /
 * 0x1ee9d chain --- */
#define FUNC_1EE0A FUNC_1ED73
#define FUNC_1EEA1 FUNC_1EE9D
#define FUNC_1EEAB FUNC_1EE9D

/* --- 0x1ee92: interior of unregister-slot 0x1ee56 --- */
#define FUNC_1EE92 FUNC_1EE56

/* --- 0x1f2b8..0x1f2cd: interiors of the ticks helper 0x1f2a7 --- */
#define FUNC_1F2B8 FUNC_1F2A7
#define FUNC_1F2C3 FUNC_1F2A7
#define FUNC_1F2CD FUNC_1F2A7

/* --- 0x1f7b8..0x1f7c9: stack-patching prologue of the driver stream
 * startup whose reconstructed tail is 0x1f7e5 --- */
#define FUNC_1F7B8 FUNC_1F7E5
#define FUNC_1F7BF FUNC_1F7E5
#define FUNC_1F7C9 FUNC_1F7E5

/* --- 0x21d05: data, not code -- the Borland C++ 1991 runtime message
 * strings and their far-pointer table ("Null pointer assignment",
 * "Divide error", "Abnormal program termination", ...) --- */
#define FUNC_21D05 MOM_RT_MSG_TABLE

/* ---- WIZARDS.EXE interiors (W-prefixed names, see wiz_recon.c) ---------- */

/* --- 0x543: second byte of the `mov bp,sp` prologue of 0x541 (the
 * prologue scan entered at 0x543 first and decoded `in al,dx`) --- */
#define WFUNC_00543 WFUNC_00541

/* --- 0x880: second byte of the `cmp ax,0x20` in the printable test 0x879 -- */
#define WFUNC_00880 WFUNC_00879

/* --- 0x3c20 / 0x3c25: interiors of the strcat 0x3bfe (the true stream is
 * `not cx; sub di,cx; xchg di,si; test si,1; ... rep movsw`) --- */
#define WFUNC_03C20 WFUNC_03BFE
#define WFUNC_03C25 WFUNC_03BFE

/* --- 0x21076..0x21087: stack-patching prefixes of the driver stream
 * startup whose reconstructed tail is 0x210A3 (0x21087 registers a driver
 * entry through 0x2038D first; the register-passed arguments of that
 * phantom frame are not modelled) --- */
#define WFUNC_21076 WFUNC_210A3
#define WFUNC_2107D WFUNC_210A3
#define WFUNC_21087 WFUNC_210A3

/* --- 0x2011d..0x2082e: the resident dispatch/timer cluster.  Every `iret`
 * entry is the compiler's `pushf; push cs; call iret` flag-restore idiom
 * (the following code is the epilogue of the routine whose frame is still
 * on the stack), and the `mov [bp+2],imm` entries are stack-patched
 * argument chains flowing through the parent routine. --- */
#define WFUNC_2011D WFUNC_200EB
#define WFUNC_20170 WFUNC_2012E
#define WFUNC_201A0 WFUNC_2017A
#define WFUNC_201C8 WFUNC_201AA
#define WFUNC_202D3 WFUNC_20248
#define WFUNC_2031E WFUNC_202DD
#define WFUNC_20382 WFUNC_20328
#define WFUNC_203FB WFUNC_2038D
#define WFUNC_20405 WFUNC_2038D
#define WFUNC_2040F WFUNC_2038D
#define WFUNC_20420 WFUNC_2038D
#define WFUNC_2044D WFUNC_2038D
#define WFUNC_20481 WFUNC_20458
#define WFUNC_20496 WFUNC_20458
#define WFUNC_204B5 WFUNC_204BF
#define WFUNC_204DC WFUNC_204BF
#define WFUNC_20522 WFUNC_20505
#define WFUNC_20595 WFUNC_2054B
#define WFUNC_205AF WFUNC_205A0
#define WFUNC_205B9 WFUNC_205A0
#define WFUNC_205D6 WFUNC_205A0
#define WFUNC_20612 WFUNC_205E1
#define WFUNC_20627 WFUNC_2061D
#define WFUNC_206C8 WFUNC_20631
#define WFUNC_20750 WFUNC_20714
#define WFUNC_2075F WFUNC_2075B
#define WFUNC_20769 WFUNC_2075B
#define WFUNC_207E2 WFUNC_20787
#define WFUNC_2082E WFUNC_20787

/* --- 0x20b8b: stack-patched tail of the ticks helper 0x20b65 (the
 * `mov [bp+2],0x4240; call 0x201fd` chain) --- */
#define WFUNC_20B8B WFUNC_20B65
#define WFUNC_20B76 WFUNC_20B65
#define WFUNC_20B81 WFUNC_20B65

/* --- 0x214cf / 0x214d9: stack-patched argument pushes inside the driver
 * table reset chain that starts at 0x214c1 --- */
#define WFUNC_214CF WFUNC_214C1
#define WFUNC_214D9 WFUNC_214C1

/* --- 0x21243: alternate entry of the driver record registration 0x21234
 * (it rewrites its own return address, runs the table reset 0x214c1 and
 * falls into the shared body at 0x2125a) --- */
#define WFUNC_21243 WFUNC_21234

/* --- 0x21b4: interior of the screen rectangle copy 0x2190 (the loop body
 * entered after the local width is computed) --- */
#define WFUNC_021B4 WFUNC_02190

/* --- 0xbad: alternate far-call entry of the path builder 0xb86.  It pops
 * its return address into ES, takes the drive number from AX instead of the
 * drive string and returns through the caller's frame (`mov sp,bp`), so the
 * body runs on the caller's arguments. --- */
#define WFUNC_00BAD WFUNC_00B86

/* --- 0x560: second half of the select-disk wrapper 0x554 (the prologue
 * scan split it after `dec dl`; the stream continues with `mov ah,0xe`) --- */
#define WFUNC_00560 WFUNC_00554

/* --- 0xb78: mid-instruction entry at the third byte of
 * `mov si,[bp+6]` in the current-directory helper 0xb6d --- */
#define WFUNC_00B78 WFUNC_00B6D

/* --- 0x50a: second half of the find-first helper 0x4e1 (the stream
 * continues after the `jb` with the DTA cleanup and return) --- */
#define WFUNC_0050A WFUNC_004E1

/* --- 0x67e: second half of the unsigned lmod 0x643 (the division core).
 * The only caller that enters here directly hands over register inputs and
 * two dead stack words, so the flat model uses the recording stub
 * WFUNC_0067E_ALT instead of the full C core. --- */
#define WFUNC_0067E WFUNC_0067E_ALT

/* --- 0x23689..0x26a9f: the Borland overlay stub/manager table of the
 * WIZARDS main image (it runs from the end of the VDSK code up to the
 * runtime message strings at 0x26aa0).  Every entry below is data -
 * `int 3Fh` stub records and overlay metadata (segment table, file
 * offsets, sizes) - not code; the prologue scan seeded them from byte
 * patterns inside the records.  WIZ_OVR_STUB_TABLE names DS:0x24110,
 * where the segment table proper begins.
 * These are also fixup targets for overlay far calls; expose as callable
 * no-op stubs so reconstructions can name the call site. --- */
#define WFUNC_23DE5(...) ((u16)0)
#define WFUNC_23E10(...) ((u16)0)
#define WFUNC_23E40(...) ((u16)0)
#define WFUNC_23ED1(...) ((u16)0)
#define WFUNC_23F40(...) ((u16)0)
#define WFUNC_240B0(...) ((u16)0)
/* segidx 154: 2 args (x,y/grid coords), returns s16 index (used by 038BE) */
#define WFUNC_26400(a,b) ((s16)0)
#define WFUNC_267F0(...) ((u16)0)
#define WFUNC_26825(...) ((u16)0)
#define WFUNC_24110(...) ((u16)0)
#define WFUNC_2418E(...) ((u16)0)
#define WFUNC_24250(...) ((u16)0)
#define WFUNC_2425F(...) ((u16)0)
#define WFUNC_24264(...) ((u16)0)
#define WFUNC_24440(...) ((u16)0)
#define WFUNC_24490(...) ((u16)0)
#define WFUNC_245B0(...) ((u16)0)
#define WFUNC_24760(...) ((u16)0)
#define WFUNC_247E0(...) ((u16)0)
#define WFUNC_24840(...) ((u16)0)
#define WFUNC_24A80(...) ((u16)0)
#define WFUNC_25080(...) ((u16)0)
#define WFUNC_25685(...) ((u16)0)
#define WFUNC_2579C(...) ((u16)0)
#define WFUNC_25934(...) ((u16)0)
#define WFUNC_25CBA(...) ((u16)0)
#define WFUNC_25DD5(...) ((u16)0)
#define WFUNC_25FB4(...) ((u16)0)
#define WFUNC_25FFA(...) ((u16)0)
#define WFUNC_2602C(...) ((u16)0)
#define WFUNC_260D0(...) ((u16)0)
#define WFUNC_261C0(...) ((u16)0)
#define WFUNC_261C5(...) ((u16)0)

/* --- 0x00f45 / 0x00f4e: interior entries of the printf engine 0x00f1e
 * (emit-one-byte and buffer-flush helpers, sharing its stack frame) --- */
#define WFUNC_00F45 WFUNC_00F1E
#define WFUNC_00F4E WFUNC_00F1E

/* --- 0x010ad: mid-instruction entry inside the printf engine 0x00f1e
 * (the recursive-descent disassembly lost sync in its conversion dispatch
 * and rejoined the body at 0x1371, the final buffer flush) --- */
#define WFUNC_010AD WFUNC_00F1E

/* --- 0x0f8c8: mid-instruction entry inside 0x0f89e (the walk stopped on the
 * first byte 0x9a of an lcall; 0xf8c8 is inside its operand bytes, which
 * continue as lcall 0x1579:0xa89 = 0x16219, 0x1579:0x9de = 0x1616e and
 * 0x1579:0x3b4 = 0x16144 before the pop ds / retf epilogue) --- */
#define WFUNC_0F8C8 WFUNC_0F89E

/* --- 0x0fb75: shared epilogue of the Mode X line reveal 0x0fb2b and its
 * alternate entry 0x0fb3b (the walk stopped on the first two bytes of the
 * lcall 0x1579:0x776 = 0x15f06; 0xfb75 is inside its operand) --- */
#define WFUNC_0FB75 WFUNC_0FB2B

/* --- 0x04025: alternate entry into the save tail of the configuration
 * driver 0x03ec7 (`out dx,al; jmp 0x4052`, the second byte of the shared
 * `mov di,[bp-0xe]`; 0x35ff2 calls it with its own frame) --- */
#define WFUNC_04025 WFUNC_03EC7

#endif /* MOM_INTERIOR_H */
