/* libcd: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: GCC 2.7.
static int CD_cachefile(int dir)
{
    LBA     entryLba;
    u_char *rec;
    int     i;
    short  *namePtr;

    if (dir == cached_dir_num_)
        return 1;                                           /* already resident */

    /* MATCH (w51-a4): the oracle scales the RAW `dir` by the 0x2C stride off a base that sits
     * one entry BELOW `dire` (`sll;addu;sll;subu;sll` on $s6 == dir*44, no `addiu -1`), i.e.
     * the original indexed a 1-BASED view of the table -- the byte-exact Rage Racer libcd decomp
     * spells it as its own symbol `g_CdPathEntryLbaByDirNum[dir]`
     * (C:/Temp/rage-racer-decomp/src/main/PAL/lib/libcd/iso_cache_file.c).  `(dire - 1)[dir]`
     * is the same view without inventing a second symbol (the -0x2C folds into the %lo addend);
     * `dire[dir - 1]` instead emits an extra `addiu v0,s6,-1` and scales the decremented
     * index. 13 -> PASS. */
    if (cd_read(1, (dire - 1)[dir].lba.addr, load_buf) != 1) {
        if (CD_debug > 0) printf("CD_cachefile: dir not found\n");
        return -1;
    }
    if (CD_debug > 1) printf("CD_cachefile: searching...\n");

    rec = (u_char *)load_buf;
    i   = 0;
    while (rec < (u_char *)load_buf + 0x800) {
        if (rec[0] == 0)                                    /* zero reclen -> end of records */
            break;
        entryLba.i = ((LBA *)&rec[2])->i;                   /* extent LBA (misaligned -> lwl/lwr) */
        CdIntToPos(entryLba.addr, &file[i].pos);
        ((LBA *)&file[i].size)->i = ((LBA *)&rec[0xA])->i; /* data length (misaligned copy) */
        switch (i) {
        case 0:                                             /* first record = "." */
            namePtr = (short *)file[i].name;
            __builtin_memcpy(namePtr, ".", 2);              /* halfword store (oracle: sh) */
            break;
        case 1:                                             /* second record = ".." */
            namePtr = (short *)file[i].name;
            __builtin_memcpy(namePtr, "..", 3);             /* sh + sb (oracle) */
            break;
        default:
            memcpy(file[i].name, &rec[0x21], rec[0x20]); /* namelen re-read (oracle: 2x lbu 0x20) */
            file[i].name[rec[0x20]] = '\0';
            break;
        }
        if (CD_debug > 1)
            printf("\t(%02x:%02x:%02x) %8d %s\n", file[i].pos.minute, file[i].pos.second,
                   file[i].pos.sector, (int)file[i].size, file[i].name);
        rec += rec[0];                                      /* ISO directory-record stride */
        if (++i >= 0x40)
            break;
    }

    cached_dir_num_ = dir;
    if (i < 0x40)
        file[i].name[0] = 0;                                /* terminate the cache */
    if (CD_debug > 1) printf("CD_cachefile: %d files found\n", i);
    return 1;
}

// cc: unknown
static int CD_control(u8 com, u8* param, u8* result, int arg3) {
    int i;
    void* prev_cb = CD_cbsync;

    for (i = 3; i != -1; i--) {
        CdSyncCallback(NULL);

        if ((com != 1) && (CdStatus() & CdlStatShellOpen)) {
            CD_cw(1, NULL, NULL, 0);
        }

        if (param == 0 || setloc[com] == 0 ||
            CD_cw(CdlSetloc, param, result, 0) == 0) {
            CdSyncCallback(prev_cb);
            if (CD_cw(com, param, result, arg3) == 0) {
                return 0;
            }
        }
    }

    CdSyncCallback(prev_cb);
    return -1;
}

// cc: GCC 2.7.
extern int CD_cw(unsigned char com, unsigned char *param, unsigned char *result, int arg3)
{
    volatile CD_intr *ip;
    char **cmdNames;
    volatile CD_intr *ep;
    int i;
    int ret;
    unsigned char *tbl;
    unsigned char *cnt;

    if (CD_debug > 1)
        printf("%s...\n", CD_comstr[com]);
    if (_cd_param_count[com] != 0 && param == 0) {
        if (CD_debug > 0)
            printf("%s: no param\n", CD_comstr[com]);
        return -2;
    }
    CD_sync(0, 0);
    if (com == 2)
        for (i = 0; i < 4; i++)
            CD_pos[i] = param[i];
    if (com == 0xe)
        CD_mode = param[0];
    /* MATCH (W62-A6): 75 -> 49.  THE FRAME IS NOW RETAIL'S EXACTLY (72 bytes /
     * `vars= 16` -> 56 / `vars= 0`, 20 diffs) -- the two DANGLING `(use (reg))`
     * pseudos w61-a7 located are GONE.  MECHANISM (gcc-cited, combine.c
     * distribute_notes ~11395): when a REG_DEAD note for a pseudo whose set combine
     * folded away finds no home, the backward scan runs to a CODE_LABEL and gcc
     * plants `(use (reg))` after that label; reload then hands the def-less pseudo an
     * 8-byte stack slot.  Each of the two orphans was worth 8 bytes of frame.
     * The CURE is to RESHAPE the two expressions so combine deletes the set instead:
     *   (a) the ready-flag test as an INDEX-FIRST CAST -- `*(int *)((com << 2) +
     *       (int)_cd_result_flag)` (12D A6 spelling); the plain subscript, `!= 0`,
     *       a named `int flag` local and a `&_cd_result_flag[com]` pointer local ALL
     *       leave the orphan (each measured: 76 with the loop already fixed);
     *   (b) the parameter loop as `i = 0; if (count > 0) do { ... } while (i < count);`
     *       -- the guard must be a REAL statement outside the loop.  The `for` form
     *       (any bound spelling) and a `while` form both keep the orphan.
     * Ladder: 75 -> 64 (both orphans dead, frame exact, count exact 259/259)
     *      -> 57 (identity fence on `ip`: the ready-clear now reuses the materialized
     *             base, `sb zero,1(v1)`, instead of the `lui at; sb` macro.  This is
     *             the SAME fence w61-a7 measured at 94 in the pre-landing basin --
     *             04Z basin-relativity, re-probe parked fences after every landing)
     *      -> 49 (a FRESH fenced tail pointer `ep` for the `sync == 5` test: retail
     *             re-materializes `&Intr` there as a `la` and reads `lbu 0(reg)`,
     *             where our folded `lui; lbu %lo` was 1 insn short; routing the test
     *             through the existing `ip` instead costs a 9th callee-saved reg = 88).
     * FALSIFIED in this basin: all 23 permutations of the 4 preamble statements
     * (57 or 61 -- the preamble block order is a sched1 tie, TEXT_MOVES only); a
     * shared bare-symbol `tbl = _cd_result_flag` pointer for the count (58) or for
     * both accesses (57); index-first casts on the count sites (57); `+ 256` spelled
     * on the cast (57); `ep` placed before `ret = 0` (52, count exact).  */
    /* MATCH (w52-a1): the two Intr byte-clears go through ONE materialized base
     * (`lui a1; addiu a1; sb zero,0(a1) ... sb zero,1(a1)`), not two independent
     * `sb $0,SYM+N` assembler macros -- same lever CD_flush already carries. */
    ip = &Intr;
    __asm__("" : "=r"(ip) : "0"(ip));
    __asm__("" : : : "$4");   /* MATCH (W75-A17): 20B zero-insn hard-register DENIAL of $a0
                               * inside `ip`'s live range (and outside `i`'s) -- see the
                               * W75-A17 receipt above.  Without it `ip` finds $a0 free and
                               * takes it, pushing the com<<2 index onto $a1. */
    ip->sync = 0;
    tbl = _cd_result_flag;
    if (_cd_result_flag[com] != 0)
        ip->ready = 0;
    CDREG0 = 0;
    /* MATCH (w52-a1): the parameter-count table is _cd_result_flag's OWN array 0x100
     * bytes on (oracle: `addiu v0,v1,256; addu v1,a0,v0; lw`), i.e. one base shared by
     * the ready-clear flag and the count -- the same `[0x40 + command]` spelling the
     * byte-exact Rage Racer libcd decomp uses.
     * W63-A5 (41 -> 40, count now EXACT 259/259 and this whole region STRUCTURALLY
     * retail-shaped): the `+ 0x40` must be its OWN STATEMENT on a base POINTER LOCAL
     * (`tbl = _cd_result_flag; ... cnt = tbl + 0x40; cnt[com]`).  Spelling the count as
     * `_cd_result_flag[0x40 + com]` folds the whole thing into ONE `la sym+256` (2 insns,
     * +1 over retail); spelling it with a base pointer but keeping `tbl[0x40 + com]`
     * folds the 256 into the LOAD DISPLACEMENT (`lw v0,256(v1)`) because the index add
     * happens first.  Only the split form emits retail's three-step
     * `la tbl / addiu cnt,tbl,256 / addu idx,a0,cnt / lw 0(idx)`, and the `la` then sits
     * where GNU-as (reorder mode) SPLITS it across the preceding `beqz` -- reproducing
     * the oracle's `lui v1` before the branch and `addiu v1,v1,%lo` IN its delay slot,
     * which is where our two nops were.
     * FALSIFIED in this basin (all re-gated after the alarm-struct landing, i.e. the
     * w52/w62 receipts for these were basin-stale): `tbl` used for the FLAG too 49;
     * `tbl = _cd_result_flag + 0x40` with `tbl[com]` 46 @257; an index-first cast on
     * the count 49; SOTN's `[com + 0x40]` operand order INERT 41; identity fence on
     * `tbl` 44 @261 (the UNLAUNDERED control is the winner -- 13B); read-only fence on
     * `tbl` 42 @261; `tbl` assigned before `ip` 40 (inert, same basin); dropping the
     * `ip` identity fence 47; ip read-only instead of identity 47.
     * W64-A5 (40 -> 18, count still EXACT 259/259, ZERO instructions added): the w63-a5
     * verdict above was WRONG ON THE LAYER -- none of {ip, tbl, maskedCom, idx} is a
     * local-alloc qty.  All four are GLOBAL allocnos (each spans the `beqz` at the
     * ready-clear, so REG_BASIC_BLOCK == -1 and local-alloc.c:470-77 never even considers
     * them), so global.c's priority order + find_free_reg's ascending numeric scan decide
     * the whole rotation -- and that IS priced.  Read off the .greg conflict lists:
     *     ip(p77) conflicts with tbl(p82), maskedCom(p111) and idx(p115);
     *     maskedCom does NOT conflict with tbl or idx;  tbl <-> idx DO conflict;
     *     all four conflict with hard $v0, so the scan starts at $v1.
     * Solving the scan for retail's handout {maskedCom=$v1, tbl=$v1, idx=$a0, ip=$a1}
     * gives exactly two ordering constraints: tbl BEFORE idx, and ip LAST.  (The other
     * 22 orders are provably unreachable -- with tbl after idx, idx takes $v1 and tbl is
     * pushed to $a0; with ip anywhere but last it takes $v1 or $a0.)
     * Both constraints were bought with zero-insn read-only fences, each priced with
     * tools/reqdelta272.py first:
     *   - ip LAST: `__asm__("" : : "r"(ip));` immediately before the `CD_com` store (the
     *     last point before the next call, so ip stays caller-saved).  refs 5 -> 6 AND
     *     live 8 -> 26: priority 1.2500 -> 0.4615, which drops it below tbl.  40 -> 34.
     *   - tbl BEFORE idx: a TWO-operand fence on `tbl` (reqdelta272 --flip 82 115 prints
     *     "refs 2->4 (+2, CROSSES a floor_log2 step)").  POSITION IS THE DIAL and it is
     *     the difference between free and +2 insns: at the `tbl = _cd_result_flag;`
     *     statement the fence forces a second materialisation (44 @261); placed at the
     *     CONSUMER, immediately before `cnt = tbl + 0x40;`, it is zero-insn.  34 -> 18.
     *     (1 operand is an under-dial: INERT at 34.  3 operands = same 18.)
     * FALSIFIED for the remaining 18: shortening tbl's live range instead of raising its
     * refs -- moving `tbl = _cd_result_flag;` down to the guard / after the guard / to the
     * `cnt` statement all cost the la-split-into-the-beqz-slot (+1 insn, 35 @260).
     * RESIDUAL 18 = two clusters, neither in this region: (a) 2 diffs, the parameter
     * loop's saved count-address pointer in $a2 where retail has $a1; (b) ~14 diffs of
     * pure EMISSION ORDER in the ALARM block (retail materialises the `la &Intr` for the
     * while-entry test BEFORE the deadline store and puts the `bnez` ahead of the
     * cmdNames `la`).  All 6 source orderings of the four ALARM statements are INERT at
     * 18, so (b) is a scheduler decision, not a statement-order one -- next instrument is
     * a mechanical void-barrier position sweep (fencesweep) over that block. */
    /* W72-A16 re-gate: 4 @259/259.  Residual (b) is gone (W71-A9's in-loop `cmdNames`
     * landing took the ALARM block); residual (a) -- the parameter loop's saved count
     * pointer in $a2 where retail has $a1 -- is now a QUANTIFIED HARD-REGISTER
     * CERTIFICATE, read off the allocator's own dumps rather than guessed:
     *   tools/qty272.py --keep: the pointer is global allocno 201 (refs 8 / live 11 /
     *   pri 2.1818, rank 5 of 27); its ONLY hard conflicts are $v0 and $sp; it does NOT
     *   conflict with `ip` (allocno 77), which is the allocno that holds retail's $a1.
     *   global.c find_reg (gcc-2.8.1 sources, C:/Temp/gcc-2.8.1-src) runs TWO passes and
     *   pass 0 ORs in `~regs_used_so_far` -- "we never allocate a register for the FIRST
     *   TIME in pass 0".  At 201's turn the handout so far is {$v0, $a0, $s0} (allocnos
     *   186/193/80/184/144), so $a1 is simply NOT YET A CANDIDATE; it is first handed out
     *   ten ranks later, to `ip` itself.  ⇒ for 201 to land on $a1, some EARLIER-ranked
     *   allocno must already own $a1, and no dial available here produces that: raising
     *   `ip` over 201 needs refs 6 -> 16 at live 27 (the floor_log2 pri formula), i.e. 10
     *   fence operands -- and cc1 REJECTS an asm with more than 10 operands ("more than 10
     *   operands in `asm'", measured), so the ceiling is hard; lowering 201 below `ip`
     *   needs live 11 -> 55.  MEASURED CONFIRMATION that denial only walks the allocator
     *   UPWARD, never down to an unused $a1: an in-loop 20B hard-register conflict on
     *   "$6" moves it $a2 -> $a3 (still 4 diffs, verified in the disasm), "$6","$7" and
     *   "$6","$7","$8" stay 4, and clobbering the loop's live regs is catastrophic
     *   ("$3" 52, "$4" 42, "$3"+"$6" 52, all-temps 48).
     * ALSO FALSIFIED at this basin (all gated + reverted): moving the `ip` read-only fence
     * ABOVE the parameter loop -- the obvious "let ip die first" cure -- costs 28 (its
     * demote works through the LIVE-RANGE extension, so shortening it undoes W64-A5);
     * dropping it 28; a fence before the tbl fence 28; a bare "$6" clobber before the
     * guard 15; a read-only fence on `i` or on `cnt` inside the loop 4 / 13; a launder on
     * `i` with a "$6" clobber 6.  This is a REGISTER-HANDOUT certificate, not a floor
     * verdict -- the reachable lever would be an EARLIER allocno taking $a1, i.e. a
     * hard-reg conflict on $a0 for allocno 80 (the CD_pos loop counter), which retail
     * itself keeps in $a0, so it is not spellable without breaking a matched region.
     *
     * 🔴 W74-A14 CORRECTION -- THE W72 CERTIFICATE'S PREMISE IS WRONG, AND ITS PRICE IS
     * FALSIFIED BY MEASUREMENT.  Read global.c:333-356 (gcc-2.8.1): `regs_used_so_far` is
     * SEEDED, before any allocno is handed anything, with every hard reg for which
     * `regs_ever_live[i] || call_used_regs[i]`.  $a1 is CALL-USED, so it is in
     * regs_used_so_far from the very first allocno and the pass-0 `IOR_COMPL(used,
     * regs_used_so_far)` term (global.c:948) NEVER excludes it.  "$a1 is not yet a
     * candidate at 201's turn" is not a thing; that clause only excludes CALLEE-SAVED regs
     * nobody has touched yet (the "no cost in using them" comment right above the loop).
     * The real pass-0 exclusion is the OTHER term on the same line, `regs_someone_prefers
     * [201]` -- built by prune_preferences (global.c:864) as the union of the FULL
     * PREFERENCES of every LOWER-priority CONFLICTING allocno, minus 201's own preferences.
     * ⇒ this is a PREFERENCE certificate, not a priority one.
     * MEASURED CONSEQUENCES (all gated + reverted, zero source kept):
     *  - the "raise `ip` refs 6 -> 16" price is FALSE, and the "cc1 caps an asm at 10
     *    operands so the ceiling is hard" ceiling is FALSE TOO: the cap is per-ASM, and N
     *    back-to-back read-only fences at the SAME source position stack their operand
     *    refs while leaving the live range alone.  Ladder on the `ip` fence
     *    (scratchpad/W74_A14_cw.json): 1 operand (shipped) 4 - 2 ops 4 - 4 ops 4 - 6 ops 4
     *    - 8 ops 4 - 10 ops 4 - 10+1 4 - 10+4 4 - 10+10 4 - 1+1 4 - 1+1+1+1 4 - a tied
     *    launder + 1 read-only 4 - tied launder + 10 read-only 4 - 10+10+10 (30 refs) 50.
     *    So `ip` at ~25 refs, far past the predicted 16, is completely INERT: raising its
     *    priority does not give 201 $a1, exactly as the preference reading predicts.
     *  - the prune_preferences exit (add a hard conflict on $a1 to whichever lower-priority
     *    allocno prefers it, so its preference is AND_COMPL'd away before the union) was
     *    swept by position with zero-insn 20B clobbers (scratchpad/W74_A14_cw2.json):
     *    "$5" and "$5","$6" at `ip = &Intr` 4 - at the `com == 2` guard 4 - at `ALARM.name`
     *    4 (all inert, 201 not live there and the preferring allocno evidently not either)
     *    - at `tbl =` 8 - at `ip->ready = 0` 8 - at the `tbl` fence 8 - at the `ip` fence 8
     *    (all worse: those positions DO deny $a1 to something load-bearing).
     * RESTATED CERTIFICATE: 201 avoids $a1 in pass 0 because some lower-priority
     * CONFLICTING allocno lists $a1 in hard_reg_full_preferences.  prune_preferences
     * removes $a1 from regs_someone_prefers[201] in exactly two ways: (i) 201 itself
     * prefers $a1 (the AND_COMPL at global.c:872) -- which needs a hard-reg COPY to/from
     * $a1, i.e. a register-asm PIN (banned), or a source shape in which the count pointer
     * genuinely arrives in / departs to $a1; (ii) the preferring allocno acquires a hard
     * CONFLICT with $a1 (prune_preferences AND_COMPLs hard_reg_conflicts out of the
     * preference sets at :855-57) at a point where 201 is NOT live -- the sweep above
     * found no such position.  Next instrument, if this is ever re-opened: dump
     * hard_reg_full_preferences from the instrumented cc1 (C:/Temp/nfs4-instr-cc1) to NAME
     * the preferring allocno instead of sweeping blind; the position that works must lie
     * inside ITS live range and outside 201's. */
    /* ==========================================================================
     * 🏆 W75-A17: SEALED.  4 -> 16 -> PASS 259/259.  The W72 "hard-register
     * certificate" and the W74 "preference certificate" were BOTH wrong about the
     * mechanism, and the real one is readable straight out of `tools/qty272.py`
     * (the .greg conflict lists) -- no instrumented cc1 needed.
     *
     * WHAT THE DUMP ACTUALLY SAYS (control basin, 4 diffs).  The parameter loop's
     * saved count-address pointer is global allocno 130 (NOT 201 -- 201 is the
     * INLINED `_memcpy8` destination; W72/W74 read the wrong pseudo out of a stale
     * numbering, which is why their price and their exits never matched reality).
     *   130: refs 3 / live 9 / pri 3333, rank 15, conflicts {72 74 75 76 77 80, $v0,$v1}
     *   77 (`ip`): refs 6 / live 27 / pri 4444, rank 10, home $a1
     *   80 (`i`):  rank 2, home $a0
     * global.c's ascending scan for 130 therefore reads: $v0/$v1 hard-barred, $a0
     * barred by 80, $a1 barred by **77** -> $a2.  There is no preference involved at
     * all (130's `prefs` field is empty); 130 avoids $a1 because IT CONFLICTS WITH
     * `ip`, and it conflicts with `ip` because the W64-A5 read-only fence that demotes
     * `ip` sits AFTER the parameter loop and holds `ip` live across it.  Retail's `ip`
     * is also $a1 -- it just DIES at `sb $0,1($a1)`, so retail reuses $a1 for the
     * count pointer.  ⇒ the defect was a LIVE-RANGE OVERLAP the demote device created,
     * not an allocator tie-break.
     *
     * THE FIX, two coupled parts (a CELL -- neither works alone; cf. 21E-1/22C-8):
     *  (1) DELETE the `ip` read-only fence (its only job was "ip after tbl") and buy
     *      the same ordering on the OTHER side instead: raise `tbl`'s refs from 4 to 8
     *      by widening the existing zero-insn read-only fence from 2 to 6 operands.
     *      tbl 5714 -> 17142 (rank 9 -> 7), ip 4444 -> 12500 with live 27 -> 8.
     *      `ip` now dies before the loop, 130 takes $a1 = retail.  4 -> 16.
     *  (2) The 16 is a NEW, DIFFERENT rotation: with its live range shortened, `ip`
     *      (rank 9) finds $a0 FREE -- it does not conflict with `i`(80) -- and takes it,
     *      pushing the `com << 2` index (allocno 115) onto $a1.  Cure = a 20B ZERO-INSN
     *      HARD-REGISTER DENIAL of $a0 placed strictly INSIDE `ip`'s live range and
     *      OUTSIDE `i`'s: `__asm__("" : : : "$4");`.  `ip` -> $a1, 115 -> $a0.  16 -> 0.
     *
     * MEASURED (all gated; the ladder is the receipt):
     *   tbl fence operand ladder with the ip fence dropped: 3 ops 28 - 4 ops 28 -
     *     5 ops 28 - 6 ops 16 - 7 ops 16 - 8 ops 16 - 10 ops 16  (the floor_log2 step
     *     at refs 8 is the dial; 6 operands = 8 refs is the minimum that lands it)
     *   ip fence MOVED above the loop instead of dropped, same ladder: 3/4 28 - 6/8 16
     *     (identical -- confirming the fence's position is irrelevant once tbl outranks
     *     it, i.e. w64-a5's "position is the dial" was basin-local)
     *   $a0-denial position/mask sweep from the 16 basin: "$4" after the ip identity
     *     fence 0 - after `ip->sync = 0` 0 - before the ready-flag guard 0 - BEFORE
     *     `ip = &Intr` 16 (INERT: outside ip's live range, the 22B-1 law) - "$4","$5"
     *     at all three inside positions 8 - "$5" alone at all three 16 (INERT).
     *   FALSIFIED on the way: moving `ip = &Intr` (+ its identity fence) up to just
     *     after `CD_sync(0,0)` to demote by an EARLIER BIRTH rather than a later death
     *     -- 11 @258/259 in every variant (fence kept 15, fence before the loop 11,
     *     fence at the tbl fence 11, no extra fence 11, 2-operand fence 11); the
     *     earlier birth also costs an instruction, so that whole family is out.
     *   The plain "move the ip fence above the loop" control (no tbl boost) reproduces
     *     W64-A5's 28 exactly.
     *
     * 🔑 TRANSFERABLE LAWS:
     *  (a) A READ-ONLY (live-extending) DEMOTE FENCE IS ALSO A CONFLICT GENERATOR.
     *      When the demoted value's register is one the oracle REUSES later in the
     *      function, the fence's own live extension is what blocks the reuse.  Prefer
     *      buying the ordering by PROMOTING THE RIVAL (a ref-only dial, live-neutral)
     *      whenever the demoted value's register is reused downstream.
     *  (b) READ THE PSEUDO NUMBER OFF A FRESH DUMP.  Two waves of certificates were
     *      built on a stale pseudo id; qty272's conflict list would have refuted both
     *      in one call.  A conflict list is a stronger instrument than a preference
     *      argument -- check conflicts FIRST, preferences second.
     *  (c) The 20B denial DOES reach a global allocno whose scan simply finds a free
     *      lower-numbered register (unlike 22B-2's adjacent-def/use QTY, where there is
     *      no decision left to deny).  Gate on "is the register free at this allocno's
     *      turn", not on "is there a tie".
     * ========================================================================== */
    __asm__("" : : "r"(tbl), "r"(tbl), "r"(tbl), "r"(tbl), "r"(tbl), "r"(tbl));
    /* MATCH (W64-A5 device, W75-A17 re-dialled): +6 refs on `tbl` (4 -> 8, crossing the
     * floor_log2 step) so tbl outranks `ip` WITHOUT the live-extending ip fence. */
    cnt = tbl + 0x40;
    i = 0;
    if (cnt[com] > 0)
        do {
            CDREG2 = param[i];
            i++;
        } while (i < cnt[com]);
    CD_com = (unsigned char)com;
    CDREG1 = CD_com;
    if (arg3 != 0)
        return 0;

    /* MATCH (W61-A7): 84 -> 75.  The alarm is inlined HERE (it was routed through the
     * shared get_alarm(), the only caller) with the SAME shape CD_sync/CD_ready carry --
     * three cooperating pieces, each measured:
     *   (1) a `cmdNames` local: retail hoists the command-name table into the loop
     *       PREHEADER (`lui s5; addiu s5` right after the entry test) and therefore
     *       carries EIGHT callee-saved registers where the shared-get_alarm form bought
     *       only seven.  The shared copy's single `CD_comstr[CD_com]` use gives cse no
     *       common subexpression, so no invariant pseudo exists to hoist and the base is
     *       re-materialized inside the arg block (`lui a2; addu a2,a2,v1`, +1 insn).
     *       An IDENTITY FENCE on the local is NOT needed and is a NET LOSS here (77 vs 75):
     *       it materializes the `la` before the loop ENTRY TEST (s3) instead of in the
     *       preheader (s5) and rotates the whole s3/s4/s5 band.
     *   (2) the split locals `syncIdx` / `readyName` (the w53-a9 CD_datasync lever) --
     *       falsified against the SHARED get_alarm() in w53-a9 (90 -> 93), it lands here
     *       once the copy is private to CD_cw.
     *   (3) the `alarm` VARIABLE + `if (alarm != 0) return -1;` funnel, not a direct
     *       `return -1` inside the timeout block: that is retail's extra
     *       `addu v0,zero,zero; bnez v0` pair and it makes the count exact.
     * FALSIFIED in this basin (all re-measured after the landing): identity fence on
     * cmdNames 77 · an explicit `statusNames` local 79 · `cmdNames = CD_comstr` moved to
     * the last preamble statement 75 (INERT) · identity fence on `ip` 94 · a separate
     * loop counter `j` for the parameter loop 93 · dropping the store-flag breaker 86. */
    ALARM.deadline = VSync(-1) + 0x3c0;
    ALARM.counter = 0;
    ALARM.name = 0;
    while (Intr.sync == 0) {
        int alarm;
        /* MATCH (W71-A9, 18 -> 4): the command-name base is assigned INSIDE the loop.
         * Retail materialises it in the loop PREHEADER (`lui s5; addiu s5` AFTER the
         * entry `bnez`); a preheader source statement (`cmdNames = CD_comstr;` written
         * before the `while`) lands in the ENTRY block instead, which is where our whole
         * 14-diff ALARM-block "emission order" cluster came from -- with the la in the
         * entry block, sched1 also re-lays the four ALARM stores/loads around it.
         * Written in the loop body it is a loop-INVARIANT with n_times_set == 1, so
         * loop.c builds a movable and hoists it to exactly retail's slot; the ALARM
         * block then falls into retail's order for free.  (The w61-a7 note above --
         * "the shared get_alarm() copy gives cse no common subexpression so no invariant
         * pseudo exists to hoist" -- had the right mechanism and the wrong cure: the
         * pseudo has to be BORN IN THE LOOP, not merely local to this function.)
         * Measured: here 4 · assigned in BOTH places 22 · as the last preamble statement
         * 18 (inert, the w61-a7 reading) · plus a read-only fence on it 14. */
        cmdNames = CD_comstr;
        if (ALARM.deadline < VSync(-1) || _spin_bump() > 0x3c0000) {
            int syncIdx;
            char *readyName;
            puts("CD timeout: ");
            syncIdx   = Intr.sync;
            readyName = CD_intstr[Intr.ready];
            printf("%s:(%s) Sync=%s, Ready=%s\n", ALARM.name,
                   cmdNames[CD_com], CD_intstr[syncIdx], readyName);
            CD_flush();
            alarm = -1;
        } else {
            alarm = 0;
        }
        if (alarm != 0)
            return -1;
        if (CheckCallback())
            callback();
    }
    _memcpy8(result, D_8014899C);
    /* MATCH (w52-a1 diagnosed / w53-a9 APPLIED): the oracle picks the return value with a
     * real BRANCH and a shared `addu v0,a0,zero` funnel (`addu a0,zero,zero; ...; li v0,5;
     * bne v1,v0; addu v0,a0,zero; li a0,-1; addu v0,a0,zero`), i.e. default-then-override
     * through a named result var -- an arithmetic `-(sync == 5)` compiles to the
     * branchless `xori; sltiu; negu` triple instead.
     * w53-a9 FALSIFICATION: this default-then-override spelling is DIFF-NEUTRAL (90 -> 90) --
     * so are `if (sync == 5) return -1; return 0;`, the inverted `ret = -1; if (sync != 5)
     * ret = 0;` and the early-return form: cc1-2.7.2 canonicalizes ALL FOUR back to the
     * store-flag triple (jump.c folds a single-set guarded block).  Keeping the branched
     * spelling because it is what the oracle's `li v0,5; bne v1,v0; addu v0,a0,zero` shows;
     * the STORE-FLAG BREAKER (make the guarded block 2 insns, e.g. a zero-insn fence beside
     * the store -- catalog w46 fence grammar mode 2) is the named next angle. */
    ret = 0;
    ep = &Intr;
    __asm__("" : "=r"(ep) : "0"(ep));
    /* W61-A7: NON-VOLATILE ALIAS READ (catalog: CD_get_intr lever 3) -- a volatile
     * QImode read cannot fold its zero-extend into the `lbu`, which is where our
     * redundant `andi v0,v0,255` before the ==5 test came from. */
    if (*(const unsigned char *)&ep->sync == 5) {
        ret = -1;
        __asm__("" : : "i"(0));   /* STORE-FLAG BREAKER: jump.c's `-(cond)` fold only matches
                                   * a SINGLE-set guarded block; the zero-insn void-tail fence
                                   * makes it two, so the oracle's real `li v0,5; bne v1,v0`
                                   * branch + `addu v0,a0,zero` funnel come back (90 -> 84). */
    }
    return ret;
}

