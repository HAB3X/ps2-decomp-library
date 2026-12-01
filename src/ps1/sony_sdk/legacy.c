/* legacy: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
void CdAltDataCallback(s32 arg0) {
    DMACallback(3, arg0);
}

// cc: MASPSX
void CdAudioFade(u16 a0, int a1) {
    if (a1 >= 2) {
        u16 v = SoundState.x26C4;
        SoundState.x26C6 = a1;
        SoundState.x26C8 = 0;
        SoundState.x26CA = a0;
        SoundState.x26CC = v;
    } else {
        CdAudioSetVolume(a0);
        SoundState.x26C6 = 0;
        SoundState.x26C8 = 0;
        SoundState.x26CA = 0;
        SoundState.x26CC = 0;
        if (a0 == 0) {
            int r = SoundState.x269C;
            if (r != -1) {
                if (SoundState.x2670 != 1) {
                    SoundState.x2670 = 4;
                    SoundState.x2678 = 0;
                    SoundState.x26A8 = 0;
                    if (r == 2) CdAudioSetVolume(SoundState.x26CE);
                } else {
                    if (SoundState.x26B0 < 0x20) {
                        SoundState.x26B4 = 2;
                    } else {
                        SoundState.x2670 = 4;
                        SoundState.x2678 = 0;
                        SoundState.x26A8 = 0;
                    }
                }
            }
        }
    }
}

// cc: MASPSX
void CdAudioFadeStep()
{
  int d = SoundState.h26C6;
  int t;
  int v;
  int from;
  unsigned c;
  int to;
  if (d > 0)
  {
    c = SoundState.h26C8;
    if (((short) SoundState.h26C8) < d)
    {
      t = c + 1;
      to = SoundState.h26CA;
      from = SoundState.h26CC;
      v = (to - from) << 12;
      v = (v / d) * ((short) t);
      SoundState.h26C8 = t;
      if (v < 0)
      {
        v += 0xFFF;
      }
      v = (v >> 12) + from;
      CdAudioSetVolume(v & 0xFFFF, &SoundState, from);
      return;
    }
    SoundState.h26C6 = 0;
    CdAudioMute(d, &SoundState);
  }
}

// cc: MASPSX
void CdAudioFilterStep(void) {
    char sp[8];
    switch (SoundState.c) {
    case 0:
        sp[0] = 1;
        sp[1] = SoundState.a;
        if (CdControl(0xD, sp, 0) != 0) {
            SoundState.c++;
            return;
        }
        if (CdDiskReady(1) == 0x10) {
            SoundState.d = 1;
            SoundState.e = -3;
            SoundState.b = -1;
            SoundState.c = 0;
            return;
        }
        return;
    case 1:
        SoundState.b = -1;
        SoundState.c = 0;
        SoundState.e = 0;
        SoundState.g = SoundState.a;
        break;
    }
}

// cc: MASPSX
void CdAudioLoopStep(void) {
    switch (SoundState.x26A4) {
    case 0:
        SoundState.x2674 = 0;
        SoundState.x26A4 = 1;
        SoundState.x2664 = SoundState.x2684;
        SoundState.x266C = SoundState.x2698;
        break;
    case 1:
        if (SoundState.x2674 == 0) {
            CdAudioBeginPlay(1);
            SoundState.x26A4 = 2;
        }
        break;
    }
}

// cc: MASPSX
void CdAudioMute(void) {
    CdAudioFade(0, 0);
}

// cc: MASPSX
void CdAudioPauseStep()
{
    int r;
    switch (CdAudioFadeState) {
    case 0:
        SoundState.f269C = 2;
        CdAudioSetVolume(0);
        SoundState.f2678 = SoundState.f2678 + 1;
    case 1:
        if (CdSync(1, 0) == 0) break;
        SoundState.f2678 = SoundState.f2678 + 1;
    case 2:
        if (CdControl(9, 0, 0) == 0) break;
        goto inc;
    case 3:
        r = CdSync(1, 0);
        if (r == 2) {
    inc:
            SoundState.f2678 = SoundState.f2678 + 1;
        } else if (r == 5) {
            CdAudioFadeState = 1;
        }
        break;
    case 4:
        SoundState.f2670 = -1;
        SoundState.f2678 = 0;
        if (SoundState.f26B8 == 1) SoundState.f2694 = SoundState.f2688;
        break;
    }
}

// cc: MASPSX
void CdAudioPlayStep()
{
    int r;
    int pad[2];
    B *p;
    switch (CdAudioFadeState) {
    case 0:
        if (CdSync(1, 0) == 0) break;
        if (SoundState.f269C != -1) break;
        SoundState.f2678 = SoundState.f2678 + 1;
    case 1:
        if (CdControl(0x1B, 0, 0)) {
            SoundState.f2678 = SoundState.f2678 + 1;
            break;
        }
        if (CdDiskReady(1) == 0x10) {
            SoundState.f267C = 1;
            SoundState.f2680 = -2;
            SoundState.f2670 = -1;
            SoundState.f2678 = 0;
        }
        break;
    case 2:
        r = CdSync(1, 0);
        if (r == 2) {
            SoundState.f2678 = SoundState.f2678 + 1;
            CdAudioSetVolumeRaw(SoundState.h26C0);
        } else if (r == 5) {
            CdAudioFadeState = 1;
        }
        break;
    case 3:
        CdControl(1, 0, CdAudioStatusReportBuf);
        p = (B *)(CdAudioStatusReportBuf - 0x265C);
        if (*((unsigned char *)p + 0x265C) & 0x20) {
            p->f2678 = p->f2678 + 1;
            break;
        }
        p->f26A8 = p->f26A8 + 1;
        if (p->f26A8 >= 0x169) {
            p->f26B0 = p->f26B0 + 1;
            if (p->f26B0 >= 0x21) p->f26B0 = 0x20;
            p->f2678 = 0;
        }
        break;
    case 4:
        SoundState.f2670 = -1;
        SoundState.f2678 = 0;
        SoundState.f269C = 1;
        SoundState.f2680 = 0;
        SoundState.f26A8 = 0;
        SoundState.f26AC = 0;
        SoundState.f26B0 = 0;
        break;
    }
}

// cc: MASPSX
void CdAudioRequestPause()
{
    switch (SoundState.f269C) {
    case 0:
    case 1:
        if (SoundState.f2670 != 2) {
            SoundState.f2670 = 2;
            SoundState.f2678 = 0;
            SoundState.h26CE = SoundState.h26C4;
        }
        if (SoundState.f269C == 1) {
            SoundState.f26B8 = SoundState.f269C;
        } else {
            SoundState.f26B8 = 0;
            SoundState.f2694 = SoundState.f2664;
        }
        break;
    case 2:
        if (SoundState.f2670 != 3) {
            SoundState.f2670 = 3;
            SoundState.f26A4 = 0;
            SoundState.f2678 = 0;
        }
        break;
    }
    if (SoundState.f2670 == 1) {
        if (SoundState.f26B0 < 0x20) {
            SoundState.f26B4 = SoundState.f2670;
            return;
        }
        SoundState.f2670 = 2;
        SoundState.f2678 = 0;
        SoundState.h26CE = SoundState.h26C4;
    }
}

// cc: MASPSX
void CdAudioResumeStep(void) {
    switch (SoundState.x26A4) {
    case 0:
        CdAudioSetVolume(SoundState.x26CE);
        SoundState.x2664 = SoundState.x2694;
        SoundState.x2674 = 0;
        SoundState.x26A4++;
        break;
    case 1:
        if (SoundState.x2674 == 0) {
            if (SoundState.x26BC == 1) CdAudioBeginPlay(SoundState.x26A0);
            else SoundState.x2670 = -1;
            CdCloseStateStep = 0;
        }
        break;
    }
}

// cc: MASPSX
void CdAudioSetVolume(u16 a0) {
    s16 s;
    if (SoundState.v != a0) {
        SoundState.v = (u8)a0;
        s = (SoundState.v * CdMusicMasterVolume) / 16;
        SsSetSerialVol(0, s, s);
    }
}

// cc: MASPSX
void CdAudioSetVolumeRaw(s32 arg0) {
    s32 var_a0;
    u32 temp_a1;

    var_a0 = (arg0 & 0xFF) * CdMusicMasterVolume;
    if (var_a0 < 0) {
        var_a0 += 0xF;
    }
    temp_a1 = (u32) var_a0 >> 4;
    SsSetSerialVol(0, temp_a1, temp_a1);
}

// cc: MASPSX
void CdAudioStopStep()
{
    int r;
    switch (CdAudioFadeState) {
    case 0:
        SoundState.f269C = 4;
        SoundState.f26BC = 0;
        CdAudioSetVolumeRaw(0);
        SoundState.f2678 = SoundState.f2678 + 1;
    case 1:
        if (CdSync(1, 0) == 0) break;
        SoundState.f2678 = SoundState.f2678 + 1;
    case 2:
        if (CdControl(9, 0, 0) == 0) break;
        goto inc;
    case 3:
        r = CdSync(1, 0);
        if (r == 2) {
    inc:
            SoundState.f2678 = SoundState.f2678 + 1;
        } else if (r == 5) {
            CdAudioFadeState = 1;
        }
        break;
    case 4:
        SoundState.f269C = -1;
        SoundState.f2670 = -1;
        SoundState.f2678 = 0;
        PsyqBzero(SoundState.blk, 0x1C);
        break;
    }
}

// cc: MASPSX
void CdAudioUpdate(void) {
    s32 ready;
    AudioState *phaseState = &SoundState;
    u8 filter[2];
    CdLocation location;
    AudioState *var_v0;
    s32 temp_v1_2;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    register s32 temp_v0_2 __asm__("a2");
    s32 temp_v0_3;
    s32 rate;
    s32 temp_v0_4;
    register s32 temp_v0_5 __asm__("a2");
    s32 temp_v0_6;
    s32 temp_v1;
    s32 temp_v1_3;

    if (SoundState.sector2664 < 0) {
        switch (SoundState.action2670) {
        case 1:
            CdAudioPlayStep();
            break;
        case 2:
            CdAudioPauseStep();
            break;
        case 3:
            CdAudioResumeStep();
            break;
        case 4:
            CdAudioStopStep();
            break;
        case 5:
            CdAudioLoopStep();
            break;
        case 6:
            CdAudioFilterStep();
            break;
        }
        goto block_34;
    }
    switch (SoundState.phase2674) {
    case 0:
                if (CdSync(1, 0) != 0) {
                    SoundState.state269C = 0;
                    SoundState.timer26A8 = 0;
                    SoundState.phase2674 = (s32) ((u32) SoundState.phase2674 + 1U);
                    goto seek;
                }
                goto timeout;
    case 1:
seek:
        CdIntToPos(SoundState.sector2664, location.c);
        CdControlF(0x15, location.c);
        SoundState.phase2674 = (s32) ((u32) SoundState.phase2674 + 1U);
        goto block_34;
    case 2:
        ready = 2;
            temp_v0_2 = CdSync(1, 0);
            if (temp_v0_2 == ready) {
                filter[0] = 1;
                filter[1] = (u8) SoundState.filter266C;
                if (CdControlF(0xD, filter) != 0) {
                    SoundState.phase2674 = (s32) ((u32) SoundState.phase2674 + 1U);
                }
            } else if (temp_v0_2 == 5) {
                SoundState.phase2674 = 1;
                if (CdDiskReady(1) == 0x10) {
                    ready = -1;
                    SoundState.flag267C = 1;
                    goto block_27;
                }
            } else {
timeout:
                temp_v0_3 = (u32) phaseState->timer26A8 + 1U;
                phaseState->timer26A8 = temp_v0_3;
                if (temp_v0_3 >= 0x169) {
                    ready = -1;
block_27:
                    phaseState->flag2680 = ready;
                    CdFlush();
                    phaseState->sector2664 = ready;
                    phaseState->phase2674 = 0;
                }
            }
            goto block_34;
    case 3:
        ready = 2;
                temp_v0 = CdSync(1, 0);
                if (temp_v0 == ready) {
                    temp_v1 = SoundState.sector2664;
                    SoundState.sector2664 = -1;
                    SoundState.phase2674 = 0;
                    SoundState.state269C = -1;
                    SoundState.flag267C = 0;
                    SoundState.flag2680 = 0;
                    SoundState.sector2668 = temp_v1;
                    SoundState.position2688 = temp_v1;
                    SoundState.index2698 = (s32) SoundState.filter266C;
                    if (SoundState.state26AC == temp_v0) {
                        SoundState.state26AC = 0;
                    }
                } else if (temp_v0 == 5) {
                    SoundState.phase2674 = 1;
                }
                goto block_34;
    }
block_34:
    var_v0 = &SoundState;
    temp_a0 = var_v0->request26B4;
    if (temp_a0 != 0 && var_v0->action2670 == -1) {
        switch (temp_a0) {
        case 1:CdAudioRequestPause();CdAudioRequestState=0;break;
        case 2:CdAudioMute();CdAudioRequestState=0;break;
        default:CdAudioRequestState=0;break;
        }
    }
    if (SoundState.state269C == 1) {
        temp_v0_4 = SoundState.toc28C8[SoundState.bankA8CC][SoundState.index2698].position;
        SoundState.previous26DC = (s32) SoundState.tick26D8;
        SoundState.base26F0 = temp_v0_4;
        rate = SoundState.rate26F4;
        __asm__("" : : "r"(rate));
        if (rate != 0) {
            SoundState.tick26D8 = (s32) ((((u32) temp_v0_4 + 10U) * (u32) rate) / 600000U);
        } else {
            SoundState.tick26D8 = 0;
        }
        SoundState.tick26D0 = 0;
        SoundState.half26D2 = 0;
        temp_v1_2 = (u32) SoundState.tick26D8 - (u32) SoundState.previous26DC;
        SoundState.quarter26D4 = 0;
        if (temp_v1_2 == 1) {
            temp_a1 = (u32) SoundState.tick26D8 + (u32) SoundState.offset26E8;
            SoundState.tick26D0 = temp_v1_2;
            if (!(temp_a1 & 1)) {
                SoundState.half26D2 = temp_v1_2;
            }
            if (!(temp_a1 & 3)) {
                SoundState.quarter26D4 = temp_v1_2;
            }
        }
        if ((u32) SoundState.position2688 > (u32) SoundState.end2690) {
            if (SoundState.flag26A0 == 0) {
                SoundState.action2670 = 4;
                SoundState.step2678 = 0;
            } else if (SoundState.action2670 != 5) {
                SoundState.action2670 = 5;
                SoundState.timer26A4 = 0;
                DebugPrintStub(XaRepeatMsg, &SoundState);
            }
            CdAudioSetVolumeRaw(0);
        }
            if (SoundState.previous268C != SoundState.position2688) {
            SoundState.timer26A8 = 0;
        } else {
            SoundState.timer26A8 = (s32) ((u32) SoundState.timer26A8 + 1U);
        }
        if (SoundState.timer26A8 >= 0x1E) {
            SoundState.action2670 = 4;
            SoundState.step2678 = 0;
            SoundState.timer26A8 = 0;
        }
    }
    CdAudioFadeStep();
    SoundState.previous268C = (s32) SoundState.position2688;
    if ((u32) ((u32) SoundState.state269C - 1U) < 2U) {
        temp_v0_5 = CdSync(1, SoundState.status265C);
        switch (temp_v0_5) {
        case 0:
        case 1:
            break;
        case 2:
            if (CdLastCom() == 0x11) {
                temp_v0_6 = CdPosToInt(&SoundState.status265C[5]);
                if (temp_v0_6 > 0) {
                    SoundState.position2688 = temp_v0_6;
                }
            }
            CdControlF(0x11, 0);
            return;
        case 5:
            if (SoundState.state269C == 2) {
                CdAudioSetVolume(SoundState.volume26CE);
            }
            temp_v1_3 = SoundState.state269C;
            SoundState.state269C = -1;
            SoundState.action2670 = -1;
            SoundState.step2678 = 0;
            SoundState.state26AC = temp_v1_3;
            break;
        }
    }
}

// cc: MASPSX
void CdCommandCallback(void) {
    u8 *p=&CD_intr_status[1];
    u8 *q=p-1;
    s32 saved=*CD_reg0 & 3;
    s32 result;
    while((result=getintr())) {
        if(result & 4) {
            if(CD_cbready) {
                /* ASM_BARRIER: Load the byte argument before preparing its data-page argument. */
                register s32 argument=*p;
                /* ASM_BARRIER: Retain the callback's data-page argument for its call delay slot. */
                register u8 *page __asm__("$5");
                /* ASM_BARRIER: Materialize the callback data page only on its active path. */
                __asm__ volatile("" : : "r"(argument) : "$5");
                page=(u8 *)0x80110000U;
                /* ASM_BARRIER: Keep the data-page offset separate for call scheduling. */
                __asm__("" : "+r"(page));
                CD_cbready(argument,page+0x320);
            }
        }
        if(result & 2) {
            if(CD_cbsync) {
                /* ASM_BARRIER: Load the byte argument before preparing its data-page argument. */
                register s32 argument=*q;
                /* ASM_BARRIER: Retain the callback's data-page argument for its call delay slot. */
                register u8 *page __asm__("$5");
                /* ASM_BARRIER: Materialize the callback data page only on its active path. */
                __asm__ volatile("" : : "r"(argument) : "$5");
                page=(u8 *)0x80110000U;
                /* ASM_BARRIER: Keep the data-page offset separate for call scheduling. */
                __asm__("" : "+r"(page));
                CD_cbsync(argument,page+0x318);
            }
        }
    }
    *CD_reg0=saved;
}

