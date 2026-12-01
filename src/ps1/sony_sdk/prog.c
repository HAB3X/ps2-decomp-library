/* prog: PS1 Sony SDK functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: PSYQ_4
VOID Card_blink_head(ULONG Mode)
{
    MWORK* pMw;    // local alias for the memory card work block pMwork
    SCHAR Phase;   // new pulse value; the step reverses at 0 and 0x0F

    pMw = pMwork;
    Phase = pMw->Mark_pulse + pMw->Mark_step;
    pMw->Mark_pulse = Phase;
    if (Phase == 0x0F || Phase == 0)
    {
        pMw->Mark_step *= -1;
    }
    if (pMw->Ident_sel != 0)
    {
        Mess_print(0x16, ((INT)((UINT)pMw->Mark_pulse << 24) >> 27) + 0x24, &card_mes_data[card_mes_ofs[67]], 0x44002);
    }
    else
    {
        Mess_print(0x16, ((INT)((UINT)pMw->Mark_pulse << 24) >> 27) + 0x24, &card_mes_data[card_mes_ofs[66]], 0x44002);
    }
}

// cc: PSYQ_4
UINT Card_check(INT Port)
{
    INT Tries;      // remaining polls
    UINT Status;    // card event code from the latest poll
    UINT Last;      // event code of the previous poll, 0xFF before the first

    Tries = 8;
    Last = 0xFF;
    Clear_event();
    do
    {
        if (_card_info(Port << 4) != 0)
        {
            Status = Get_card_event();
            if (Status == 3)
            {
                return 3;
            }
            if ((Status & 1) == 0 && Status == Last)
            {
                break;
            }
            Last = Status;
        }
    } while (--Tries != 0);

    if (Status == 2)
    {
        Card_clear(Port);
        Status = 0;
    }
    return Status;
}

// cc: PSYQ_4
INT Card_clear(INT Port)
{
    INT Tries;  // remaining clear attempts
    INT Event;  // card event code, starts as 2 (failure)

    Tries = 10;
    Event = 2;
    Clear_event2();
    do
    {
        if (_card_clear(Port << 4) != 0)
        {
            Event = Get_card_event2();
            if (Event == 0)
            {
                break;
            }
        }
    } while (--Tries != 0);
    return Event;
}

// cc: PSYQ_4
VOID Card_event_set(VOID)
{
    EnterCriticalSection();
    Ev0 = OpenEvent(0xF4000001, 4, 0x2000, (LONG (*)())0x0);
    Ev1 = OpenEvent(0xF4000001, 0x100, 0x2000, (LONG (*)())0x0);
    Ev2 = OpenEvent(0xF4000001, 0x2000, 0x2000, (LONG (*)())0x0);
    Ev3 = OpenEvent(0xF4000001, 0x8000, 0x2000, (LONG (*)())0x0);
    Ev10 = OpenEvent(0xF0000011, 4, 0x2000, (LONG (*)())0x0);
    Ev11 = OpenEvent(0xF0000011, 0x100, 0x2000, (LONG (*)())0x0);
    Ev13 = OpenEvent(0xF0000011, 0x8000, 0x2000, (LONG (*)())0x0);
    ExitCriticalSection();
    EnableEvent(Ev0);
    EnableEvent(Ev1);
    EnableEvent(Ev2);
    EnableEvent(Ev3);
    EnableEvent(Ev10);
    EnableEvent(Ev11);
    EnableEvent(Ev13);
}

// cc: PSYQ_4
UINT Card_format(INT Port)
{
    UCHAR Key[6];  // card device name with the port digit patched in

    memcpy(Key, Mc_fname_tmpl, 6);
    Key[2] += Port;
    return format((CHAR*)Key) ^ 1;
}

// cc: PSYQ_4
INT Card_format_check(INT Port)
{
    INT Tries;  // remaining polls
    INT Event;  // card event code from the latest poll

    // Event is left unassigned until the first card event sets it.
    Tries = 3;
    Clear_event();
    do
    {
        if (_card_load(Port << 4) != 0)
        {
            Event = Get_card_event();
            if (Event == 0)
            {
                return 0;
            }
        }
    } while (--Tries != 0);
    return Event;
}

// cc: PSYQ_4
VOID Card_mess_disp(INT Rno, INT Mode, UINT Cursor, INT Err_code)
{
    ULONG i;                  // visible file row
    ULONG Kido_flg;           // 1 when the background panel brightness ramps up
    ULONG No;                 // save slot number shown on this row
    ULONG Col;                // text colour index, shifted into the print attribute
    MWORK* p;                 // local alias for the memory card work block pMwork
    UCHAR Mess_work[67];      // row text build buffer, 0xFE terminated
    SAVE_BLOCK* pSave_info;   // save summary of the slot shown on this row
    UCHAR Disp_ofs;           // length of the row name prefix (offset of its 0xFE terminator)
    UCHAR* pMes;              // write position inside Mess_work
    UCHAR End_flg;            // set when the typing animation reaches the last character
    ULONG Win_flg;            // 1 when the identity window brightness ramps up
    ULONG Row;                // row y shared by the two number prints
    ULONG Lim;                // loop test copy of i

    p = pMwork;
    Kido_flg = 0;
    Win_flg = 0;
    switch (Rno)
    {
    case SLOT_CHECK:
        break;
    case SEL_SLOT:
        if (Mode == 0)
        {
            Mess_print((SHORT)Mess_center_x(5, 1), 0x40, MESS_STR(5), 0x4002);
            Mess_print((SHORT)Mess_center_x(3, 1), 0x90, MESS_STR(0), 0x4002);
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(6, 1), 0x40, MESS_STR(6), 0x4002);
            Mess_print((SHORT)Mess_center_x(3, 1), 0x90, MESS_STR(1), 0x4002);
        }
        Mess_print((SHORT)Mess_center_x(3, 1), 0x60, MESS_STR(2), 0x4002);
        Mess_print((SHORT)Mess_center_x(3, 1), 0x78, MESS_STR(3), 0x4002);
        Cursor_disp((SHORT)Mess_center_x(3, 1) - 0x10, Cursor * 0x18 + 0x60);
        break;
    case IDENT_SEL:
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 0x13, 0x2C, MESS_STR(68), 0x4002);
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 5, 0x40, MESS_STR(70), 0x4002);
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 5, 0x54, MESS_STR(71), 0x4002);
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 0x13, 0x78, MESS_STR(69), 0x4002);
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 5, 0x8C, MESS_STR(72), 0x4002);
        Mess_print((SHORT)Mess_center_x(0x46, 1) - 5, 0xA0, MESS_STR(73), 0x4002);
        Win_flg = 1;
        if (pMwork->Cdisp == 0)
        {
            if (Cursor != 0)
            {
                ((PRINT14_VA)Print14)((SHORT)Mess_center_x(0x46, 1) - 0x21, 0x78, 0, 0, (UCHAR*)"&", 0);
            }
            else
            {
                ((PRINT14_VA)Print14)((SHORT)Mess_center_x(0x46, 1) - 0x21, 0x2C, 0, 0, (UCHAR*)"&", 0);
            }
        }
        break;
    case OVERWRITE:
        Mess_print((SHORT)Mess_center_x(8, 1), 0xB2, MESS_STR(8), 0x4012);
        Mess_print(0x8B, 0xC4, MESS_STR(9), 0x4002);
        Mess_print(0x8B, 0xD6, MESS_STR(10), 0x4002);
        Cursor_disp(0x7B, Cursor * 0x12 + 0xC4);
        ((PRINT14_VA)Print14)((0x68 - (SHORT)Mess_width(0x22)) / 2 - 7, p->Cursor_old * 0x14 + 0x38, 3, 0, (UCHAR*)"&", 0);
    case FILE_SEL:
    case READY:
    case SAVE_MESS:
    case SAVE_MESS2:
    case SAVE:
    case SAVE_DEMO:
    case LOAD:
    case ERR_MESS2:
    case SCRL_UP:
    case SCRL_DOWN:
        Card_blink_head(Mode);
        for (i = 0; (Lim = i, (p->Scrl_cnt != 0) ? Lim < 6 : Lim < 5); i++)
        {
            if (Rno == SCRL_DOWN)
            {
                Col = 0;
                No = i + p->Scrl_ofs - 1;
            }
            else
            {
                Col = 0;
                No = i + p->Scrl_ofs;
            }
            if (No < 9)
            {
                Mess_work[0] = 0;
            }
            else
            {
                Mess_work[0] = (No + 1) / 10 + 12;
            }
            Mess_work[1] = (No + 1) % 10 + 12;
            Mess_work[2] = 0xFE;
            Mess_print((0x68 - (SHORT)Mess_width(0x22)) / 2 + 2, p->Scrl_cnt + (Row = i * 0x14 + 0x38), Mess_work, 0x4002);
            Mess_work[0] = 1;
            Mess_work[1] = 0xFE;
            Mess_print((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x19, p->Scrl_cnt + Row, Mess_work, 2);
            if (p->F_num[No] < 0xF)
            {
                pSave_info = &p->Save_info[No];
                if (pSave_info->Status_bak & 0x40000000)
                {
                    if (pSave_info->Pl_id & 1)
                    {
                        Memcpy(Mess_work, MESS_STR(34), 14);
                        Col = 2;
                    }
                    else
                    {
                        Memcpy(Mess_work, MESS_STR(33), 14);
                        Col = 4;
                    }
                }
                else
                {
                    if (pSave_info->Pl_id & 1)
                    {
                        Memcpy(Mess_work, MESS_STR(32), 14);
                        Col = 2;
                    }
                    else
                    {
                        Memcpy(Mess_work, MESS_STR(31), 14);
                        Col = 4;
                    }
                }
                if (pSave_info->Status_bak & 0x4000000)
                {
                    Col = 0;
                }
                if (pSave_info->Status_bak & 0x4000)
                {
                    if (pSave_info->Pl_id == 0)
                    {
                        Memcpy(Mess_work, MESS_STR(37), 14);
                    }
                    else
                    {
                        Memcpy(Mess_work, MESS_STR(38), 14);
                    }
                    if (pSave_info->Pl_id == 11)
                    {
                        Memcpy(Mess_work, MESS_STR(40), 14);
                    }
                    if (pSave_info->Pl_id == 14)
                    {
                        Memcpy(Mess_work, MESS_STR(39), 14);
                    }
                    if (pSave_info->Pl_id == 0x10)
                    {
                        Memcpy(Mess_work, MESS_STR(41), 14);
                    }
                    else
                    {
                        // reuses pMes as a pointer instead of indexing Mess_work directly
                        pMes = Mess_work;
                        pMes += Mc_slot_ofs[pSave_info->Pl_id];
                        *pMes += (UCHAR)pSave_info->Dummy16;
                    }
                    Col = 1;
                }
                if (pSave_info->Pl_id == 12)
                {
                    Memcpy(Mess_work, MESS_STR(35), 14);
                    Col = 3;
                }
                if (pSave_info->Pl_id == 13)
                {
                    Memcpy(Mess_work, MESS_STR(36), 14);
                    Col = 0;
                }
                pMes = Mess_work;
                Disp_ofs = 0;
                while (*pMes != 0xFE)
                {
                    pMes++;
                    Disp_ofs++;
                }
                // append the save count and area name; this part is printed one list-name width
                // right of the character name
                Memcpy(&Mess_work[Disp_ofs], MESS_STR(42), 4);
                Mess_work[Disp_ofs + 1] += pSave_info->Save_cnt / 10;
                Mess_work[Disp_ofs + 2] += pSave_info->Save_cnt % 10;
                Memcpy(&Mess_work[Disp_ofs + 4], MESS_STR(43 + pSave_info->Save_area), 0x18);
                if ((Rno == SAVE_DEMO) && (i == Cursor))
                {
                    End_flg = 0;
                    if (p->Input_wait == 1)
                    {
                        End_flg = (Mess_work[p->Cursor_x + 1] == 0xFE);
                    }
                    if (p->Cursor_x >= 0)
                    {
                        if (((UCHAR)(Mess_work[p->Cursor_x] + 0x12) < 2) || (Mess_work[p->Cursor_x] == 0xF0))
                        {
                            p->Cursor_x = p->Cursor_x + 1;
                        }
                        if (Cursor_x_old != p->Cursor_x)
                        {
                            if (Mess_work[p->Cursor_x] != 0)
                            {
                                Snd_se_stad(0x2220000, (VECTOR*)0);
                            }
                            else
                            {
                                Snd_se_stad(0x2240000, (VECTOR*)0);
                                p->Input_wait = 10;
                            }
                        }
                        Mess_work[p->Cursor_x + 1] = 0xFE;
                    }
                    else
                    {
                        Mess_work[0] = 0xFE;
                    }
                    if (Disp_ofs <= p->Cursor_x)
                    {
                        Mess_print((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x25 + (SHORT)Mess_width(0x22), (p->Scrl_cnt + 0x38) + i * 0x14, &Mess_work[Disp_ofs], 0x4002);
                    }
                    if (End_flg)
                    {
                        p->Cursor_x = -2;
                    }
                }
                else
                {
                    Mess_print((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x25 + (SHORT)Mess_width(0x22), (p->Scrl_cnt + 0x38) + i * 0x14, &Mess_work[Disp_ofs], 0x4002);
                }
                Mess_work[Disp_ofs] = 0xFE;
                Mess_work[Disp_ofs + 1] = 0;
            }
            else
            {
                if (p->Total_size == 0x1E000)
                {
                    Col = 3;
                }
                Memcpy(Mess_work, MESS_STR(17), 0xF);
            }
            Mess_print((0x68 - (SHORT)Mess_width(0x22)) / 2 + 0x25, (p->Scrl_cnt + 0x38) + i * 0x14, Mess_work, Col << 4 | 0x4002);
        }
        if (p->Port == 0)
        {
            Mess_print((SHORT)Mess_center_x(2, 1), 0x14, MESS_STR(2), 0x4002);
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(3, 1), 0x14, MESS_STR(3), 0x4002);
        }
        if ((Rno != ERR_MESS2) && (Rno != OVERWRITE) && (Rno != SAVE_DEMO))
        {
            Cursor_disp((0x68 - (SHORT)Mess_width(0x22)) / 2 - 7, Cursor * 0x14 + 0x38);
        }
        if ((Rno == ERR_MESS2) && ((Err_code == 2) || (Err_code == 3) || (Err_code == 7) || (Err_code == 8)))
        {
            ((PRINT14_VA)Print14)((0x68 - (SHORT)Mess_width(0x22)) / 2 - 7, p->Cursor_old * 0x14 + 0x38, 3, 0, (UCHAR*)"&", 0);
        }
        Kido_flg = 1;
        if (Rno != SAVE_DEMO)
        {
            if (p->Scrl_cnt != 0)
            {
                if (Main.pDb->Draw.ofs[1] == 0xF0)
                {
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[0][1]);
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[1][1]);
                }
                else
                {
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[0][0]);
                    AddPrim(G.pOt0 + 1, &p->Scrl_mask[1][0]);
                }
            }
            Mess_work[0] = 0xFE;
            Mess_work[1] = 0xFE;
            p->Scrl_disp++;
            if (p->Scrl_disp > 0x1F)
            {
                p->Scrl_disp = 0;
            }
            if ((p->Scrl_disp < 0x10) || (p->Scrl_cnt != 0))
            {
                if (p->Scrl_ofs != 0)
                {
                    Mess_work[0] = 0x9C;
                    Mess_print(0x99, 0x24, Mess_work, 2);
                }
                if (p->Scrl_ofs < 10)
                {
                    Mess_work[0] = 11;
                    Mess_print(0x99, 0x9C, Mess_work, 2);
                }
            }
        }
        break;
    case FORMAT_CHECK:
        if (p->Port == 0)
        {
            Mess_print((SHORT)Mess_center_x(2, 1), 0x14, MESS_STR(2), 0x4002);
        }
        else
        {
            Mess_print((SHORT)Mess_center_x(3, 1), 0x14, MESS_STR(3), 0x4002);
        }
        Mess_print((SHORT)Mess_center_x(0xB, 1), 0x40, MESS_STR(11), 0x4012);
        Mess_print((SHORT)Mess_center_x(0xD, 1), 0x60, MESS_STR(12), 0x4002);
        Mess_print((SHORT)Mess_center_x(0xD, 1), 0x78, MESS_STR(13), 0x4002);
        Cursor_disp((SHORT)Mess_center_x(0xD, 1) - 0x10, Cursor * 0x18 + 0x60);
        Card_blink_head(Mode);
        break;
    case USE_CARD:
        Mess_print((SHORT)Mess_center_x(0xF, 1), 0x60, MESS_STR(14), 0x4002);
        Mess_print((SHORT)Mess_center_x(0xF, 1), 0x78, MESS_STR(15), 0x4002);
        Cursor_disp((SHORT)Mess_center_x(0xF, 1) - 0x10, Cursor * 0x18 + 0x60);
        break;
    case ERR_MESS:
        if (Err_code != 4)
        {
            if (pMwork->Port == 0)
            {
                Mess_print((SHORT)Mess_center_x(2, 1), 0x14, MESS_STR(2), 0x4002);
            }
            else
            {
                Mess_print((SHORT)Mess_center_x(3, 1), 0x14, MESS_STR(3), 0x4002);
            }
        }
        Card_blink_head(Mode);
        Mess_print((SHORT)Mess_center_x(Err_code + 0x14, 1), 0x60, MESS_STR(Err_code + 20), 0x4012);
        break;
    case EXIT_CHECK:
        Mess_print((SHORT)Mess_center_x(0x12, 1), 0x40, MESS_STR(18), 0x4012);
        Mess_print((SHORT)Mess_center_x(0x12, 1), 0x54, MESS_STR(19), 0x4012);
        Mess_print((SHORT)Mess_center_x(10, 1), 0x74, MESS_STR(9), 0x4002);
        Mess_print((SHORT)Mess_center_x(10, 1), 0x8C, MESS_STR(10), 0x4002);
        Cursor_disp((SHORT)Mess_center_x(10, 1) - 0x10, Cursor * 0x18 + 0x74);
        break;
    }
    if (Kido_flg)
    {
        p->Bg_kido += 3;
        if (p->Bg_kido > 0x1E)
        {
            p->Bg_kido = 0x1E;
        }
    }
    else
    {
        p->Bg_kido = 0;
    }
    if (Win_flg != 0)
    {
        p->Win_kido += 3;
        if (p->Win_kido > 0x1E)
        {
            p->Win_kido = 0x1E;
        }
    }
    else
    {
        p->Win_kido = 0;
    }
    Cursor_x_old = p->Cursor_x;
    Fade_adjust(1, p->Win_kido << 7, 0, &p->Win_rect[0]);
    Fade_adjust(2, p->Win_kido << 7, 0, &p->Win_rect[1]);
    Fade_adjust(3, p->Bg_kido << 7, 0, &p->Bg_rect);
}

// cc: PSYQ_4
VOID Card_mess_make(VOID* Mess, ULONG Save_data, CHAR Cursor)
{
    tagGLOBAL* pG;  // local alias for the global state G

    (VOID)Save_data;
    pG = &G;
    Cursor++;

    if ((G.System_flg & SYS_EX_BATTLE) != 0)
    {
        if ((pG->SaveData.Pl_id & 1) != 0)
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x8c\x82\x81\x82\x89\x82\x92\x82\x85\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        else
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x6b\x82\x85\x82\x8f\x82\x8e\x81\x40\x81\x40\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        if (pG->SaveData.Pl_id == 0x0B)
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x88\x82\x92\x82\x89\x82\x93\x81\x40\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        if (pG->SaveData.Pl_id == 0x0E)
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x60\x82\x84\x82\x81\x81\x40\x81\x40\x81\x40\x82\x4f\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        if (pG->SaveData.Pl_id == 0x10)
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x48\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        else
        {
            ((UCHAR*)Mess)[0x1D] = ((UCHAR*)Mess)[0x1D] + (CHAR)pG->SaveData.Sce_timer;
        }
    }
    else
    {
        if (G.SaveData.Pl_id != 0xC && G.SaveData.Pl_id != 0xD)
        {
            if ((G.SaveData.Status_bak & 0x40000000) != 0)
            {
                if ((G.SaveData.Pl_id & 1) != 0)
                {
                    Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x8c\x82\x81\x82\x89\x82\x92\x82\x85\x82\x61\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
                }
                else
                {
                    Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x6b\x82\x85\x82\x8f\x82\x8e\x82\x61\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
                }
            }
            else if ((G.SaveData.Pl_id & 1) != 0)
            {
                Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x62\x82\x8c\x82\x81\x82\x89\x82\x92\x82\x85\x82\x60\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
            }
            else
            {
                Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x6b\x82\x85\x82\x8f\x82\x8e\x82\x60\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
            }
        }
        else if (G.SaveData.Pl_id == 0xC)
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x67\x82\x95\x82\x8e\x82\x8b\x81\x40\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
        else
        {
            Memcpy(Mess, "\x82\x71\x82\x64\x82\x51\x81\x40\x81\x40\x82\x4f\x82\x4f\x81\x44\x82\x73\x82\x8f\x82\x86\x82\x95\x81\x40\x81\x40\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x26);
        }
    }
    if ((UCHAR)Cursor >= 10)
    {
        ((UCHAR*)Mess)[0x0B] = ((UCHAR*)Mess)[0x0B] + (UCHAR)Cursor / 10;
    }
    else
    {
        Memcpy((UCHAR*)Mess + 10, "\x81\x40", 2);
    }
    if ((pG->SaveData.Status_bak & 0x4000000) != 0)
    {
        Memcpy((UCHAR*)Mess + 8, "\x82\x64", 2);
    }
    if ((pG->SaveData.Status_bak & 0x20000000) != 0)
    {
        Memcpy((UCHAR*)Mess + 8, "\x82\x71", 2);
    }
    if ((pG->SaveData.Status_bak & 2) != 0)
    {
        Memcpy((UCHAR*)Mess + 8, "\x82\x74", 2);
    }
    if ((pG->SaveData.Status_bak & 0x4000) != 0)
    {
        Memcpy((UCHAR*)Mess + 8, "\x82\x61", 2);
    }
    ((UCHAR*)Mess)[0x0D] = ((UCHAR*)Mess)[0x0D] + (UCHAR)Cursor % 10;
    ((UCHAR*)Mess)[0x21] = ((UCHAR*)Mess)[0x21] + (CHAR)(pG->SaveData.Save_cnt / 10);
    ((UCHAR*)Mess)[0x23] = ((UCHAR*)Mess)[0x23] + (CHAR)(pG->SaveData.Save_cnt % 10);
    Memcpy((UCHAR*)Mess + MC_HDR_NAME_OFS, Save_area[pG->SaveData.Save_area], 0x1B);
}

// cc: PSYQ_4
BOOL Card_poll(INT Port)
{
    MWORK* pMw;  // local alias for the memory card work block pMwork

    pMw = pMwork;
    if (_card_info(Port << 4) != 0)
    {
        pMw->Card_poll_req = 1;
        return pMw->Card_ready != 0;
    }
    return 0;
}

// cc: PSYQ_4
ULONG Card_read(VOID* Head, CHAR* Name, size_t Cap, off_t Offset)
{
    CHAR Fname[32];  // full card file path: device name plus file name
    INT Fd;          // open file descriptor
    UINT Attempt;    // retry counter

    memcpy(Fname, Mc_fname_tmpl, 6);
    memset(Fname + 6, 0, 26);
    Fname[2] += pMwork->Port;
    strcpy(Fname + 5, Name);

    for (Attempt = 0; Attempt < 3; Attempt++)
    {
        Fd = open(Fname, 1);
        if (Fd != -1 && lseek(Fd, Offset, 0) != -1 && read(Fd, Head, Cap) == Cap)
        {
            close(Fd);
            return 0;
        }
    }
    return 2;
}

// cc: PSYQ_4
VOID Card_search(CHAR Port, CFILE_INFO* Buff, CHAR* Pattern)
{
    struct DIRENTRY Dir;  // directory entry returned by firstfile/nextfile
    CHAR Fname[32];       // card device path plus the search pattern
    UINT i;               // file entry index

    memcpy(Fname, Mc_fname_tmpl, 6);
    memset(Fname + 6, 0, 26);
    strcpy(Fname + 5, Pattern);
    Fname[2] += Port;

    Buff->num = 0;
    Buff->total_size = 0;
    if (firstfile(Fname, &Dir) == &Dir)
    {
        do
        {
            strcpy((CHAR*)Buff->title[Buff->num], (CHAR*)Dir.name);
            Buff->size[Buff->num] = Dir.size;
            Buff->total_size += Dir.size;
            Buff->num++;
        } while (nextfile(&Dir) == &Dir);
    }

    for (i = 0; i < 15; i++)
    {
        if (i < Buff->num)
        {
            Buff->title[i][20] = 0;
        }
        else
        {
            Buff->title[i][0] = 0;
        }
    }
}

// cc: PSYQ_4
ULONG Card_write(VOID* Head, CHAR Port, CHAR* Name, CHAR* Title, UINT Cap)
{
    UCHAR Verify[512];  // read-back buffer for the write check
    CHAR Fname[32];     // full card file path: device name plus file name
    INT Fd;             // open file descriptor
    INT Try;            // open/write retry counter
    UINT Wrote;         // bytes written by write()
    UINT Attempt;       // whole write-and-verify attempt counter
    LONG Got;           // bytes read back by the verify read
    UINT Blocks;        // whole 8 KB card blocks in Cap

    memcpy(Fname, Mc_fname_tmpl, 6);
    memset(Fname + 6, 0, 26);

    Blocks = Cap >> 13;
    if ((Cap & 0x1FFF) != 0)
    {
        ((_CARD*)Head)->blockEntry = Blocks + 1;
    }
    else
    {
        ((_CARD*)Head)->blockEntry = Blocks;
    }
    Fname[2] += Port;
    strcpy(Fname + 5, Name);
    strcpy(((_CARD*)Head)->title, Title);

    Fd = open(Fname, ((UINT)((_CARD*)Head)->blockEntry << 16) | 0x200);
    close(Fd);

    for (Attempt = 0; Attempt < 3; Attempt++)
    {
        for (Try = 3; (Fd = open(Fname, 2)) == -1; )
        {
            if (--Try == 0)
            {
                return 1;
            }
        }
        for (Try = 3; (Wrote = write(Fd, Head, Cap)) != Cap; )
        {
            if (--Try == 0)
            {
                return 2;
            }
        }
        close(Fd);

        Fd = open(Fname, 1);
        if (Fd == -1)
        {
            return 2;
        }
        Got = read(Fd, Verify, 0x200);
        close(Fd);

        if (Got == 0x200)
        {
            return 0;
        }
    }
    return 2;
}

// cc: PSYQ_4
VOID Cardaccess_exit(INT Param)
{
    ULONG Status;  // fade status polled until the fade-out completes

    Fade_off(1);
    Fade_off(2);
    Fade_off(3);
    Fade_set(0x200, 0x1800, 7, 1);
    while (Status = Fade_status(0), Status == 0)
    {
        Task_sleep(1);
    }
    Fade_set(0x200, 0, 7, 1);
    Fade_adjust(0, 0x7FFF, 0xFFFFFF, (RECT*)0);
    Task_sleep(1);
    if (Param == 0 && (G.System_flg & SYS_ENDING) == 0)
    {
        Main.Vloop = 2;
        Main.Bg_chg_flg = 2;
    }
}

// cc: PSYQ_4
VOID Cardaccess_init(CHAR Mode)
{
    RECT Rect;     // scratch source rect for the scroll mask draw-moves
    ULONG Status;  // fade status polled until the fade-in completes
    INT Width;     // pixel width of message 0x22 (file row text)
    INT Centre;    // centred X origin of message 0x46 (identity window text)
    SHORT Pos;     // left X of the identity window rectangles
    MWORK* pMw;    // local alias for the memory card work block pMwork

    pMw = pMwork;
    Fade_set(0x101, 0, 7, 3);
    Fade_adjust(1, 0, 0, (RECT*)0);
    Fade_set(0x102, 0, 7, 3);
    Fade_adjust(2, 0, 0, (RECT*)0);
    Fade_set(0x103, 0, 7, 1);
    Fade_adjust(3, 0, 0, (RECT*)0);
    Memclr(pMw, 0x47B);
    Main.Vloop = 2;
    Cd_read(TYPE00_PIX, (ULONG*)TIMFile, 0, (UCHAR*)"MEMORY CARD BG");
    Bg_set_mode(0, 0);
    Fade_set(0x200, -0x1800, 7, 1);
    while (Status = Fade_status(0), Status == 0)
    {
        Task_sleep(1);
    }

    // four VRAM moves, Scrl_mask[strip][buffer]: each copies the strip above or below the file
    // list from the other display buffer into the one being drawn, over the sliding rows.
    // Card_mess_disp links them only while Scrl_cnt is non-zero, which no path leaves it at when
    // the screen is drawn
    Width = Mess_width(0x22);
    Rect.x = (SHORT)((0x68 - (SHORT)Width) / 2);
    Width = Mess_width(0x22);
    Rect.w = 0x140 - (0x68 - (SHORT)Width) / 2 * 2;
    Rect.y = 0x114;
    Rect.h = 0xE;
    SetDrawMove(&pMw->Scrl_mask[0][0], &Rect, Rect.x, 0x24);
    Rect.y = 0x18C;
    Rect.h = 0x14;
    SetDrawMove(&pMw->Scrl_mask[1][0], &Rect, Rect.x, 0x9C);
    Rect.y = 0x24;
    Rect.h = 0xE;
    SetDrawMove(&pMw->Scrl_mask[0][1], &Rect, Rect.x, 0x114);
    Rect.y = 0x9C;
    Rect.h = 0x14;
    SetDrawMove(&pMw->Scrl_mask[1][1], &Rect, Rect.x, 0x18C);

    pMw->Bg_kido = 0;
    Width = Mess_width(0x22);
    pMw->Bg_rect.x = (SHORT)((0x68 - (SHORT)Width) / 2) - 4;
    pMw->Bg_rect.y = 0x32;
    Width = Mess_width(0x22);
    pMw->Bg_rect.w = (SHORT)Width + 0xE2;
    pMw->Bg_rect.h = 0x6A;

    pMw->Win_kido = 0;
    Centre = Mess_center_x(0x46, 1);
    Pos = (SHORT)Centre - 11;
    pMw->Win_rect[1].x = Pos;
    pMw->Win_rect[0].x = Pos;
    pMw->Win_rect[0].y = 0x3C;
    pMw->Win_rect[1].y = 0x88;
    pMw->Win_rect[1].w = 0xE6;
    pMw->Win_rect[0].w = 0xE6;
    pMw->Win_rect[1].h = 0x2A;
    pMw->Win_rect[0].h = 0x2A;

    pMw->Mark_step = 1;
    pMw->Win_show_flg = 1;
    pMw->Scrl_ofs = 0;
    pMw->Scrl_cnt = 0;
    pMw->Scrl_disp = 0;
    pMw->Pad_stop = 0;
    pMw->Unk_11d5 = 0;
    pMw->Mark_pulse = 0;
    if (Mode == 0 || (G.System_flg & SYS_EX_BATTLE) != 0)
    {
        pMw->Win_show_flg = 0;
    }
    pMw->Ident_sel = 0;
    if ((G.System_flg & (SYS_EX_BATTLE | SYS_ARRANGE)) != 0)
    {
        pMw->Ident_sel = 1;
    }
    Task_sleep(2);
}

// cc: PSYQ_4
static LONG CdReset2(LONG Mode)
{
    UCHAR Param; // set-mode parameter byte
    UCHAR Status; // CD status byte from the last command result
    ULONG Time_out; // retry count for shell-open / spindle waits

    Time_out = 0;
    if (Mode == 0)
    {
        Param = 0x90;  // double speed | size0
    }
    else
    {
        Param = 0xA8;  // double speed | 2340-byte sectors | filter
    }
    // the SetMode command and the status read are one block, reached on entry and from every continue
    for (DsControlB(DslSetmode, &Param, pMovie_result), Status = *pMovie_result;
         (Status & 0x15) != 0;
         DsControlB(DslSetmode, &Param, pMovie_result), Status = *pMovie_result)
    {
        while (Status & 0x10)  // shell open
        {
            VSync(5);
            DsControlB(DslNop, NULL, pMovie_result);
            Time_out++;
            Status = *pMovie_result;
            if (Time_out >= 0x25)
            {
                return 0;
            }
        }
        Time_out = 0;
        if (Status & 2)  // motor on: retry
        {
            continue;
        }

        do
        {
            // wait for spindle
            VSync(5);
            DsControlB(DslNop, NULL, pMovie_result);
            Time_out++;
            Status = *pMovie_result;
            if (Time_out >= 0x25)
            {
                return 0;
            }
        } while ((Status & 2) == 0);
    }

    VSync(3);
    DsIntToPos((floc[0].sec_high << 16) | floc[0].sector, &Loc);
    do
    {
        while (DsSync(1, NULL) != DslComplete);
    } while (DsControlB(DslSeekL, (UCHAR*)&Loc, NULL) == 0 || DsControlB(DslPause, NULL, NULL) == 0);
    return 1;
}

// cc: PSYQ_4
UCHAR Floor_check(LONG check_x, LONG check_z, ULONG nfloor)
{
    register SHORT* A0;     // cursor over the 12-byte floor records
    register ULONG D0;      // records remaining
    register ULONG D1;      // floor field of the current record
    VECTOR Vec;             // point being tested

    A0 = G.pRoom->pFloor;
    D0 = *A0++;
    A0 += D0 * 6;          // end of the 12-byte record table
    Vec.vx = check_x;
    Vec.vz = check_z;

    while (D0-- > 0U)
    {
        A0 -= 6;              // previous 12-byte record
        D1 = A0[5];           // Floor field (+10)
        if (!(D1 & 0x80) && nfloor == (D1 & 0x7F) && Hit_ck_box(&Vec, (BOX*)A0))
        {
            return ((UCHAR*)A0)[8];   // Type byte (+8)
        }
    }
    return 0x1D;
}

// cc: PSYQ_4
VOID Hikidashi_entrance(VOID)
{
    tagGLOBAL* pG = &G;               // local alias for global state G
    static LONG Key_work;             // Item_work index of the key being consumed
    static SCE_ITEM_DATA* pItem_dat;  // item AOT data inside the drawer
    static SCE_AOT* pAot;             // AOT of the drawer being opened; stored in step 5, never read
    USHORT* pDat;                     // drawer AOT data: [0] key flag, [1] item AOT index

    pDat = pG->pAot_data->Data;
    switch (pG->Front_func_rtn)
    {
    case 0:
        break;

    case 1:
        if (pG->SaveData.Item_work[10].Id == 0x30)
        {
            Moji.Mess_item = 0x30;
        }
        else
        {
            Key_work = Search_item_id(0x1F);
            Moji.Mess_item = 0x1F;
        }
        Mess_set(0, 0x100, 3, 0xFF000000);
        pG->Front_func_rtn = 2;
        break;

    case 2:
        if ((Moji.Mess_flg & 0x80) == 0)
        {
            if ((Moji.Mess_flg & 1) == 0)
            {
                Flg_on(pG->SaveData.Key_flg, pDat[0]);
                Snd_se_stad(0x2270000, NULL);
                if (pG->SaveData.Item_work[10].Id == 0x30)
                {
                    Moji.Mess_item = 0x30;
                }
                else
                {
                    Moji.Mess_item = 0x1F;
                    pG->SaveData.Item_work[Key_work].Num--;
                    if (pG->SaveData.Item_work[Key_work].Num == 0)
                    {
                        pG->SaveData.Item_work[Key_work].Size = 0;
                        pG->SaveData.Item_work[Key_work].Id = 0;
                    }
                    Sort_item();
                }
                Mess_set(0, 0x100, 5, 0xFF000000);
            }
            pG->Front_func = NULL;
            pG->Front_func_rtn = 0;
        }
        break;

    case 4:
        if ((G.Status_flg & STAT_STATUS_SCREEN) == 0)
        {
            G.Status_flg &= ~STAT_CAM_LOCK;
            pG->Ob_model[pItem_dat->Om_no].Be_flg &= ~0x11;
            pG->Front_func = NULL;
            pG->Front_func_rtn = 0;
        }
        break;

    case 5:
        pAot = pG->pAot_data;
        pItem_dat = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
        pG->pAot_data = pG->Sce_aot[pDat[1]];
        St.St_type = 2;
        G.Status_flg &= ~STAT_PL_BUSY;
        G.Status_flg |= STAT_STATUS_SCREEN;
        Game.Doordemo_flg = DOORDEMO_FADE_OUT;
        Cut_change(pG->SaveData.Cut_no_old);
        pG->SaveData.Cut_no = pG->SaveData.Cut_no_old;
        G.Status_flg |= STAT_CAM_LOCK;
        pG->Get_item_id = Moji.Mess_item = pItem_dat->Data0;
        pG->Front_func_rtn--;
        break;

    default:
        pG->Front_func_rtn--;
        break;
    }
}

// cc: PSYQ_4
VOID InitGeom_func(VOID)
{
    InitGeom();
    Task_exit();
}

// cc: PSYQ_4
VOID Item_box_entrance(VOID)
{
    static SHORT Dir_spd;    // lid rotation speed; frame counter in step 3
    static SHORT Spd_add;    // lid rotation acceleration
    // pointer to the item box OBJ_MODEL_WORK (G.Ob_model[Ibox_Futa_no]); the lid
    // rotation is its Cdir_z.
    static OBJ_MODEL_WORK* pOwork;
    SHORT Old_spd;          // unused; reserves this stack/register slot
    tagGLOBAL* pG = &G;     // local alias for global state G

    switch (pG->Back_func_rtn)
    {
    case 0:
        Dir_spd = 1;
        Spd_add = 3;
        Game.Stop_bak = pG->Stop_flg;
        pG->Stop_flg |= 0x7F000000;
        Snd_se_stad(0x2150000, NULL);
        pG->Back_func_rtn = 1;
        pOwork = &pG->Ob_model[pG->Ibox_Futa_no];
        // fall through
    case 1:
        // lid opening: accelerate
        pOwork->Cdir_z -= Dir_spd;
        Dir_spd += Spd_add;
        if (pOwork->Cdir_z < -399)
        {
            pG->Back_func_rtn = 2;
            // reverses the acceleration; written as a multiply by -1 (not a negation) for
            // code generation
            Spd_add *= -1;
        }
        break;

    case 2:
        // lid opening: decelerate until the speed reaches 0
        pOwork->Cdir_z -= Dir_spd;
        Dir_spd += Spd_add;
        if (Dir_spd > 0)
        {
            break;
        }
        St.St_type = 1;
        Game.Doordemo_flg = DOORDEMO_FADE_OUT;
        Dir_spd = 0;
        pG->Back_func_rtn = 3;
        pG->Status_flg |= STAT_STATUS_SCREEN;
        // fall through
    case 3:
        // wait a few frames, then set the lid angle back to 0
        Dir_spd++;
        if (Dir_spd < 5)
        {
            break;
        }
        pOwork->Cdir_z = 0;
        pG->Back_func_rtn = 0;
        pG->Back_func = NULL;
        break;

    default:
        break;
    }
}

// cc: PSYQ_4
VOID Key_lost(VOID)
{
    static LONG Key_work;   // Item_work index of the key being consumed
    tagGLOBAL* pG = &G;     // local alias for global state G

    if (pG->Front_func_rtn == 0)
    {
        if ((Moji.Mess_flg & 0x80) == 0)
        {
            if ((Moji.Mess_flg & 1) == 0)
            {
                pG->SaveData.Item_work[Key_work].Id = 0;
                pG->SaveData.Item_work[Key_work].Size = 0;
                Sort_item();
            }
            else
            {
                pG->SaveData.Item_work[Key_work].Num = 1;
            }
            pG->Front_func = NULL;
        }
    }
    else
    {
        Key_work = pG->Front_func_rtn - 1;
        if ((Moji.Mess_flg & 0x80) == 0)
        {
            if (--pG->SaveData.Item_work[Key_work].Num == 0)
            {
                Mess_set(0, 0x100, 9, 0xFF000000);
                pG->Stop_flg |= 0xFF000000;
            }
            else
            {
                pG->Front_func = NULL;
            }
            pG->Front_func_rtn = 0;
        }
    }
}

// cc: PSYQ_4
ULONG Nothing(VOID* pAot)
{
    G.SaveData.F_atari = (SHORT)Old_Fatari;
    G.SaveData.U_atari = (SHORT)Old_Uatari;
    return 0;
}

// cc: PSYQ_4
VOID Save_entrance(VOID)
{
    register tagGLOBAL* pG = &G;    // local alias for global state G

    switch (pG->Back_func_rtn)
    {
    case 0:
        if (Search_item_id(0x1E) >= 0)
        {
            Mess_set(0, 0x100, 1, 0xFF000000);
            pG->Back_func_rtn = 1;
        }
        else
        {
            pG->Stop_flg = Game.Stop_bak;
            Mess_set(0, 0x100, 0, 0xFF000000);
            pG->Back_func = NULL;
            pG->Back_func_rtn = 0;
        }
        break;
    case 1:
        if ((Moji.Mess_flg & 0x80) == 0)
        {
            if ((Moji.Mess_flg & 1) == 0)
            {
                Game.Doordemo_flg = DOORDEMO_FADE_OUT;
                pG->System_flg |= SYS_SAVE_GAME;
            }
            else
            {
                pG->Stop_flg = Game.Stop_bak;
            }
            pG->Back_func = NULL;
            pG->Back_func_rtn = 0;
        }
        break;
    }
}

// cc: PSYQ_4
ULONG Sce_Damage(VOID* pAot)
{
    USHORT* pDat;   // damage AOT data: [0] Routine_1 of the hit routine, [1] damage amount
    LONG Dir;       // knockback direction relative to the entity's facing; the centre uses pCAot's X/Z/W/D

    if ((G.pEm->Damage_cnt & 0x80) != 0)
    {
        return 1;
    }
    pDat = (USHORT*)pAot;
    if ((G.pEm->Status_flg & 2) != 0)
    {
        G.pEm->Status_flg &= ~2;
        return 1;
    }
    G.pEm->Damage_cnt |= 0x80;
    G.pEm->Life -= pDat[1];
    if (G.pEm->Life < 0)
    {
        if (G.pEm->Routine_0 != 3)
        {
            G.pEm->Routine_0 = 3;
            G.pEm->Routine_1 = 0;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
    }
    else
    {
        G.pEm->Routine_0 = 2;
        G.pEm->Routine_1 = (UCHAR)pDat[0];
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        Dir = Direction_ck(pCAot->X + (pCAot->W >> 1), pCAot->Z + (pCAot->D >> 1), G.pEm->Pos_x, G.pEm->Pos_z);
        Dir -= G.pEm->Cdir_y;
        G.pEm->Spd_x = 200;
        Add_speedXZ(G.pEm, Dir);
        Pad_vib_set0(4, 0);
        Pad_vib_set1(10, 0x96, 0);
    }
    return 1;
}

// cc: PSYQ_4
ULONG Sce_Door(VOID* pAot)
{
    IN_DOOR_WORK* pDoor;    // door AOT data
    tagGLOBAL* pG;          // local alias for global state G
    ULONG Key_type;         // key item required (or DOOR_KEY_TYPE_* special value)
    LONG Key_work;          // Item_work index of the key in inventory, <0 if absent

    pDoor = (IN_DOOR_WORK*)pAot;
    pG = &G;
    if (G.Player.pOn_om != NULL)
    {
        return 0;
    }
    if ((G.Status_flg & (STAT_PLAYER | STAT_SUB_PLAYER)) == (STAT_PLAYER | STAT_SUB_PLAYER) && (G.pEnemy[1]->Be_flg & 1) != 0 && ((*(USHORT*)&G.pEnemy[1]->Free[2]) & 0x2000) != 0)
    {
        Mess_set(0, 0x100, 8, 0xFF000000);
        return 0;
    }
    if ((pDoor->Key_id & 0x80) == 0 || Flg_ck(pG->SaveData.Key_flg, pDoor->Key_id & 0x3F) != 0)
    {
        goto door_enter;
    }
    Key_type = pDoor->Key_type;
    if (Key_type == DOOR_KEY_TYPE_UNLOCK)
    {
        // unlocked from this side
        Mess_set(0, 0x100, 10, 0xFF000000);
        Snd_se_stad(0x2260000, NULL);
        goto door_in;
    }
    if (Key_type == DOOR_KEY_TYPE_LOCKED)
    {
        Snd_se_stad(0x2160000, NULL);
        Mess_set(0, 0x100, 11, 0xFF000000);
        return 0;
    }
    Key_work = Search_item_id(Key_type);
    if (Key_work >= 0)
    {
        // key in inventory: use it
        Moji.Mess_item = (UCHAR)Key_type;
        Mess_set(0, 0x100, 5, 0xFF000000);
        Snd_se_stad(0x2250000, NULL);
        pG->Front_func = Key_lost;
        pG->Front_func_rtn = (UCHAR)(Key_work + 1);
door_in:
        Flg_on(pG->SaveData.Key_flg, pDoor->Key_id & 0x3F);
        return 0;
    }
    Snd_se_stad(0x2160000, NULL);
    Mess_set(0, 0x100, Key_type - 0x4C, 0xFF000000);
    return 0;
door_enter:
    // unlocked: enter
    G.pSce_aot_on = pAot;
    G.Stop_flg |= 0xFF000000;
    Game.Doordemo_flg = DOORDEMO_FADE_OUT;
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Event(VOID* pAot)
{
    if ((G.Stop_flg & 0x2000000) == 0)
    {
        Event_exec(((USHORT*)pAot)[0], ((UCHAR*)pAot)[3]);
    }
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Flg_chg(VOID* pAot)
{
    USHORT* pDat;   // flag-change AOT data: [0] flag table, [1] bit number, [2] set/clear
    ULONG* pFlg;    // flag word being modified
    ULONG Bit;      // bit number within the flag table

    pDat = (USHORT*)pAot;
    Bit = pDat[1];
    // the word index is taken from the low byte of the bit number ((Bit & 0xFF) >> 5): bit
    // numbers above 255 wrap into the first eight words of the table. The bit inside the
    // word still uses all of Bit (& 0x1F).
    pFlg = Flg_addr[pDat[0]] + ((UCHAR)Bit >> 5);
    if (pDat[2] != 0)
    {
        *pFlg |= 0x80000000U >> (Bit & 0x1F);
    }
    else
    {
        *pFlg &= ~(0x80000000U >> (Bit & 0x1F));
    }
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Hikidashi(VOID* pAot)
{
    register tagGLOBAL* pG = &G;                // local alias for global state G
    register USHORT* pDat = (USHORT*)pAot;      // drawer AOT data: [0] key flag, [1] item AOT index, [2] cut
    register ULONG* Flg_addr;                   // taken-items flag table for the current stage
    SCE_ITEM_DATA* pItem;                       // item AOT data inside the drawer

    if (!G.Front_func && !G.Player.Damage_cnt && !(G.Status_flg & (STAT_STATUS_SCREEN | STAT_PL_BUSY)) && G.Next_cut_no == G.SaveData.Cut_no)
    {
        // Item_flg (stages 0 to 3) or Item_flg2 (stage 4 and later) records the items already taken
        if (G.SaveData.Stage_no >= 4)
        {
            Flg_addr = pG->SaveData.Item_flg2;
        }
        else
        {
            Flg_addr = pG->SaveData.Item_flg;
        }

        // Data2 of the item AOT is the taken-flag index tested in Flg_addr
        pItem = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
        if (!Flg_ck(Flg_addr, (USHORT)pItem->Data2))
        {
            if (!Flg_ck(pG->SaveData.Key_flg, pDat[0]))
            {
                if (Search_item_id(0x1F) >= 0 || pG->SaveData.Item_work[10].Id == 0x30)
                {
                    pG->pAot_data = pCAot;
                    pG->Front_func_rtn = 1;
                    pG->Front_func = Hikidashi_entrance;
                }
                else
                {
                    Mess_set(0, 0x100, 2, 0xFF000000);
                }
            }
            else
            {
                pG->pAot_data = pCAot;
                Snd_se_stad(0x2280000, NULL);
                pItem = (SCE_ITEM_DATA*)&pG->Sce_aot[pDat[1]]->Data;
                pG->Ob_model[pItem->Om_no].Be_flg |= 0x11;
                Cut_change(pDat[2]);
                Game.Stop_bak = G.Stop_flg;
                G.Stop_flg |= 0xFF000000;
                G.Status_flg |= STAT_PL_BUSY;

                pG->Cccut_next->Xz[0][0] = -32700;
                pG->Cccut_next->Xz[1][0] = -32700;
                pG->Cccut_next->Xz[2][0] = -32600;
                pG->Cccut_next->Xz[3][0] = -32600;
                pG->Cccut_next->Xz[0][1] = -32700;
                pG->Cccut_next->Xz[1][1] = -32600;
                pG->Cccut_next->Xz[2][1] = -32600;
                pG->Cccut_next->Xz[3][1] = -32700;

                pG->Front_func_rtn = 0x23;
                pG->Front_func = Hikidashi_entrance;
            }
        }
        else
        {
            Mess_set(0, 0x100, 4, 0xFF000000);
        }
    }
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Item(VOID* pAot)
{
    SCE_ITEM_DATA* pItem;   // item AOT data

    pItem = (SCE_ITEM_DATA*)pAot;
    G.Get_item_id = Moji.Mess_item = *(UCHAR*)pItem;
    G.pAot_data = pCAot;
    if ((G.System_flg & SYS_ALT_DATA_SET) != 0 && G.Get_item_id == 0x1E)
    {
        pItem->Data1 = 2;
    }
    if ((pItem->Free & ITEM_ACTION_KNEEL) != 0)
    {
        G.Player.Routine_1 = 6;
        G.Player.Routine_2 = 0;
        return 1;
    }
    St.St_type = 2;
    Game.Doordemo_flg = DOORDEMO_FADE_OUT;
    Game.Stop_bak = G.Stop_flg;
    G.Status_flg |= STAT_STATUS_SCREEN;
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Itembox(VOID* pAot)
{
    SCE_AOT* pAot2;     // the AOT being handled (pCAot), with its full header
    USHORT* pDat;       // itembox AOT data: [0] lid object no, [1] tpage

    pAot2 = pCAot;
    pDat = pAot2->Data;
    G.Ibox_Futa_no = (UCHAR)pDat[0];
    St.Itembox_tpage = (UCHAR)pDat[1];
    G.Back_func = Item_box_entrance;
    G.Back_func_rtn = 0;
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Message(VOID* pAot)
{
    // local declaration without a parameter list, kept for code generation: pDat[1] + 0x300 is
    // passed as a full word, without USHORT narrowing
    LONG Mess_set();
    USHORT* pDat;   // message AOT data passed to Mess_set (3 USHORT words)

    pDat = (USHORT*)pAot;
    Mess_set(0, pDat[1] + 0x300, pDat[0], pDat[2] << 16);
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Move(VOID* pAot)
{
    ENEMY_WORK* pEm;    // entity being moved (G.pEm)
    SHORT* pDat;        // move AOT data: x/y/z displacement

    pDat = (SHORT*)pAot;
    pEm = G.pEm;
    pEm->Pos_x += pDat[0];
    pEm->Pos_y += pDat[1];
    pEm->Pos_z += pDat[2];
    G.pEm->Be_flg |= 0x20000;
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Normal(VOID* pAot)
{
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Save(VOID* pAot)
{
    SCE_AOT* pAot2;     // the AOT being handled (pCAot), with its full header

    pAot2 = pCAot;
    G.Back_func = Save_entrance;
    G.Back_func_rtn = 0;
    // the position of this store, before the Stop_bak copy, is kept for code generation;
    // the data is read at +0x0C, also for a four-point AOT
    G.SaveData.Save_area = (UCHAR)pAot2->Data[0];
    Game.Stop_bak = G.Stop_flg;
    G.Stop_flg |= 0xFF000000;
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Status(VOID* pAot)
{
    Game.Doordemo_flg = DOORDEMO_FADE_OUT;
    St.St_type = 0;
    Game.Stop_bak = G.Stop_flg;
    G.Status_flg |= STAT_STATUS_SCREEN;
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Water(VOID* pAot)
{
    G.pEm->Water = ((SHORT*)pAot)[0];
    return 0;
}

// cc: PSYQ_4
ULONG Sce_Windows(VOID* pAot)
{
    ULONG b2;   // window number high part (byte 2 of the AOT data)
    ULONG b0;   // window number low part (byte 0 of the AOT data)

    // reading both bytes before Doordemo_flg is set is kept for code generation
    b2 = ((UCHAR*)pAot)[2];
    b0 = ((UCHAR*)pAot)[0];
    Game.Doordemo_flg = DOORDEMO_EXIT_WINDOWS;
    G.Window_no = b2 * 16 + b0;
    return 0;
}

// cc: PSYQ_4
VOID Sce_at(VOID)
{
    ENEMY_WORK** ppEw;      // cursor over the enemy pointer table
    ENEMY_WORK* pEw;        // entity being tested
    ENEMY_WORK* pEw2;       // end of the object-model array

    if (G.Player.Life < 0)
    {
        return;
    }

    G.Player.Water = 0;
    if ((G.Status_flg & STAT_INSPECT) != 0)
    {
        Sce_at_check((ENEMY_WORK*)&G.Player, SCE_PLAYER, SCE_MANUAL);
    }

    Sce_at_check((ENEMY_WORK*)&G.Player, SCE_PLAYER, 0);

    for (ppEw = G.pEnemy + 2; ppEw != G.ppEnemy_end; ppEw++)
    {
        pEw = *ppEw;
        if ((pEw->Be_flg & 1) != 0)
        {
            pEw->Water = 0;
            Sce_at_check(pEw, SCE_ENEMY, 0);
        }
    }

    pEw = (ENEMY_WORK*)G.Ob_model;
    pEw2 = (ENEMY_WORK*)&G.Ob_model[G.pRoom->nOmodel];
    while (pEw < pEw2)
    {
        if ((pEw->Be_flg & OM_ENABLED) != 0)
        {
            pEw->Water = 0;
            Sce_at_check(pEw, SCE_04, 0);
        }
        pEw = (ENEMY_WORK*)((OBJ_MODEL_WORK*)pEw + 1);
    }

    if ((G.pEnemy[1]->Be_flg & 1) != 0)
    {
        G.pEnemy[1]->Water = 0;
        Sce_at_check(G.pEnemy[1], SCE_08, 0);
    }
}

// cc: PSYQ_4
ULONG Sce_at_check(ENEMY_WORK* pEm, ULONG attribute, ULONG auto_flg)
{
    SVECTOR Svec;               // forward probe offset (0x26C along Cdir_y)
    VECTOR Vec;                 // probe point in front of the entity (Pos + Svec)
    register ULONG Hit_flg;     // result of the last point/box hit test
    register ULONG i;           // number of live AOT slots visited so far
    register ULONG D0;          // cached G.nSce_aot (live AOT count)
    // [0..1] base x/z, [2..9] four x/z points, or X,Z,W,D in [2..5] for a box
    SHORT Work[10];             // AOT area, base-relative
    register SCE_AOT* pAot;     // AOT currently tested
    ULONG j;                    // index into G.Sce_aot[] (includes empty slots)

    Svec.vx = 0x26C;
    Svec.vz = 0;
    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Vec.vx = Svec.vx + pEm->Pos_x;
    Vec.vz = Svec.vz + pEm->Pos_z;
    G.pEm = pEm;

    D0 = G.nSce_aot;
    i = 0;
    j = 0;
    while (i < D0)
    {
        pCAot = pAot = G.Sce_aot[j];
        j++;
        if (pAot == NULL)
        {
            continue;
        }

        Old_Fatari = G.SaveData.F_atari;
        Old_Uatari = G.SaveData.U_atari;
        i++;

        if (!(pAot->Type & attribute) || (pAot->Type & SCE_MANUAL) != auto_flg)
        {
            continue;
        }

        if (!(pAot->nFloor & 0x80))
        {
            if (pEm->nFloor != pAot->nFloor)
            {
                continue;
            }
        }

        // base position (AOT attached to an object model or an enemy)
        if (pAot->Super & 0x80)
        {
            if (pAot->Super & 0x40)
            {
                Work[0] = G.pEnemy[pAot->Super & 0x3F]->Pos_x;
                Work[1] = G.pEnemy[pAot->Super & 0x3F]->Pos_z;
            }
            else
            {
                Work[0] = G.Ob_model[pAot->Super & 0x3F].Pos_x;
                Work[1] = G.Ob_model[pAot->Super & 0x3F].Pos_z;
            }
        }
        else
        {
            *(LONG*)Work = 0;
        }

        // 4-point area: all four points are relative to the base
        if (pAot->Type & SCE_POINT4)
        {
            Work[2] = Work[0] + ((SCE_AOT2*)pAot)->Xz[0][0];
            Work[3] = Work[1] + ((SCE_AOT2*)pAot)->Xz[0][1];
            Work[4] = Work[0] + ((SCE_AOT2*)pAot)->Xz[1][0];
            Work[5] = Work[1] + ((SCE_AOT2*)pAot)->Xz[1][1];
            Work[6] = Work[0] + ((SCE_AOT2*)pAot)->Xz[2][0];
            Work[7] = Work[1] + ((SCE_AOT2*)pAot)->Xz[2][1];
            Work[8] = Work[0] + ((SCE_AOT2*)pAot)->Xz[3][0];
            Work[9] = Work[1] + ((SCE_AOT2*)pAot)->Xz[3][1];
        }
        else
        {
            // box: only X and Z are relative to the base, W and D are sizes
            Work[2] = Work[0] + pAot->X;
            Work[3] = Work[1] + pAot->Z;
            Work[4] = pAot->W;
            Work[5] = pAot->D;
        }

        if (pAot->Type & SCE_UNDER)
        {
            if (pAot->Type & SCE_POINT4)
            {
                Hit_flg = Hit_ck_point4((VECTOR*)&pEm->Pos_x, (VCUT*)Work);
            }
            else
            {
                Hit_flg = Hit_ck_box((VECTOR*)&pEm->Pos_x, (BOX*)&Work[2]);
            }
            if (Hit_flg != 0)
            {
                G.SaveData.U_atari = j - 1;
                goto hit;
            }
        }

        if (!(pAot->Type & SCE_FRONT))
        {
            continue;
        }

        if (pAot->Type & SCE_POINT4)
        {
            Hit_flg = Hit_ck_point4(&Vec, (VCUT*)Work);
        }
        else
        {
            Hit_flg = Hit_ck_box(&Vec, (BOX*)&Work[2]);
        }
        if (!Hit_flg)
        {
            continue;
        }

        G.SaveData.F_atari = j - 1;
hit:
        if (auto_flg)
        {
            if (!pAot->Id)
            {
                continue;
            }
            pEm->At_sce_no = j - 1;
            // the 4-point data starts at +0x14, after X1,Z1,X2,Z2; SCE_AOT.Data is at +0x0C, so W (+0x08 from Data) gives that address
            if (pAot->Type & SCE_POINT4)
            {
                return Sce_at_jump_tbl[pAot->Id](&((SCE_AOT*)&pAot->Data)->W);
            }
            return Sce_at_jump_tbl[pAot->Id](&pAot->Data);
        }

        pEm->At_sce_no = j - 1;
        if (pAot->Type & SCE_POINT4)
        {
            Sce_at_jump_tbl[pAot->Id](&((SCE_AOT*)&pAot->Data)->W);
        }
        else
        {
            Sce_at_jump_tbl[pAot->Id](&pAot->Data);
        }
    }
    return 0;
}

// cc: PSYQ_4
LONG Water_ck(LONG Pos_x, LONG Pos_z)
{
    VECTOR Vec;                 // point being tested
    register ULONG i;           // number of live AOT slots visited so far
    register ULONG D0;          // cached G.nSce_aot (live AOT count)
    register SCE_AOT* pAot;     // AOT currently tested
    SHORT Work[10];   // [0..1] unused (uninitialised), [2..9] points
    ULONG j;                    // index into G.Sce_aot[] (includes empty slots)

    Vec.vx = Pos_x;
    Vec.vy = 0;
    Vec.vz = Pos_z;

    D0 = G.nSce_aot;
    i = 0;
    j = 0;
    while (i < D0)
    {
        pAot = G.Sce_aot[j];
        j++;
        if (pAot == NULL)
        {
            continue;
        }
        i++;
        if (pAot->Id != SCE_WATER)
        {
            continue;
        }
        if ((pAot->Type & SCE_POINT4) != 0)
        {
            Work[2] = ((SCE_AOT2*)pAot)->Xz[0][0];
            Work[3] = ((SCE_AOT2*)pAot)->Xz[0][1];
            Work[4] = ((SCE_AOT2*)pAot)->Xz[1][0];
            Work[5] = ((SCE_AOT2*)pAot)->Xz[1][1];
            Work[6] = ((SCE_AOT2*)pAot)->Xz[2][0];
            Work[7] = ((SCE_AOT2*)pAot)->Xz[2][1];
            Work[8] = ((SCE_AOT2*)pAot)->Xz[3][0];
            Work[9] = ((SCE_AOT2*)pAot)->Xz[3][1];
            if (Hit_ck_point4(&Vec, (VCUT*)Work) != 0)
            {
                return (SHORT)((SCE_AOT2*)pAot)->Data[0];   // +0x14
            }
        }
        else
        {
            if (Hit_ck_box(&Vec, (BOX*)&pAot->X) != 0)
            {
                return (SHORT)pAot->Data[0];   // +0x0C
            }
        }
    }
    return 0;
}
