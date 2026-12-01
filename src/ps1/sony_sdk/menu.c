/* menu: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: MASPSX
int CardLoadStep(short a0, int a1) {
    int i;
    int r;
    int q;
    if (a0 > 0) {
        CardSaveDialogChoice = 0;
    }
    switch (CardSaveDialogChoice) {
    case 0:
        CardSavePromptId = 0;
        CardSaveDialogChoice = 1;
        break;
    case 1:
        CardSaveDialogChoice = 2;
        break;
    case 2:
        for (i = 0x1D; i >= 0; i--) {
        }
        if (CardTransferMode != 0x10) {
            r = CardReadFile((short)a1, 0, CardTargetFileName, SaveBuffer, 1);
        } else {
            r = CardReadFileAt((short)a1, 0, CardTargetFileName, SaveBuffer, 0x80, 0x280);
        }
        if (r == -1) {
            if (CardSavePromptId < 3) {
                CardSavePromptId = (unsigned short)CardSavePromptId + 1;
                break;
            }
            CardSaveDialogChoice = 5;
        } else {
            CardSaveDialogChoice = 3;
        }
        break;
    case 3:
        q = GetHwCardEvent();
        if (q != 0) {
            if (q == 1) {
                if (ApplySaveData(CardTransferMode) != 0) {
                    CardSaveDialogChoice = 4;
                } else {
                    CardSaveDialogChoice = 6;
                }
            } else {
                if (CardSavePromptId >= 3) {
                    CardSaveDialogChoice = 5;
                } else {
                    CardSaveDialogChoice = 1;
                    CardSavePromptId = (unsigned short)CardSavePromptId + 1;
                }
            }
        }
        break;
    case 4:
    case 5:
    case 6:
        break;
    }
    return CardSaveDialogChoice;
}

// cc: MASPSX
void CardMenuModeEnter(void) {
    unsigned long clearAddress;
    u16 clockLow;
    s32 selection;
    u16 modeRange;
    s16 bank;
    s32 ready;
    s32 i;
    s32 defaultChoice;
    u16 phase;

    if (GameModeType == 4) {
        UpdateLinkHandshake(2);
        if (LinkState == -1) {
            _sio_control(1, 1, 0);
        }
    }
    phase = SubmodeState;
    switch (phase) {
    case 0:
        SetDispMask(0);
        SetupDrawDispEnvs(0x20, 0x20, 0x20, 2);
        ModeFrame = 0;
        GpSaveSlotCursor = 0;
        CardPromptChoices[CardPromptIndex] = 3;
        /* ASM_BARRIER: finish the choice write before the clock read. */
        __asm__("" : : : "memory");
        __builtin_memcpy(&clockLow, &ActivePlayerIndex, sizeof(clockLow));
        bank = clockLow & 1;
        MenuActiveControllerIndex = bank;
        CardActivePort = bank;
        ClearScreenOverlayState();
        i = 23;
        clearAddress = CardTargetFileName;
        /* ASM_BARRIER: retain the real buffer address before its byte offset. */
        __asm__("" : "+r"(clearAddress));
        clearAddress += i;
        do {
            *(char *)clearAddress = 0;
            i--;
            clearAddress--;
        } while (i >= 0);
        CopyStringClearTail(CardTargetFileName,CardSaveFileName);
        selection = CardMenuOperation;
        /* ASM_BARRIER: keep the signed snapshot separate from the range read. */
        __asm__("" : "+r"(selection));
        modeRange = (u16)CardMenuOperation;
        modeRange = (u16)(modeRange - 6);
        if (selection == 0) {
            InitUiRow(0x22, 0xC, 0x40, 0x44, 0x20, 0, 0, 1, 0, 0x66);
            InitUiRow(0x23, 0xC, 0x68, 0x44, 0x20, 0, 0, 1, 0, 0x65);
            InitUiRow(0x24, 0xC, 0x90, 0x44, 0x20, 0, 0, 1, 0, 0x64);
            InitUiRow(0x25, 0xC, 0xB8, 0x44, 0x20, 0, 0, 1, 0, 0x55);
            MenuStateIndex = 0;
            CardTransferMode = 0;
            LoadMenuStatusPromptId = 0x1001A;
            SeqStartTrack(0);
        } else if (modeRange < 2U) {
            if (selection == 6) {
                InitUiRow(0x22, 0xC, 0x40, 0x44, 0x20, 0, 0, 1, 0, 0x66);
                InitUiRow(0x23, 0xC, 0x68, 0x44, 0x20, 0, 0, 1, 0, 0x65);
                InitUiRow(0x24, 0xC, 0x90, 0x44, 0x20, 0, 0, 1, 0, 0x55);
                LoadMenuStatusPromptId = 0x1001A;
            } else {
                InitUiRow(0x22, 0xC, 0x40, 0x44, 0x20, 0, 0, 1, 0, 0x66);
                InitUiRow(0x23, 0xC, 0x68, 0x44, 0x20, 0, 0, 1, 0, 0x55);
                LoadMenuStatusPromptId = 0x10012;
            }
            CardTransferMode = 0x10;
            MenuStateIndex = 0x29;
            InitBadgeRow(1, 0x80, 0x58, 0xA8, 0x80, 0, 0xE02);
            BadgeRows[1].half02 = 1;
            GarageExtraDefaultTimes[0] = -1;
            GarageExtraDefaultTimes[1] = -1;
            GarageExtraDefaultTimes[2] = -1;
        } else {
            if (selection == 1 || selection == 3 || selection == 5) {
                InitUiRow(0x22, 0xC, 0x40, 0x44, 0x20, 0, 0, 1, 0, 0x66);
                InitUiRow(0x23, 0xC, 0x68, 0x44, 0x20, 0, 0, 1, 0, 0x55);
                LoadMenuStatusPromptId = 0x10012;
                if (CardMenuOperation == 3) {
                    MenuStateIndex = 0x17;
                } else {
                    MenuStateIndex = 0x20;
                }
                InitBadgeRow(1, 0x80, 0x58, 0xA8, 0x80, 0, 0x702);
                BadgeRows[1].half02 = 1;
                CardTransferMode = (s16) (u16) CardMenuOperation;
            } else if (selection == 2) {
                LoadMenuStatusPromptId = 0x10016;
                InitUiRow(0x22, 0xC, 0x40, 0x44, 0x20, 0, 0, 1, 0, 0x65);
                InitUiRow(0x23, 0xC, 0x68, 0x44, 0x20, 0, 0, 1, 0, 0x55);
                MenuStateIndex = 0x21;
                CardTransferMode = selection;
            } else {
                LoadMenuStatusPromptId = 0x1001A;
            }
        }
        InitUiRow(0x26, 0x80, 0xE0, 0x1C, 0x20, 0, 0, 1, 0, 0x68);
        InitUiRow(0x27, 0x80, 0x108, 0x1C, 0x20, 0, 0, 1, 0, 0x69);
        InitBadgeRow(0, 0xC, 0x130, 0x128, 0x58, 0, 0);
        BadgeRows[0].half02 = 1;
        ResetScreenCounters();
        defaultChoice = 3;
        /* ASM_BARRIER: keep the initialized fill value apart from the count. */
        __asm__("" : "+r"(defaultChoice));
        DialogueSceneMode = 3;
        CardPromptIndex = 0;
        for (i = 2; i >= 0; i--) {
            CardPromptChoices[i] = defaultChoice;
        }
        CardReplayLoadedFlag = 0;
        for (i = 0; i < 3; i++) {
            SaveSlotSnapshots[i] = SaveSlotSelections[i];
        }
        SubmodeState = 1;
        break;
    case 1:
        ModeFrame = (ModeFrame + 1U);
        if (ModeIndex == phase) {
            SetDispMask(1);
        }
        ready = LoadMenuCarModelsStep();
        if (ready == phase) {
            SetDispMask(1);
            ModeGroup = ready;
            ModeIndex = 0x48;
            SubmodeState = 0;
        }
        break;
    }
    UpdateScreenFade(LoadMenuStatusPromptId);
    SetMenuFrameOptions(0, 1, 1);
}