// cc: GCC 2.7.
extern int CD_datasync(int mode)
{
    char **comstr;
    volatile unsigned char *intr;
    char **intstr;
    int spinmax;
    int ret;

    ALARM.deadline = VSync(-1) + 0x3c0;
    spinmax = 0x3c0000;
    comstr = CD_comstr;
    intr   = &Intr.sync;
    intstr = CD_intstr;
    ALARM.counter = 0;
    ALARM.name = 0;
    do {
        int status;
        if (VSync(-1) > ALARM.deadline || _spin_bump() > spinmax) {
            /* MATCH (w53-a9): the oracle's arg block issues
             *   lbu sync; lbu ready; lw name; <ready index+load>; <sync sll>;
             *   lbu CD_com; <com index+load>; sw ready,16(sp); lw sync-value
             * i.e. the CD_com byte load comes LATE (after the ready STRING is
             * already in a register) and the sync STRING load is the very last
             * insn before the call.  With all four args spelled inline, cc1's
             * sched1 hoists the CD_com lbu to the head of the load group (all
             * three byte loads back-to-back) -- 22 diffs.  Splitting the two
             * "ready" arg into a NAMED local, and the "sync" arg's INDEX BYTE
             * (only the index -- the string load stays inline so it lands last)
             * into another, gives the RTL the oracle's evaluation order and
             * sched1 reproduces the block exactly.  Hoisting the sync STRING
             * instead (or both strings) pulls its load forward = 12; hoisting
             * only the ready string = 20; hoisting both index bytes = 22. */
            /* W62-A6 -- the ONE genuinely new device the w60-a4 sched1 HARDNESS
             * CERTIFICATE had not been tested against: a zero-insn SCHEDULING BARRIER
             * (13B head-of-thread void fence).  All three placements measured on this,
             * the 8-diff instance: before `puts` 10, after `puts` 10, BETWEEN the arg
             * chain and the `printf` 10 -- every one WORSE than the unfenced 8.  The
             * certificate therefore stands: the residual is a sched1 ready-list pick
             * forced by the MIPS-I load-delay hazard on the CD_com load, and a barrier
             * cannot change WHICH insn is ready at that cycle.  */
            int syncIdx;
            char *readyName;
            puts("CD timeout: ");
            syncIdx   = intr[0];
            readyName = intstr[intr[1]];
            printf("%s:(%s) Sync=%s, Ready=%s\n", ALARM.name,
                   comstr[CD_com], intstr[syncIdx], readyName);
            CD_flush();
            status = -1;
        } else {
            status = 0;
        }
        if (status != 0) {
            ret = -1;
            return ret;
        }
        if ((*D_8013C250 & 0x1000000) == 0) {
            ret = 0;
            goto done;
        }
    } while (mode == 0);
    ret = 1;
done:
    return ret;
}

// cc: unknown
void CD_dmastart(
    s32 ch,
    u32 madr,
    u32 count,
    u32 size,
    u32 chcrVal,
    u8 mode,
    u32 unused) {
    volatile long dummy;
    long i;
    volatile u_long *p;
    u_char *dptr;
    volatile u_long *dp;
    register long bv asm("$4");

    i = 0;
    while (*(volatile u_long *)(0x1F801088 + (ch << 4)) & 0x01000000) {
        if (i == 0x10000) {
            printf(g_MsgDmaStatusError, *(volatile u_long *)(0x1F801088 + (ch << 4)));
            break;
        }
        i++;
    }

    if (mode == 1) {
        dptr = g_DmaDicr;
        bv = dptr[2];
        dptr[2] = bv | (1 << ch);
    } else {
        dptr = g_DmaDicr;
        bv = dptr[2];
        dptr[2] = bv & ~(1 << ch);
    }

    dummy = *(volatile u_long *)g_DmaDicr;
    asm volatile("");
    {
        register long dv asm("$6");
        long bit;

        dv = ch * 4;
        bit = 1 << (dv + 3);
        asm volatile("");
        p = (volatile u_long *)(0x1F801080 + (ch << 4));
        dp = g_DmaDpcr;
        dv = *dp;
        *dp = dv | bit;
        *p++ = madr;
        *p++ = (count << 16) | size;
        while (!(*D_800993D0 & 0x40)) {
        }
        *p = chcrVal;
        dummy = *p;
    }
}

// cc: GCC 2.7.
extern void CD_flush(void)
{
    /* MATCH (w51-a4): shape TRANSPLANTED from the byte-exact Rage Racer libcd decomp,
     * C:\Temp\rage-racer-decomp\src\main\PAL\lib\libcd\drive_initialization.c :: CD_flush.
     * Two levers carried over: (1) the tail takes a real `volatile u_char *` to the .ready
     * field, which is what forces the oracle's ONE `lui/addiu` base register reused by
     * displacement (`sb 2(v1) / lbu 2(v1) / sb 1(v1) / sb 0(v1)`); a bare `Intr.field = ...`
     * or a plain `CD_intr *` local both compile to per-field `sb $0,SYM+N` assembler macros
     * on the gcc-2.7.2 lane.  (2) the poll loop is the guarded do/while the oracle rotates to.
     * The `% 8` spelling is Rage Racer's; `& 7` is identical here (u_char).
     *
     * MATCH (w55-a5): 13 (54/53, count WRONG) -> PASS 53/53.  THREE cooperating pieces --
     *  (1) the anchor must be OPAQUE.  A plain `state = &Intr.sync` is const-folded straight
     *      back to the symbol at every subscript, so `state[2]`/`state[1]` still come out as
     *      `sb $0,Intr+2` ASSEMBLER MACROS (`lui $at; sb $0,%lo`) -- only `state[0]` survived
     *      as a displacement.  The W49 IDENTITY FENCE makes the address one un-foldable pseudo
     *      and the whole `sb 2 / lbu 2 / sb 1 / sb 0` displacement block appears.
     *  (2) `reg = D_8013C20C;` as its own local (Rage Racer's `reg`) hoists the CDREG0 pointer
     *      load into the middle of that block, exactly where the oracle has it.
     *  (3) the residual was then a UNIFORM $v0<->$v1 swap (anchor $v0 / byte $v1, oracle the
     *      reverse) at count-EXACT 53/53.  An IDENTITY FENCE on the reloaded byte `c` (+2 refs,
     *      the W50 ref-step PROMOTE dial) lifts its local-alloc qty above the anchor's, so `c`
     *      takes $v0 and the anchor drops to $v1 = retail.  FALSIFIED in this basin: decl-order
     *      swap (14), double fence on the anchor (14), read-only fence on the anchor (18),
     *      anchoring at `&Intr` instead of `&Intr.sync` (14), hoisting the anchor above the
     *      poll loop (23), unfenced anchor (14). */
    volatile unsigned char *state;   /* $v1 : &Intr, reached by displacement 0/1/2 */
    volatile unsigned char *reg;     /* $a0 : CDREG0 pointer                       */
    unsigned char c;
    CDREG0 = 1;
    while (CDREG3 & 7) {
        CDREG0 = 1;
        CDREG3 = 7;
        CDREG2 = 7;
    }
    state = &Intr.sync;
    __asm__("" : "=r"(state) : "0"(state));   /* (1) keep the anchor un-foldable */
    state[2] = 0;                             /* Intr.c     = 0 */
    c = state[2];                             /* oracle genuinely RELOADS .c (volatile) */
    __asm__("" : "=r"(c) : "0"(c));           /* (3) ref-step PROMOTE: c -> $v0 */
    state[1] = c;                             /* Intr.ready = Intr.c */
    reg = D_8013C20C;                         /* (2) CDREG0 pointer hoist */
    state[0] = 2;                             /* Intr.sync  = 2 */
    *reg = 0;
    CDREG3 = 0;
    *D_8013C21C = 0x1325;
}

// cc: GCC 2.7.
extern int CD_get_intr(void)
{
    volatile unsigned char nReg;
    volatile unsigned char result[8];
    int i;
    int j;

    int bHasError;
    volatile unsigned char *p;

    CDREG0 = 1;
    p = D_8013C218;
    nReg = *p & 7;
    if (nReg == 0)
        return 0;

    bHasError = 0;
    while (nReg != (*p & 7))
        nReg = *p & 7;

    for (i = 0; i < 8; i++) {
        volatile unsigned char *q = &result[i];
        if ((CDREG0 & 0x20) == 0)
            break;
        *q = CDREG1;
    }
      /* MATCH (W60-A4): stop cse sharing the i<8 test */
    for (j = i; j < 8; j++)
        result[j] = 0;

    CDREG0 = 1;  CDREG3 = 7;  CDREG2 = 7;

    if ((*(const unsigned char *)&nReg) != 3 || _cd_status_ok[CD_com]) {
        if (!(CD_status & 0x10) && (result[0] & 0x10))
            CD_nopen++;
        CD_status  = result[0];
        bHasError  = CD_status & 0x1d;
    }
    /* MATCH (W60-A4): VOID-TAIL FENCE at the HEAD of the nReg==5 thread.  Reorg
     * STEALS the first insn of a branch TARGET thread when the branch can be
     * redirected past it (steal_delay_list_from_target): ours copied this block's
     * `li $2,5` into the `beq $2,$0` slot of the _cd_status_ok test and moved the
     * label after it, where retail has a plain `nop`.  A zero-insn void-tail fence
     * at the thread head makes the thread unstealable (the CdInit device).  This
     * is the LAST 2 diffs -- CD_get_intr is PASS 343/343 with it, PAIRED with the
     * two PER_FN_TEXT_MOVES rows for the case-4/5 `la` order (see RECEIPTS.md);
     * fence alone / moves alone do NOT seal.  Inside the block instead of before
     * it = 2 (the steal happens at the thread HEAD). */
    __asm__("" : : "i"(0));
    if ((*(const unsigned char *)&nReg) == 5) {
        /* MATCH (W65-A3, calltarget): retail calls PRINTF here, not puts -- the
         * oracle's first jal in this arm is `jal printf` with a lone `%hi/%lo
         * (D_800577A0)` arg ("DiskError: ", 12 bytes before the format string at
         * D_800577AC).  A transcription bug the reloc-name-lenient gate could
         * never see; the instruction stream is unchanged (one pointer arg either
         * way), only the call TARGET was wrong. */
        if (CD_debug > 0)
            printf("DiskError: ");
        if (CD_debug > 0)
            printf("com=%s,code=(%02x)\n", CD_comstr[CD_com], CD_status);
    }

    switch (nReg) {
    case 3:
        if (bHasError) {
            Intr.sync = 5;
            _memcpy8(D_8014899C, (unsigned char *)result);
            return 2;
        }
        if (_cd_int3_ack[CD_com]) {
            Intr.sync = 3;
            _memcpy8(D_8014899C, (unsigned char *)result);
            return 1;
        }
        Intr.sync = 2;
        _memcpy8(D_8014899C, (unsigned char *)result);
        return 2;
    case 2:
        Intr.sync = bHasError ? 5 : 2;
        _memcpy8(D_8014899C, (unsigned char *)result);
        return 2;
    case 1:
        if (bHasError && i == 1)
            bHasError = 0;
        {
            unsigned char rv = bHasError ? 5 : 1;
            volatile unsigned char *b = (volatile unsigned char *)&Intr;
            __asm__("" : "=r"(b) : "0"(b));  /* MATCH (W60-A4): OPAQUE BASE -- see the receipt above */
            b[1] = rv;
        }
        _memcpy8(D_801489A4, (unsigned char *)result);
        CDREG0 = 0;  CDREG3 = 0;
        return 4;
    case 4:
        /* MATCH (w52-a1): STORE-THEN-READ-BACK through a BLOCK-LOCAL base -- oracle
         * `lui v0; addiu v0; li v1,4; sb v1,2(v0); lbu v1,2(v0); sb v1,1(v0)`.  A chained
         * `Intr.ready = Intr.c = 4;` emits two independent `sb $0,SYM+N` assembler macros
         * and no reload; a FUNCTION-scope base gets CSE'd into one hoisted register for
         * the whole switch (measured: 74 -> 98).  Rage Racer libcd carries the same
         * per-case `volatile u_char *sp = &g_CdSyncStatus.sync;` shape.
         *
         * MATCH (W79-A3, strict 8 -> PASS 343/343): expand this case's first
         * `_memcpy8` directly and tie its destination to the Intr base in ONE
         * fence.  The destination then materializes in $a0 before the base in
         * $v0, as retail does.  Splitting the volatile read-back into `value`,
         * then assigning `src`, then storing `value` lets `addiu $a1,$sp,24`
         * fill the read's load-delay slot.  Case 5 repeats the same exact shape. */
        {
            unsigned char *dst = D_801489AC;
            unsigned char *src;
            int count;
            int end;
            volatile unsigned char *b = (volatile unsigned char *)&Intr;
            __asm__("" : "=r"(b), "=r"(dst) : "0"(b), "1"(dst));
            b[2] = 4;
            {
                unsigned char value = b[2];
                src = (unsigned char *)result;
                b[1] = value;
            }
            if (dst != 0) {
                count = 7;
                end = -1;
                do {
                    *dst++ = *src++;
                } while (--count != end);
            }
        }
        _memcpy8(D_801489A4, (unsigned char *)result);
        return 4;
    case 5:
        /* MATCH (w52-a1): as case 4 -- .ready is written FIRST, then .sync is a
         * read-back of it (`li v1,5; sb v1,1(v0); lbu v1,1(v0); sb v1,0(v0)`). */
        {
            unsigned char *dst = D_8014899C;
            unsigned char *src;
            int count;
            int end;
            volatile unsigned char *b = (volatile unsigned char *)&Intr;
            __asm__("" : "=r"(b), "=r"(dst) : "0"(b), "1"(dst));
            b[1] = 5;
            {
                unsigned char value = b[1];
                src = (unsigned char *)result;
                b[0] = value;
            }
            if (dst != 0) {
                count = 7;
                end = -1;
                do {
                    *dst++ = *src++;
                } while (--count != end);
            }
        }
        _memcpy8(D_801489A4, (unsigned char *)result);
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", nReg);
        return 0;
    }
}

// cc: GCC 2.7.
extern int CD_getsector(void *madr, int size)
{
    CDREG0 = 0;
    CDREG3 = 0x80;
    *D_8013C240 = 0x20943;
    *D_8013C21C = 0x1323;
    *D_8013C244 |= 0x8000;
    *D_8013C248 = (unsigned)madr;
    *D_8013C24C = size | 0x10000;
    while ((CDREG0 & 0x40) == 0)
        ;
    *D_8013C250 = 0x11000000;
    while (*D_8013C250 & 0x1000000)
        ;
    *D_8013C21C = 0x1325;
    return 0;
}

// cc: GCC 2.7.
extern int CD_getsector2(void *madr, int size)
{
    volatile int tmp;    /* oracle spills the D3_CHCR readback to a stack slot -> volatile local */
    CDREG0 = 0;
    CDREG3 = 0x80;
    *D_8013C240 = 0x21020843;
    *D_8013C21C = 0x1325;
    *D_8013C244 |= 0x8000;
    *D_8013C248 = (unsigned)madr;
    *D_8013C24C = size | 0x10000;
    while ((CDREG0 & 0x40) == 0)
        ;
    *D_8013C250 = 0x11400100;
    tmp = *D_8013C250;   /* readback stored to the stack slot; NOT re-read (no `(void)tmp` -> no extra lw) */
    return 0;
}

