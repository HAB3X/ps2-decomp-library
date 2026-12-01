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