// cc: MASPSX
void SpuGetVoiceVolume(u32 voice, u16 *left, u16 *right) {
    SpuVoiceRegisters *registers = (SpuVoiceRegisters *)(voice * 16 + (unsigned long)_spu_RXX);
    u16 raw_left = registers->left;
    u16 raw_right = registers->right;
    u32 value = raw_left & 0xFFFF;
    u32 half_range;
    u32 right_value;
    if (value >= 0x4000U) {
        half_range = 0x8000;
        *left = value - half_range;
    } else {
        *left = raw_left;
    }
    right_value = raw_right & 0xFFFF;
    if (right_value >= 0x4000U) {
        half_range = 0x8000;
        *right = right_value - half_range;
        return;
    }
    *right = raw_right;
}

// cc: MASPSX
void SsSetMono(void) {
    s32 value = 1;
    /* ASM_BARRIER: preserve the original assembler temporary as the address base. */
    register s16 *base __asm__("$1") = (s16 *)0x80110000U;
    /* PAL RAM mapping: _svm_stereo_mono is base plus 0xE8. */
    /* ASM_BARRIER: retain the address and value registers for the return-slot store. */
    __asm__("" : "=r"(base), "=r"(value) : "0"(base), "1"(value));
    base[(0xE8) / 2] = value;
}

