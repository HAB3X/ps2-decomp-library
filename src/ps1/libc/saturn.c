/* saturn: PS1 libc functions as C. Not cross-matched yet; each keeps the names it was written with. See ps1-functions.csv. */

// cc: gcc-2.8.1
void abort(void)
{
    c_test_fail(1);
}

// cc: gcc-2.8.1
int vsprintf(char* out, const char* format, va_list args)
{
    char* start = out;
    const char* cursor;

    for (cursor = format; *cursor != 0; cursor++) {
        char pad = ' ';
        int width = 0;
        long value;

        if (*cursor != '%') {
            *out++ = *cursor;
            continue;
        }
        cursor++;
        if (*cursor == '0') {
            pad = '0';
            cursor++;
        }
        while (*cursor >= '0' && *cursor <= '9')
            width = width * 10 + (*cursor++ - '0');
        if (*cursor == 'l')
            cursor++;
        switch (*cursor) {
        case 'X':
            out = format_number(out, va_arg(args, unsigned long), 16, width, pad, 1, 0);
            break;
        case 'x':
            out = format_number(out, va_arg(args, unsigned long), 16, width, pad, 0, 0);
            break;
        case 'u':
            out = format_number(out, va_arg(args, unsigned long), 10, width, pad, 0, 0);
            break;
        case 'd':
            value = va_arg(args, long);
            out = format_number(out, value < 0 ? -value : value, 10, width, pad, 0, value < 0);
            break;
        case 'c':
            *out++ = (char)va_arg(args, int);
            break;
        case 's': {
            const char* string = va_arg(args, const char*);
            while (*string != 0)
                *out++ = *string++;
            break;
        }
        case 0:
            cursor--;
            break;
        default:
            *out++ = *cursor;
            break;
        }
    }
    *out = 0;
    return out - start;
}