// cc: GCC 2.7.
extern int CD_init(void)
{
    static CD_init_struct tab = {
        (CD_intr *)&Intr, D_8014899C, &CD_com, &CD_status, CD_pos,
        "$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp yos $"
    };
    /* MATCH (w55-a5): the Intr reset block is the SAME fenced byte anchor + `reg`
     * local recipe that took CD_flush to PASS (see its receipt) -- 24 diffs at
     * 120/120 -> 15 at 117/120.  The remaining 3-instruction shortfall is all in
     * the tail: retail BRANCHES on the CD_sync result (`addu $a0,$v0,$zero;
     * li $v1,2; bne $a0,$v1; li $v0,-1; j; addu $v0,$zero,$zero; li $v0,-1` --
     * note the duplicated -1 and the un-propagated result copy, same 06E class as
     * CdReset above), where ours store-flag-folds it to `xori;sltu;negu`.
     * FALSIFIED in the PRE-anchor basin (all 24, gcc canonicalized them to the
     * identical stream): `== 2` first, a named result temp with/without an
     * identity fence, a named `two = 2` compare constant.  RE-PROBE THEM IN THIS
     * BASIN -- the 3-insn gap is exactly the store-flag fold, and CD_cw's tail
     * (drv.c:560) already shows a zero-insn void-tail fence is the breaker for
     * jump.c's `-(cond)` fold when the guarded block is single-set. */
    volatile unsigned char *state;
    volatile unsigned char *reg;
    unsigned char c;
    int cwCom;
    int cwZero;
    /* MATCH (W78 source-only, 4 -> PASS 120/120): stage the first CdlNop
     * arguments before the Intr-base materialization.  The asm-label alias
     * preserves CD_cw's real u_char definition while exposing the raw ABI int
     * at this call, avoiding a spurious `andi a0,255` on the opaque carrier. */
    puts("CD_init:");
    printf("addr=%08x\n", &tab);
    CD_com     = 0;
    CD_mode    = 0;
    CD_cbready = 0;
    CD_cbsync  = 0;
    CD_status  = 0;
    ResetCallback();
    InterruptCallback(2, _cd_intr_dispatch);

    CDREG0 = 1;
    while (CDREG3 & 7) {
        CDREG0 = 1;
        CDREG3 = 7;
        CDREG2 = 7;
    }
    cwCom = 1;
    cwZero = 0;
    __asm__("" : "=r"(cwCom), "=r"(cwZero) : "0"(cwCom), "1"(cwZero));
    state = &Intr.sync;
    __asm__("" : "=r"(state) : "0"(state));   /* keep the anchor un-foldable (see CD_flush) */
    state[2] = 0;                             /* Intr.c     = 0 */
    c = state[2];                             /* volatile RELOAD */
    /* W71-A9: the `c` identity fence recorded here was already flagged INERT in W64-A5 and
     * is re-confirmed inert in this basin (9 with and without) -- removed as scaffolding.
     * The `state` identity fence above IS load-bearing (9 -> 18 without it). */
    state[1] = c;                             /* Intr.ready = Intr.c */
    reg = D_8013C20C;
    state[0] = 2;                             /* Intr.sync  = 2 */
    *reg = 0;
    CDREG3 = 0;
    *D_8013C21C = 0x1325;

    CD_cw_i(cwCom, (unsigned char *)cwZero, 0, 0); /* CdlNop */
    if (CD_status & 0x10)
        CD_cw(1, 0, 0, 0);
    if (CD_cw(0xa, 0, 0, 0))                 /* CdlReset */
        return -1;
    /* MATCH (W71-A9, 10 -> 9 and the R2 THREAD CHOICE SOLVED): the two error exits are
     * ASYMMETRIC IN RETAIL and the source has to be asymmetric too.  Retail's CdlReset
     * `bnez` eager-steals `li $v0,-1` from its TARGET thread (ours matches there), but
     * the CdlDemute `bnez` takes `addu $a0,$zero,$zero` from the FALL-THROUGH thread --
     * the W64-A5 "sharpened angle" that was filed as needing a reorg trace.  The cure is
     * the 16C CFG dial: route ONLY this arm to a shared `err:` block whose head carries a
     * zero-insn void fence.  reorg's `stop_search_p` returns 1 at ANY asm (reorg.c:685),
     * so the target thread yields no candidate, reorg falls back to the fall-through, and
     * the arg setup lands in the slot exactly as retail has it.  The branch polarity and
     * the `li $v0,-1`-in-the-`bne`-slot tail come with it (ours 120 -> 119 @ oracle 120).
     * Measured: this asymmetric form 9 · ALL THREE exits routed to `err:` 10 (the reset
     * arm must keep its own stealable `return -1`) · `goto err` with NO fence at the
     * label 12 · the fence doubled 9 (inert) · re-priced in this basin and still inert:
     * a named `sr_` CD_sync result with an identity launder 9, with a read-only fence 9
     * (confirming the W64-A5 mechanism note -- the copy is a hard-reg suggestion, not a
     * combine_regs tie).  The old STORE-FLAG BREAKER fence in the CD_sync arm is now
     * INERT (9 with and without) and has been dropped as scaffolding. */
    if (CD_cw(0xc, 0, 0, 0))                 /* CdlDemute */
        goto err;
    /* MATCH (w55-a5): STORE-FLAG BREAKER, the CD_cw device (drv.c:560) applied to
     * both arms.  jump.c's `-(cond)` fold turns this guard into `xori;sltu;negu`
     * (3 insns, no branch) unless each arm is more than a single set; a zero-insn
     * void-tail fence in BOTH arms restores retail's real `li $v1,2; bne; li -1;
     * j; addu $v0,$zero,$zero; li -1` branch + duplicated-constant tail.
     * 15 (117/120) -> 10 at count-EXACT 120/120.  One fence only = 10 @118/120. */
    /* W62-A6: the 12D A5 DEAD-PSEUDO STAGING law was tested here and is FALSIFIED for
     * this function.  Retail copies CD_sync's result into $a0 (`addu $a0,$v0,$zero`) and
     * tests $a0, filling the `bne`'s slot with `li $v0,-1`.  A5 says to assign into the
     * variable that ALREADY owns $a0 -- here the only owner is CD_sync's own first
     * argument, so the argument was made a variable and the result assigned back into
     * it: `sarg = 0; sarg = CD_sync(sarg, 0);` INERT (10), the same with both arguments
     * from the carrier INERT (10), and the plain named result temp INERT (10) -- all
     * count-EXACT 120/120.  The 13B anti-steal void fence in the earlier `return -1`
     * arms (retail fills the preceding `bnez`'s slot with the `addu $a0,$zero,$zero` arg
     * setup where we steal `li $v0,-1` into it) is WORSE: CdlDemute arm 13, CdlReset arm
     * 15, both 18.  Class stands as 3b old-gcc no-copy-prop + one reorg steal choice.
     * W63-A5: the 10 splits into TWO independent items, and the tail one is now
     * MECHANISM-NAMED rather than "a reorg steal choice":
     *   (R1, 2 diffs) a pure CODE MOTION -- retail emits `li $a0,1; move $a1,$0` (the
     *     CD_cw(CdlNop,...) arg setup) BEFORE the `la` of the Intr base; ours emits them
     *     four insns later, after the `lbu`.  Everything else in the block is identical,
     *     so this is a PER_FN_TEXT_MOVES take/after row (spec + anchors in
     *     scratchpad/w63a5/moves_cd_init.json, NOT submitted -- the anchors were derived
     *     from the -dl dump's out.s and did not fire against the build pipeline's .s, so
     *     it lacks the mandatory probe proof; re-derive from the pipeline .s).
     *   (R2, 4 diffs) retail's `li $v0,-1` sits in the FINAL `bne`'s delay slot, which is
     *     WHY the tested value has to live somewhere else -- reorg cannot fill a slot with
     *     an insn writing a register the branch READS (09L, reorg.c insn_sets_resource_p).
     *     So retail's `addu $a0,$v0,$zero` copy is a CONSEQUENCE of that fill, not a
     *     separate no-copy-prop artifact: the cure must stop reorg stealing the -1 into the
     *     EARLIER CdlDemute `bnez` slot so it is still available for the `bne`.
     * Also re-gated here (04Z, post-alarm-struct): the `c` identity fence is now INERT
     * (10 with and without) -- it is documented as a ref-step promote but no longer buys
     * anything; the `state` identity fence IS load-bearing (10 -> 19 @123 without it).
     * And the Intr triple's spelling is CERTIFIED FREE: our store/reload/store form, the
     * chained `state[1] = state[2] = 0;` (sotn-decomp psxsdk/libcd/bios.c) and the
     * two-statement `state[2] = 0; state[1] = state[2];` (psyz decomp/src/libcd/bios.c)
     * all gate identically at 10 @120/120 -- the corpus angle is confirmed equivalent,
     * not a lever. */
    /* W64-A5 re-probe of R2 (still 10 @120/120).  13B's IDENTITY LAUNDER on the CD_sync
     * result -- the one device W62's "plain named result temp INERT" note never gated, and
     * which the 13B law says must be tried before believing such a note -- is ALSO INERT
     * here: a named `syncRet` with an identity fence 10, with a read-only fence 10, two
     * identity fences 10, Yoda `2 != syncRet` 10, plain 10; dropping the store-flag void
     * fences with the launder 15 @117.  MECHANISM (why the launder cannot reach it): the
     * value is set FROM A HARD REG (the call's $v0), and combine_regs takes the hard-reg
     * branch (local-alloc.c ~1895) which records `qty_phys_sugg = $v0` for the pseudo
     * instead of tying it -- a suggestion no die-twice trick removes.
     * SHARPENED ANGLE for R2 (replaces "stop reorg stealing the -1"): the two builds differ
     * only in what fills the CdlDemute `bnez`'s slot -- retail takes `addu $a0,$zero,$zero`
     * from the FALL-THROUGH thread, ours eager-steals `li $v0,-1` from the TARGET thread.
     * reorg.c:3901 picks the thread from `mostly_true_jump`, which for this NE branch scores
     * 1 (likely taken) via the `case NE: return 1` rule at reorg.c ~1440 once
     * `rare_fallthrough - rare_dest` is 0.  So the question is precisely: what makes retail's
     * target thread yield nothing (or its rarity differ) -- a `-dj`/reorg trace on the two
     * `return -1` predecessors, NOT another source spelling. */
    /* 🏆 W72-A16 (5 -> PASS 120/120).  R2's `qty_phys_sugg = $v0` CERTIFICATE IS RETIRED --
     * the "suggestion no die-twice trick removes" IS removable, by the 20B ZERO-INSN
     * HARD-REGISTER CONFLICT (a launder whose clobber list names the suggested reg).
     * Chain of three, each measured on the gate:
     *  (1) `__asm__("" : "=r"(sr) : "0"(sr) : "$2")` -- the clobber puts $v0 into the
     *      qty's hard-reg conflict set, so local-alloc CANNOT honour qty_phys_sugg and
     *      retail's `addu $a0,$v0,$zero` copy MINTS.  This is the SAME device W64-A5
     *      tried as a plain launder (10, inert): the launder alone does nothing here
     *      because it does not touch the suggestion -- only the CLOBBER does.
     *      Count went EXACT 120/120 immediately; the R1 "TEXT_MOVES" item (the
     *      `li $a0,1; move $a1,$0` CD_cw(CdlNop) arg pair emitted four insns late) FELL
     *      OUT WITH IT and needs no orchestrator row.  5 -> 6 with `$2` alone, because
     *      the compare's literal 2 then takes $v0 and re-blocks the slot.
     *  (2) so the CONSTANT needs the same treatment: name it and give it a tied output on
     *      the same asm.  With both values laundered under one `"$2"` clobber, `sr`->$a0
     *      and `two`->$v1, exactly retail (6 -> 2).  Two SEPARATE laundered locals each
     *      with `"$2"` also gate 2; clobbering `$a0` on the constant's fence pushes `sr`
     *      off $a0 (6); `"$2","$3"` on `sr` alone is 6.
     *  (3) the last diff was the `bne`'s slot: reorg could not steal retail's `li $v0,-1`
     *      from the shared `err:` block because W71-A9 put a stop_search_p VOID BARRIER at
     *      its head (for the CdlDemute `bnez`, which must take its FALL-THROUGH).  The two
     *      exits want OPPOSITE reorg behaviour, so they must be SEPARATE blocks: the
     *      CdlDemute arm keeps `goto err` + the barrier, and THIS arm gets its own inline
     *      `return -1` with no barrier -- reorg then duplicates its `li $v0,-1` into the
     *      slot exactly as retail does.  Measured: inline return here 0 (PASS) - dropping
     *      the `err:` barrier instead 3 - dropping it AND inlining 3 - inlining WITH a
     *      void barrier in the arm 4.  (Generalises W71-A9's own finding that "the two
     *      error exits are ASYMMETRIC IN RETAIL": there are THREE exits and all three
     *      want different reorg treatment.) */
    {
        int sr = CD_sync(0, 0);
        int two = 2;
        __asm__("" : "=r"(sr), "=r"(two) : "0"(sr), "1"(two) : "$2");
        if (sr != two) {
            return -1;
        }
    }
    __asm__("" : : "i"(0));
    return 0;
err:
    __asm__("" : : "i"(0));   /* reorg stop_search_p barrier -- see the CdlDemute note */
    return -1;
}

// cc: GCC 2.7.
extern int CD_initintr(void)
{
    CD_cbready = 0;
    CD_cbsync  = 0;
    CD_status  = 0;
    ResetCallback();
    InterruptCallback(2, _cd_intr_dispatch);
    /* MATCH: NO `return 0;` -- the oracle sets up no $v0 at all (retail's return value is
     * incidental); an explicit `return 0` adds `addu v0,zero,zero` (ours 20 vs oracle 19). */
}

// cc: GCC 2.7.
extern int CD_initvol(void)
{
    unsigned char vol[4];
    if (D_8013C220[0x1b8 / 2] == 0) {
        if (D_8013C220[0x1ba / 2] == 0) {
            D_8013C220[0x180 / 2] = 0x3fff;
            D_8013C220[0x182 / 2] = 0x3fff;
        }
    }
    D_8013C220[0x1b0 / 2] = 0x3fff;
    D_8013C220[0x1b2 / 2] = 0x3fff;
    D_8013C220[0x1aa / 2] = 0xc001;
    vol[0] = vol[2] = 0x80;
    vol[1] = vol[3] = 0;
    CDREG0 = 2;
    CDREG2 = vol[0];
    CDREG3 = vol[1];
    CDREG0 = 3;
    CDREG1 = vol[2];
    CDREG2 = vol[3];
    CDREG3 = 0x20;
    return 0;
}

// cc: unknown
long CD_namecmp(char *lhs, char *rhs) {
    return strncmp((u8 *)lhs, (u8 *)rhs, 0xC) == 0;
}

// cc: GCC 2.7.
static int CD_newmedia(void)
{
    u_char *buf;
    RawWord pt_lba;
    u_char *rec;
    u_char *end;
    u_char *lim;
    u_char *lbaBase;
    u_char *nameBase;
    u_char *entryName;
    int     idx;
    int     r;

    /* MATCH (W71-A9, 6 -> 2): the FIRST cd_read takes the SYMBOL, and `buf` is bound
     * AFTER the call.  Retail issues the two integer args (`li $a0,1; li $a1,16`) at the
     * very head of the function, BEFORE the first callee-saved store and before the
     * `la load_buf`; with `buf = load_buf;` written first, that `la` is a lower-luid
     * RTL insn and sched2 issues it ahead of the arg constants (ours had them 3 slots
     * late).  Binding `buf` after the call puts the address materialization where retail
     * has it and costs nothing: `buf == load_buf` either way, and the identity launder
     * below still owns the pseudo (the allocno demote that gives buf $s0 / r $s1 is
     * unchanged -- whole-TU re-gate 4/6 -> 5/6, zero PASS->FAIL). */
    r = cd_read(1, 0x10, (char *)load_buf);     /* read PVD at LBA 0x10 */
    buf = (u_char *)load_buf;
    /* MATCH (w61-a8): READ-ONLY FENCE on `buf` -- the allocno DEMOTE dial.  32 -> 11
     * diffs.  Lengthening buf's live range past the first cd_read drops its priority
     * so it takes retail's $s0 and `r` takes $s1 (we had them swapped, which shifted
     * every s-register in the function).  PLACEMENT IS THE DIAL: the same fence on
     * the `buf = load_buf` line scores 15, because an asm at the top of the
     * function is a scheduling barrier and retail sets up the cd_read arguments
     * BEFORE the callee-saved stores.  Operand count is inert here (1/2/3 all 11). */
    __asm__("" : "=r"(buf) : "0"(buf));
    if (r != 1) {
        if (CD_debug > 0) printf("CD_newmedia: Read error in cd_read(PVD)\n");
        return 0;
    }
    if (strncmp((char *)buf + 1, "CD001", 5) != 0) {         /* standard identifier */
        if (CD_debug > 0) printf("CD_newmedia: Disc format error in cd_read(PVD)\n");
        return 0;
    }

    /* W64-A5 -- SOLVED (11 -> 6, count-EXACT 177/177) BY THE IDENTITY LAUNDER, and the
     * w51-a4/W56/W63-A6 verdict below ("the base-fold is not reachable") is RETIRED.
     * SYMPTOM was: the oracle reads the misaligned path-table LBA off the SAME base
     * register as every other buf reference (`lwl 143(s0)/lwr 140(s0)`), while gcc-2.7.2
     * CONST-FOLDS `buf` back to the symbol for the unaligned load and emits its own
     * `la $5,load_buf+140` + `lwl 3($5)/lwr 0($5)` (+2 insns).  Every previous angle
     * attacked the ACCESS (casts, a real PVD struct + COMPONENT_REF from the psyz/sotn
     * matched twins, -fforce-addr/-fforce-mem, decl order, a whole-function void-barrier
     * position sweep).  All of those leave `buf` PROVABLY EQUAL to load_buf, so cse
     * substitutes the symbol no matter how the load is spelled.  The cure is to attack the
     * POINTER instead: 13B's IDENTITY LAUNDER `__asm__("" : "=r"(buf) : "0"(buf))` makes
     * the pseudo die twice, so cse can no longer prove the equality and the load must go
     * through the register -- the two `la` insns vanish (178 -> 176).  It REPLACES the
     * w61-a8 read-only fence on the same line and keeps that fence's allocno-demote effect
     * (buf still takes retail's $s0 and `r` $s1).
     * The launder alone left us 1 SHORT (176/177) with a clean 19-diff residual, which
     * exposed the second, independent item below.  ⇒ ALWAYS GATE THE UNLAUNDERED CONTROL
     * (13B): the read-only fence had been masking a reachable fold for three waves. */

    pt_lba = *(RawWord *)(buf + 140);                        /* type-L path table LBA (misaligned;
                                                              * indexed off buf so the +140 folds into
                                                              * the lwl/lwr displacement, oracle
                                                              * `lwl 143(s0)/lwr 140(s0)`) */
    if (cd_read(1, *(int *)&pt_lba, (char *)buf) != r) {
        if (CD_debug > 0) printf("CD_newmedia: Read error (PT:%08x)\n", *(int *)&pt_lba);
        return 0;
    }
    if (CD_debug > 1) printf("CD_newmedia: sarching dir..\n");

    /* MATCH (W79): keep the zero-trip limit in a short-lived `lim`, then copy it to the
     * callee-saved `end` only after the guard.  Separate path-table LBA/name bases make GCC
     * issue the three base instructions before that copy, matching retail.  Integer addition
     * for `entryName` preserves retail's scaled-offset + base operand order; pointer addition
     * canonicalizes the operands in the opposite order. */
    idx = 0;
    rec = buf;
    lim = buf + 0x800;
    if (rec < lim) {
        lbaBase = (u_char *)&dire[0].lba;
        nameBase = lbaBase + 4;
        end = lim;
        while (rec < end) {
            if (rec[0] == 0)
                break;
            ((LBA *)(lbaBase + idx * (int)sizeof(CdlDIR)))->i = ((LBA *)&rec[2])->i;
            dire[idx].parentNum = rec[6];                   /* parent directory number */
            dire[idx].num       = idx + 1;
            entryName = (u_char *)((u_long)(idx * (int)sizeof(CdlDIR)) +
                                   (u_long)nameBase);
            memcpy(entryName, &rec[8], rec[0]);
            entryName[rec[0]] = '\0';
            rec += 8 + rec[0] + rec[0] % 2;                 /* ISO path-table record stride */
            if (CD_debug > 1)
                printf("\t%08x,%04x,%04x,%s\n", dire[idx].lba.addr, dire[idx].num,
                       dire[idx].parentNum, entryName);
            if (++idx >= 0x80)
                break;
        }
    }
    if (idx < 0x80)
        dire[idx].parentNum = 0;                        /* sentinel: no more entries */

    cached_dir_num_ = 0;
    if (CD_debug > 1) printf("CD_newmedia: %d dir entries found\n", idx);
    return 1;
}

// cc: gcc-2.5.7
s32 CD_read(void)
{
    u8 mode;
    g_cd_ready_cb = NULL;
    g_cd_sync_cb = NULL;
    while (g_cd_read_state.state-- > 0) {
        if (g_cd_read_state.state < 7) {
            puts(g_str_bios_init_cd_read_retry);
            BIOS_Printf(g_str_bios_init_d_pos_02x_02x, g_cd_read_state.state, g_cd_read_retry_cnt[0], g_cd_read_retry_cnt[1], g_cd_read_retry_cnt[2]);
            cd_sync_disc();
            if (CD_cw(9, NULL, NULL, 0) != 0) {
                continue;
            }
            if (CD_cw(2, g_cd_read_retry_cnt, NULL, 0) != 0) {
                continue;
            }
        }
        cd_reset_hw();
        if ((mode = g_cd_read_state.mode) != g_cd_read_mode_val) {
            if (CD_cw(0x0E, &mode, NULL, 0) != 0) {
                continue;
            }
        }
        g_cd_ready_cb = cb_read;
        g_cd_read_state.cursor = g_cd_read_state.count;
        CD_cw(6, NULL, NULL, 1);
        g_cd_read_state.remaining = g_cd_read_state.buffer;
        g_cd_read_state.time = VSync(-1) + 0x1E0;
        return g_cd_read_state.remaining;
    }
    return g_cd_read_state.remaining = -1;
}

// cc: gcc-2.5.7
s32 CD_readsync(s32 mode, u8 *result)
{
    cd_set_timeout(g_str_cd_com_sync);
    while (1) {
        if (cd_check_timeout() != 0) {
            return;
        }
        if (CheckCallback() != 0) {
            cd_poll_interrupts();
        }
        cd_publish_response(result, g_cd_ready_result_buf);
        if (VSync(-1) > g_cd_read_state.time + 0x3C) {
            CD_read();
        }
        if (g_cd_read_state.remaining == 0) {
            CD_datasync(0);
        }
        if (mode == 0 && g_cd_read_state.remaining > 0) {
            continue;
        }
        return g_cd_read_state.remaining;
    }
}

// cc: GCC 2.7.
extern int CD_ready(int mode, unsigned char *result)
{
    char **cmdNames;
    char **statusNames;
    volatile CD_intr *intr;
    volatile unsigned char *readyp;
    volatile unsigned char *cflag;
    int interrupt;
    unsigned char restore;
    int c;
    int ready;

    ALARM.deadline = VSync(-1) + 0x3c0;
    cmdNames = CD_comstr;
    statusNames = CD_intstr;
    intr = &Intr;
    readyp = &intr->ready;
    cflag = &intr->c;
    ALARM.counter = 0;
    ALARM.name = 0;

    for (;;) {
        int alarm;
        if (ALARM.deadline < VSync(-1) || _spin_bump() > 0x3c0000) {
            /* MATCH (w53-a9): see CD_datasync. */
            int syncIdx;
            char *readyName;
            puts("CD timeout: ");
            syncIdx   = intr->sync;
            readyName = statusNames[intr->ready];
            printf("%s:(%s) Sync=%s, Ready=%s\n", ALARM.name,
                   cmdNames[CD_com], statusNames[syncIdx], readyName);
            CD_flush();
            alarm = -1;
        } else {
            alarm = 0;
        }
        if (alarm != 0)
            return -1;

        if (CheckCallback()) {
            restore = CDREG0 & 3;
            for (;;) {
                interrupt = CD_get_intr();
                if (interrupt == 0)
                    break;
                if ((interrupt & 4) && CD_cbready != 0)
                    ((CdlCB)CD_cbready)(*readyp, D_801489A4);
                if ((interrupt & 2) && CD_cbsync != 0)
                    ((CdlCB)CD_cbsync)(intr->sync, D_8014899C);
            }
            CDREG0 = restore;
        }

        c = *cflag;
        if (c != 0) {
            intr->c = 0;
            _memcpy8(result, D_801489AC);
            return c;
        }
        ready = cflag[-1];
        if (ready != 0) {
            intr->ready = 0;
            _memcpy8(result, D_801489A4);
            return ready;
        }
        if (mode != 0)
            return 0;
    }
}

// cc: gcc-2.5.7
s32 CD_reset(void)
{
    puts(g_str_bios_init_cd_init);
    BIOS_Printf(g_str_bios_init_addr_08x_n, g_spu_voice_reg_base);
    g_cd_com_flags_tab[0] = 0;
    g_cd_read_mode_val = 0;
    cd_init_callbacks();
    cd_reset_hw();
    CD_cw(1, NULL, NULL, 0);
    if (g_cd_read_sectors & 0x10) {
        CD_cw(1, NULL, NULL, 0);
    }
    cd_sync_disc();
    if (CD_cw(0x0A, NULL, NULL, 0) != 0) {
        return -1;
    }
    if (CD_cw(0x0C, NULL, NULL, 0) != 0) {
        return -1;
    }
    return -(CD_sync(0, NULL) != 2);
}

// cc: GCC 2.7.
static int CD_searchdir(int parent, char *name)
{
    int k = 0;
    do {
        if (dire[k].parentNum == 0)
            return -1;                          /* end of table */
        if (dire[k].parentNum == parent && strcmp(name, dire[k].name) == 0)
            return k + 1;
        k++;
    } while (k < 0x80);
    return -1;
}

// cc: GCC 2.7.
extern void CD_set_test_parmnum(int n) { ComAttr[0x79] = n; }

// cc: GCC 2.7.
extern int CD_sync(int mode, unsigned char *result)
{
    char **cmdNames;
    char **statusNames;
    volatile CD_intr *intr;
    volatile unsigned char *ready;
    int interrupt;
    unsigned char restore;
    unsigned char sync;

    ALARM.deadline = VSync(-1) + 0x3c0;
    cmdNames = CD_comstr;
    statusNames = CD_intstr;
    intr  = &Intr;
    ready = &intr->ready;
    ALARM.counter = 0;
    ALARM.name = 0;

    for (;;) {
        int alarm;
        if (ALARM.deadline < VSync(-1) || _spin_bump() > 0x3c0000) {
            /* MATCH (w53-a9): see CD_datasync -- the "ready" string as a named
             * local + the "sync" INDEX BYTE as a named local reproduce the
             * oracle's arg-block schedule (late CD_com lbu, sync string load
             * last). */
            int syncIdx;
            char *readyName;
            puts("CD timeout: ");
            syncIdx   = intr->sync;
            readyName = statusNames[intr->ready];
            printf("%s:(%s) Sync=%s, Ready=%s\n", ALARM.name,
                   cmdNames[CD_com], statusNames[syncIdx], readyName);
            CD_flush();
            alarm = -1;
        } else {
            alarm = 0;
        }
        if (alarm != 0)
            return -1;

        if (CheckCallback()) {
            restore = CDREG0 & 3;
            for (;;) {
                interrupt = CD_get_intr();
                if (interrupt == 0)
                    break;
                if ((interrupt & 4) && CD_cbready != 0)
                    ((CdlCB)CD_cbready)(*ready, D_801489A4);
                if ((interrupt & 2) && CD_cbsync != 0)
                    ((CdlCB)CD_cbsync)(intr->sync, D_8014899C);
            }
            CDREG0 = restore;
        }

        {
            /* MATCH (w52-a1): the oracle masks the just-`lbu`'d sync byte with an
             * otherwise-redundant `andi a2,v0,255`.  gcc range-proves an `lbu` result
             * to 0..255 and folds any `& 0xff` away, so the mask only survives behind
             * a zero-insn opacity fence (catalog w47 §A; the byte-exact Rage Racer
             * decomp carries the identical `asm("" : "=r"(x) : "0"(x))` at this site). */
            /* MATCH (W60-A4, 22 -> 8): retail keeps the MASKED byte (`andi a2,v0,255`)
             * live across the whole tail -- both `== 2` / `== 5` tests AND the return
             * value come out of $a2 -- while the raw `lbu` result dies immediately.
             * Ours returned the RAW byte (cse substitutes it for the mask result: an
             * `lbu` is already zero-extended, so the two are provably equal) which
             * pinned the raw pseudo to the exit and pushed the _memcpy8 sentinel off
             * $a3.  A zero-insn IDENTITY FENCE on the masked value makes it cse-opaque,
             * so the mask survives as its own pseudo and takes $a2 with the sentinel
             * falling back to $a3 -- the oracle's whole tail band. */
            int syncv;
            sync = intr->sync;
            syncv = sync;
            if (syncv == 2 || syncv == 5) {
                intr->sync = 2;
                _memcpy8(result, D_8014899C);
                return syncv;
            }
        }
        if (mode != 0)
            return 0;
    }
}