// cc: MASPSX
void CardMenuModeUpdate(void) {
    ModeFrame += 1;
    if (GameModeType == 4) {
        UpdateLinkHandshake(2);
        if (LinkState == -1) {
            _sio_control(1, 1, 0);
        }
    }
    StepCardMenuStateMachine();
    UpdateBadgeRowAnim(0);
    if (CardMenuOperation == 3 || CardMenuOperation == 6 || CardMenuOperation == 7) {
        UpdateBadgeRowAnim(1);
    }
    UpdateScreenFade(LoadMenuStatusPromptId);
    SetMenuFrameOptions(1, 1, 1);
}

// cc: MASPSX
int CardSaveStep(short initialize, int port) {
    int index;
    int status;
    EmblemSaveData1380 *emblemSave;

    if (initialize > 0) {
        CardSaveStepState = 0;
    }
    switch (CardSaveStepState) {
    case 0:
        CardSaveRetryCount = 0;
        PsyqBzero(SaveBuffer, 0x1AA8);
        index = ExtraModeUnlockedFlag != 0;
        if (initialize == 1) {
            CardSaveIsMainData = 1;
            if (CardTransferMode < 0x10) {
                BuildCardHeaderStatic((CardFileHeader280 *)SaveBuffer, CardHeaderTitles[index], 0x250, 0x1FC, 0x254, 0x1D8, &CardExtraDataTitleBuf);
                BuildSaveData(CardTransferMode);
            } else if (CardTransferMode & 0x10) {
                BuildCardHeaderStatic((CardFileHeader280 *)SaveBuffer, CardTitleStrings[GpSaveSlotCursor], 0x250, 0x1FC, 0x254, 0x1D8, &CardSlotHeaderTitles[GpSaveSlotCursor]);
                BuildSaveData(CardTransferMode);
            } else if (CardTransferMode == 0x20) {
                *(CardFileImage4000 *)SaveBuffer = *(const CardFileImage4000 *)CdDirectoryBuffer;
            }
        } else if (initialize >= 2) {
            CardSaveIsMainData = 0;
            if (CardTransferMode < 0x10) {
                BuildCardHeaderStatic((CardFileHeader280 *)SaveBuffer, CardHeaderTitles[index], 0x250, 0x1FC, 0x254, 0x1D8, &CardExtraDataTitleBuf);
                BuildSaveData(CardTransferMode);
            } else if (CardTransferMode & 0x10) {
                BuildCardHeaderStatic((CardFileHeader280 *)SaveBuffer, CardTitleStrings[GpSaveSlotCursor], 0x250, 0x1FC, 0x254, 0x1D8, &CardSlotHeaderTitles[GpSaveSlotCursor]);
                BuildSaveData(CardTransferMode);
            } else if (CardTransferMode == 0x20) {
                *(CardFileImage4000 *)SaveBuffer = *(const CardFileImage4000 *)CdDirectoryBuffer;
            }
        }
        CardSaveStepState = 1;
        break;
    case 1:
        CardSaveStepState = 2;
        break;
    case 2:
        for (index = 0x1D; index >= 0; index--) {
        }
        if (CardTransferMode == 0x20) {
            status = CardWriteFile((short)port, 0, CardTargetFileName, SaveBuffer, 2, CardSaveIsMainData);
        } else {
            status = CardWriteFile((short)port, 0, CardTargetFileName, SaveBuffer, 1, CardSaveIsMainData);
        }
        if (status == -1) {
            if (CardSaveRetryCount < 3) {
                CardSaveRetryCount = (unsigned short)CardSaveRetryCount + 1;
                break;
            }
            CardSaveStepState = 5;
        } else {
            CardSaveStepState = 3;
        }
        break;
    case 3:
        index = GetHwCardEvent();
        if (index != 0) {
            if (index == 1) {
                CardSaveStepState = 4;
                switch (CardMenuOperation) {
                case 3:
                    SaveSlotSnapshots[GpSaveSlotCursor] = SelectionState;
                    for (index = 0; index < 3; index++) {
                        SaveSlotSelections[index] = SaveSlotSnapshots[index];
                    }
                    break;
                case 6:
                case 7:
                    emblemSave = (EmblemSaveData1380 *)SaveBuffer;
                    GarageExtraDefaultTimes[GpSaveSlotCursor] = emblemSave->editFrames280;
                    break;
                }
            } else {
                if (CardSaveRetryCount >= 3) {
                    CardSaveStepState = 5;
                } else {
                    CardSaveStepState = 1;
                    CardSaveRetryCount = (unsigned short)CardSaveRetryCount + 1;
                }
            }
        }
        break;
    case 4:
    case 5:
        break;
    }
    return CardSaveStepState;
}