// cc: MASPSX
s32 SsUtChangePitch(s32 raw_input, s32 bank, s32 program, s32 group, s32 unused, u32 first_input, u32 second_input)
{
    s32 raw_voice=raw_input;
    u32 first=(u16)first_input;
    u32 second=(u16)second_input;
    s32 voice, offset;
    s16 *state;
    u8 *byte_page;
    s32 selected_bank;
    s32 selected_program;
    /* ASM_BARRIER: stage the bank address in the eventual first selector argument. */
    register u8 *bank_page __asm__("$4");
    /* ASM_BARRIER: stage the program address after the incoming bank argument dies. */
    register u8 *program_page __asm__("$5");
    /* ASM_BARRIER: use the original temporary for the final selector address. */
    register u8 *group_page __asm__("$3");
    u16 pitch;
    /* ASM_BARRIER: prepare the first pitch argument before publishing the request. */
    register u32 pitch_first __asm__("$4");
    /* ASM_BARRIER: reuse v1 only after the pitch byte offset has been consumed. */
    register u8 *flags_page __asm__("$3");
    u8 flags;
    if ((u16)raw_voice >= 24) return -1;
    voice = (s16)raw_voice;
    offset = voice * sizeof(ChannelControlRow36);
    /* ASM_BARRIER: finish the row offset before replacing the incoming a0 value. */
    __asm__("" : : "r"(offset) : "$4");
    bank_page=(u8*)0x80110000U;
    /* ASM_BARRIER: retain the actual PAL bank-field page for indexed addressing. */
    __asm__("" : "+r"(bank_page));
    selected_bank=*(s16*)(bank_page+offset-0x6E0);
    if (selected_bank != (s16)bank) return -1;
    program_page=(u8*)0x80110000U;
    /* ASM_BARRIER: retain the actual PAL program-field page for indexed addressing. */
    __asm__("" : "+r"(program_page));
    selected_program=*(s16*)(program_page+offset-0x6E4);
    if (selected_program != (s16)program) return -1;
    group_page=(u8*)0x80110000U;
    /* ASM_BARRIER: retain the actual PAL group-field page for indexed addressing. */
    __asm__("" : "+r"(group_page));
    if (*(s16*)(group_page+offset-0x6EA) != (s16)group) return -1;
    _SsVmVSetUp(selected_bank, selected_program);
    pitch_first=first;
    state = D_8011010C.fields08;
    state[0] = 0x21;
    state[2] = raw_voice;
    /* ASM_BARRIER: publish the request halfwords before the fresh row-byte address. */
    __asm__("" : : : "$2","memory");
    byte_page=(u8*)0x80110000U;
    /* ASM_BARRIER: retain the PAL page for the row byte reloaded after selection. */
    __asm__("" : "+r"(byte_page));
    ((SpuPitchRequest*)((u8*)state-8))->instrument00=*(byte_page+offset-0x6E2);
    pitch = note2pitch2(pitch_first,second);
    *(u16 *)((voice * sizeof(SpuCachedVolumeEntry)) + (unsigned long)_svm_sreg_dirty.voices[0].pad04) = pitch;
    /* ASM_BARRIER: store pitch before reusing its offset register for fresh flags. */
    __asm__("" : : : "$3","memory");
    flags_page=(u8*)0x80110000U;
    /* ASM_BARRIER: retain the PAL flag page for the indexed load. */
    __asm__("" : "+r"(flags_page));
    flags=*(flags_page+voice-0x1E8);
    _svm_sreg_dirty.flags[voice]=flags|4;
    return 0;
}