// cc: GCC 2.7.
extern int CD_vol(unsigned char *vol)
{
    CDREG0 = 2;
    CDREG2 = vol[0];
    CDREG3 = vol[1];
    CDREG0 = 3;
    CDREG1 = vol[2];
    CDREG2 = vol[3];
    CDREG3 = 0x20;
    return 0;
}

// cc: maspsx
int CdControlF_Impl(int command, void *parameters) {
    int retries;
    void *parameter;
    int one;
    int command_word;
    int command_byte;
    CdlCB saved_callback;
    u32 *command_flags;
    int status;
    int exhausted;
    u32 *flag_table;

    saved_callback = g_CdSyncCallback;
    retries = command;
    parameter = parameters;
    command_word = retries;
    retries = 3;
    one = 1;
    command_byte = command_word & 0xFF;
    flag_table = g_CdCommandHasParam;
    command_flags = &flag_table[command_byte];
    status = 0;
    exhausted = -1;

    do {
        g_CdSyncCallback = 0;
        if (command_byte != one && (*(u8 *)&g_CdStatus & 0x10) != 0) {
            CD_cw(1, 0, 0, 0);
        }
        if (parameter != 0 && command_flags[0] != 0 &&
            CD_cw(2, parameter, 0, 0) != 0) {
            continue;
        }
        g_CdSyncCallback = saved_callback;
        if (CD_cw(command_word & 0xFF, parameter, 0, 1) == 0) {
            goto done;
        }
    } while (--retries != exhausted);

    g_CdSyncCallback = saved_callback;
    status = -1;
done:
    return status + 1;
}

// cc: maspsx
int CdControl_Impl(int cmd, void *param, u8 *extra) {
    register int tries;
    register void *param_reg;
    register u8 *extra_reg;
    register int cmd_reg;
    register int cmd_byte;
    register CdlCB saved asm("$21");
    register u32 *slot;
    register int ret asm("$23");
    register int minus_one;
    register int one asm("$8");
    register u32 *table;

    param_reg = param;
    extra_reg = extra;
    tries = cmd;
    cmd_reg = tries;
    tries = 3;
    cmd_byte = cmd_reg & 0xFF;
    table = g_CdCommandHasParam;

    saved = g_CdSyncCallback;
    slot = &table[cmd_byte];
    ret = 0;

    minus_one = -1;

    do {
        g_CdSyncCallback = 0;
        one = 1;
        if (cmd_byte != one && (*(u8 *)&g_CdStatus & 0x10) != 0) {
            register int command = 1;
            register void *payload;
            register u8 *result;

            payload = 0;
            result = 0;
            CD_cw(command, payload, result, 0);
        }
        if (param_reg != 0 && slot[0] != 0) {
            if (CD_cw(2, param_reg, extra_reg, 0) != 0) {
                continue;
            }
        }
        g_CdSyncCallback = saved;
        if (CD_cw(cmd_reg & 0xFF, param_reg, extra_reg, 0) != 0) {
            continue;
        }
        return ret + 1;

    } while (--tries != minus_one);
    g_CdSyncCallback = saved;
    ret = -1;
    asm volatile("" : "=r"(ret) : "0"(ret));
    return ret + 1;
}

// cc: unknown
void CdDefaultReadCallback(void) {
    DeliverEvent(0xF0000003, 0x40);
}

// cc: unknown
void CdDefaultReadyCallback(void) {
    DeliverEvent(0xF0000003, 0x40);
}

// cc: unknown
void CdDefaultSyncCallback(void) {
    DeliverEvent(0xF0000003, 0x20);
}

// cc: GCC 2.7.
int CdDiskReady(int mode)
{
    u_char result[8];
    int ok;
    (void)mode;

    CdControlB(1, 0, result);
    if ((result[0] & 0x10) != 0)
        return 16;
    ok = CdControlB(0x13, 0, result);
    if (result[0] != 2 || ok == 0)
        return 5;
    return 2;
}

// cc: unknown
void CdDispatchInterrupts(void) {
    u_char *statusByte;
    long status;
    long saved;

    saved = *g_CdReg0 % 4;
    statusByte = &g_CdSyncStatus.ready;

    while ((status = CdReadInterruptStatus()) != 0) {
        if ((status & 4) != 0) {
            if (g_CdReadyCallback != 0) {
                g_CdReadyCallback(*statusByte, g_CdReadyResult);
            }
        }

        if ((status & 2) != 0) {
            CdCallback doneCallback;
            u_char *resultByte;

            doneCallback = g_CdSyncCallback;
            if (doneCallback != 0) {
                resultByte = &g_CdSyncStatus;
                asm volatile("" : "=r"(resultByte) : "0"(resultByte));
                doneCallback(*resultByte, g_CdSyncResult);
            }
        }
    }

    *g_CdReg0 = saved;
}

// cc: GCC 2.7.
int CdGetDiskType(void)
{
    CdlLOC loc;
    u_char result[8];
    u_char sector[2048];
    int ready = 0;
    int tries;

    CdControl(1, 0, result);
    if ((result[0] & 0x10) != 0)
        return 16;

    CdIntToPos(16, &loc);
    for (tries = 0; tries != 10; ++tries) {
        CdControl(0x1b, (u_char *)&loc, 0);
        ready = CdReady(0, result);
        if (ready == 1)
            break;
    }

    if (ready != 1) {
        if ((result[0] & 0x10) != 0)
            return 16;
        if ((result[0] & 1) != 0 && (result[1] & 0x40) != 0)
            return 1;
        return (result[0] & 2) != 0;
    }

    CdControl(9, 0, 0);
    CdGetSector(sector, 512);
    return strncmp((char *)sector + 1, "CD001", 5) == 0 ? 2 : 1;
}

// cc: MASPSX
int CdInitAttempt() {
    int r;
    if (CD_init() == 0) { r = CD_initvol() == 0; } else r = 0;
    return r;
}

// cc: unknown
void CdMixDataSync(void) {
    CD_datasync();
}

// cc: unknown
long CdPosToInt_Local(CdlLOC *loc) {
    u_char sector = loc->sector;
    u_char second = loc->second;
    u_char minute = loc->minute;

#define DECODE_BCD(x) (((x) >> 4) * 10 + ((x) & 0xF))
    return (DECODE_BCD(minute) * 60 + DECODE_BCD(second)) * 75 +
           DECODE_BCD(sector) - 150;
#undef DECODE_BCD
}

// cc: unknown
void CdReadDataReadyCallback(u_char intr, long result) {
    volatile long *p;
    long dv;
    long buf[4];

    if (intr == 1) {
        p = &g_CdReadRemaining;
        if (*p > 0) {
            if (g_CdReadSectorWords == 0x200) {
                CdGetSector2(buf, 3);
                if (CdPosToInt_Local(buf) != g_CdReadExpectedSector) {
                    puts(&g_MsgCdReadSectorError);
                    *p = -1;
                }
            }
            p = &g_CdReadPtr;
            dv = *p;
            CdGetSector2((void *)dv, g_CdReadSectorWords);
            *p = (g_CdReadSectorWords * 4) + *p;
            g_CdReadRemaining = g_CdReadRemaining - 1;
            g_CdReadRemaining;
            g_CdReadExpectedSector = g_CdReadExpectedSector + 1;
            g_CdReadExpectedSector;
        }
    } else {
        volatile long *q = &g_CdReadRemaining;
        *q = -1;
    }

    {
        volatile long *r = &g_CdReadLastVSync;
        *r = VSync(-1);
    }

    if (g_CdReadRemaining < 0) {
        CdReadRetry(1);
    }

    if (VSync(-1) > g_CdReadStartVSync + 0x4B0) {
        g_CdReadRemaining = -1;
    }

    if (g_CdReadRemaining == 0 || VSync(-1) > g_CdReadStartVSync + 0x4B0) {
        CdSyncCallback(g_CdReadSavedSyncCallback);
        CdReadyCallback(g_CdReadSavedReadyCallback);
        CdControl(9, 0, 0);
        if (g_CdReadCallback != 0) {
            g_CdReadCallback((g_CdReadRemaining == 0) ? 2 : 5, result);
        }
    }
}

// cc: unknown
long CdReadInterruptStatus(void) {
    volatile u_char mode;
    volatile u_char buf[8];
    long i;
    long flag;
    long v;
    volatile u_char *p;
    volatile u_char *q;

    *g_CdReg0 = 1;
    p = g_CdReg3;
    mode = *p % 8;
    if (mode == 0) {
        return 0;
    }
    flag = 0;
    while (mode != (*p % 8)) {
        mode = *p % 8;
    }
    i = 0;
    q = buf;
    for (; i < 8; i++) {
        if (!(*g_CdReg0 & 0x20)) {
            break;
        }
        *q++ = *g_CdReg1;
    }
    if (i < 8) {
        volatile u_char *r;
        r = (volatile u_char *)(i + (long)buf);
        do {
            *r++ = 0;
        } while ((long)r < (long)&buf[8]);
    }

    *g_CdReg0 = 1;
    *g_CdReg3 = 7;
    *g_CdReg2 = 7;

    if (!(mode == 3 && g_CdCommandAckHasStatus[g_CdLastCommand] == 0)) {
        if (!(CD_STATUS_WORD & 0x10) && (buf[0] & 0x10)) {
            g_CdShellOpenCount++;
        }
        v = buf[0];
        flag = v & 0x1d;
        CD_STATUS_WORD = v;
        CD_ERROR_WORD = buf[1];
    }

    if (mode == 5) {
        puts(&g_MsgCdDiskError);
        if (g_CdDebugLevel > 0) {
            printf(&g_MsgCdErrorCommandCode, g_CdCommandNames[g_CdLastCommand], CD_STATUS_WORD, CD_ERROR_WORD);
        }
    }

    switch (mode) {
    case 3:
        if (flag) {
            volatile u_char *sp = &g_CdSyncStatus.sync;
            *sp = 5;
            copy8(g_CdSyncResult, (u_char *)buf);
            return 2;
        }
        if (g_CdCommandHasComplete[g_CdLastCommand] != 0) {
            volatile u_char *sp = &g_CdSyncStatus.sync;
            *sp = 3;
            copy8(g_CdSyncResult, (u_char *)buf);
            return 1;
        }
        {
            volatile u_char *sp = &g_CdSyncStatus.sync;
            *sp = 2;
        }
        copy8(g_CdSyncResult, (u_char *)buf);
        return 2;
    case 2:
        g_CdSyncStatus.sync = flag ? 5 : 2;
        copy8(g_CdSyncResult, (u_char *)buf);
        return 2;
    case 1:
        if (flag) {
            if (i == 1) {
                flag = 0;
            }
        }
        g_CdSyncStatus.ready = flag ? 5 : 1;
        copy8(g_CdReadyResult, (u_char *)buf);
        *g_CdReg0 = 0;
        *g_CdReg3 = 0;
        return 4;
    case 4: {
        volatile u_char *sp = &g_CdSyncStatus.ready;
        g_CdDataEndStatus = 4;
        *sp = g_CdDataEndStatus;
        copy8(g_CdDataEndResult, (u_char *)buf);
        copy8(g_CdReadyResult, (u_char *)buf);
        return 4;
    }
    case 5: {
        volatile u_char *sp = &g_CdSyncStatus.sync;
        g_CdSyncStatus.ready = 5;
        *sp = g_CdSyncStatus.ready;
        copy8(g_CdSyncResult, (u_char *)buf);
        copy8(g_CdReadyResult, (u_char *)buf);
        return 6;
    }
    default:
        puts(&g_MsgCdUnknownIntr);
        printf(&g_MsgCdUnknownIntrCode, mode);
        break;
    }
    return 0;
}

// cc: unknown
long CdReadRetry(long mode) {
    u_char buf[8];
    long t;

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0) {
            puts(&g_MsgCdReadShellOpen);
        }
        CdControlF(1, 0);
        {
            volatile long *q = &g_CdReadStartVSync;
            *q = VSync(-1);
        }
        g_CdReadRemaining = -1;
        return g_CdReadRemaining;
    }
    if (mode != 0) {
        puts(&g_MsgCdReadRetry);
        CdControl(9, 0, 0);
        if (CdControl(2, CdLastPos(), 0) == 0) {
            long value = -1;
            volatile long *q = &g_CdReadRemaining;

            *q = value;
            return *q;
        }
    }
    CdFlush();
    {
        volatile long *q = &g_CdReadMode;
        t = *q;
    }
    buf[0] = t;
    if (((u8)t) != CdMode() || mode != 0) {
        if (CdControl(0xE, (long)buf, 0) == 0) {
            g_CdReadRemaining = -1;
            return g_CdReadRemaining;
        }
    }
    {
        volatile long *q = &g_CdReadExpectedSector;
        *q = CdPosToInt_Local((void *)CdLastPos());
    }
    CdReadyCallback((long)CdReadDataReadyCallback);
    g_CdReadPtr = g_CdReadBuffer;
    CdControlF(6, 0);
    g_CdReadRemaining = g_CdReadSectorCount;
    g_CdReadLastVSync = VSync(-1);
    return g_CdReadRemaining;
}

// cc: unknown
long CdResetState(void) {
    puts(g_MsgCdInit);
    printf(g_MsgCdInitAddr, g_CdDebugInfo);

    g_CdLastCommand = 0;
    g_CdModeByte = 0;
    g_CdReadyCallback = 0;
    g_CdSyncCallback = 0;
    CD_ERROR_WORD = 0;
    CD_STATUS_WORD = 0;
    KernelCallbackSlot3();
    KernelCallbackSlot2(2, CdDispatchInterrupts);

    *g_CdReg0 = 1;
    while ((*g_CdReg3 % 8) != 0) {
        *g_CdReg0 = 1;
        *g_CdReg3 = 7;
        *g_CdReg2 = 7;
    }

    g_CdSyncStatus.ready = g_CdSyncStatus.command = 0;
    g_CdSyncStatus.sync = 2;
    *g_CdReg0 = 0;
    *g_CdReg3 = 0;
    *g_ComDelayReg = 0x1325;

    CD_cw(1, 0, 0, 0);
    if ((CD_STATUS_WORD & 0x10) != 0) {
        CD_cw(1, 0, 0, 0);
    }

    if (CD_cw(0xA, 0, 0, 0) != 0) {
        return -1;
    }
    if (CD_cw(0xC, 0, 0, 0) != 0) {
        return -1;
    }
    if (CD_sync(0, 0) != 2) {
        return -1;
    }
    return 0;
}

// cc: unknown
void CdSetSectorParam(long words) {
    g_CdTestParamCount = words;
}

// cc: MASPSX
int DS_cachefile(int dir) {
    int sp18;
    unsigned char *p;
    int i;

    if (dir == DS_cachedDir) {
        return 1;
    }
    if (cd_read(1, DS_pathTable[dir].a, CdIsoSectorBuf) != 1) {
        if (CD_debug > 0) {
            DebugPrintStub(CdCacheFileDirNotFoundMsg);
            return -1;
        }
        return -1;
    }
    p = CdIsoSectorBuf;
    if (CD_debug >= 2) {
        DebugPrintStub(CdCacheFileSearchMsg);
    }
    i = 0;
    while (p < CdIsoSectorBuf + 0x800) {
        if (p[0] == 0) {
            break;
        }
        *(U4 *)&sp18 = ((U4 *)(p + 2))[0];
        CdIntToPos(sp18, DsDirFileCache[i].pos);
        *(U4 *)&DsDirFileCache[i].size = ((U4 *)(p + 2))[2];
        switch (i) {
        case 0:
            __builtin_memcpy(DsDirFileCache[0].name, &D_80011CE0, 2);
            break;
        case 1:
            __builtin_memcpy(DsDirFileCache[1].name, &D_80011CE4, 3);
            break;
        default:
            PsyqMemcpy(DsDirFileCache[i].name, p + 0x21, p[0x20]);
            DsDirFileCache[i].name[p[0x20]] = 0;
            break;
        }
        if (CD_debug >= 2) {
            DebugPrintStub(
                CdFileEntryFmt,
                DsDirFileCache[i].pos[0],
                DsDirFileCache[i].pos[1],
                DsDirFileCache[i].pos[2],
                DsDirFileCache[i].size,
                DsDirFileCache[i].name
            );
        }
        p += p[0];
        i++;
        if (i >= 0x40) {
            break;
        }
    }
    DS_cachedDir = dir;
    if (i < 0x40) {
        DsDirFileCache[i].name[0] = 0;
    }
    if (CD_debug >= 2) {
        DebugPrintStub(StrCdCacheFileCountFmt, i);
    }
    return 1;
}

// cc: MASPSX
int DS_newmedia(void) {
    int sp18;
    unsigned char *p;
    int i;
    unsigned char *p8c;
    int pad;
    int dummy;

    if (cd_read(1, 0x10, CdIsoSectorBuf) != 1) {
        if (CD_debug > 0) {
            DebugPrintStub(CdNewMediaReadErrorStr);
        }
        return 0;
    }
    if (PsyqStrncmp(CdIsoSectorBuf + 1, StrCd001, 5) != 0) {
        if (CD_debug > 0) {
            DebugPrintStub(CdNewMediaFormatErrorMsg);
        }
        return 0;
    }
    p8c = CdIsoSectorBuf;
    /* ASM_BARRIER: prevent cse2 from folding s0+0x8C back to symbol+0x8C */
    __asm__ volatile("" : "=r"(p8c) : "0"(p8c));
    *(U4 *)&sp18 = ((U4 *)p8c)[0x8C / 4];
    if (cd_read(1, sp18, p8c) != 1) {
        if (CD_debug > 0) {
            DebugPrintStub(StrCdNewmediaReadError, sp18);
        }
        return 0;
    }
    p = p8c;
    if (CD_debug >= 2) {
        DebugPrintStub(D_80011C4C);
    }
    i = 0;
    while (p < p8c + 0x800) {
        if (p[0] == 0) {
            break;
        }
        *(U4 *)&CD_pathtbl[i].c = ((U4 *)(p + 2))[0];
        CD_pathtbl[i].b = p[6];
        CD_pathtbl[i].a = i + 1;
        PsyqMemcpy(CD_pathtbl[i].name, p + 8, p[0]);
        dummy = (p < p8c + 0x800);
        CD_pathtbl[i].name[p[0]] = 0;
        pad = (p[0] & 1) + 8;
        p += p[0] + pad;
        if (CD_debug >= 2) {
            DebugPrintStub(
                CdFileInfoFmt,
                CD_pathtbl[i].c,
                CD_pathtbl[i].a,
                CD_pathtbl[i].b,
                CD_pathtbl[i].name
            );
        }
        i++;
        if (i >= 0x80) {
            break;
        }
    }
    if (i < 0x80) {
        CD_pathtbl[i].b = 0;
    }
    DS_cachedDir = 0;
    if (CD_debug >= 2) {
        DebugPrintStub(StrCdNewMediaDirCountFmt, i);
    }
    return 1;
}

// cc: unknown
long DS_searchdir(long type, u_char *name) {
    long i = 0;
    u_char *entryName = (u_char *)g_CdDirEntryName;
    long offset = 0;
    long entryType;

    while (i < 0x80) {
        entryType = *(long *)((u_char *)g_CdPathEntryParentDir + offset);
        if (entryType != 0) {
            if (entryType == type && strcmp((u8 *)name, (u8 *)entryName) == 0) {
                return i + 1;
            }

            entryName += sizeof(CdSearchDirEntry);
            i++;
            offset += sizeof(CdSearchDirEntry);
        } else {
            return -1;
        }
    }

    return -1;
}

// cc: maspsx
static inline int ENCODE_BCD(int value) {
    return ((value / 10) << 4) + (value % 10);
}

