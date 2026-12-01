/* gameutil: functions that compile to the same bytes in two or more PS2 games.
   See functions.csv for the games each one matches in. */

// cc: ee-gcc2.96 -O2 -G0
void *GAMEUTIL_get_parent_object(void *actor)
{
    void *l = GetLayoutClass(actor);
    if (l == 0)
        return 0;
    return GetLayoutParentObj(l);
}

// cc: ee-gcc2.96 -O2 -G0
void *GAMEUTIL_get_parent_object(void *actor)
{
    void *l = GetLayoutClass(actor);
    if (l == 0)
        return 0;
    return GetLayoutParentObj(l);
}