// cc: MASPSX
s32 SsVabTransBody(const u16 *source,s32 raw) {
 s32 result;
 if((u16)raw<=16) {
  s32 bank=(s16)raw;
  /* ASM_BARRIER: Preserve the byte offset across both state-changing calls. */
  register u32 offset __asm__("$18");
  register u8 *flags __asm__("$3");
  u32 flag;
  /* ASM_BARRIER: Normalize the bank before creating the flag-page address. */
  __asm__("" : : "r"(bank) : "$3");
  flags=(u8*)0x80110000U;
  /* ASM_BARRIER: Expose the indexed flag load through its real PAL page. */
  __asm__("" : "+r"(flags));
  flag=*(u8*)(flags+bank+0x120);
  {s32 two=2;
  /* ASM_BARRIER: Keep the flag comparison constant independent of offset scaling. */
  __asm__("" : "+r"(two));
  if(flag==two) {
   register unsigned long allocation __asm__("$16");
   offset=(u32)bank*4;
   /* ASM_BARRIER: Finish scaling before materializing the allocation page. */
   __asm__("" : : "r"(offset) : "$16");
   allocation=0x80110000U;
   /* ASM_BARRIER: Read the actual allocation page into the preserved address register. */
   __asm__("" : "+r"(allocation));
   allocation=*(u32*)(allocation+offset+0x180);
   SpuSetTransferMode(0);
   if(SpuSetTransferStartAddr(allocation)) {
    register u8 *sizes __asm__("$5");
    /* ASM_BARRIER: Load the size page only after successful address programming. */
    __asm__("" : : : "$5");
    sizes=(u8*)0x80110000U;
    /* ASM_BARRIER: Expose the fresh size load in its outgoing argument register. */
    __asm__("" : "+r"(sizes));
    SpuWrite(source,*(u32*)(sizes+offset+0x138));
    result=bank;
    /* ASM_BARRIER: Capture the returned bank before publishing its success flag. */
    __asm__("" : "+r"(result));
    {
     register u8 *final __asm__("$1");
     u32 one=1;
     /* ASM_BARRIER: Materialize the success byte before its PAL page address. */
     __asm__("" : : "r"(one) : "$1");
     final=(u8*)0x80110000U;
     /* ASM_BARRIER: Keep the actual success-store address in the assembler temporary. */
     __asm__("" : "+r"(final));
     final+=result;
     final[0x120]=one;
    }
    return result;
   }
  }
 }
 }
 _spu_setInTransfer(0);
 return -1;
}