// cc: GCC 2.7.
extern void StCdInterrupt(void)
{
    /* MATCH (P430, 2026-08-31): 27 -> PASS (583/583), superseding the
     * historical basin notes below.  SotN's symbol-bearing C_011 copy proves
     * that this member's cached slot is a file-static pointer to volatile
     * u16 data.  Restoring that qualifier changed the allocation/scheduling
     * basin from 27 to 8 diffs.  Reading only the first ID halfword through
     * an ordinary single-read view removed cc1's redundant zero-extension;
     * assigning the volatile frame halfword directly restored retail's one
     * `andi 0xffff`.  The former zero-instruction asm fence and explicit mask
     * are therefore unnecessary and have been removed. */
    /* W64-A6 re-gate: 27 @576/583 (w63's landed void barrier holds).  TWO axes re-run
     * in the NEW basin per 04Z and both CLOSED:
     *  (a) A SECOND void barrier: tools/fencesweep.py over all 116 statement positions
     *      in this body finds NOTHING under 27 -- the best non-baseline results are 28
     *      (5 positions) and 29 (7 positions), everything else 27 or worse.  (The same
     *      sweep is what found the 36 -> 27 barrier, so its emptiness is a real negative.)
     *  (b) COMPILER LADDER: 2.6.0 66 / 2.6.3 66 / 2.7.2 27 (wired) / 2.7.2-970404 756 /
     *      2.8.0 756 / 2.8.1 756.  The wired 272 lane is decisively optimal.
     * The residual is still the w52-a2 cluster list; the ring-mechanics twins the W64
     * corpus sweep looked for do not exist (see the file header note). */
    volatile short hdr[4];   /* status/sub-header scratch (sp+0x20); stages result[0..1] at [1]/[2] */
    int     loc[2];          /* CdlLOC sub-header staging (sp+0x28) -> copied into the ring slot     */
    u_char  result[8];       /* CdReady result buffer (sp+0x30)                                      */
    u_char *p;
    int     t0;
    unsigned i;
    volatile int *dly_;      /* W71-A9: CDROM_DELAY reg ptr, loaded BEFORE the slot copy */

    if (StFinalSector == 1)
        return;

    /* RGB24: never disturb an in-flight MDECout DMA -- retry next interrupt. */
    if (StRgb24 != 0 && (*_d1_chcr & 0x1000000)) {
        StCdIntrFlag = 1;
        if (StEmu_Addr != 0)
            StEmu_Idx++;
        debug_cause = 1;
        return;
    }

    if (CdReady(1, result) == 5)                    /* CdlDiskError */
        return;
    hdr[1] = result[0];
    hdr[2] = result[1];
    if (hdr[1] & 4) {                               /* error flag in status */
        debug_cause = 3;
        return;
    }

    _st_slot = (u_short *)(StRingAddr + (StRingIdx1 << 5));
    if (_st_slot[0] != 0) {                         /* target slot not yet consumed -> overflow */
        if (StEmu_Addr != 0)
            StEmu_Idx++;
        debug_cause = 4;
        return;
    }

    /* ---- pull the sector sub-header off the drive ------------------------------------------- */
    *_cd_idx  = 0;
    *_cd_reg3 = 0;
    *_cd_idx  = 0;
    *_cd_reg3 = 0x80;
    *_cdrom_delay = 0x20943;
    *_com_delay   = 0x1323;
    /* MATCH (W71-A9, 27 -> 24): the sub-header counter is zeroed BEFORE the StMode guard.
     * Retail fills the guard `bnez`'s DELAY SLOT with `addu $a0,$zero,$zero` (i = 0), so
     * that zeroing is UNCONDITIONAL (methodology 3.1) -- writing it inside the guarded
     * block leaves it behind `p = &loc[0]` in the fall-through thread, reorg's simple
     * backward scan finds nothing eligible and the slot stays a `nop` (cluster (A) of the
     * w52-a2 residual list).  Measured: here 24 · `i = 0;` as the first statement INSIDE
     * the block 25 · `p` assigned inside the loop 24 (inert on top) · hoisting `p` above
     * the guard as well 77 (the &loc[0] address must NOT leave the guarded block). */
    i = 0;
    if (StMode == 0) {
        p = (u_char *)&loc[0];                      /* &hdr[4] == loc -> 4 raw sub-header bytes */
        for (; i < 4; i++) p[i] = *_cd_reg2;        /* MATCH: INDEX form (oracle `addu v1,a1,a0`) */
        for (i = 0; i < 8; i++) (void)*_cd_reg2;    /* drain */
    }

    /* ---- deposit the raw sector into the slot (emulated copy or CD DMA) ---------------------- */
    t0 = 0x11000000;
    if (StEmu_Addr != 0) {
        _st_copy_words((int *)_st_slot, (int *)(StEmu_Addr + (StEmu_Idx << 11)), 8, 0);
    } else {
        _st_dma(3, (int)_st_slot, 0, 8, t0, 0, 0);
    }
    while (*_d3_chcr & 0x1000000)
        ;
    /* MATCH (W71-A9, 24 -> 7, cluster (B) of the w52-a2 list SOLVED): TWO cooperating
     * pieces -- neither works alone, which is why five waves of Pack4-only probes
     * (w52-a2 36->43, w61-a8 "reproduces the lwl/lwr EXACTLY but still scores 43",
     * W71 first pass 24->31) all read as a net loss:
     *   (1) the ALIGN-1 struct assignment reproduces retail's unaligned movstrsi
     *       (`lwl 43(sp)/lwr 40(sp)/nop/swl 31(v0)/swr 28(v0)`, +3 insns of the
     *       8-insn shortfall) -- the plain `*(int *)` store is 2 insns and no
     *       spelling of it can grow;
     *   (2) `_cdrom_delay` must be READ INTO A LOCAL BEFORE the copy.  Retail loads
     *       BOTH pointers up front (`lw v0,_st_slot; lw v1,_cdrom_delay`) and only
     *       then runs the copy, storing the delay constant AFTER it (`sw a0,0(v1)`);
     *       with the deref left inline, cc1 emits the delay pointer load AFTER the
     *       copy and the copy temp lands in the wrong register, which is exactly the
     *       "surrounding coloring costs more than it gains" the old receipts recorded.
     * Measured in this basin: minimal pair 7 · Pack4 alone 31 · the pointer local
     * alone (no Pack4) 28 · adding `d1_`/`slot_` locals for the constant and the slot
     * base 7 (inert, so they are NOT part of the lever) · `char b[3]; char c;` as the
     * pack struct 31 (the trailing named byte re-aligns it to 4).  The old
     * "NEXT DIAL: get the constant materialized first" reading was wrong -- the
     * constant is free, the POINTER LOAD is the dial. */
    dly_ = _cdrom_delay;
    *(Pack4_ *)((char *)_st_slot + 0x1C) = *(Pack4_ *)&loc[0];  /* sub-header word -> slot+0x1C */
    *dly_ = 0x20843;
    *_com_delay   = 0x1325;

    /* ---- start-frame gating ----------------------------------------------------------------- */
    if (StSTART_FLAG == 1 && StStartFrame != 0) {
        if (StStartFrame == _st_slot[4]) {
            StSTART_FLAG = 0;                       /* reached the requested start frame */
        } else {
            _st_slot[0] = 0;                        /* skip frames before it */
            if (StEmu_Addr != 0)
                StEmu_Idx++;
            return;
        }
    }

    /* ---- submode / channel filter ----------------------------------------------------------- */
    /* The owner is a pointer to volatile ring data.  Retail's ID test performs
     * one `lhu` without a second zero-extension; this single-read ordinary view
     * prevents old cc1 from redundantly appending `andi 0xffff`. */
    if (*(u_short *)_st_slot != 0x160 || ((_st_slot[1] >> 10) & 0x1F) != CChannel) {
        /* MATCH (W71-A9, 5 -> 0 -- CLUSTER (C) SOLVED, the function PASSES 583/583):
         * the emulated-stream arm and the real-drive arm are NOT merged in retail.
         * Oracle (StCdInterrupt.s @0x800F8200):
         *      beqz  StEmu_Addr, .L800F8220
         *      lui   at,%hi(StEmu_Idx)
         *      j     .L800F8224
         *       sw   zero,%lo(StEmu_Idx)(at)     <- StEmu_Idx = 0, in the j's slot
         *  .L800F8220:
         *      lhu   v0,0(a0)                    <- a DEAD read of _st_slot[0], on the
         *                                           StEmu_Addr == 0 EDGE ONLY
         *  .L800F8224:
         *      lui   v1,%hi(_st_slot); lw v1,...  <- _st_slot RE-LOADED for the store
         * i.e. the else arm really does read the slot's consumed-flag and throw the
         * value away.  Modelling it as a VOLATILE read inside an explicit `else`
         * reproduces all three residual insns at once: the read is undeletable, it
         * gives the else arm its own one-insn block (so the two arms stop
         * cross-jumping and the if arm keeps its own `j` + delay-slot store), and it
         * breaks the cached-base equivalence so the `_st_slot[0] = 0` store reloads
         * the pointer like retail.  It is also the honest semantics: `_st_slot[0]` is
         * cleared asynchronously by the ring consumer.
         * Measured: else-arm + volatile 0 (PASS) · the SAME read hoisted out of the
         * else, unconditional, 5 · non-volatile in the else arm 6 · read kept in BOTH
         * places 16 · a laundered `_st_slot` pointer local for the store 8 ·
         * `*(volatile u_short *)&_st_slot[0] = 0;` on the store instead 5. */
        if (StEmu_Addr != 0) { StEmu_Idx = 0; }
        else                 { (void)*(volatile u_short *)&_st_slot[0]; }
        /* W71-A9: the w63-a6 zero-insn VOID BARRIER that used to sit here (36 -> 27,
         * found by a whole-body fence-position sweep) is RETIRED -- it was papering
         * over exactly the un-merged else arm above, and with the real shape in place
         * it measures INERT (0 with and without).  Removed per floor-hygiene: a
         * matching device that no longer buys anything is scaffolding. */
        debug_cause = 5;
        _st_slot[0] = 0;
        return;
    }

    /* ---- sector-offset / frame-number sync check -------------------------------------------- */
    if (Stsector_offset != _st_slot[2] ||
        (Stframe_no != 0 && Stframe_no != _st_slot[4])) {
        Stframe_no      = 0;
        Stsector_offset = 0;
        init_ring_status(StRingIdx2, (unsigned)(StRingIdx1 - StRingIdx2));
        StRingIdx1      = StRingIdx2;
        _st_slot[0]     = 0;
        if (StEmu_Addr != 0) StEmu_Idx++;
        debug_cause = 6;
        return;
    }

    /* ---- first sector of a new frame: range-check + ring-space bookkeeping ------------------- */
    if (_st_slot[2] == 0) {
        Stsector_offset = 0;
        /* With the source-accurate volatile pointee, old cc1 retains retail's
         * single `andi 0xffff` naturally; an explicit mask duplicated it. */
        Stframe_no = _st_slot[4];

        if (StEndFrame != 0 && (unsigned)Stframe_no >= (unsigned)StEndFrame) {  /* past the end frame */
            Stframe_no      = 0;
            Stsector_offset = 0;
            init_ring_status(StRingIdx2, (unsigned)(StRingIdx1 - StRingIdx2));
            StRingIdx1      = StRingIdx2;
            _st_slot[0]     = 0;
            StSTART_FLAG    = 1;
            if (StFunc2 != 0) ((void (*)())StFunc2)();
            if (StEmu_Addr != 0) StEmu_Idx++;
            debug_cause = 7;
            return;
        }

        if ((unsigned)(StRingSize - StRingIdx1 - 1) < (unsigned)_st_slot[3]) {  /* frame won't fit */
            if (StEndFrame == 0) {                  /* endless stream -> wait/wrap */
                _st_slot[0]  = 1;
                StSTART_FLAG = 1;
                if (StFunc2 != 0) ((void (*)())StFunc2)();
                if (StEmu_Addr != 0) StEmu_Idx++;
                debug_cause = 8;
                return;
            }
            /* bounded stream: rewind to slot 0 if it is free, else stall */
            if (*(short *)StRingAddr != 0) {
                _st_slot[0] = 0;
                if (StEmu_Addr != 0) StEmu_Idx++;
                debug_cause = 9;
                return;
            }
            _st_slot[0] = 1;
            {
                int *dst = (int *)StRingAddr;   /* MATCH: dst declared FIRST -- retail's first-
                                                 * loaded global ($a1) is the DESTINATION */
                int *src = (int *)_st_slot;
                StRingIdx1 = 0;
                for (i = 0; i < 8; i++) *dst++ = *src++;   /* copy header down to slot 0 */
                _st_slot = (u_short *)StRingAddr;
            }
        }
        StRingIdx2 = StRingIdx1;
    }

    /* ---- dispatch the sector body into the ring's frame area -------------------------------- */
    debug_cause = 0xA;
    Stsector_offset = (short)(Stsector_offset + 1);
    StRingBase = StRingAddr + (StRingSize << 5) + ((StRingIdx1 * 0x3F) << 5);

    if (StRgb24 != 0) {
        t0 = 0x11000000;
        *_cdrom_delay = 0x20943;
        *_com_delay   = 0x1323;
    } else {
        *_cdrom_delay = 0x21020843;
        t0 = 0x11400100;
    }

    if ((int)_st_slot[3] - 1 == (int)_st_slot[2]) {     /* last sector of the frame */
        StFinalSector = 1;
        if (StEmu_Addr != 0) {
            _st_copy_words((int *)StRingBase, (int *)(StEmu_Addr + (StEmu_Idx << 11) + 0x20), 0x1F8, 1);
            StEmu_Idx++;
        } else {
            _st_dma(3, StRingBase, 0, 0x1F8, t0, 1, 0);
        }
        Stsector_offset = 0;
        Stframe_no      = 0;
        CChannel        = StCHANNEL;
    } else {
        if (StEmu_Addr != 0) {
            _st_copy_words((int *)StRingBase, (int *)(StEmu_Addr + (StEmu_Idx << 11) + 0x20), 0x1F8, 0);
            StEmu_Idx++;
        } else {
            _st_dma(3, StRingBase, 0, 0x1F8, t0, 0, 0);
        }
    }

    *_com_delay = 0x1325;
    _st_slot[0] = 3;                                /* mark the slot "DMA in flight" */
    StRingIdx1++;
    if (StEmu_Addr != 0 && StFinalSector != 0)
        data_ready_callback();
}

// cc: cc1-psx-26
static inline void StCdInterrupt2(u_char intr, u_char* result) {
    StCdInterrupt();
}

// cc: GCC 2.7.
extern void StClearRing(void)
{
    StRingIdx3    = 0;
    StRingIdx2    = 0;
    StRingIdx1    = 0;
    StFinalSector = 0;
    init_ring_status(0, (unsigned)StRingSize);
    StCdIntrFlag    = 0;
    Stsector_offset = 0;
    Stframe_no      = 0;
}

// cc: GCC 2.7.
extern u_long StFreeRing(u_long *base)
{
    int slot;
    int i;
    short nsectors;
    u_short *frame;
    u_short *sector;

    slot = (base - (u_long *)(StRingAddr + (StRingSize << 5))) / 504;
    frame = (u_short *)(StRingAddr + (slot << 5));
    nsectors = frame[3];
    if (*(short *)frame != 4)
        return 1;
    i = 0;
    if (nsectors > 0) do {
        sector = (u_short *)(StRingAddr + ((i + slot) << 5));
        i++;
        *sector = 0;
    } while (i < nsectors);
    StRingIdx3 = i + slot;
    return 0;
}

// cc: GCC 2.7.
extern int StGetBackloc(CdlLOC *loc)
{
    if (StMode != 0)
        return -1;
    CdIntToPos(CdPosToInt(&fp_2) + 1, loc);
    return D_801489D4;
}

// cc: GCC 2.7.
extern u_long StGetNext(u_long **addr, u_long **header)
{
    u_short *slot = (u_short *)(StRingAddr + (StRingIdx3 << 5));

    if (slot[0] == 1) {
        StRingIdx3 = 0;
        if (StEndFrame != 0)
            slot[0] = 0;
        slot = (u_short *)(StRingAddr + (StRingIdx3 << 5));
    }
    /* DMA owns the ring status asynchronously.  This zero-insn compiler
     * memory barrier expresses that boundary and prevents reusing the entry
     * load made before the wrap path. */
    __asm__("" : : : "memory");
    {
        u_long r = 1;
        if (slot[0] != 2)
            return r;
    }
    slot[0] = 4;
    *addr = (u_long *)(StRingAddr + (StRingSize << 5) +
                       ((StRingIdx3 * 0x3F) << 5));
    *header = (u_long *)slot;
    return 0;
}

// cc: GCC 2.6.3
void StRingStatus(s16* free_sectors, s16* read_sectors) {
    s32 index = g_psyq_cd_stream_ring_sectors;
    StHEADER* record;
    *free_sectors = 0;
    *read_sectors = g_psyq_cd_stream_write_index - g_psyq_cd_stream_read_index;
    if (*read_sectors < 0) {
        for (index--; index >= 0; index--) {
            record = &g_psyq_cd_stream_ring[index];
            if (record->id == StREWIND)
                break;
        }
        index++;
        *read_sectors += index;
    }
    for (index--; index >= 0; index--) {
        record = &g_psyq_cd_stream_ring[index];
        if (record->id == StFREE) {
            (*free_sectors)++;
        }
    }
}

// cc: GCC 2.7.
extern void StSetMask(u_long mask, u_long start_frame, u_long end_frame)
{
    StSTART_FLAG = (int)mask;
    StStartFrame = (int)start_frame;
    StEndFrame = (int)end_frame;
}

// cc: GCC 2.7.
extern void StSetStream(u_long mode, u_long start_frame, u_long end_frame,
                        void (*func1)(), void (*func2)())
{
    StSetMask(1, start_frame, end_frame);
    StEmu_Addr      = 0;
    StFunc1         = (int)func1;
    StRgb24         = (int)(mode & 1);
    CChannel        = 0;
    StCHANNEL       = 0;
    Stsector_offset = 0;
    Stframe_no      = 0;
    StFunc2         = (int)func2;
}

// cc: GCC 2.7.
extern void StUnSetRing(void)
{
    EnterCriticalSection();
    if (DS_active == 1) {
        DsDataCallback(0);
        DsReadyCallback(0);
    } else {
        CdDataCallback(0);
        CdReadyCallback(0);
    }
    *_un_cd_idx = 0;
    *_un_cd_reg3 = 0;
    ExitCriticalSection();
}

// cc: GCC 2.7.
extern int _cd_event_init(void)
{
    if (CD_init() != 0)
        return 0;                 /* controller init failed */
    return (unsigned)CD_initvol() < 1u;  /* MATCH: sltiu (unsigned < 1) not slti */
}

// cc: GCC 2.7.
extern void _cd_event_read(int intr, int result)  { DeliverEvent(0xF0000003, 0x40); }

// cc: GCC 2.7.
extern void _cd_event_ready(int intr, int result) { DeliverEvent(0xF0000003, 0x40); }

// cc: GCC 2.7.
extern void _cd_event_sync(int intr, int result)  { DeliverEvent(0xF0000003, 0x20); }

// cc: GCC 2.7.
extern void _cd_intr_dispatch(void) { callback(); }

// cc: GCC 2.7.
static int _cmp(const char *a, const char *b)
{
    return (unsigned)strncmp(a, b, 0xC) < 1u;   /* MATCH: sltiu (unsigned < 1) not slti */
}

// cc: cc1-psx-26
static inline void _memcpy(void* _dst, void* _src, size_t _size) {
    char* pDst = (char*)_dst;
    char* pSrc = (char*)_src;

    if (pDst == NULL) {
        return;
    }

    while (_size--) {
        *pDst++ = *pSrc++;
    }
}

// cc: GCC 2.7.
static inline void _memcpy8(unsigned char *dst, unsigned char *src)
{
    unsigned char *d;
    unsigned char *s;
    int count;
    int end;

    d = dst;
    s = src;
    if (d == 0)
        return;
    count = 7;
    end = -1;
    do {
        *d++ = *s++;
    } while (--count != end);
}

// cc: GCC 2.7.
extern void _read_data_int(void)
{
    volatile int *e = (volatile int *)&_cdr;   /* $s0 : &_cdr (word-indexed) */
    __asm__("" : "=r"(e) : "0"(e));            /* MATCH: one `la`, not a split lui/addiu */

    e[2] += e[4] * 4;            /* w08 cursor += w10 sector bytes */
    e[5]--;                      /* w14 : one fewer remaining      */
    e[8]++;                      /* w20 : next expected sector     */
    if (e[5] != 0)
        return;

    CdReadyCallback(e[11]);      /* w2c */
    if (CD_read_dma_mode & 1)
        CdDataCallback((void (*)(void))e[12]); /* w30 */
    CdSyncCallback((CdlCB)_read_sync);
    CdControlF(9, 0);           /* CdlPause */
    {
        CdlCB cb = CD_cbread;   /* MATCH: load BEFORE the w24 store (see (2)) */
        /* CORRECTNESS (w48-a6): the oracle's `sw $v0,0x24($s0)` sits in the `beqz $v1`
         * DELAY SLOT, so `reading = 1` executes on BOTH paths -- it is NOT inside the
         * CD_cbread guard.  (Delay-slot placement is semantics, methodology 3.1.) */
        *(int *)&e[9] = 1;      /* w24; MATCH: non-volatile cast -- reorg refuses to
                                 * slot-fill a volatile MEM (3.25-3c). */
        if (cb != 0)
            cb(2, (u_char *)e[13]); /* w34 */
    }
}

// cc: GCC 2.7.
extern void _read_int(u_char intr, u_char *result)
{
    /* MATCH (W74-A14, 5 -> 1): the HEAD ANCHOR + W49 IDENTITY FENCE, the same device as the
     * tail anchor above and for the same reason (retail's one self-temping `la $v1,_cdr`
     * vs cc1's split `lui $v0,%hi; addiu $v1,$v0,%lo`; combine_regs cannot tie a GLOBAL
     * allocno's lo_sum, local-alloc.c:1946 requires reg_qty[sreg] == -2).  W71-A8 swept
     * exactly these forms and measured 16-19 (all worse than its 9) -- that sweep was run
     * BEFORE the tail anchor existed; from the post-tail basin the same forms are the win
     * (21E-1).  Measured here (scratchpad/W74_A14_rint_head.json, all gated):
     *   volatile-struct + fence 1 (kept) - `volatile char *` + fence 1 - `volatile int *`
     *   + fence 1 - volatile struct WITHOUT the fence 5 (inert) - a bare block wrap 5
     *   (inert control) - NON-volatile struct + fence 9 (the volatile qualifier is
     *   load-bearing: without it cse re-derives the field addresses).  */
    {
    volatile CdrEnv *h = &_cdr;                     /* $v1 : one `la` for the head region */
    __asm__("" : "=r"(h) : "0"(h));
    h->w34 = result;                                /* remember driver result for user cb */

    if ((intr & 0xFF) == 1) {                       /* CdlDataReady */
        if (h->w14 > 0) {                            /* still sectors to read */
            if (h->w10 == 0x200) {                   /* 2048-byte mode: verify the MSF header */
                /* MATCH: a 16-byte scratch (Rage Racer read_callbacks.c spells it
                 * `long buf[4];`), not a 4-byte CdlLOC -- the oracle reserves 16
                 * bytes at sp+0x10 for it (frame 0x30, first save at 0x20). */
                long hdr[4];
                if (CD_read_dma_mode & 1) {
                    CdDataCallback(0);
                    CdGetSector2(hdr, 3);
                    CdDataSync(0);
                    CdDataCallback((int)_read_data_int);
                } else {
                    CdGetSector(hdr, 3);
                }
                {   /* MATCH: retail anchors this region on `&_cdr.w20` ($s0, offset 0) and
                     * derives `&_cdr` from it as `addiu $v1,$s0,-32` for the w14 store. */
                    volatile int *exp = &_cdr.w20;
                    __asm__("" : "=r"(exp) : "0"(exp));
                    if (CdPosToInt((CdlLOC *)hdr) != *exp) {
                        volatile CdrEnv *e = (volatile CdrEnv *)(exp - 8);
                        puts("CdRead: sector error\n");
                        e->w14 = -1;
                    }
                }
            }
            /* copy the sector body.
             * MATCH (per-region field anchor, w47-a5 "Per-region %hi/%lo anchor";
             * the same device Rage Racer uses throughout read_callbacks.c): the
             * oracle materializes a FRESH `%hi/%lo(_cdr+8)` anchor for this block
             * and reaches w10 by +8 off it, then derives `&_cdr` as `anchor-8`
             * for the three read-modify-writes.  A plain `_cdr.field` recon
             * rematerializes `%hi/%lo(_cdr)` per access instead.
             *
             * MATCH (W74-A14, 1 -> PASS): retail leaves the `beqz` slot `nop`; ours had
             * reorg steal the DMA arm's leading `lui %hi(_cdr+8)` out of the fall-through
             * thread (fill_eager_delay_slots -> fill_slots_from_thread, gcc-2.8.1
             * reorg.c:3455).  A zero-insn VOID BARRIER as each arm's first statement stops
             * the thread scan (reorg.c stop_search_p returns 1 for any asm) and the slot
             * goes back to `nop`.  🔑 NEW LAW -- the barrier must be placed in BOTH ARMS:
             * one arm alone measures 3 (it blocks the steal but de-merges the two arms'
             * shared `cur` anchor prologue, which jump.c cross-jumped), both arms 0.
             * The barrier must also sit AFTER the C89 declaration, so `cur` is split
             * decl/assign.  Measured (scratchpad/W74_A14_rint_slot.json): void both arms 0
             * (kept) - void DMA arm only 3 - void before the `if` 1 (inert) - a NON-volatile
             * launder on the live `result` at the arm head / before the `if` / in both arms 1
             * (inert: reorg stops at it, but it is not a sched1 barrier, and here the steal
             * needs the sched1 fence too) - splitting the decl alone 1 (inert control). */
            if (CD_read_dma_mode & 1) {
                volatile int *cur;
                __asm__("" : : "i"(0));
                cur = (volatile int *)&_cdr.w08;
                __asm__("" : "=r"(cur) : "0"(cur));
                CdGetSector2((u_char *)cur[0], cur[2]); /* DMA: advance deferred to _read_data_int */
            } else {
                volatile int *cur;
                __asm__("" : : "i"(0));
                cur = (volatile int *)&_cdr.w08;
                __asm__("" : "=r"(cur) : "0"(cur));
                CdGetSector((u_char *)cur[0], cur[2]);
                {   /* the `&_cdr` view is derived AFTER the call so it lands in a
                     * CALLER-saved temp (oracle `addiu $a0,$s0,-8`); computing it
                     * before the call forces a second callee-saved register. */
                    /* W62-A6: the 3.25-3c non-volatile-store lever that landed on
                     * CdRead and _read_issue is FALSIFIED here even though retail
                     * carries `sw $v0,32($a0)` in a `j` slot: w20 25, w14 23, w08 34,
                     * w14+w20 22, all three 22 -- every one worse than 15.  The lever
                     * is strictly site-selective.  */
                    volatile CdrEnv *g = (volatile CdrEnv *)(cur - 2);
                    g->w08 = (u_char *)(cur[0] + cur[2] * 4);  /* cursor += sector bytes */
                    g->w14--;                                   /* one fewer remaining */
                    /* W71-A8: 12 -> 9.  The 3.25-3c NON-VOLATILE-CAST-ON-THE-STORE
                     * lever, RE-PRICED in the post-w24 basin (w62-a6 measured it at 25
                     * from the 15-diff basin -- falsifications are basin-relative).
                     * Retail carries this store in the arm's `j` delay slot; a volatile
                     * MEM is unreachable to reorg.  Still SITE-SELECTIVE in this basin:
                     * w14 18, w08 31, w14+w20 17 -- only w20 alone is the win. */
                    *(int *)&g->w20 = g->w20 + 1;               /* next expected sector */
                }
            }
        }
    } else {
        /* CORRECTNESS (w51-a3): the oracle sets `$v0 = -1` in the `bne $a0,$v0`
         * DELAY SLOT and this arm is `sw $v0,0x14($v1)` -- the value stored is
         * -1 (error), NOT 1.  The old recon stored 1, which made a non-DataReady
         * interrupt look like "one sector still to go" instead of tripping the
         * error path that re-issues the read.  (methodology 3.1: the delay slot
         * runs before the branch lands, so its constant belongs to BOTH arms.) */
        h->w14 = -1;                                 /* @80108A14 : non-DataReady intr */
    }
    }

    /* ---- common tail @80108A18 ---------------------------------------------------------------- */
    /* MATCH (W74-A14, 9 -> 5): the TAIL ANCHOR + W49 IDENTITY FENCE -- the exact device
     * `_read_data_int` uses, and the one w52-a2 measured at 60 and filed as FALSIFIED.
     * That verdict was taken from the 24-diff basin; two W71 landings later it is the
     * win (catalog 21E-1: RE-PRICE any documented-exhausted cluster after a sibling
     * cluster in the same fn changes basin).  WHY it is needed: retail reaches the whole
     * tail through ONE self-temping `la $s0,_cdr` (`lui $s0,%hi; addiu $s0,$s0,%lo`);
     * cc1's default -msplit-addresses puts the HIGH in its own short-lived pseudo
     * (`lui $v1,%hi; addiu $s0,$v1,%lo`) and local-alloc's combine_regs can NEVER tie the
     * two, because the tie is refused unless the SET reg is block-local with a single
     * death (local-alloc.c:1868/1877/1946, reg_qty[sreg] must be -2) and this base is a
     * GLOBAL allocno that crosses calls.  The identity fence turns the completed address
     * into ONE opaque pseudo, so the self-temp form is all that can be emitted.
     * Measured in this basin (scratchpad/W74_A14_rint_tail.json, all gated):
     *   volatile-struct + fence 5 (kept) - `volatile char *` + fence 5 - non-volatile
     *   struct + fence 12 - volatile struct WITHOUT the fence 14 - non-volatile struct
     *   without the fence 21 - a bare block wrap / pure re-spelling 9 (inert controls).
     * The extra block scope is required for C89 declaration placement and is codegen-inert
     * on its own (the `respell_wrapped` control also measures 9). */
    {
    volatile CdrEnv *t = &_cdr;                     /* $s0 : one `la` for the whole tail */
    __asm__("" : "=r"(t) : "0"(t));
    t->w18 = VSync(-1);
    if (t->w14 < 0)                                  /* error -> re-issue the read */
        _read_issue(1);
    if (VSync(-1) > t->w1c + 0x4B0)                  /* overall watchdog (1200 frames) */
        t->w14 = -1;
    if (t->w14 != 0 && !(VSync(-1) > t->w1c + 0x4B0))
        return;                                      /* still busy, not timed out -> wait */

    /* ---- read finished (or timed out) @80108A98 ---------------------------------------------- */
    CdReadyCallback(t->w2c);                         /* restore ready cb */
    if (CD_read_dma_mode & 1)
        CdDataCallback(t->w30);                      /* restore data cb */
    CdSyncCallback((CdlCB)_read_sync);              /* install completion sync handler */
    CdControlF(9, 0);                               /* CdlPause */
    {
        /* CORRECTNESS (W71-A8, the same w48-a6 class already fixed in _read_data_int
         * below): the oracle's `sw $v0,0x24($s0)` sits in the `beqz $v1` DELAY SLOT,
         * so `reading = 1` executes on BOTH paths -- it is NOT inside the CD_cbread
         * guard (methodology 3.1).  The old shape stored w24 only when a user
         * CdReadCallback was installed, so a callback-less read never cleared the
         * flag path CdReadSync polls.  MATCH: load the callback BEFORE the store
         * (the store's fence/alias would otherwise sink the load) and write w24
         * through a NON-VOLATILE lvalue cast so reorg may slot-fill it (3.25-3c). */
        CdlCB cb = CD_cbread;
        *(int *)&t->w24 = 1;
        if (cb != 0)
            cb(t->w14 == 0 ? 2 : 5, result);
    }
    }
}

