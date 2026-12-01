/* system: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: unknown
void Card_Clear_Hw_Events(void)
{
    for (int i = 0; i < 4; i++)
        TestEvent(card_hw_events[i]);
}

// cc: unknown
void Card_Clear_Sw_Events(void)
{
    for (int i = 0; i < 4; i++)
        TestEvent(card_sw_events[i]);
}

// cc: unknown
int Card_Create_File(const char *filename)
{
    int fd = open(filename, FCREAT | 1 << 16);
    if (fd >= 0)
        close(fd);
    return fd >= 0;
}

// cc: unknown
int Card_Info(int slot)
{
    _card_info(slot << 4);
    return Card_Wait_Sw_Event();
}

// cc: unknown
int Card_Is_Full(int slot)
{
    for (int i = 0; i < CARD_BLOCKS; i++)
        if (card_slots[slot].entries[i].status == CARD_EMPTY)
            return 0;
    return 1;
}

// cc: unknown
int Card_Wait(void)
{
    return Card_Wait_Sw_Event();
}

// cc: unknown
int Card_Wait_Hw_Event(void)
{
    for (;;) {
        if (TestEvent(card_hw_events[0]) == 1)
            return 0;
        if (TestEvent(card_hw_events[1]) == 1)
            return 1;
        if (TestEvent(card_hw_events[2]) == 1)
            return 2;
        if (TestEvent(card_hw_events[3]) == 1)
            return 3;
    }
}

// cc: unknown
int Card_Wait_Sw_Event(void)
{
    for (;;) {
        if (TestEvent(card_sw_events[0]) == 1)
            return 0;
        if (TestEvent(card_sw_events[1]) == 1)
            return 1;
        if (TestEvent(card_sw_events[2]) == 1)
            return 2;
        if (TestEvent(card_sw_events[3]) == 1)
            return 3;
    }
}

// cc: unknown
int Card_Write_File(const void *header, const char *filename, const void *data)
{
    int fd = open(filename, FWRITE);
    if (fd < 0)
        return 0;
    int ok = write(fd, header, CARD_HEADER_SIZE) == CARD_HEADER_SIZE && write(fd, data, CARD_DATA_SIZE) == CARD_DATA_SIZE;
    close(fd);
    return ok;
}

// cc: MASPSX
void PadClearPulse(int i) {
    PadPulseState18 *t = &PadPulseState[i];
    t->delay10[0] = 0;
    t->limit00[0] = 0;
    t->delay10[1] = 0;
    t->limit00[1] = 0;
    t->repeat04 = 0;
    t->once06 = 0;
    t->repeatTick08 = 0;
    t->onceTick0A = 0;
    t->repeatStep0C = 0;
    t->onceStep0E = 0;
}

// cc: MASPSX
void PadPollPort(int a0)
{
  int w11_r;
  int s3 = a0;
  int s2 = a0 * 16;
  int s0;
  int v1;
  ControllerState5C *s1 = &PlayerControllers[a0];
  s0 = PadGetState(s2);
  if (s0 == 0)
  {
    s1->input00.fields.type = 0;
    s1->protocol10 = -1;
    return;
  }
  if (PadInfoMode(s2, 2, 0) == 0)
    s1->kind1C = 0;
  else
    s1->kind1C = 1;
  if (s0 == 1)
    s1->flag1B = 0;
  if (s1->changed1E != 0)
  {
    if (s1->flag1B == 0)
      goto B;
    s1->flag1B = 0;
  }
  if (s1->flag1B != 0)
    return;
B:
  if (s0 == 2)
  {
    s1->flag40 = 0;
    s1->flag1B = 1;
    s1->changed1E = 0;
    return;
  }
  if (s0 != 6)
    return;
  { int t = PadInfoMode(s2, 1, 0); v1 = PadInfoMode(s2, 2, 0); s0 = t; }
  if (s0 == 0xE && v1 == 0x300)
  {
    PsyqBzero(&s1->flag40, 0x1C);
    s1->flag40 = 1;
    s1->protocol10 = 2;
    PadSetAct(s2, &s1->actuator44, 1);
    if (PadSetActAlign(s2, PadActAlignBytes) != 0)
    {
      s1->flag1B = 1;
      s1->changed1E = 0;
      PadSetRumbleFlags(s3, 3);
    }
    return;
  }
  if (s0 != 2)
  {
    s1->flag40 = 0;
    s1->protocol10 = 0;
    s0 = 0;
    s3 = PadInfoAct(s2, -1, s0);
    if (s3 == 1)
    {
      w11_r = PadInfoAct(s2, 0, 1);
      v1 = PadInfoAct(s2, 0, 2);
      if (w11_r == 4 && v1 == 3)
        s1->flag40 = s3;
    }
    PadSetAct(s2, &s1->output19[0], 2);
    if (PadSetActAlign(s2, PadDualShockActAlignCmd) == 0)
      return;
    s1->flag1B = 1;
    s1->changed1E = 0;
  }
  else
  {
    s1->protocol10 = -1;
    s1->flag40 = 0;
    s1->flag1B = 1;
  }
}

// cc: MASPSX
void PadRangeCheckSet(unsigned a, unsigned b, short c, short d) {
    PadPulseState18 *t;
    if (a >= 2) {
        DebugPrintStub(StrControllerNoErrorFmt, a);
    }
    if (b >= 2) {
        DebugPrintStub(StrActuatorNoErrorFmt, b);
    }
    t = &PadPulseState[a];
    t->delay10[b] = d;
    t->limit00[b] = c;
    t->active14 = 0;
    t->reserved16 = 0;
}

// cc: MASPSX
void PadRumbleStart(int i) {
    ControllerState5C *t = &PlayerControllers[i];
    t->rumbleActive50 = 1;
    PadSetRumbleFlags(i, 2);
    t->rumbleLevel49 = 0xF;
}

// cc: MASPSX
void PadRumbleStop(int i) {
    ControllerState5C *t = &PlayerControllers[i];
    t->rumbleActive50 = 0;
    t->rumbleLevel49 = 0;
    t->rumbleDir52 = 0;
}

// cc: MASPSX
void PadSetRumbleFlags(int i, int flags) {
    ControllerState5C *t = &PlayerControllers[i];
    if (flags & 1) {
        if (!(t->actuator44 & 0x40)) {
            t->rumbleFlags48 |= 0x40;
        }
    }
    if (flags & 2) {
        if (!(t->actuator44 & 0x80)) {
            t->rumbleFlags48 |= 0x80;
        }
    }
    if ((flags & 3) == 3) {
        t->rumble46 = 0;
        t->rumble47 = 0;
        t->rumbleActive50 = 0;
        t->rumbleLevel49 = 0;
    }
    if (flags == 4) {
        if (!(t->rumbleFlags48 & 4)) {
            t->rumble47 = t->position42;
            t->rumbleFlags48 |= 0x84;
        }
    }
}

// cc: MASPSX
void PadSetRumbleParams(s32 channel, s32 direction, s32 level) {
    ControllerState5C *controller = &PlayerControllers[channel];
    controller->rumbleDir52 = direction;
    controller->rumbleLevel49 = level;
}

// cc: MASPSX
void PadStartPulse(int i, int k, int v) {
    PadPulseState18 *t = &PadPulseState[i];
    switch (k) {
    case 0:
        t->repeat04 = 0;
        return;
    case 1:
        t->repeat04 = v + 1;
        t->repeatTick08 = 0;
        t->repeatStep0C = 0;
        t->active14 = 0;
        return;
    case 2:
        t->once06 = v + 1;
        t->onceTick0A = 0;
        t->onceStep0E = 0;
        t->active14 = 0;
        return;
    }
}

// cc: MASPSX
void PadUpdate(void) {
    PadPort28 *ports[2] = { &PadPorts[0], &PadPorts[1] };
    ControllerState5C *states[2] = { &PlayerControllers[0], &PlayerControllers[1] };
    s32 i;
    s16 val;

    for (i = 0; i < 2; i++) {
        if (ports[i]->type01 != states[i]->input00.fields.type) {
            states[i]->changed1E = 1;
            states[i]->protocol10 = -1;
        }
        states[i]->input00.fields.status = ports[i]->status00;
        states[i]->input00.fields.type = ports[i]->type01;
        if (ports[i]->status00 != 0) {
            PadActuatorInitStage[i] = 1;
            PadMotorActuatorCmd[i] = 0x22;
            PadPortConnectionFlags[i] |= 0x10;
        } else if (PadMotorActuatorCmd != NULL) {
            PadMotorActuatorCmd[i]--;
            if (ports[i]->type01 == 0x23) {
                u16 btn = ~((ports[i]->data02 << 8) | ports[i]->data03);
                if ((btn & 0x5000) == 0x5000 || (btn & 0xA000) == 0xA000 || (btn & 0x1C4)) {
                    PadActuatorInitStage[i] = 2;
                    PadMotorActuatorCmd[i] = 0x22;
                    PadPortConnectionFlags[i] |= 0x10;
                }
            }
        }
        PadPortConnectionFlags[i] >>= 1;
        if (PadPortConnectionFlags[i] != 0) {
            PadPort28 *port = ports[i];
            ControllerState5C *pad = states[i];
            port->type01 = 0;
            pad->input00.fields.type = 0;
        } else {
            PadActuatorInitStage[i] = 0;
        }
        if (states[i]->input00.fields.type != 0 && states[i]->protocol10 < 0) {
            if (states[i]->input00.fields.type == 0x41) {
                states[i]->protocol10 = 0;
            } else if (states[i]->input00.fields.type == 0x23) {
                states[i]->protocol10 = 1;
            } else if (states[i]->input00.fields.type == 0x73) {
                states[i]->protocol10 = 0;
            } else {
                states[i]->protocol10 = -1;
            }
        }
        switch (ports[i]->type01) {
        case 0x41:
            states[i]->previous04 = states[i]->input00.fields.buttons;
            states[i]->input00.fields.buttons = ~((ports[i]->data02 << 8) | ports[i]->data03);
            states[i]->edges08.fields.pressed = states[i]->input00.fields.buttons & ~states[i]->previous04;
            states[i]->released06 = states[i]->previous04 & (states[i]->input00.fields.buttons ^ states[i]->previous04);
            states[i]->steering20 = (((states[i]->input00.fields.buttons >> 13) & 1) - ((states[i]->input00.fields.buttons & 0x8000) ? 1 : 0)) * TwistRangeLimits[PadDigitalSteerSpeed] + 0x80;
            states[i]->pressure22 = (states[i]->input00.fields.buttons & 0x40) ? 0x6A : 0;
            states[i]->pressure24 = (states[i]->input00.fields.buttons & 0x80) ? 0x6A : 0;
            states[i]->pressure26 = (states[i]->input00.fields.buttons & 4) ? 0x6A : 0;
            states[i]->action28 = states[i]->edges08.fields.pressed & 0x820;
            states[i]->action2C = states[i]->edges08.fields.pressed & 0x40;
            states[i]->action30 = states[i]->edges08.fields.pressed & 0x20;
            states[i]->action34 = states[i]->edges08.fields.pressed & 0x40;
            states[i]->idleStage54 = 0;
            states[i]->idleTick58 = 0;
            break;
        case 0x23:
            states[i]->previous04 = states[i]->input00.fields.buttons;
            states[i]->input00.fields.buttons = ~((ports[i]->data02 << 8) | ports[i]->data03);
            states[i]->released06 = states[i]->previous04 & (states[i]->input00.fields.buttons ^ states[i]->previous04);
            states[i]->steering20 = ports[i]->analog04.bytes[0];
            states[i]->pressure22 = ports[i]->analog04.bytes[1] - Options.config.p[i].offset02;
            states[i]->pressure24 = ports[i]->analog04.bytes[2] - Options.config.p[i].offset04;
            states[i]->pressure26 = ports[i]->analog04.bytes[3] - Options.config.p[i].offset06;
            if (states[i]->pressure22 < 0) {
                states[i]->pressure22 = 0;
            }
            if (states[i]->pressure24 < 0) {
                states[i]->pressure24 = 0;
            }
            if (states[i]->pressure26 < 0) {
                states[i]->pressure26 = 0;
            }
            if (states[i]->steering20 >= 0xA3) {
                states[i]->input00.fields.buttons |= 0x2000;
            }
            if (states[i]->steering20 < 0x5E) {
                states[i]->input00.fields.buttons |= 0x8000;
            }
            if (states[i]->pressure22 >= 0x36) {
                states[i]->input00.fields.buttons |= 0x40;
            }
            if (states[i]->pressure24 >= 0x36) {
                states[i]->input00.fields.buttons |= 0x80;
            }
            if (states[i]->pressure26 >= 0x36) {
                states[i]->input00.fields.buttons |= 4;
            }
            states[i]->edges08.fields.pressed = states[i]->input00.fields.buttons & ~states[i]->previous04;
            states[i]->action28 = states[i]->edges08.fields.pressed & 0x840;
            states[i]->action2C = states[i]->edges08.fields.pressed & 0x80;
            states[i]->action30 = states[i]->edges08.fields.pressed & 0x40;
            states[i]->action34 = states[i]->edges08.fields.pressed & 0x80;
            states[i]->idleStage54 = 0;
            states[i]->idleTick58 = 0;
            break;
        case 0x73:
            states[i]->previous04 = states[i]->input00.fields.buttons;
            states[i]->input00.fields.buttons = ~((ports[i]->data02 << 8) | ports[i]->data03);
            states[i]->edges08.fields.pressed = states[i]->input00.fields.buttons & ~states[i]->previous04;
            states[i]->released06 = states[i]->previous04 & (states[i]->input00.fields.buttons ^ states[i]->previous04);
            states[i]->steering20 = ports[i]->analog04.bytes[2];
            states[i]->pressure22 = (states[i]->input00.fields.buttons & 0x40) ? 0x6A : 0;
            states[i]->pressure24 = (states[i]->input00.fields.buttons & 0x80) ? 0x6A : 0;
            states[i]->pressure26 = (states[i]->input00.fields.buttons & 4) ? 0x6A : 0;
            states[i]->action28 = states[i]->edges08.fields.pressed & 0x820;
            states[i]->action2C = states[i]->edges08.fields.pressed & 0x40;
            states[i]->action30 = states[i]->edges08.fields.pressed & 0x20;
            states[i]->action34 = states[i]->edges08.fields.pressed & 0x40;
            states[i]->axes14.word = ports[i]->analog04.word;
            states[i]->idleStage54 = 0;
            states[i]->idleTick58 = 0;
            break;
        case 0xE3:
            states[i]->previous04 = states[i]->input00.fields.buttons;
            states[i]->input00.fields.buttons = ~((ports[i]->data02 << 8) | ports[i]->data03);
            states[i]->edges08.fields.pressed = states[i]->input00.fields.buttons & ~states[i]->previous04;
            states[i]->released06 = states[i]->previous04 & (states[i]->input00.fields.buttons ^ states[i]->previous04);
            states[i]->position41 = ports[i]->analog04.bytes[0];
            states[i]->position42 = ports[i]->analog04.bytes[1];
            states[i]->position43 = ports[i]->analog04.bytes[2];
            states[i]->position45 = states[i]->position42;
            states[i]->previous4E = states[i]->position4C;
            states[i]->steering20 = states[i]->position4C = states[i]->position41 + ((s8)states[i]->position45 << 8);
            states[i]->pressure22 = (states[i]->input00.fields.buttons & 0x40) ? 0x6A : 0;
            states[i]->pressure24 = (states[i]->input00.fields.buttons & 0x80) ? 0x6A : 0;
            states[i]->pressure26 = (states[i]->input00.fields.buttons & 4) ? 0x6A : 0;
            states[i]->action28 = states[i]->edges08.fields.pressed & 0x820;
            states[i]->action2C = states[i]->edges08.fields.pressed & 0x40;
            states[i]->action30 = states[i]->edges08.fields.pressed & 0x20;
            states[i]->action34 = states[i]->edges08.fields.pressed & 0x40;
            states[i]->idleStage54 = 0;
            if (states[i]->previous04 == states[i]->input00.fields.buttons) {
                if (VSyncThreshold == 0x80) {
                    states[i]->idleTick58 += 1;
                } else {
                    states[i]->idleTick58 += 2;
                }
                if (states[i]->idleTick58 >= 0xBB9) {
                    states[i]->idleTick58 = 0xBB8;
                }
            } else {
                states[i]->idleTick58 = 0;
            }
            if (states[i]->idleTick58 >= 0xBB8) {
                states[i]->idleStage54 = 2;
            } else if (states[i]->idleTick58 >= 0xABF) {
                states[i]->idleStage54 = 1;
            }
            break;
        case 0x12:
            states[i]->previous04 = states[i]->input00.fields.buttons;
            states[i]->input00.fields.buttons = ~((ports[i]->data02 << 8) | ports[i]->data03);
            states[i]->edges08.fields.pressed = states[i]->input00.fields.buttons & ~states[i]->previous04;
            states[i]->released06 = states[i]->previous04 & (states[i]->input00.fields.buttons ^ states[i]->previous04);
            states[i]->axes14.word = ports[i]->analog04.word;
            states[i]->action28 = 0;
            states[i]->action2C = 0;
            states[i]->action30 = 0;
            states[i]->action34 = 0;
            states[i]->idleStage54 = 0;
            states[i]->idleTick58 = 0;
            break;
        default:
            if (PadActuatorInitStage[i] == 0) {
                PadActuatorInitStage[i] = 2;
            }
            states[i]->input00.fields.status = 1;
            states[i]->input00.fields.buttons = 0;
            states[i]->edges08.fields.pressed = 0;
            states[i]->edges08.fields.repeat = 0;
            states[i]->steering20 = 0x80;
            states[i]->pressure22 = 0;
            states[i]->pressure24 = 0;
            states[i]->pressure26 = 0;
            states[i]->action28 = 0;
            states[i]->action2C = 0;
            states[i]->action30 = 0;
            states[i]->action34 = 0;
            states[i]->idleStage54 = 0;
            states[i]->idleTick58 = 0;
            break;
        }
        states[i]->edges08.fields.repeat = states[i]->edges08.fields.pressed;
        if (states[i]->input00.fields.buttons == states[i]->previous04) {
            states[i]->repeatTick0C++;
            if (states[i]->repeatTick0C >= 0x22) {
                states[i]->edges08.fields.repeat = states[i]->input00.fields.buttons;
                states[i]->repeatTick0C = 0x1E;
            }
        } else {
            states[i]->repeatTick0C = 0;
        }
        switch (ports[i]->type01) {
        case 0x23:
            val = states[i]->steering20 - (Options.config.p[i].center00 + 0x80);
            if (val > 0) {
                val -= PadDeadzoneTable[Options.config.p[i].deadzone08];
                if (val < 0) {
                    val = 0;
                }
                if (val > TwistRangeLimits[Options.config.p[i].range0A]) {
                    val = TwistRangeLimits[Options.config.p[i].range0A];
                }
            } else {
                val += PadDeadzoneTable[Options.config.p[i].deadzone08];
                if (val > 0) {
                    val = 0;
                }
                if (val < -TwistRangeLimits[Options.config.p[i].range0A]) {
                    val = -TwistRangeLimits[Options.config.p[i].range0A];
                }
            }
            states[i]->steering3C = val;
            break;
        case 0xE3:
            val = states[i]->steering20;
            if (val > 0) {
                val -= WheelDeadzoneTable[Options.config.w[i].deadzone00];
                if (val < 0) {
                    val = 0;
                }
                if (val > PadRangeLimits[Options.config.w[i].range01]) {
                    val = PadRangeLimits[Options.config.w[i].range01];
                }
            } else {
                val += WheelDeadzoneTable[Options.config.w[i].deadzone00];
                if (val > 0) {
                    val = 0;
                }
                if (val < -PadRangeLimits[Options.config.w[i].range01]) {
                    val = -PadRangeLimits[Options.config.w[i].range01];
                }
            }
            states[i]->steering3C = (val << 7) / PadRangeLimits[Options.config.w[i].range01];
            break;
        case 0x73:
            val = states[i]->steering20 - 0x80;
            if (abs(val) < 0x18) {
                val = 0;
            }
            if (val > 0) {
                val -= 0x10;
            }
            if (val < 0) {
                val += 0x10;
            }
            states[i]->steering3C = (val * 0x7F) / 111;
            break;
        }
        if (states[i]->pressure22 >= 0x6B) {
            states[i]->pressure22 = 0x6A;
        }
        if (states[i]->pressure24 >= 0x6B) {
            states[i]->pressure24 = 0x6A;
        }
        if (states[i]->pressure26 >= 0x6B) {
            states[i]->pressure26 = 0x6A;
        }
    }
    PadStepPulse();
    PadUpdateRumble();
    for (i = 0; i < 2; i++) {
        PadPollPort(i);
    }
}

// cc: MASPSX
void PadUpdateRumble(void) {
    s32 i;
    s32 j;
    u8 mask;
    s32 t1;
    u8 t0;
    u8 a0;
    ControllerState5C *t;

    for (i = 0; i < 2; i++) {
        t = &PlayerControllers[i];
        for (j = 0; j < 2; j++) {
            mask = 1 << (j + 6);
            if (t->rumbleFlags48 & mask) {
                if (t->actuator44 & mask) {
                    t->actuator44 &= ~mask;
                } else {
                    t->actuator44 |= mask;
                    t->rumbleFlags48 &= ~mask;
                }
            } else if (t->actuator44 & mask) {
                s32 cond = (VSyncThreshold == 0x80) && !(t->position43 & mask);
                if (!cond) {
                    t->actuator44 &= ~mask;
                    t->rumble46 += t->rumble47;
                    t->rumble47 = 0;
                    t->rumbleFlags48 &= ~4;
                }
            }
        }
        t1 = t->actuator44 & 0xC0;
        t0 = t1;
        if (t->rumbleLevel49 >= 0x10) {
            t->rumbleLevel49 = 0xF;
        }
        a0 = (t->rumbleLevel49 * Options.config.w[i].rumble02) / 2;
        if (t->rumbleActive50 != 0) {
            if (t->rumbleDir52 != 0 && __builtin_abs((s16)t->position4C) < PadRangeLimits[Options.config.w[i].range01]) {
                if (a0 != 0) {
                    t0 = t1 | (1 << (t->rumbleDir52 + 3));
                }
            } else {
                if (t->rumbleDir52 != 0) {
                    t->rumbleDir52 = 0;
                }
                if (a0 != 0) {
                    t0 = t1 | 0x30;
                }
            }
        } else {
            if (a0 != 0) {
                t0 = t1 | (1 << (t->rumbleDir52 + 3));
            }
        }
        t->actuator44 = t0 | a0;
    }
}