// cc: MASPSX
void _SsStart(s32 direct)
{
    s32 wait=999;
    u32 counter;
    register s32 period __asm__("$17");
    SpuTickCallback callback;
    register s32 interrupt __asm__("$4");
    u8 *setup;
    u8 *state;
    do {wait--;} while(wait>=0);
    counter=0xF2000002;
    period=0x44E8;
    setup=(u8 *)&_snd_seq_tick_env+RR_FIELD_OFFSET(SpuTickState20,flags);
    FLAG(setup,interrupt)=6;
    FLAG(setup,direct)=0;
    FLAG(setup,divided)=0;
    FIELD(setup,SpuTickCallback,previous)=0;
    switch(FIELD(setup,s32,selector)) {
    case 0:FLAG(setup,interrupt)=127;return;
    case 5:
        FLAG(setup,interrupt)=0;
        if(direct==0) FLAG(setup,direct)=1;
        else {counter=0xF2000003;period=1;}
        break;
    case 2:break;
    case 3:period=0x89D0;break;
    default:
        {
        register u8 *active=(u8 *)&_snd_seq_tick_env+RR_FIELD_OFFSET(SpuTickState20,active);
        if(*(s32 *)active!=0) return;
        {
            register s32 frequency=*(s32 *)(active-4);
            register u8 *parent=active-4;
            if(frequency<70) {
                register s32 quotient=0x204CC0/frequency;
                /* ASM_BARRIER: Capture the initialized quotient before the flag phase. */
                __asm__("" : : "r"(quotient));
                parent[RR_FIELD_OFFSET(SpuTickState20,flags)+1]++;
                /* ASM_BARRIER: Publish the divided flag before assigning the period. */
                __asm__("" : : "m"(parent[RR_FIELD_OFFSET(SpuTickState20,flags)+1]), "r"(quotient) : "$17");
                period=quotient;
            } else { register s32 quotient __asm__("$2")=0x409980/frequency;  period=quotient; }
        }
        }
    }
    state=(u8 *)&_snd_seq_tick_env+RR_FIELD_OFFSET(SpuTickState20,flags);
    if(FLAG(state,direct)) {
        EnterCriticalSection();
        VSyncCallback(FIELD(state,SpuTickCallback,callback));
    } else {
        EnterCriticalSection();
        ResetRCnt(counter);
        SetRCnt(counter,(u16)period,0x1000);
        interrupt=FLAG(state,interrupt);
        if(interrupt==0) {
            interrupt=0;
            /* ASM_BARRIER: Keep the initialized IRQ argument distinct from null. */
            __asm__("" : "+r"(interrupt));
            FIELD(state,SpuTickCallback,previous)=InterruptCallback(interrupt,0);
            interrupt=FLAG(state,interrupt);
            callback=_SsTickCallback;
        } else {
            callback=_SsTickCallbackDivided;
            if(FLAG(state,divided)==0) callback=FIELD(state,SpuTickCallback,callback);
        }
        InterruptCallback(interrupt,callback);
    }
    ExitCriticalSection();
}

