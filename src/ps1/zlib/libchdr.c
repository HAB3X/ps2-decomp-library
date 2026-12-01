/* libchdr: PS1 zlib functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: psyq.
static void zlib_allocator_free(voidpf opaque)
{
	zlib_allocator *alloc = (zlib_allocator *)opaque;
	int i;

	for (i = 0; i < MAX_ZLIB_ALLOCS; i++)
		if (alloc->allocptr[i])
			free(alloc->allocptr[i]);
}

// cc: psyq.
chd_error zlib_codec_decompress(void *codec, const uint8_t *src, uint32_t complen, uint8_t *dest, uint32_t destlen)
{
	zlib_codec_data *data = (zlib_codec_data *)codec;
	size_t in_bytes = complen;
	size_t out_bytes = destlen;
	tinfl_status status;

	if (data->inflater == NULL)
		return CHDERR_DECOMPRESSION_ERROR;

	/* one hunk == one complete raw-deflate stream, decoded in a single call
	 * into a buffer that holds all of it: no zlib header, no further input to
	 * come, and the output buffer doubles as the dictionary */
	tinfl_init(data->inflater);
	status = tinfl_decompress(data->inflater, (const mz_uint8 *)src, &in_bytes,
		(mz_uint8 *)dest, (mz_uint8 *)dest, &out_bytes,
		TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF);

	if (status != TINFL_STATUS_DONE || out_bytes != destlen) {
		return CHDERR_DECOMPRESSION_ERROR;
	}

	return CHDERR_NONE;
}

// cc: psyq.
void zlib_codec_free(void *codec)
{
	zlib_codec_data *data = (zlib_codec_data *)codec;

	if (data != NULL && data->inflater != NULL)
	{
		if (!data->borrowed)
			free(data->inflater);
		data->inflater = NULL;
		data->borrowed = 0;
	}
}

// cc: psyq.
chd_error zlib_codec_init(void *codec, uint32_t hunkbytes)
{
	zlib_codec_data *data = (zlib_codec_data *)codec;

	(void)hunkbytes;

	/* A borrowed inflater is seeded before init runs; keep it across the
	 * wipe rather than allocating a second one. */
	tinfl_decompressor *lent = data->borrowed ? data->inflater : NULL;

	memset(data, 0, sizeof(zlib_codec_data));
	if (lent != NULL)
	{
		data->inflater = lent;
		data->borrowed = 1;
		return CHDERR_NONE;
	}
	data->inflater = (tinfl_decompressor *)malloc(sizeof(tinfl_decompressor));
	if (data->inflater == NULL)
		return CHDERR_OUT_OF_MEMORY;
	tinfl_init(data->inflater);
	return CHDERR_NONE;
}

// cc: psyq.
void zlib_codec_lend(void *codec, void *owner)
{
	zlib_codec_data *data = (zlib_codec_data *)codec;
	zlib_codec_data *src = (zlib_codec_data *)owner;

	data->inflater = src->inflater;
	data->borrowed = 1;
}

// cc: psyq.
static voidpf zlib_fast_alloc(voidpf opaque, zlib_alloc_size items, zlib_alloc_size size)
{
	zlib_allocator *alloc = (zlib_allocator *)opaque;
	uintptr_t paddr = 0;
	uint32_t *ptr;
	int i;

	/* compute the size, rounding to the nearest 1k */
	size = (size * items + 0x3ff) & ~0x3ff;

	/* reuse a hunk if we can */
	for (i = 0; i < MAX_ZLIB_ALLOCS; i++)
	{
		ptr = alloc->allocptr[i];
		if (ptr && size == *ptr)
		{
			/* set the low bit of the size so we don't match next time */
			*ptr |= 1;

			/* return aligned block address */
			return (voidpf)(alloc->allocptr2[i]);
		}
	}

	/* alloc a new one */
    ptr = (uint32_t *)malloc(size + sizeof(uint32_t) + ZLIB_MIN_ALIGNMENT_BYTES);
	if (!ptr)
		return NULL;

	/* put it into the list */
	for (i = 0; i < MAX_ZLIB_ALLOCS; i++)
		if (!alloc->allocptr[i])
		{
			alloc->allocptr[i] = ptr;
			paddr = (((uintptr_t)ptr) + sizeof(uint32_t) + (ZLIB_MIN_ALIGNMENT_BYTES-1)) & (~(ZLIB_MIN_ALIGNMENT_BYTES-1));
			alloc->allocptr2[i] = (uint32_t*)paddr;
			break;
		}

	/* set the low bit of the size so we don't match next time */
	*ptr = size | 1;

	/* return aligned block address */
	return (voidpf)paddr;
}

// cc: psyq.
static void zlib_fast_free(voidpf opaque, voidpf address)
{
	zlib_allocator *alloc = (zlib_allocator *)opaque;
	uint32_t *ptr = (uint32_t *)address;
	int i;

	/* find the hunk */
	for (i = 0; i < MAX_ZLIB_ALLOCS; i++)
		if (ptr == alloc->allocptr2[i])
		{
			/* clear the low bit of the size to allow matches */
			*(alloc->allocptr[i]) &= ~1;
			return;
		}
}