// cc: MASPSX
void CardSlotUiNoop(void) {
}

// cc: maspsx
void MemCard_DrawProgress(void) {
    int i;
    int count;

    Draw_OffsetCursor(0, 10);
    Draw_FlushPrimList(g_MemCardProgressPrimList);
    if (g_MemCardProgressPrimList != 0x40) {
        count = MemCard_GetActiveProgressBlocks();
        i = 0;
        Draw_OffsetCursor(0x10, 0x14);
        while (i < 8) {
            if (i < count) {
                Draw_AllocSprite(0x83);
            } else {
                Draw_AllocSprite(0x82);
            }
            i++;
            Draw_OffsetCursor(0x10, 0);
        }
    }
}

// cc: maspsx
unsigned int MemCard_GetDialogMode(void) {
    return g_McDialogMode;
}

// cc: maspsx
void MemCard_InitSlotState(void) {
    int value = g_GeomOtZ[0];

    g_MenuSaveBgFadeState = 1;
    g_MenuSaveBgFadeStep = 1;
    g_MenuSaveBgFadeIndex = 0;
    g_MenuSaveBgFadeHeight = value;

    /* value is a zero-extended byte, so the < 0 arm is dead at runtime,
     * but it is what retail compiled (bgez). */
    if (value < 0) {
        g_MenuSaveBgFadeHeight = 1;
    } else if (value >= 0x21) {
        g_MenuSaveBgFadeHeight = 0x20;
    }
}