// cc: MASPSX
void _SsTickCallback(void) {
 void (**p)() = D_800A4D44;
 /* ASM_BARRIER: keeps D_800A4D44 address in one register (lui+addiu) so p[-1] uses a negative offset */
 __asm__("" : "=r"(p) : "0"(p));
 if (p[0] != 0) p[0]();
 p[-1]();
}

// cc: MASPSX
void _SsTickCallbackDivided(void) {
    if (D_800A4D4C == 0) {
        /* ASM_BARRIER: Retain the assembler temporary for the state publication. */
        register u8 *page __asm__("$1");
        s32 one = 1;
        /* ASM_BARRIER: Materialize the state value before its store address. */
        __asm__ volatile("" : : "r"(one) : "$1", "memory");
        /* PAL mapping: page + 0x4D4C is &D_800A4D4C. */
        page = (u8 *)0x800A0000U;
        /* ASM_BARRIER: Expose the PAL store so it can fill the epilogue jump delay slot. */
        __asm__("" : "=r"(page) : "0"(page));
        *(s32 *)(page + 0x4D4C) = one;
    } else {
        /* ASM_BARRIER: Retain the assembler temporary for the state publication. */
        register u8 *page __asm__("$1");
        void (*callback)(void) = D_800A4D40;
        /* ASM_BARRIER: Snapshot the callback before materializing the state-store address. */
        __asm__ volatile("" : : "r"(callback) : "$1", "memory");
        /* PAL mapping: page + 0x4D4C is &D_800A4D4C. */
        page = (u8 *)0x800A0000U;
        /* ASM_BARRIER: Expose the PAL store so it can fill the callback call delay slot. */
        __asm__("" : "=r"(page) : "0"(page));
        *(s32 *)(page + 0x4D4C) = 0;
        callback();
    }
}