// cc: GCC 2.7.
extern int _read_issue(int retry)
{
    /* W62-A6: 22 -> 15.  TWO OPPOSITE delay-slot devices, both from the same law
     * (3.25 3c: gcc's reorg will not move a VOLATILE mem, and reorg.c stop_search_p
     * stops the backward scan at ANY asm):
     *   (1) SUPPLY a slot retail has -- `g->w20` and `g->w14` written through a
     *       NON-VOLATILE lvalue cast let reorg put those two stores in the following
     *       `jal` delay slots, exactly retail's shape (21 -> 15, -2 insns).  PRICED PER
     *       SITE: w20 alone 18, w14 alone 18, w08 26, w18 24 (+2 insns), all four 23 --
     *       only the w20+w14 pair is the win.
     *   (2) BLOCK a slot retail leaves EMPTY -- a zero-insn void fence as the first
     *       statement of the `retry` block stops reorg stealing the `puts` string's
     *       `lui` into the `beqz $s2` slot, restoring retail's `nop` (22 -> 21).
     *       Fence placements measured: inside the block 21 (kept); BEFORE the `if`
     *       22; before `CdFlush()` 22; after the CdlSetloc guard 22; and all three are
     *       still 15 (INERT) once the two casts land.
     * RESIDUAL 15 (ours 119 / oracle 122, 3 SHORT): three more `lui`-half steals into
     * slots retail leaves `nop`, the tail anchor's `lui $s0` materialized one call
     * earlier than retail's, and `CdControl(9,0,0)`'s third argument (the cse-substituted
     * live `$a1` zero, the same class as CdRead's).  NAMED ANGLE: the tail anchor's
     * materialization POSITION -- retail mints `la $s0,_cdr` only after the CdPosToInt
     * result is in `$a0`; splitting the sector value into its own local ahead of the
     * anchor is the untested shape.  */
    volatile CdrEnv *g;
    volatile int *mp;
    int sect;
    int cb;
    CdSyncCallback(0);
    CdReadyCallback(0);
    if (CD_read_dma_mode & 1)
        CdDataCallback(0);

    if (CdStatus() & 0x10) {                        /* shell open */
        if ((VSync(-1) & 0x3F) == 0)               /* throttle the spam */
            puts("CdRead: Shell open...\n");
        CdControlF(1, 0);                          /* CdlNop */
        {
            volatile CdrEnv *sh;
            int v;
            v = VSync(-1);
            sh = &_cdr;
            __asm__("" : "=r"(sh) : "0"(sh));
            sh->w1c = v;
            sh->w14 = -1;
            return sh->w14;
        }
    }

    if (retry != 0) {
        puts("CdRead: retry...\n");
        CdControl(9, 0, 0);                                  /* CdlPause */
        if (CdControl(2, (u_char *)CdLastPos(), 0) == 0)     /* CdlSetloc */
            goto error;
    }

    CdFlush();
    /* MATCH (w63-a6, 12 -> 8 @122/122 COUNT-EXACT): two more zero-insn VOID
     * BARRIERS at the branch delay slots retail leaves `nop`.  reorg.c stop_search_p
     * halts the backward scan at any asm, so the `lui` halves of the following
     * region anchors can no longer be stolen into the CdlSetloc `beqz` and the
     * CdlSetmode `bnez` slots.  Sweep (scratchpad/w63a6/probe_issue2.py, on the
     * 12-diff basin): before CdFlush 12 (inert), AFTER CdFlush 11, error-label head 9,
     * before-CdFlush+error 9, AFTER-CdFlush+error 8 -- POSITION is the dial, exactly
     * per the W45 fence-fixpoint law. */
    {
        int    m;
        u_char modeb;
        mp = &_cdr.w0c;   /* MATCH: FIELD ANCHOR ($s1) held across CdMode() */
        __asm__("" : "=r"(mp) : "0"(mp));
        m     = *mp;                    /* MATCH: ONE load of w0c ($s0), reused for both uses */
        modeb = (u_char)m;
        if ((m & 0xFF) != CdMode() || retry != 0) {
            if (CdControl(0xE, &modeb, 0) == 0) {            /* CdlSetmode */
            error:
                {
                    volatile CdrEnv *er = &_cdr;
                    __asm__("" : "=r"(er) : "0"(er));
                    er->w14 = -1;
                    return er->w14;
                }
            }
        }
    }

    /* delay-slot capture: w20 receives CdPosToInt()'s result (computed before CdReadyCallback). */
    /* MATCH (w63-a6, 15 -> 12): the TAIL-ANCHOR POSITION angle named in the w62-a6
     * residual note, now measured.  Retail mints `la $s0,_cdr` only AFTER the
     * CdPosToInt result exists (`jal CdPosToInt` / `lui a0;addiu a0` for _read_int /
     * `lui s0;addiu s0` / `jal CdReadyCallback` with `sw v0,32(s0)` in its slot);
     * ours had reorg steal the `lui $s0` half backwards into an earlier jal's delay
     * slot where retail keeps a `nop`.  TWO parts, both required (either alone is
     * inert at 15): (a) split the sector value into its own local so the anchor is
     * minted after the call, (b) a zero-insn VOID BARRIER immediately before the
     * anchor -- reorg.c's stop_search_p halts the backward scan at any asm, so the
     * `lui` can no longer be stolen.  Measured: (a) alone 15, (b) alone 15,
     * (a)+(b) 12 @120/122, (a) without the identity fence 19.
     * scratchpad/w63a6/probe_issue.py. */
    sect = CdPosToInt((CdlLOC *)CdLastPos());                        /* start sector */
    /* W84: keep mp live in retail's $s1, but make the zero-byte fence dependent
     * on the completed nested call so it is ineligible for either delay slot. */
    __asm__("" : : "r"(mp), "r"(sect));
    cb = (int)_read_int;
    __asm__("" : "=r"(cb) : "0"(cb), "r"(sect));
    g = &_cdr;                      /* MATCH: TAIL ANCHOR ($s0) -- one `la` for the whole tail */
    __asm__("" : "=r"(g) : "0"(g));
    *(int *)&g->w20 = sect;
    CdReadyCallback((CdlCB)cb);
    if (CD_read_dma_mode & 1)
        CdDataCallback(_read_data_int);
    /* MATCH (W71-A8): this store PRECEDES CdControlF -- retail carries it in that call's
     * delay slot (`jal CdControlF; sw $v0,0x8($s0)`), which executes BEFORE the call
     * (3.1); the sotn twin `cd_read_retry` has the same source order.  NON-VOLATILE cast
     * so reorg is allowed to slot-fill it (3.25-3c). */
    *(u_char **)&g->w08 = g->w04;                            /* cursor = buffer */
    CdControlF(6, 0);                                        /* CdlReadN */
    *(int *)&g->w14 = g->w00;                                        /* remaining = sectors */
    g->w18 = VSync(-1);
    return g->w14;
}

// cc: GCC 2.7.
extern void _read_sync(void)
{
    volatile int *saved = &_cdr.w28;
    __asm__("" : "=r"(saved) : "0"(saved));
    CdSyncCallback((CdlCB)*saved); /* restore saved sync callback */
    {
        volatile CdrEnv *g = (volatile CdrEnv *)(saved - 10);
        g->w24 = 0;              /* reading = 0 */
    }
}

// cc: GCC 2.7.
static inline int _spin_bump(void)
{
    int c = ALARM.counter;
    int old = c++;
    ALARM.counter = c;
    return old;
}

// cc: GCC 2.7.
extern void _st_copy_words(int *dst, int *src, unsigned num, int arg3)
{
    /* MATCH (w51-a4, cc1_272 lane): a counted `for (i = 0; i < num; i++)` makes gcc-2.7.2
     * reserve an 8-byte `vars` frame on every such loop (`.frame $sp,8` -> subu/addu $sp),
     * where the oracle is frameless.  Guard-then-goto is frameless and reproduces the
     * oracle byte-for-byte (`beqz num` with `i=0` in the slot; bottom `sltu`/`bnez` with
     * `addiu a0,a0,4` in ITS slot).  Lane-neutral: still PASSes on the 2.8 lane. */
    unsigned i = 0;
    (void)arg3;
    if (num == 0)
        return;
loop:
    *dst++ = *src++;
    i++;
    if (i < num)
        goto loop;
}

// cc: GCC 2.7.
extern void _st_dma(int ch, int madr, int blocks, int blocksize, volatile int chcr,
                    u_char enable_irq, int arg6)
{
    volatile int  dummy;
    int           i;
    volatile int *p;
    volatile int *dp;
    int           bv;
    int           mode;
    (void)arg6;

    mode = enable_irq;
    i = 0;
    while (*(volatile int *)(0x1F801088 + (ch << 4)) & 0x01000000) {
        if (i == 0x10000) {
            printf("DMA STATUS ERROR %x\n",   /* retail text @0x80057110 (the old wording here was invented) */
                   *(volatile int *)(0x1F801088 + (ch << 4)));
            break;
        }
        i++;
    }

    if (mode == 1) {
        u_char *dptr;
        dptr = (u_char *)_dicr;
        bv = dptr[2];
        dptr[2] = bv | (1 << ch);
    } else {
        u_char *dptr;
        dptr = (u_char *)_dicr;
        bv = dptr[2];
        dptr[2] = bv & ~(1 << ch);
    }

    /* RESIDUAL 25 (w62-a7 re-gate, ours 107 / oracle 106 = 1 LONG).  Two clusters:
     * (a) ours emits an EXTRA `li v0,1` in the busy-wait guard's `beqz` delay slot
     *     (reorg rematerialises the `mode == 1` constant there) where retail fills that
     *     slot with `lui a2,1` (the 0x10000 limit) and materialises the 1 only once;
     * (b) retail computes the BCR word BEFORE the DPCR read-modify-write and reuses the
     *     BASE constant's register for the channel address (`addu a1,v0,a1`) where ours
     *     reuses the shift temp's (`addu a1,a1,a2`).
     * FALSIFIED W62-A7 (all gated + reverted): a named `bcr` local before the DPCR update
     * 25 (INERT -- cse hoists the expression there anyway), `bcr` at the block top 39,
     * the mode test straight off the u_char parameter (no `mode` copy) 37, both 37, the
     * channel address as a mutated pointer (`p = 0x1F801080; p += ch << 2;`) 33, and that
     *
     * W64-A6 -- THREE MORE AXES CLOSED, all measured in the CURRENT basin (04Z):
     * (i) COMPILER LADDER re-run after w63's StCdInterrupt landing (rungs driven with
     *     NFS4_FORCE_CC1_ALT through the 272 recipe): 2.6.0 25 / 2.6.3 25 / 2.7.2 25
     *     (the wired lane) / 2.7.2-970404 81 / 2.8.0 74 / 2.8.1 77.  The wired 2.7.2 is
     *     optimal and the sub-2.8 rungs are merely equal -- no version lever here.
     * (ii) EVERY LANDED FENCE IN THIS FUNCTION IS LOAD-BEARING (the w64 CdRead lesson --
     *     an inherited fence can itself be the blocker -- was tested here and does NOT
     *     apply): drop the `bv` read-only fence 43 / drop the two `bit` identity fences
     *     39 / keep only ONE `bit` fence 31 / add a THIRD 25 (saturated) / drop the `dp`
     *     identity fence 39 / drop the FIRST __volatile__ barrier 37 @105 / drop BOTH
     *     barriers 41 @105.  Only the SECOND __volatile__ barrier is inert (25) -- it is
     *     kept as documentation of the Rage-Racer CD_dmastart shape.
     * (iii) The cluster-(b) address/BCR EMISSION ORDER is a STRONG structural floor:
     *     SIX distinct source spellings compile BYTE-IDENTICALLY (25 @107) --
     *     `int base` + index-first sum, `int base` + base-first sum, literal index-first
     *     sum, `p` computed before `dp`, a named `bcr` hoisted above the DPCR RMW, and
     *     base+bcr together.  cse/RTL canonicalisation absorbs the whole family, so the
     *     `addu a1,v0,a1` vs `addu a1,a1,a2` operand/dest tie (12D qty_combine) is not
     *     reachable from C here.  Fencing the `bcr` temp instead COSTS 2 insns (53 @109).
     *     Also re-confirmed inert: naming the 0x10000 busy-wait limit (27, slightly
     *     worse -- it does NOT move retail's `lui a2,1` into the guard's delay slot).
     * with `bcr` 33. */
    /* 🏆 W75-A17: 25 -> 21 @107/106 -- the FIRST movement on this function in four waves,
     * and it re-classifies cluster (b).  THE LANDING: a NAMED `idx` local for `ch << 4`
     * plus a ZERO-INSN READ-ONLY FENCE on it (see the code below).  All the w62/w64/w72/w74
     * spellings that were measured byte-identical (`int base` + index-first sum, literal
     * index-first sum, `p`-before-`dp`, named `bcr`, ...) touched only the EXPRESSION; none
     * of them changed the local-alloc QTY table, which is what actually decides this region.
     * THE INSTRUMENT (tools/qty272.py --all, block 8 = the tail): every value here is a
     * BLOCK-LOCAL qty, priority = floor_log2(refs)*refs*10000/live.  Control basin:
     *   idx      refs 2  live  4  pri 5000 -> $a1        base  refs 2 live 7 pri 2857 -> $a2
     * The read-only fence lengthens idx's live range 4 -> 12 (refs 2 -> 3), pri 5000 -> 2500,
     * which pushes idx BELOW the base constant; the base then takes $a1 -- and because `p`
     * (global allocno 80, prefs $a1) is tied to it, retail's `lui $a1;ori $a1 ... addu
     * $a1,$v0,$a1` dest-is-the-BASE form appears.  -4 diffs, ZERO insns added, whole-TU 2/3
     * held (gated twice).
     * ⇒ RE-CLASSIFICATION OF CLUSTER (b): the w62/w64/w72/w74 receipts treated the BCR /
     * address emission order as a sched1 DAG tie ("every legal statement order produces the
     * same DAG").  The `-dR` (sched2) dump proves the tail order is decided POST-RELOAD, in
     * sched2, where the dependence graph is over HARD REGISTERS -- so (b) is DOWNSTREAM of
     * the register handout, not an independent scheduling tie.  Fix the handout and the
     * emission order follows (it already did once, for the base/p pair).
     * RESIDUAL 21, now ONE named allocation defect plus its two consequences:
     *   (i)  the dv-chain (`ch*4`, `+3`) holds $v0 and `idx` holds $a2; retail has them
     *        SWAPPED (dv -> $a2, idx -> $v0).  qty272 prices it exactly: the dv chain is
     *        refs 2 / live 2 / pri 10000, idx is refs 2+1 / live 12 / pri 2500.  For idx to
     *        reach $v0 it must outrank 10000, i.e. floor_log2(r)*r/live > 1 -- at live 12
     *        that is refs >= 8.  MEASURED LADDER on the fence operand count (refs = 2+n):
     *        n=1 21 (shipped) - n=2 33 - n=3 33 - n=4 33 - n=5 33 - n=6..10 46 @108.  The
     *        priority does cross the step, but the extra refs re-colour the whole block
     *        first; so the ref dial CANNOT reach it from the idx side.
     *        The dv side is equally barred: every device that lengthens the dv chain's live
     *        range costs an insn -- read-only fence on `dv` at the `p` statement 32 @108, at
     *        `dp` 32 @108, two operands 32 @108, a split `sh` variable with the fence at `p`
     *        32 @108 / before `dv = *dp` 32 @108 / at `p` in the pre-landing basin 32 @108.
     *   (ii) the BCR pair still lands after the MADR store (consequence of (i)).
     *   (iii) the extra `li $v0,1` in the busy-wait guard's slot (cluster (a), unchanged).
     * ALSO FALSIFIED AT THIS BASIN (all gated + reverted): identity fence on idx 32 @108 /
     * identity+read-only 40 @108 / two fence SITES 40 @108 / fence moved after `p` 21
     * (inert) / after `dp` 21 (inert) / after the stores 21 (inert) / plain named idx with
     * no fence 25 / idx assigned before `dv` 22 @108 / a named `base` local + identity fence
     * 29 / read-only or identity fence on `p` before `dp` 41 @109 / void barrier before `dp`
     * 21 (inert) / `dp` before `p` 21 (inert) / named `bcr` hoisted above `dp` 21, above the
     * `*dp` store 21, after `dv = *dp` 21 (all inert -- cse re-sinks it), `bcr` + read-only
     * fence 32 @108 / moving `bit` below `idx` 35.
     * PER-FN FLAG + RUNG AXES CLOSED AT THIS BASIN (scratch harness
     * scratchpad/w75/a17_mkbuild.py -- an env-driven per-fn (rung x extra-flags) splice on
     * the 272 lane, so the composition cell is measurable without touching build.py):
     *   flags  -fno-delayed-branch 35 - -fno-schedule-insns 33 @109 - -fno-schedule-insns2
     *          42 @108 - -fno-expensive-optimizations 47 - -fno-rerun-cse-after-loop 58 @112
     *          - -fforce-addr 50 @108 - -fno-peephole / -fno-cse-follow-jumps /
     *          -fno-thread-jumps / -fno-force-mem / -fno-function-cse / -fno-caller-saves /
     *          -fno-defer-pop / -mno-gpopt / -G4 / -G8 all 25 (INERT, control basin)
     *   rungs  2.6.0 25 - 2.6.3 25 - 2.7.2 25 (wired) - 2.7.2-970404 81 @103 - 2.8.0 74 @104
     *          - 2.8.1 77 @103 - 2.91.66 123 - 2.95.2 143 @95; 2.6.3/2.6.0 +
     *          -fno-delayed-branch 35.  No rung and no flag beats the wired lane.
     * THE 20B HARD-REGISTER-CONFLICT ANGLE IS NOW MEASURED AND CLOSED HERE TOO -- the one
     * position the w72/w74 clobber sweeps never covered is strictly INSIDE the dv chain's
     * live range (between `dv = ch*4` and the `sllv`), and it is completely INERT: a bare
     * zero-ref clobber there scores 21 for "$2", "$2","$3", "$4", "$5", "$6", for a split
     * `t3 = dv + 3` with the clobber between the two halves, before the `bit` fences, and at
     * the `idx` statement -- EIGHT positions/masks, all byte-identical to the control.  That
     * is the W74-A14 22B-2 law at a new site: denial cannot reach a qty whose def and use
     * are adjacent, because there is no allocation decision left to deny.
     * ⇒ NEXT ANGLE (named, unmeasured): every SOURCE dial for the dv/idx swap is now spent
     * (refs ladder, live ladder, clobber positions, statement order, spellings, flags,
     * rungs).  What is NOT spent is the local-alloc HANDOUT ORDER itself: qty272 gives the
     * priority table but not find_free_reg's per-qty scan, and the instrumented cc1
     * (C:/Temp/nfs4-instr-cc1, [find_free_reg]/[qty_compare] traces) has never been pointed
     * at a cc1_272-lane function.  The ask is a 272-lane qtytrace: dump the block-8 scan and
     * read WHY $v0 is offered to the dv chain before idx -- i.e. whether it is the priority
     * order at all, or a qty_phys_copy_sugg/prune_preferences effect (the same correction
     * W74-A14 had to make to the CD_cw certificate one file over). */
    /* 🏆 W85-M9: THE `register int dv __asm__("$6")` PIN IS RETIRED -- the same
     * residual 1 @107/106 is now reached PIN-FREE by two plain-C shape levers, and the
     * `__asm__ __volatile__("")` fence that used to sit inside this block is gone too.
     * (History: W76-A17 landed 21 -> 1 with a pin because the dv/$a2 seat looked
     * pin-territory; the Rage Racer decomp needed `register long dv asm("$6")` for the
     * same seat.  It was NOT pin-territory -- it was two missed source dials.)
     *  (1) `dv = ch << 2;` NOT `dv = ch * 4;`.  With the pin dropped, the multiply
     *      spelling alone costs 38 diffs: plain `int dv;` + `ch * 4` = 47, plain
     *      `int dv;` + `ch << 2` = 9.  (`ch * 4` is folded to the same `sll`, but the
     *      MULT rtx shape reaches local-alloc with a different qty/copy structure.)
     *  (2) 3.12 #14 IN-PLACE MUTATION, at BOTH dv sites.  Retail mutates the dead dv
     *      register in place -- `addiu $a2,$a2,3` and `or $a2,$a2,$v1` -- where an
     *      anonymous sub-expression lands in a fresh temp (`addiu $v0,$a2,3`,
     *      `or $v1,$a2,$v1`).  Write `dv += 3;` before `bit = 1 << dv;` and
     *      `dv |= bit; *dp = dv;` instead of `*dp = dv | bit;`.
     *      Measured (all whole-TU gated, both neighbours PASS throughout):
     *        no pin, `ch * 4`, both stores anonymous ....... 47
     *        no pin, `ch << 2` .............................  9
     *        no pin, `ch << 2` + in-place at site 1 .........  5
     *        no pin, `ch << 2` + in-place at site 2 .........  5
     *        no pin, `ch * 4`  + in-place at both ...........  5
     *        no pin, `ch << 2` + in-place at BOTH ...........  1  <- landed, pin-free
     *        PIN kept + `ch << 2` + in-place at both ........  3  (the pin is now a LOSS)
     *      Falsified on the way: `int bit` declared first (47), `unsigned dv` (47),
     *      `register int dv` with no seat (47), two separate dv variables (47),
     *      `bit = 8 << dv` folding the +3 away (46 @106; and 4 @106 with the fence).
     *  (3) The in-block `__asm__ __volatile__("")` (the second Rage Racer barrier) is
     *      REPLACED by spelling the shift as two statements, `bit = 1; bit <<= dv;`.
     *      The fence existed to stop sched1 sinking the `li $v1,1; sllv` pair two insns
     *      past the `lui $a1/ori $a1` address pair (5 diffs without it); the split
     *      spelling holds the pair in place with no device (1 diff).  Falsified:
     *      four statement orders of {dv,bit,p,dp} without the fence (all 5), `p` or
     *      `dp` hoisted out of the block (34 / 28).
     * THE RESIDUAL 1 = `li v0,1` duplicated into the busy-guard's beqz delay slot, and it
     * is the CURRENT pipeline-identity residual (sec.3.25-3b), mechanism read from
     * reorg.c + dumps:
     *   - the guard's fall-through steal (retail's slot = the preheader `lui a2,1`
     *     0x10000 limit) is impossible in cc1: the 65536 pseudo is loop-carried
     *     ("dies in 0 places", flow dump), so mark_target_live_regs' REG_DEAD walk keeps
     *     $a2 "live" at the loop exit and fill_slots_from_thread refuses the trial;
     *   - fill_simple's backward scan cannot reach any earlier candidate because the
     *     VOLATILE busy-read sits between (scan stops at a volatile ref);
     *   - so cc1's eager fill duplicates the target's `li v0,1` (label NUSES=2 -> copy,
     *     not move) = the +1 insn; measured invariant across shapes: for-loop, guarded
     *     do-while, named limit in-loop, named limit pre-loop (entry-block li lands ABOVE
     *     the branch and is STILL not taken -- scratchpad/w76/a17_slotsweep.py).
     *   Retail's slot is ASPSX's OWN fall-through fill under -fno-delayed-branch (the
     *   3.25-3b identity); per-fn -fno-delayed-branch was re-measured at 35 (W75) because
     *   GNU-as reorder cannot reproduce ASPSX's fills elsewhere in the fn.  The presently
     *   available compiler/route ladder does not reach 106/106, so the residual remains
     *   open for a better source shape or a newly identified original toolchain input.
     * 🔑 W85-M9 -- THE REFUSAL CONDITION IS NOW DEMONSTRATED, NOT ONLY DERIVED, AND IT IS
     *   NOT THE `volatil` BAR.  W84-C4 read the mechanism out of reorg.c: the guard's
     *   target `.L800F8838` has NO `BARRIER` before it (the loop back-edge is a
     *   CONDITIONAL branch), so `find_basic_block` returns block 0, the live-set walk
     *   starts at the function head and passes THROUGH the limit constant's own defining
     *   insn, and `insn_sets_resource_p (trial, &opposite_needed, 1)` then refuses the
     *   fall-through trial for ANY register and ANY placement.  This wave PROVED that
     *   reading by CONSTRUCTING the barrier: writing the printf arm out of line with an
     *   unconditional `goto` over it --
     *       while (busy) { if (i == 0x10000) goto st_busy; i++; }
     *       goto st_ok;  st_busy: printf(...);  st_ok: ;
     *   -- puts a real `j` (hence a BARRIER) immediately before the loop-exit label, and
     *   our cc1 THEN PERFORMS RETAIL'S FALL-THROUGH STEAL: the emitted `.s` reads
     *   `beq $2,$0,$L79 / li $6,0x00010000`, insn count is EXACT (106 == 106), and
     *   oracle indices 19-21 (`beqz`/`lui a2,1`/`beq a0,a2`) match byte for byte.
     *   It scores 18 only because that same `goto` forces the printf block INLINE
     *   (our idx 30-37) where retail keeps it out of line after the `mode == 1` arm
     *   (oracle idx 40-47).  ⇒ THE FLOOR IS EXACTLY THIS INCOMPATIBILITY: on this cc1 the
     *   steal needs an unconditional jump immediately before the loop-exit label, and
     *   retail's block order has the loop's conditional back-edge there.  Retail's cc1
     *   did not need one (post-2.7.2 `find_dead_or_set_registers` follows both arms of one
     *   conditional jump; W84-C4 §3.5 rung table) -- so this is a REORG-VINTAGE identity,
     *   and the acquisition target named in W84-C4 (a 2.7.2-codegen cc1 carrying the
     *   post-2.7.2 reorg) is unchanged and now has a second, sharper acceptance test.
     *   🏆 RUNTIME-PROVEN SEMANTICALLY EQUIVALENT (2026-09-13, runtime/ lane): THIS
     *   107-insn body was relocated into live RAM on the dev-CD build (fn_probe.py,
     *   scratch 0x801E6000, 3 call sites redirected) and executed 526 times over a
     *   300-frame deterministic paired run -- full 2MiB RAM IDENTICAL to the retail
     *   baseline outside the probe's own patch sites (runtime/status/probe-_st_dma.patch,
     *   traces det-a vs stdma-cand).  The residual FAIL 1 is byte-cosmetic only.
     *   ALSO CLOSED THIS WAVE, with numbers:
     *     - the busy read IS genuine MMIO (`0x1F801088 + ch*16` = D<ch>_CHCR), so the
     *       3.25-3c cast-away-volatile lever does not apply on semantic grounds; measured
     *       anyway as a pure diagnostic -- non-volatile loop condition 27 @105, both reads
     *       non-volatile 27 @105 (cse hoists the address out of the loop).  Branch shut.
     *     - a 1-word non-load, non-volatile insn between the volatile read and the guard:
     *       structurally unavailable.  The oracle's own window there is `lbu $s1,0x44($sp)`
     *       (a load -- barred from a slot by mips.md `define_delay`), and W84-C4's sched2
     *       trace shows that single load-delay filler position is taken by that `lbu`.  Any
     *       insn we add is +1; the only insn whose move would MATCH is the limit constant
     *       itself, and it cannot be scheduled there (named limit 3, named limit + late
     *       `mode` read 15, no `mode` variable 13).
     *     - RAW rewrite of the busy-wait head: `for(;;)`+break 1 (gcc re-rotates), goto
     *       form with an explicit unconditional back edge 43 @109, `do/while` 15 @109,
     *       counter tested after the increment 11 @111, printf-to-tail 18 @106 (above). */
    /* W82-root: branch-local `dptr` variables give each arm its own short-lived
     * pointer quantity.  That naturally hands dptr/bv the retail $v1/$a0 pair,
     * so the former read-only asm fence on `bv` is no longer needed.  Detailed
     * gate remains 1 @107/106; both TU neighbors remain PASS. */
    dummy = *(volatile int *)_dicr;
    /* KEEP (W85-M9, measured): the ONLY surviving device in this function.  Retail keeps
     * the DICR read-back SERIAL (`lui;lw;nop;lw;nop;sw`); without a full scheduling
     * barrier sched1 SINKS the whole read-back below the dv/bit chain and interleaves it
     * (17 diffs @105).  In gcc-2.7.2's sched.c ONLY an asm gives a whole-block barrier --
     * a volatile MEM orders against other MEMs but not against the ALU insns that do the
     * filling -- and the read-back's `sw` is a leaf with no data successor, so its
     * priority is minimal and no statement order can hold it up (the whole tail is ONE
     * basic block, so source order is inert by construction).  Falsified this wave:
     * `bit` last (5), `p` hoisted out of the block (34), `dp` hoisted out (28), the split
     * `bit = 1; bit <<= dv;` alone (17 @105).  Transplanted verbatim from the byte-exact
     * Rage Racer CD_dmastart, i.e. a reference-decomp idiom, not an invented device. */
    __asm__ __volatile__("");  /* MATCH: Rage Racer CD_dmastart barrier -- keep the DICR read-back serial */
    {
        int dv;
        int bit;

        dv  = ch << 2;   /* MATCH (W85-M9): `<< 2`, NOT `* 4` -- see the receipt above */
        dv += 3;         /* MATCH: 3.12 #14 in-place mutation -> retail `addiu a2,a2,3` */
        bit = 1;         /* MATCH: split shift replaces the second Rage Racer asm fence  */
        bit <<= dv;
        p   = (volatile int *)(0x1F801080 + (ch << 4));
        dp  = _dpcr;
        dv  = *dp;
        dv |= bit;       /* MATCH: 3.12 #14 in-place -> retail `or a2,a2,v1; sw a2,0(a0)` */
        *dp = dv;
        *p++ = madr;                                /* MADR */
        *p++ = (blocks << 16) | blocksize;          /* BCR  */
        while ((*_cd_idx & 0x40) == 0)              /* wait until the CD is ready to DMA */
            ;
        *p = chcr;                                  /* CHCR -- kick the transfer */
        dummy = *p;
    }
}

