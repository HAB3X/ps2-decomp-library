/* main_exe: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: maspsx
void *valloc(u32 size)
{
    struct VMhead vh; /* Header for the free block left after a split. */
    struct VMhead *vhp;
    u32 *vmpt;

    if (virtual_memory_pool == 0)
    {
        struct VMhead vh;

        virtual_memory_pool = VMEM_DEFAULT_POOL;
        vh.size = VMEM_DEFAULT_CAPACITY;
        vh.next = 0;
        *(struct VMhead *)virtual_memory_pool = vh;
    }

    if ((size & 3) != 0)
        size += 4;
    size >>= 2;

    for (vmpt = (u32 *)virtual_memory_pool; vmpt != 0;
         vmpt = (u32 *)vhp->next)
    {
        vhp = (struct VMhead *)vmpt;
        if (!(vmpt[0] & VMEM_BLOCK_IN_USE) && size <= vmpt[0])
        {
            if (vmpt[0] - size < VMEM_MIN_SPLIT_SLACK)
            {
                vmpt[0] |= VMEM_BLOCK_IN_USE;
                vmpt = vmpt + VMEM_HEADER_WORDS;
            }
            else
            {
                vmpt += size + VMEM_HEADER_WORDS;
                vh.size = vhp->size - size - VMEM_HEADER_WORDS;
                vh.next = vhp->next;
                vhp->size = size | VMEM_BLOCK_IN_USE;
                vhp->next = (struct VMhead *)vmpt;
                *(struct VMhead *)vmpt = vh;
                vmpt = (u32 *)(vhp + 1);
            }
            break;
        }
    }

    if (vmpt == 0)
    {
        u8 str[1024];
        u32 maxsize;
        u32 freesize;
        maxsize = 0;
        {
            struct VMhead *vhp;

            for (vhp = (struct VMhead *)virtual_memory_pool; vhp != 0;
                 vhp = vhp->next)
            {
                if (!(vhp->size & VMEM_BLOCK_IN_USE) &&
                    maxsize < (u32)vhp->size)
                    maxsize = vhp->size;
            }
        }

        freesize = 0;
        maxsize <<= 2;
        {
            struct VMhead *vhp;

            for (vhp = (struct VMhead *)virtual_memory_pool; vhp != 0;
                 vhp = vhp->next)
            {
                if (!(vhp->size & VMEM_BLOCK_IN_USE))
                    freesize += vhp->size;
            }
        }

        sprintf((char *)str, msg_out_of_memory, size << 2, maxsize, freesize << 2);
        SystemOut(str);
    }
    return vmpt;
}