// cc: MASPSX
void _SsVmDamperOn(void) {
    s32 value = 2;
    /* ASM_BARRIER: preserve the original assembler temporary as the address base. */
    register s16 *base __asm__("$1") = (s16 *)0x80110000U;
    /* PAL RAM mapping: _svm_damper is base plus 0xA0. */
    /* ASM_BARRIER: retain the address and value registers for the return-slot store. */
    __asm__("" : "=r"(base), "=r"(value) : "0"(base), "1"(value));
    base[(0xA0) / 2] = value;
}

// cc: MASPSX
s32 _SsVmGetSeqLVol(s32 input) {
    s32 channel = input;
    u32 offset = (channel & 0xFF) * sizeof(ChannelValueRecordB0 *);
    /* ASM_BARRIER: preserve the indexed table-address computation in v1. */
    register ChannelValueRecordB0 **table __asm__("$3");
    /* ASM_BARRIER: reuse v1 for the loaded channel-record pointer. */
    register ChannelValueRecordB0 *record __asm__("$3");
    s32 group;
    /* ASM_BARRIER: form the pointer-table offset before materializing its base. */
    __asm__ volatile("" : : "r"(offset) : "$3");
    /* PAL table mapping: _ss_score is 0xF98 bytes below this page. */
    table = (ChannelValueRecordB0 **)0x80110000U;
    /* ASM_BARRIER: preserve the explicit table base through the indexed load. */
    __asm__("" : "=r"(table) : "0"(table));
    table += (s32)(offset / sizeof(*table));
    record = table[-0xF98 / 4];
    _svm_cur_vab_id = channel;
    /* ASM_BARRIER: record the channel id before decoding its row number. */
    __asm__ volatile("" : "=r"(channel) : "0"(channel) : "memory");
    group = (channel & 0xFF00) >> 8;
    record += group;
    return (s16)record->value58;
}