// cc: GCC 2.7.
static inline void callback(void)
{
    int interrupt;
    unsigned char restore;

    restore = CDREG0 & 3;
    for (;;) {
        interrupt = CD_get_intr();
        if (interrupt == 0)
            break;
        if ((interrupt & 4) && CD_cbready != 0)
            ((CdlCB)CD_cbready)(Intr.ready, D_801489A4);
        if ((interrupt & 2) && CD_cbsync != 0)
            ((CdlCB)CD_cbsync)(Intr.sync, D_8014899C);
    }
    CDREG0 = restore;
}

// cc: unknown
void cb_data(void) {
    ReadAttr.dest_cur += ReadAttr.payload_words;
    --ReadAttr.status;
    ++ReadAttr.sector_num;

    if (ReadAttr.status != 0) {
        return;
    }

    CdSyncCallback(ReadAttr.cbsync);
    CdReadyCallback(ReadAttr.cbready);

    if (ReadAttr.block_mode & NONBLOCKING) {
        CdDataCallback(ReadAttr.cbdata);
    }

    CdControlF(CdlPause, 0);

    if (CD_cbread != NULL) {
        CD_cbread(2, ReadAttr.unk34);
    }
}

// cc: cc1-psx-26
void cb_read(u_char arg0, u_char* result) {
    int pos[3];

    if (arg0 == 1) {
        if (D_80032DBC.unk14 > 0) {
            if (D_80032DBC.unk10 == 0x200) {
                CdGetSector(pos, 3);
                if (CdPosToInt(pos) != D_80032DBC.unk20) {
                    puts("CdRead: sector error\n");
                    D_80032DBC.unk14 = -1;
                }
            }
            CdGetSector(D_80032DBC.unk8, D_80032DBC.unk10);
            D_80032DBC.unk8 += D_80032DBC.unk10;
            D_80032DBC.unk14--;
            D_80032DBC.unk20++;
        }
    } else {
        D_80032DBC.unk14 = -1;
    }
    D_80032DBC.unk18 = VSync(-1);
    if (D_80032DBC.unk14 < 0) {
        cd_read_retry(true);
    }
    if (VSync(-1) > D_80032DBC.unk1C + 1200) {
        D_80032DBC.unk14 = -1;
    }
    if (D_80032DBC.unk14 && VSync(-1) <= D_80032DBC.unk1C + 1200) {
        return;
    }
    CdSyncCallback(D_80032DBC.sync);
    CdReadyCallback(D_80032DBC.ready);
    CdControl(CdlPause, NULL, NULL);
    if (CD_ReadCallbackFunc != NULL) {
        CD_ReadCallbackFunc(
            D_80032DBC.unk14 == 0 ? CdlComplete : CdlDiskError, result);
    }
}

// cc: unknown
void cd_ack_irq_flags()
{
    int i;

    *cd_reg0 = 1;
    *cd_reg3 = 0x1F;
    for (i = 0; i < 4; i++) {
        *(int *)0 = i;
    }
}

// cc: unknown
void cd_ack_irq_flags_init()
{
    volatile int i;

    *cd_reg0_b = 1;
    *cd_reg3_b = 0x1F;
    for (i = 0; i < 4; i++) {
        *(volatile int *)0 = i;
    }
}

// cc: gcc-2.5.7
void cd_callback(void) {
    s32 event;
    s32 pending;
    u8 bank;
    volatile u8 *ready_status;

    bank = *g_cd_reg0 & 3;
    ready_status=g_cd_in_callback;
loop_1:
    pending = getintr();
    event = pending;
    if (pending != 0) {
        pending = event;
        if (event & 4) {
            if (g_cd_ready_cb[0] != NULL) {
                g_cd_ready_cb[0](ready_status[0], g_cd_ready_result_buf);
            }
            pending = event;
        }
        if (((pending & 2) != 0) && (g_cd_sync_cb[0] != NULL)) {
            g_cd_sync_cb[0](g_cd_status[0], g_cd_sync_result_buf);
        }
        goto loop_1;
    }
    *g_cd_reg0 = bank;
}

// cc: gcc-2.5.7
static inline s32 cd_check_timeout(void)
{
    if (VSync(-1) > g_cd_timeout_deadline || g_cd_timeout_ticks++ > 0x1E0000) {
        puts(g_str_bios_com_cd_timeout);
        BIOS_Printf(g_str_bios_com_s_s_sync_s, g_cd_timeout_cmd_name[0], g_cd_com_str_ptrs[g_cd_com_flags_tab[0]], g_cd_intr_str_ptrs[g_cd_status.sync], g_cd_intr_str_ptrs[g_cd_status.ready]);
        CD_initvol();
        return -1;
    }
    return 0;
}

// cc: unknown
void cd_clear_param_fifo()
{
    volatile int i;

    *cd_reg0_b = 1;
    *cd_reg3_b = 0x40;
    for (i = 0; i < 4; i++) {
        *(volatile int *)0 = i;
    }
}

// cc: unknown
void cd_cmd18_result()
{
    cd_cmd18_out[0] = *cd_reg1_b;
    cd_cmd18_out[1] = *cd_reg1_b;
    cd_cmd18_out[2] = *cd_reg1_b;
    cd_cmd18_out[3] = *cd_reg1_b;
    cd_cmd18_out[4] = *cd_reg1_b;
    cd_cmd18_out[5] = *cd_reg1_b;
    cd_cmd18_out[6] = *cd_reg1_b;
    cd_cmd = 0xFFFF;
    B_DeliverEvent(0xF0000003, 0x20);
}