// cc: MASPSX
void PadStepPulse(void) {
    s32 port;
    u16 repeat_tick;
    u16 once_tick;
    const PulseRow *repeat_row;
    const PulseRow *once_row;

    for (port = 0; port < 2; port++) {
        ControllerState5C *output;
        PadPulseState18 *state;
        state = &PadPulseState[port];
        output = &PlayerControllers[port];
        if (Options.controls.pulse[port].disabled02 != 0) {
            /* ASM_BARRIER: retain the disabled-port path before the shared clear. */
            __asm__ ("" ::: "memory");
            output->output19[0] = 0;
            output->output19[1] = 0;
        } else {
            if (state->repeat04 != 0) {
                if (output->kind1C != 0) {
                    repeat_row = &PadPulseRepeatStepTable[state->repeat04 - 1][state->repeatStep0C];
                    output->output19[0] = repeat_row->first;
                    output->output19[1] = repeat_row->second;
                } else {
                    repeat_row = &PadPulseRepeatStepTable[state->repeat04 + 2][state->repeatStep0C];
                    output->output19[0] = 64;
                    output->output19[1] = repeat_row->first;
                }
                repeat_tick = ++state->repeatTick08;
                if ((s16)repeat_tick >= repeat_row->duration) {
                    state->repeatStep0C = (u16)state->repeatStep0C + 1;
                    if (repeat_row[1].duration < 0) {
                        state->repeatTick08 = 0;
                        state->repeatStep0C = 0;
                    }
                }
            } else {
                output->output19[0] = 0;
                output->output19[1] = 0;
            }
            if (state->once06 != 0) {
                if (output->kind1C != 0) {
                    once_row = &PadPulseOnceStepTable[state->once06 - 1][state->onceStep0E];
                    output->output19[0] = once_row->first;
                    output->output19[1] = once_row->second;
                } else {
                    once_row = &PadPulseOnceStepTable[state->once06 + 2][state->onceStep0E];
                    output->output19[0] = 64;
                    output->output19[1] = once_row->first;
                }
                once_tick = ++state->onceTick0A;
                if ((s16)once_tick >= once_row->duration) {
                    state->onceStep0E = (u16)state->onceStep0E + 1;
                    if (once_row[1].duration < 0) {
                        state->once06 = 0;
                        if (output->kind1C != 0) {
                            output->output19[0] = 0;
                        } else {
                            output->output19[0] = 64;
                        }
                        output->output19[1] = 0;
                    }
                }
            }
        }
    }
}