// cc: MASPSX
s32 _SsVmGetSeqRVol(s32 input) {
    s32 channel = input;
    u32 offset = (channel & 0xFF) * sizeof(ChannelValueRecordB0 *);
    /* ASM_BARRIER: preserve the indexed table-address computation in v1. */
    register ChannelValueRecordB0 **table __asm__("$3");
    /* ASM_BARRIER: reuse v1 for the loaded channel-record pointer. */
    register ChannelValueRecordB0 *record __asm__("$3");
    s32 group;
    /* ASM_BARRIER: form the pointer-table offset before materializing its base. */
    __asm__ volatile("" : : "r"(offset) : "$3");
    /* PAL table mapping: _ss_score is 0xF98 bytes below this page. */
    table = (ChannelValueRecordB0 **)0x80110000U;
    /* ASM_BARRIER: preserve the explicit table base through the indexed load. */
    __asm__("" : "=r"(table) : "0"(table));
    table += (s32)(offset / sizeof(*table));
    record = table[-0xF98 / 4];
    _svm_cur_vab_id = channel;
    /* ASM_BARRIER: record the channel id before decoding its row number. */
    __asm__ volatile("" : "=r"(channel) : "0"(channel) : "memory");
    group = (channel & 0xFF00) >> 8;
    record += group;
    return (s16)record->value5A;
}

// cc: MASPSX
s32 _SsVmGetSeqVol(s32 input, u16 *left, u16 *right) {
    s32 channel = input;
    u32 offset = (channel & 0xFF) * sizeof(ChannelValueRecordB0 *);
    /* ASM_BARRIER: preserve the indexed table-address computation in v1. */
    register ChannelValueRecordB0 **table __asm__("$3");
    ChannelValueRecordB0 *record;
    s32 group;
    s16 *last;
    /* ASM_BARRIER: form the pointer-table offset before materializing its base. */
    __asm__ volatile("" : : "r"(offset) : "$3");
    /* PAL table mapping: _ss_score is 0xF98 bytes below this page. */
    table = (ChannelValueRecordB0 **)0x80110000U;
    /* ASM_BARRIER: preserve the explicit table base through the indexed load. */
    __asm__("" : "=r"(table) : "0"(table));
    table += (s32)(offset / sizeof(*table));
    record = table[-0xF98 / 4];
    last = &_svm_cur_vab_id;
    *last = channel;
    
    group = (channel & 0xFF00) >> 8;
    record += group;
    *left = record->value58;
    *right = record->value5A;
    return *last;
}