// cc: unknown
int cd_cmd_backward()
{
    switch (cd_cmd) {
    case 3:
    case 4:
    case 0xE6:
    case 0xEB:
        if (cd_ready_flag == 0) {
            return 0;
        }
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    *cd_reg0_b = 0;
    *cd_reg1_b = 5;
    cd_cmd = 5;
    return 1;
}

// cc: unknown
int cd_cmd_demute()
{
    switch (cd_cmd) {
    case 3:
    case 0xE6:
    case 0xEB:
        if (cd_ready_flag == 0) {
            return 0;
        }
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    if (cd_cmd == 0xE6 || cd_cmd == 0xEB || cd_cmd == 3) {
        cd_cmd_resume = cd_cmd;
    }
    *cd_reg0_b = 0;
    *cd_reg1_b = 0xC;
    cd_cmd = 0xC;
    return 1;
}

// cc: unknown
int cd_cmd_forward()
{
    switch (cd_cmd) {
    case 3:
    case 5:
    case 0xE6:
    case 0xEB:
        if (cd_ready_flag == 0) {
            return 0;
        }
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    *cd_reg0_b = 0;
    *cd_reg1_b = 4;
    cd_cmd = 4;
    return 1;
}

// cc: unknown
int cd_cmd_mute()
{
    switch (cd_cmd) {
    case 3:
    case 0xE6:
    case 0xEB:
        if (cd_ready_flag == 0) {
            return 0;
        }
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    if (cd_cmd == 0xE6 || cd_cmd == 0xEB || cd_cmd == 3) {
        cd_cmd_resume = cd_cmd;
    }
    *cd_reg0_b = 0;
    *cd_reg1_b = 0xB;
    cd_cmd = 0xB;
    return 1;
}

// cc: unknown
int cd_cmd_pause()
{
    switch (cd_cmd) {
    case 3:
    case 4:
    case 5:
    case 0xE6:
    case 0xEB:
        if (cd_ready_flag == 0) {
            return 0;
        }
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    if (cd_cmd == 0xE6 || cd_cmd == 0xEB || cd_cmd == 3 || cd_cmd == 4 || cd_cmd == 5) {
        cd_cmd_resume = cd_cmd;
    }
    *cd_reg0_b = 0;
    *cd_reg1_b = 9;
    cd_cmd = 9;
    return 1;
}

// cc: unknown
int cd_cmd_readtoc()
{
    int r;

    cd_irq_enable_18();
    *cd_reg0 = 0;
    *cd_reg1 = 0x1E;
    if (cd_wait_response() < 0) {
        cd_irq_enable_1f();
        return -1;
    }
    r = cd_wait_response2();
    if (r < 0) {
        cd_irq_enable_1f();
        return -1;
    }
    if (r & 0x1D) {
        cd_irq_enable_1f();
        return -1;
    }
    cd_irq_enable_1f();
    return 0;
}

// cc: unknown
int cd_cmd_resume_read()
{
    unsigned char cmd;

    switch (cd_cmd_resume) {
    case 0xE6:
        cmd = 6;
        break;
    case 0xEB:
        cmd = 0x1B;
        break;
    default:
        return 0;
    }
    cd_cmd = 0x50;
    *cd_reg0_b = 0;
    *cd_reg1_b = cmd;
    return 1;
}

// cc: unknown
int cd_cmd_standby()
{
    if (cd_cmd != 0xFFFF) {
        return 0;
    }
    *cd_reg0_b = 0;
    cd_cmd = 7;
    *cd_reg1_b = 7;
    return 1;
}

// cc: unknown
int cd_cmd_stop()
{
    switch (cd_cmd) {
    case 3:
    case 4:
    case 5:
    case 0xE6:
    case 0xEB:
        if (cd_ready_flag == 0) {
            return 0;
        }
        break;
    case 0xFFFF:
        break;
    default:
        return 0;
    }
    if (cd_cmd == 0xE6 || cd_cmd == 0xEB || cd_cmd == 3 || cd_cmd == 4 || cd_cmd == 5) {
        cd_cmd_resume = cd_cmd;
    }
    *cd_reg0_b = 0;
    *cd_reg1_b = 8;
    cd_cmd = 8;
    return 1;
}

// cc: GCC 2.7.
static int cd_control(int com, u_char *param, u_char *result, int wait, int fast)
{
    int saved_sync = CD_cbsync;
    unsigned int command = (unsigned int)com & 0xff;
    int tries;

    if (command >= 32)
        return 0;

    for (tries = 0; tries != 4; ++tries) {
        CD_cbsync = 0;
        if (command != 1 && (CD_status & 0x10) != 0)
            CD_cw(1, 0, 0, 0);
        if (param != 0 && cd_needs_setloc[command] != 0 &&
            CD_cw(2, param, result, 0) != 0)
            continue;

        CD_cbsync = saved_sync;
        if (CD_cw((int)command, param, result, fast) == 0) {
            if (wait != 0)
                return CD_sync(0, result) == 2;
            return 1;
        }
    }

    CD_cbsync = saved_sync;
    return 0;
}

// cc: GCC 2.6.3
static __inline__ void cd_copy_result(u8* destination, const volatile u8* source, u32 size) {
    u8* output = destination;
    const volatile u8* input = source;
    if (!output)
        return;
    while (size--)
        *output++ = *input++;
}

// cc: cc1-psx-26
static inline cd_cw(u8 com, u8* param, u_char* result, s32 arg3) {
    CdlCB old = CD_cbsync;
    int count = 4;

    while (count--) {
        CD_cbsync = NULL;
        if (com != CdlNop && (CdStatus() & CdlStatShellOpen)) {
            CD_cw(CdlNop, NULL, NULL, 0);
        }
        if (param == NULL || D_80032A24[com] == 0 ||
            !CD_cw(CdlSetloc, param, result, 0)) {
            CD_cbsync = old;
            if (!CD_cw(com, param, result, arg3)) {
                return 0;
            }
        }
    }

    CD_cbsync = old;
    return -1;
}

// cc: unknown
int cd_dma_irq_handler()
{
    int v;

    if (!(cd_intr_regs->mask & 8)) {
        return 0;
    }
    cd_irq_stat = cd_intr_regs->stat;
    if (!(cd_irq_stat & 8)) {
        return 0;
    }
    cd_intr_regs->stat = -9;
    v = *cd_dicr_reg;
    v = (v & 0xFFFFFF) | 0x88000000;
    *cd_dicr_reg = v;
    if (--cd_dma_pending == 0) {
        B_DeliverEvent(0xF0000003, 0x10);
    }
    cd_sector_dma_busy = 0;
    return 1;
}

// cc: unknown
void cd_enable_irqs_init()
{
    *cd_reg0_b = 1;
    *cd_reg2_b = 0x1F;
}

// cc: GCC 2.7.
static void cd_event_read(u_char intr, u_char *result)
{
    (void)intr; (void)result;
    DeliverEvent(0xF0000003UL, 0x40UL);
}

// cc: GCC 2.7.
static void cd_event_ready(u_char intr, u_char *result)
{
    (void)intr; (void)result;
    DeliverEvent(0xF0000003UL, 0x40UL);
}

// cc: GCC 2.7.
static void cd_event_sync(u_char intr, u_char *result)
{
    (void)intr; (void)result;
    DeliverEvent(0xF0000003UL, 0x20UL);
}

// cc: unknown
void cd_getlocl_result()
{
    int i;

    cd_getlocl_out[0] = *cd_reg1_b;
    cd_getlocl_out[1] = *cd_reg1_b;
    cd_getlocl_out[2] = *cd_reg1_b;
    for (i = 0; i < 5; i++)
        *cd_reg1_b;
    if (cd_cmd_resume != 0xFFFF) {
        cd_cmd = cd_cmd_resume;
        cd_cmd_resume = 0xFFFF;
    } else {
        cd_cmd = 0xFFFF;
    }
    B_DeliverEvent(0xF0000003, 0x20);
}

// cc: unknown
void cd_getlocp_result()
{
    int i;
    unsigned char *p;

    i = 0;
    p = cd_getlocp_out;
    do {
        i += 4;
        p[0] = *cd_reg1_b;
        p[1] = *cd_reg1_b;
        p[2] = *cd_reg1_b;
        p[3] = *cd_reg1_b;
        p += 4;
    } while (i != 8);
    if (cd_cmd_resume != 0xFFFF) {
        cd_cmd = cd_cmd_resume;
        cd_cmd_resume = 0xFFFF;
    } else {
        cd_cmd = 0xFFFF;
    }
    B_DeliverEvent(0xF0000003, 0x20);
}

// cc: unknown
void cd_getparam_result()
{
    int i;

    i = 0;
    *cd_getparam_out = *cd_reg1_b;
    do {
        *cd_reg1_b;
        i++;
    } while (i != 3);
    cd_cmd = 0xFFFF;
    B_DeliverEvent(0xF0000003, 0x20);
}

// cc: gcc-2.5.7
static inline void cd_init_callbacks(void)
{
    s32 *ptr = (s32 *)&g_cd_read_state;
    s32 count = 9;
    g_cd_ready_cb = NULL;
    g_cd_sync_cb = NULL;
    g_cd_read_buf_ptr = 0;
    g_cd_read_sectors = 0;
    do {
        *ptr = 0;
        count--;
        ptr++;
    } while (count != -1);
    ResetCallback();
    InterruptCallback(2, &cd_callback);
}

// cc: unknown
void cd_int1_handler()
{
    unsigned char r;

    r = *cd_reg1_b;
    cd_last_stat = r;
    if (cd_cmd == 0xF6 || cd_cmd == 0xFB || cd_cmd_resume == 0xF6 || cd_cmd_resume == 0xFB) {
        cd_read_sector_ready();
        return;
    }
    if (cd_cmd == 0xE6 || cd_cmd == 0xEB || cd_cmd_resume == 0xE6 || cd_cmd_resume == 0xEB) {
        cd_read2_ready();
        return;
    }
    if (cd_cmd == 3 || cd_cmd == 4 || cd_cmd == 5) {
        cd_report_ready(r);
        return;
    }
    /* (an idle drive's unrequested data-ready: the same event either way) */
    if (cd_cmd == 0xFFFF) {
        B_DeliverEvent(0xF0000003, 0x200);
    } else {
        B_DeliverEvent(0xF0000003, 0x200);
    }
}

// cc: unknown
void cd_int2_handler()
{
    unsigned char r;
    int i;

    r = *cd_reg1_b;
    if (cd_cmd == 0x12) {
        cd_toc_start_gettd();
        return;
    }
    switch (cd_cmd) {
    case 0x16:
    case 9:
    case 0x15:
    case 8:
        if (cd_cmd_resume == 0xE6 || cd_cmd_resume == 0xEB || cd_cmd_resume == 3 || cd_cmd_resume == 4 || cd_cmd_resume == 5) {
            cd_cmd_resume = 0xFFFF;
        }
        cd_cmd = 0xFFFF;
        B_DeliverEvent(0xF0000003, 0x20);
        return;
    case 0xFFF:
        cd_cmd = 0xFFFF;
        B_DeliverEvent(0xF0000003, 0x20);
        return;
    case 0xDDD:
        cd_toc_busy = 0;
        cd_cmd = 0xFFFF;
        B_DeliverEvent(0xF0000003, 0x8000);
        return;
    case 0xCCC:
        cd_init_result = 1;
        cd_cmd = 0xFFFF;
        break;
    case 0x1A:
        cd_getid_out[0] = r;
        for (i = 1; i < 8; i++)
            cd_getid_out[i] = *cd_reg1_b;
        cd_cmd = 0xFFFF;
        B_DeliverEvent(0xF0000003, 0x20);
        return;
    case 0xFFFF:
        B_DeliverEvent(0xF0000003, 0x200);
        return;
    default:
        cd_cmd = 0xFFFF;
        B_DeliverEvent(0xF0000003, 0x20);
        return;
    }
}

// cc: unknown
void cd_int3_handler()
{
    unsigned char r;

    if (cd_cmd == 0x10) {
        cd_getlocl_result();
    } else if (cd_cmd == 0x11) {
        cd_getlocp_result();
    } else {
        r = *cd_reg1_b;
        cd_last_stat = r;
        switch (cd_cmd) {
        case 0xF2:
            cd_start_seek(0);
            break;
        case 0xE2:
            cd_start_seek(1);
            break;
        case 0xF6:
        case 0xE6:
        case 0xFB:
        case 0xEB:
            cd_ready_flag = 1;
            break;
        case 5:
        case 3:
        case 4:
            cd_ready_flag = 1;
            break;
        case 1:
            cd_getstat_result(r);
            break;
        case 0xF:
            cd_getparam_result(r);
            break;
        case 0xFE:
        case 0xEE:
            cd_start_read(r);
            break;
        case 0x50:
            cd_resume_done(r);
            break;
        case 0xB:
        case 0xC:
            cd_mute_done(r);
            break;
        case 0xF14:
            cd_toc_end_result(r);
            break;
        case 0x14:
            cd_toc_gettd_result(r);
            break;
        case 0x18:
            cd_cmd18_result(r);
            break;
        case 0xE:
        case 0x17:
            cd_setmode_done(r);
            break;
        case 0x13:
            cd_toc_gettn_result(r);
            break;
        case 0x19:
            cd_test_result(r);
            break;
        case 0xFFFF:
            B_DeliverEvent(0xF0000003, 0x200);
            break;
        case 7:
        case 9:
        case 0x15:
        case 0x1A:
        case 0xCCC:
            return;
        case 8:
        case 0x12:
        case 0x16:
        case 0xFFF:
        case 0xDDD:
            break;
        }
    }
}

// cc: unknown
void cd_int4_handler()
{
    if (cd_cmd == 0xF6 || cd_cmd == 0xFB || cd_cmd_resume == 0xF6 || cd_cmd_resume == 0xFB) {
        if (cd_dma_pending >= 0) {
            B_DeliverEvent(0xF0000003, 0x80);
        }
        if (cd_cmd == 0xF6 || cd_cmd == 0xFB) {
            cd_cmd = 0xFFFF;
        } else {
            cd_cmd_resume = 0xFFFF;
        }
    }
    if (cd_cmd == 0xE6 || cd_cmd == 0xEB || cd_cmd_resume == 0xE6 || cd_cmd_resume == 0xEB) {
        B_DeliverEvent(0xF0000003, 0x80);
        if (cd_cmd == 0xE6 || cd_cmd == 0xEB) {
            cd_cmd = 0xFFFF;
        } else {
            cd_cmd_resume = 0xFFFF;
        }
    }
    if (cd_cmd == 3 || cd_cmd == 4 || cd_cmd == 5) {
        B_DeliverEvent(0xF0000003, 0x80);
        cd_cmd = 0xFFFF;
        return;
    }
    if (cd_cmd == 0xFFFF) {
        B_DeliverEvent(0xF0000003, 0x200);
        return;
    }
    B_DeliverEvent(0xF0000003, 0x200);
}

// cc: unknown
void cd_int5_handler()
{
    int unused1;
    int unused2;
    int unused3;
    volatile int i;

    cd_error_code0 = *cd_reg1_b;
    cd_error_code1 = *cd_reg1_b;
    if (cd_cmd == 0x1A) {
        cd_getid_out2[0] = cd_error_code0;
        cd_getid_out2[1] = cd_error_code1;
        for (i = 2; i < 4; i++) {
            cd_getid_out2[i] = *cd_reg1_b;
        }
        cd_cmd_resume = 0xFFFF;
        cd_cmd = 0xFFFF;
        B_DeliverEvent(0xF0000003, 0x8000);
        return;
    }
    if (cd_cmd == 0xCCC) {
        cd_init_result = 2;
        return;
    }
    cd_toc_busy = 0;
    cd_cmd_resume = 0xFFFF;
    cd_cmd = 0xFFFF;
    B_DeliverEvent(0xF0000003, 0x8000);
}

// cc: unknown
void cd_irq_enable_18()
{
    *cd_reg0 = 1;
    *cd_reg2 = 0x18;
}

// cc: unknown
void cd_irq_enable_1f()
{
    *cd_reg0 = 1;
    *cd_reg2 = 0x1F;
}

// cc: unknown
int cd_irq_handler()
{
    int unused[4];
    struct IntrRegs *regs = cd_intr_regs;
    volatile int i;
    unsigned char irq;

    if (!(regs->mask & 4)) {
        return 0;
    }
    cd_irq_stat = regs->stat;
    if (!(cd_irq_stat & 4)) {
        return 0;
    }
    *cd_reg0_b = 1;
    irq = *cd_reg3_b & 7;
    regs->stat = -5;
    switch (irq) {
    case 1:
        cd_int1_handler();
        break;
    case 2:
        cd_int2_handler();
        break;
    case 3:
        cd_int3_handler();
        break;
    case 4:
        cd_int4_handler();
        break;
    case 5:
        cd_int5_handler();
        break;
    }
    *cd_reg0_b = 1;
    *cd_reg3_b = 7;
    for (i = 0; i < 4; i++) {
        *(volatile int *)0 = i;
    }
    return 1;
}

// cc: unknown
void cd_irq_return()
{
    B_ReturnFromException();
}

// cc: unknown
void cd_irq_return2()
{
    B_ReturnFromException();
}

// cc: unknown
void cd_mute_done()
{
    cd_cmd = cd_cmd_resume;
    cd_cmd_resume = 0xFFFF;
    B_DeliverEvent(0xF0000003, 0x20);
}

// cc: MASPSX
static inline void cd_poll_cb(volatile u8 *st, u8 *st1) {
    u8 saved = *CD_reg0 & 3;
    s32 res;
    while ((res = getintr()) != 0) {
        if ((res & 4) && CD_cbready != 0) {
            CD_cbready(*st1, CdReadyResult);
        }
        if ((res & 2) && CD_cbsync != 0) {
            CD_cbsync(*st, CD_syncResult);
        }
    }
    *CD_reg0 = saved;
}

// cc: gcc-2.5.7
static inline void cd_poll_interrupts(void)
{
    s32 event;
    u8 bank = *g_cd_reg0 & 3;
    while ((event = getintr()) != 0) {
        if ((event & 4) && g_cd_ready_cb != NULL) {
            g_cd_ready_cb(g_cd_status.ready, g_cd_ready_result_buf);
        }
        if ((event & 2) && g_cd_sync_cb != NULL) {
            g_cd_sync_cb(g_cd_status.sync, g_cd_sync_result_buf);
        }
    }
    *g_cd_reg0 = bank;
}

// cc: gcc-2.5.7
static inline void cd_publish_response(u8 *dst, u8 *src)
{
    s32 count;
    if (dst != NULL) {
        s32 end;
        count = 7;
        end = -1;
        do {
            u8 val = *src++;
            count--;
            *dst++ = val;
        } while (count != end);
    }
}

// cc: GCC 2.7.
static int cd_read(int nsec, int lba, unsigned char *buf)
{
    CdlLOC loc;
    CdIntToPos(lba, &loc);
    CdControl(2, (u_char *)&loc, 0);            /* CdlSetloc */
    CdRead(nsec, (u_long *)buf, 0x80);
    return (unsigned)CdReadSync(0, 0) < 1u;
}

// cc: unknown
void cd_read2_ready()
{
    B_DeliverEvent(0xF0000003, 0x40);
}

// cc: MASPSX
void cd_read_restore_sync() { int *p = &CdReadSavedSyncCallback; int a = *p; p -= 10; CdSyncCallback(a); p[9] = 0; }

// cc: cc1-psx-26
int cd_read_retry(int retry) {
    char mode;
    int mode2;
    CdSyncCallback(NULL);
    CdReadyCallback(NULL);
    if (CdStatus() & CdlStatShellOpen) {
        if ((VSync(-1) % 0x40) == 0) {
            puts("CdRead: Shell open...\n");
        }
        CdControlF(CdlNop, NULL);
        D_80032DBC.unk1C = VSync(-1);
        D_80032DBC.unk14 = -1;
        return D_80032DBC.unk14;
    }
    if (retry) {
        puts("CdRead: retry...\n");
        CdControl(CdlPause, NULL, NULL);
        if (!CdControl(CdlSetloc, CdLastPos(), NULL)) {
            return D_80032DBC.unk14 = -1;
        }
    }
    CdFlush();
    mode2 = D_80032DBC.mode;
    mode = mode2; // FAKE
    if ((char)mode2 != CdMode() || retry) {
        if (!CdControl(CdlSetmode, &mode, NULL)) {
            D_80032DBC.unk14 = -1;
            return D_80032DBC.unk14;
        }
    }
    D_80032DBC.unk20 = CdPosToInt(CdLastPos());
    CdReadyCallback(&cb_read);
    D_80032DBC.unk8 = D_80032DBC.unk4;
    CdControlF(CdlReadN, NULL);
    D_80032DBC.unk14 = D_80032DBC.sectors;
    D_80032DBC.unk18 = VSync(-1);
    return D_80032DBC.unk14;
}

// cc: unknown
void cd_read_sector_ready()
{
    if (cd_read_sectors_left > 0) {
        cd_read_last_dest = cd_read_dest;
        cd_read_sectors_left--;
        *cd_reg0_b = 0;
        *cd_reg0_b;
        *cd_reg3_b = 0;
        *cd_reg3_b;
        *cd_reg0_b = 0;
        *cd_reg3_b = 0x80;
        *cd_delay_reg = 0x20943;
        *cd_com_delay_reg = 0x132C;
        cdlib_dma_start(cd_read_dest, cd_read_sector_words);
        cd_read_dest += cd_read_sector_words * 4;
        if (cd_read_sectors_left == 0) {
            *cd_reg0_b = 0;
            cd_cmd = 0xFFF;
            *cd_reg1_b = 9;
        }
    } else if (cd_read_sectors_left == 0) {
        cd_read_sectors_left -= 1;
    }
}

// cc: gcc-2.5.7
static inline void cd_reset_hw(void)
{
    *g_cd_reg0 = 1;
    while (*g_cd_reg3_ptr & 7) {
        *g_cd_reg0 = 1;
        *g_cd_reg3_ptr = 7;
        *g_cd_reg2_ptr = 7;
    }
    g_cd_read_mode_val = 0;
    g_cd_status.ready = (g_cd_status.data = 0);
    g_cd_status.sync = 2;
    *g_cd_reg0 = 0;
    *g_cd_reg3_ptr = 0;
    *g_cd_com_delay_reg = 0x1325;
}

// cc: unknown
void cd_resume_done()
{
    cd_cmd = cd_cmd_resume;
    cd_cmd_resume = 0xFFFF;
    B_DeliverEvent(0xF0000003, 0x20);
}

// cc: gcc-2.5.7
static inline void cd_set_timeout(const char *name)
{
    g_cd_timeout_deadline = VSync(-1) + 0x1E0;
    g_cd_timeout_ticks = 0;
    g_cd_timeout_cmd_name[0] = name;
}

// cc: unknown
void cd_setmode_done()
{
    cd_cmd = cd_cmd_resume;
    B_DeliverEvent(0xF0000003, 0x20);
}

// cc: unknown
void cd_start_read()
{
    *cd_reg0_b = 0;
    if (!(cd_read_mode & 0x100)) {
        if (cd_cmd == 0xFE) {
            cd_cmd = 0xF6;
        } else {
            cd_cmd = 0xE6;
        }
        *cd_reg1_b = 6;
        return;
    }
    if (cd_cmd == 0xFE) {
        cd_cmd = 0xFB;
    } else {
        cd_cmd = 0xEB;
    }
    *cd_reg1_b = 0x1B;
}

// cc: gcc-2.5.7
static inline void cd_sync_disc(void)
{
    CdCallback saved_callback;
    s32 poll_count = 0;

    if (g_cd_sync_disc_state < g_cd_read_retry_max) {
        saved_callback = g_cd_sync_cb;
        g_cd_sync_cb = NULL;
        while (g_cd_read_sectors & 0x10) {
            if ((poll_count++ & 0xFF) == 0) {
                puts(g_str_bios_init_cd_opening_n);
            }
            CD_cw(1, NULL, NULL, 0);
        }
        while (CD_cw(0x16, g_cd_sync_disc_mode, NULL, 0) != 0) {
            CD_cw(1, NULL, NULL, 0);
            puts(g_str_bios_init_cd_closing_n);
        }
        g_cd_sync_cb = saved_callback;
        g_cd_sync_disc_state = g_cd_read_retry_max;
    }
}

// cc: unknown
void cd_toc_end_result()
{
    cd_toc_out[0] = *cd_reg1_b;
    cd_toc_out[1] = *cd_reg1_b;
    *cd_reg0_b = 0;
    cd_cmd = 0x13;
    *cd_reg1_b = 0x13;
}

// cc: unknown
void cd_toc_gettd_result()
{
    int st;
    unsigned char bcd;

    if (cd_toc_cur_track == cd_toc_last_track + 2) {
        cd_toc_out[0] = *cd_reg1_b;
        cd_toc_out[1] = *cd_reg1_b;
    } else {
        cd_toc_out[cd_toc_cur_track * 3 - 3] = *cd_reg1_b;
        cd_toc_out[cd_toc_cur_track * 3 - 2] = *cd_reg1_b;
    }
    if ((unsigned)(cd_toc_last_track + 1) < cd_toc_cur_track) {
        cd_cmd = 0xFFFF;
        B_DeliverEvent(0xF0000003, 0x20);
        return;
    }
    st = *cd_reg0_b;
    if ((st & 8) != 8) {
        cdlib_nop();
        return;
    }
    bcd = (unsigned char)(cd_toc_cur_track / 10 << 4) + cd_toc_cur_track % 10;
    if (cd_toc_cur_track == cd_toc_last_track + 1) {
        bcd = 0;
    }
    cd_toc_cur_track++;
    *cd_reg0_b = 0;
    *cd_reg2_b = bcd;
    cd_cmd = 0x14;
    *cd_reg1_b = 0x14;
}

// cc: unknown
void cd_toc_gettn_result()
{
    unsigned char a, b, v;
    unsigned char bcd;

    a = *cd_reg1_b;
    v = ((a >> 4) * 10 & 0xFF) + (a & 0xF);
    cd_toc_first_track = v;
    b = *cd_reg1_b;
    cd_toc_last_track = ((b >> 4) * 10 & 0xFF) + (b & 0xF);
    if ((*cd_reg0_b & 8) != 8) {
        cd_toc_cur_track = v;
        cdlib_nop();
        return;
    }
    cd_toc_cur_track = v + 1;
    bcd = (unsigned char)(v / 10 << 4) + v % 10;
    *cd_reg0_b = 0;
    *cd_reg2_b = bcd;
    cd_cmd = 0x14;
    *cd_reg1_b = 0x14;
}

// cc: unknown
void cd_toc_start_gettd()
{
    int status;

    status = *cd_reg0_b;
    if ((status & 8) != 8) {
        cdlib_nop();
        return;
    }
    cd_cmd = 0xF14;
    *cd_reg0_b = 0;
    *cd_reg2_b = 0;
    *cd_reg1_b = 0x14;
}

// cc: unknown
int cd_wait_response()
{
    int r, raw, status;

    do {
        *cd_reg0 = 1;
        raw = *cd_reg3;
        status = raw & 7;
        raw = status;
        if (status == 0) ;
    } while (status == 0);
    cd_ack_irq_flags();
    r = *cd_reg1;
    if (status == 5) {
        return -1;
    }
    return r;
}

// cc: unknown
int cd_wait_response2()
{
    int r, raw, status;

    do {
        *cd_reg0 = 1;
        raw = *cd_reg3;
        status = raw & 7;
        raw = status;
        if (status == 0) ;
    } while (status == 0);
    cd_ack_irq_flags();
    r = *cd_reg1;
    if (status == 5) {
        return -1;
    }
    return r;
}

// cc: unknown
void cdlib_nop()
{
}

// cc: MASPSX
static inline int check_alarm(const char **ac, const char ** sc, volatile u8 *st) {
    if (VSync(-1) > CD_timeout_deadline || CD_timeout_count++ > 0x3C0000) {
        PsyqPuts(CdTimeoutPrefixStr);
        {
            u8 s0_ = st[0];
            u8 s1_ = st[1];
            const char *x5 = sc[s1_];
            DebugPrintStub(
                CdTimeoutStatusFmt,
                CdWaitCallerName[0],
                ac[CD_com],
                sc[s0_],
                x5
            );
        }
        CD_flush();
        return -1;
    }
    return 0;
}

// cc: unknown
static __inline__ void copy8(u_char *dst, u_char *src) {
    long count;
    long end;

    if (dst == 0) {
        return;
    }

    count = 7;
    end = -1;
    do {
        *dst++ = *src++;
    } while (--count != end);
}

// cc: GCC 2.7.
extern void data_ready_callback(void)
{
    u_short *slot = (u_short *)(StRingAddr + (StRingIdx2 << 5));

    slot[0] = 2;
    fp_2 = *(CdlLOC *)(slot + 14);
    D_801489D4 = *(int *)(slot + 4);
    StRingIdx2 = StRingIdx1;
    if (StFunc1 != 0)
        ((void (*)())StFunc1)();
    StFinalSector = 0;
}

// cc: maspsx
static inline int data_timed_out(const char **commands, const char **events,
                                 int limit, CdInterruptEvents *state) {
    if (VSync(-1) > g_CdTimeoutDeadlineVsync || g_CdTimeoutPollCount++ > limit) {
        puts(g_CdTimeoutText);
        printf(g_CdTimeoutDetailFormat, g_CdTimeoutFuncName, commands[g_CdLastCom],
               events[state->sync], events[state->ready]);
        CD_flush();
        return -1;
    }
    return 0;
}

// cc: cc1-psx-26
static inline void def_cbread(u_char intr, u_char* result) {
    DeliverEvent(HwCdRom, EvSpDR);
}

// cc: cc1-psx-26
static inline void def_cbready(u_char intr, u_char* result) {
    DeliverEvent(HwCdRom, EvSpDR);
}

// cc: cc1-psx-26
static inline void def_cbsync(u_char intr, u_char* result) {
    DeliverEvent(HwCdRom, EvSpCOMP);
}

// cc: gcc-2.7.2-psx
void dma_execute(s32 id, void* addr, u32 blocks, u32 size, u32 control,
                 u_char arg5, u32 arg6) {
    s32 i;
    s32 temp;
    s32 temp2;
    u8 v;
    volatile s32 ret;
    volatile s32* ptr;

    for (i = 0; *(volatile u32*)(0x1F801088 + (id << 4)) & 0x01000000; i++) {
        if (i == 0x10000) {
            printf("DMA STATUS ERROR %x\n",
                   *(volatile u32*)(0x1F801088 + (id << 4)));
            break;
        }
    }
    if (arg5 == 1) {
        u8* q = (u8*)c011_dicr;
        v = q[2];
        v |= 1 << id;
        q[2] = v;
    } else {
        u8* q = (u8*)c011_dicr;
        v = q[2];
        v &= ~(1 << id);
        q[2] = v;
    }
    do {
        ret = *(volatile s32*)c011_dicr;
    } while (0);
    temp2 = id << 2;
    temp2 = temp2 + 3;
    temp = 1;
    temp = temp << temp2;
    ptr = &((volatile DMA_CONTROL*)0x1F801080)[id].madr;
    temp2 = *c011_dpcr;
    temp2 |= temp;
    *c011_dpcr = temp2;
    *ptr++ = (s32)addr;
    *ptr++ = (blocks << 16) | size;
    while (!(*c011_cd_reg0 & 0x40)) {
    }
    *ptr = control;
    do {
        ret = *ptr;
    } while (0);
}

// cc: MASPSX
s32 func_80049C80(void) {
    if (CD_init() != 0) {
        return 0;
    }
    return CD_initvol() == 0;
}

// cc: MASPSX
void func_80049CBC(void) {
    DeliverEvent(0xF0000003, 0x20);
}

// cc: MASPSX
void func_80049CE4(void) {
    DeliverEvent(0xF0000003, 0x40);
}

// cc: MASPSX
void func_80049D0C(void) {
    DeliverEvent(0xF0000003, 0x40);
}

// cc: unknown
static inline long getAlarm(void) {
    if (g_CdTimeoutDeadline < VSync(-1) ||
        g_CdTimeoutCounter++ > 0x3C0000) {
        puts(g_MsgCdTimeout);
        printf(g_FmtCdTimeoutState, ((CdAlarm *)&g_CdTimeoutDeadline)->name, g_CdCommandNames[g_CdLastCommand],
                      g_CdIntrNames[g_CdSyncStatus.sync], g_CdIntrNames[g_CdSyncStatus.ready]);
        CD_flush();
        return -1;
    }
    return 0;
}

// cc: GCC 2.7.
static inline int get_alarm(void)
{
    if (ALARM.deadline < VSync(-1) || _spin_bump() > 0x3c0000) {
        /* w53-a9 FALSIFIED HERE (90->93, +1 insn): the CD_datasync/CD_sync
         * split-local lever does NOT transfer to this shared get_alarm() copy
         * -- CD_cw's inlined instance is 4 insns SHORT of its oracle, i.e. a
         * different (structural) basin.  Re-probe after CD_cw's count is exact. */
        puts("CD timeout: ");
        printf("%s:(%s) Sync=%s, Ready=%s\n", ALARM.name,
               CD_comstr[CD_com], CD_intstr[Intr.sync], CD_intstr[Intr.ready]);
        CD_flush();
        return -1;
    }
    return 0;
}

// cc: cc1-psx-26
int getintr(void) {
    volatile char nReg;
    volatile Result_t buf;
    int i, j;
    int bHasError;

    *libcd_CDRegister0 = 1;

    nReg = *libcd_CDRegister3 & 0x7;

    if (nReg == 0) {
        return 0;
    }

    bHasError = 0;

    while (nReg != (*libcd_CDRegister3 & 7)) {
        nReg = *libcd_CDRegister3 & 0x7;
    }

    for (i = 0; i < 8; i++) {
        if ((*libcd_CDRegister0 & 0x20) == 0) {
            break;
        }
        buf[i] = *libcd_CDRegister1;
    }
    for (j = i; j < 8; j++) {
        buf[j] = 0;
    }

    *libcd_CDRegister0 = 1;
    *libcd_CDRegister3 = 7;
    *libcd_CDRegister2 = 7;
    if (nReg != 3 || D_80032C68[CD_com]) {
        if (!(CD_status & CdlStatShellOpen) && (buf[0] & CdlStatShellOpen)) {
            CD_nopen++;
        }
        CD_status = buf[0];
        CD_status1 = buf[1];
        bHasError = CD_status;
        bHasError &= (CdlStatError | CdlStatSeekError | CdlStatIdError |
                      CdlStatShellOpen);
    }
    if (nReg == 5) {
        puts("DiskError: ");
        if (D_80032AB0 > 0) {
            printf("com=%s,code=(%02x:%02x)\n", D_80032AC8[CD_com], CD_status,
                   CD_status1);
        }
    }
    switch (nReg) {
    case 3:
        if (bHasError) {
            Intr.sync = CdlDiskError;
            _memcpy(&D_80039260, &buf, sizeof(Result_t));
            return 2;
        }
        if (D_80032B68[CD_com]) {
            Intr.sync = CdlAcknowledge;
            _memcpy(&D_80039260, &buf, sizeof(Result_t));
            return 1;
        }
        Intr.sync = CdlComplete;
        _memcpy(&D_80039260, &buf, sizeof(Result_t));
        return 2;
    case 2:
        Intr.sync = bHasError ? CdlDiskError : CdlComplete;
        _memcpy(&D_80039260, &buf, sizeof(Result_t));
        return 2;
    case 1:
        if (bHasError && i == 1) {
            bHasError = 0;
        }
        Intr.ready = bHasError ? CdlDiskError : CdlDataReady;
        _memcpy(&D_80039268, &buf, sizeof(Result_t));
        *libcd_CDRegister0 = 0;
        *libcd_CDRegister3 = 0;
        return 4;
    case 4:
        Intr.ready = Intr.c = CdlDataEnd;
        _memcpy(&D_80039270, &buf, sizeof(Result_t));
        _memcpy(&D_80039268, &buf, sizeof(Result_t));
        return 4;
    case 5:
        Intr.sync = Intr.ready = CdlDiskError;
        _memcpy(&D_80039260, &buf, sizeof(Result_t));
        _memcpy(&D_80039268, &buf, sizeof(Result_t));
        return 6;
    default:
        puts("CDROM: unknown intr");
        printf("(%d)\n", nReg);
        return 0;
    }
}

// cc: GCC 2.7.
extern void init_ring_status(int base, unsigned count)
{
    unsigned i = 0;

    if (count == 0)
        return;
loop:
    *(int *)(StRingAddr + ((i + base) << 5)) = 0;
    i++;
    if (i < count)
        goto loop;
}

// cc: gcc-2.7.2-psx
static inline int loop(u_char com, u_char* param, u_char* result, int arg3) {
    int i;
    CdlCB cbprev = CD_cbsync;
    for (i = 3; i != -1; --i) {
        CD_cbsync = 0;

        if (com != 1 && (CD_status & CdlStatShellOpen) != 0) {
            CD_cw(CdlNop, 0, 0, 0);
        }

        if (param == 0 || D_80095F64[com] == 0 ||
            CD_cw(CdlSetloc, param, result, 0) == 0) {
            CD_cbsync = cbprev;
            if (CD_cw(com, param, result, arg3) == 0) {
                return 0;
            }
        }
    }

    CD_cbsync = cbprev;
    return -1;
}

// cc: cc1-psx-26
void mem2mem(s32* dst, s32* src, u32 num, u32 arg3) {
    u32 i;
    for (i = 0; i < num; i++) {
        *dst++ = *src++;
    }
}

// cc: cc1-psx-26
static void memcpy2(char* dst, char* src, size_t size) {
    while (size--) {
        *dst++ = *src++;
    }
}

// cc: GCC 2.7.
void *nfs4_CdArenaAlloc(u32 size,u32 align)
{
    u32 i=nfs4_cd_arena_index,used=nfs4_cd_arena_used,start,p;
    if(align==0)align=1;
    while(i<NFS4_CD_ARENA_COUNT){
        start=nfs4_cd_arena_start[i];
        p=(start+used+align-1)&~(align-1);
        if(p+size<=start+nfs4_cd_arena_size[i]){
            nfs4_cd_arena_index=i;
            nfs4_cd_arena_used=p+size-start;
            return(void *)p;
        }
        i++;
        used=0;
    }
    return 0;
}

// cc: GCC 2.7.
u32 nfs4_CdArenaCapacity(void)
{
    u32 i,total=0;
    for(i=0;i<NFS4_CD_ARENA_COUNT;i++)total+=nfs4_cd_arena_size[i];
    return total;
}

// cc: GCC 2.7.
void nfs4_CdArenaReset(void)
{
    nfs4_cd_arena_index=0;
    nfs4_cd_arena_used=0;
}

// cc: GCC 2.7.
int nfs4_CdEnterRace(void)
{
    int result=nfs4_GteEnterRace();
    nfs4_CdArenaReset();
    return result;
}

// cc: GCC 2.6.3
void psyq_cd_stream_ready_callback(u8 unused_event, u8* unused_result) {
    StCdInterrupt();
}

// cc: unknown
static void rescpy(void* _dst, void* _src, u32 _size) {
    char* pDst = (char*)_dst;
    char* pSrc = (char*)_src;

    if (pDst == 0)
        return;

    while (_size--) {
        *pDst++ = *pSrc++;
    }
}

// cc: unknown
static inline void setAlarm(char *name) {
    g_CdTimeoutDeadline = VSync(-1) + 0x3C0;
    g_CdTimeoutCounter = 0;
    g_CdTimeoutName = name;
}

// cc: GCC 2.7.
static inline void set_alarm(const char *name)
{
    (void)name;
    ALARM.deadline = VSync(-1) + 0x3c0;
    ALARM.counter = 0;
    ALARM.name = 0;
}
