typedef struct {
    u8 *_p;
    s32 _r;
    s32 _w;
    s16 _flags;
    s16 _file;
} PS;

const u64 D_08949870 = 0ULL;
const u64 D_08949878 = 7ULL;
const u64 D_08949880 = '0';
const u64 D_08949888 = 10ULL;
const u64 D_08949890 = 15ULL;

extern char D_08949800[16];
extern char D_08949810[16];
extern char D_08949820[];
extern char D_08949834[];
extern char D_0894983C[];
extern char D_08949850[];
extern s32 libc_default_reent;
extern s32 libc_mb_cur_max;

extern void libc_copy_bytes(void *, const void *, s32);
extern s32 libc_cstring_length(const char *);
extern s32 libc_iprintf_buffered_fd_write(s32, const void *, s32, s32);
extern char *libc_printf_group_thousands(char *, char *, char *, s32 *);
extern s32 libc_mbtowc_reentrant(s32, u16 *, const char *, s32, s32 *);
extern char *libc_memchr(const char *, s32, s32);

#define ALT       0x001
#define HEXPREFIX 0x002
#define LADJUST   0x004
#define LONGINT   0x010
#define QUADINT   0x020
#define SHORTINT  0x040
#define ZEROPAD   0x080
#define GROUPING  0x200

#define VA_ARG4(ap, T) (*(T *)((ap = (u8 *)(ap) + 4) - 4))
#define VA_ARG8(ap, T) (*(T *)((ap = (u8 *)(ap) + ((u32)(ap) & 7) + 8) - 8))

#define SARG() \
    (flags & LONGINT ? VA_ARG4(ap, s32) : \
     flags & SHORTINT ? (s32)(s16)VA_ARG4(ap, s32) : \
     VA_ARG4(ap, s32))

#define UARG() \
    (flags & LONGINT ? VA_ARG4(ap, u32) : \
     flags & SHORTINT ? (u32)(u16)VA_ARG4(ap, u32) : \
     VA_ARG4(ap, u32))

#define PRINT(ptr, len) do { \
    if (fp->_flags & 0x200) { \
        if (fp->_w > (len)) { \
            libc_copy_bytes(fp->_p, (ptr), (len)); \
            fp->_p += (len); \
            fp->_w -= (len); \
        } else { \
            libc_copy_bytes(fp->_p, (ptr), fp->_w); \
            fp->_p += fp->_w; \
            fp->_w = 0; \
        } \
    } else { \
        if (fp->_file == 0 && fp->_flags == 0) \
            fp->_file = 1; \
        libc_iprintf_buffered_fd_write(fp->_file, (ptr), (len), 0); \
    } \
} while (0)

#define PAD(howmany, with) do { \
    if ((n = (howmany)) > 0) { \
        while (n > 16) { \
            PRINT((with), 16); \
            n -= 16; \
        } \
        PRINT((with), n); \
    } \
} while (0)

s32 libc_vfiprintf_reentrant(void *unused, PS *fp, const char *fmt0, u8 *ap) {
    char sign;
    u16 wc;
    s32 size;
    char buf[0x28];
    char ox[2];
    s32 state;
    const char *fmt;
    s32 ret;
    s32 ch;
    s32 n, m;
    const char *cp;
    s32 flags;
    s32 dprec;
    s32 width;
    s32 prec;
    s32 realsz;
    s32 fieldsz;
    u64 _uquad;
    enum { OCT, DEC, HEX } base;
    const char *xdigs;

    state = 0;
    fmt = fmt0;
    ret = 0;

    for (;;) {
        cp = fmt;
        while ((n = libc_mbtowc_reentrant(libc_default_reent, &wc, fmt, libc_mb_cur_max, &state)) > 0) {
            fmt += n;
            if (wc == '%') {
                fmt--;
                break;
            }
        }
        if ((m = fmt - cp) != 0) {
            PRINT(cp, m);
            ret += m;
        }
        if (n <= 0 || (fp->_w <= 0 && (fp->_flags & 0x200)))
            goto done;
        fmt++;
        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

    rflag:
        ch = *fmt++;
    reswitch:
        switch (ch) {
        case ' ':
            if (!sign)
                sign = ' ';
            goto rflag;
        case '#':
            flags |= ALT;
            goto rflag;
        case '\'':
            flags |= GROUPING;
            goto rflag;
        case '*':
            if ((width = VA_ARG4(ap, s32)) >= 0)
                goto rflag;
            width = -width;
            /* FALLTHROUGH */
        case '-':
            flags |= LADJUST;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') {
                n = VA_ARG4(ap, s32);
                prec = n < 0 ? -1 : n;
                goto rflag;
            }
            n = 0;
            while ((u32)(ch - '0') < 10) {
                n = 10 * n + (ch - '0');
                ch = *fmt++;
            }
            prec = n < 0 ? -1 : n;
            goto reswitch;
        case '0':
            flags |= ZEROPAD;
            goto rflag;
        case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            n = 0;
            do {
                n = 10 * n + (ch - '0');
                ch = *fmt++;
            } while ((u32)(ch - '0') < 10);
            width = n;
            goto reswitch;
        case 'h':
            flags |= SHORTINT;
            goto rflag;
        case 'l':
            if (*fmt == 'l') {
                fmt++;
                flags |= QUADINT;
            } else {
                flags |= LONGINT;
            }
            goto rflag;
        case 'q':
            flags |= QUADINT;
            goto rflag;
        case 'c':
            *(char *)(cp = buf) = VA_ARG4(ap, s32);
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= LONGINT;
            /* FALLTHROUGH */
        case 'd':
        case 'i':
            _uquad = (flags & QUADINT) ? VA_ARG8(ap, s64) : (s64)SARG();
            if ((s64)_uquad < (s64)D_08949870) {
                _uquad = -_uquad;
                sign = '-';
            }
            base = DEC;
            goto number;
        case 'n':
            if (flags & QUADINT)
                *VA_ARG4(ap, s64 *) = ret;
            else if (flags & LONGINT)
                *VA_ARG4(ap, s32 *) = ret;
            else if (flags & SHORTINT)
                *VA_ARG4(ap, s16 *) = ret;
            else
                *VA_ARG4(ap, s32 *) = ret;
            continue;
        case 'O':
            flags |= LONGINT;
            /* FALLTHROUGH */
        case 'o':
            _uquad = (flags & QUADINT) ? VA_ARG8(ap, u64) : (u64)UARG();
            base = OCT;
            goto nosign;
        case 'p':
            _uquad = (u32)VA_ARG4(ap, void *);
            base = HEX;
            xdigs = D_08949820;
            flags |= HEXPREFIX;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = VA_ARG4(ap, char *)) == NULL)
                cp = D_08949834;
            if (prec >= 0) {
                char *p = libc_memchr(cp, 0, prec);
                if (p != NULL) {
                    size = p - cp;
                    if (size > prec)
                        size = prec;
                } else {
                    size = prec;
                }
            } else {
                size = libc_cstring_length(cp);
            }
            sign = '\0';
            break;
        case 'U':
            flags |= LONGINT;
            /* FALLTHROUGH */
        case 'u':
            _uquad = (flags & QUADINT) ? VA_ARG8(ap, u64) : (u64)UARG();
            base = DEC;
            goto nosign;
        case 'X':
            xdigs = D_0894983C;
            goto hex;
        case 'x':
            xdigs = D_08949820;
        hex:
            _uquad = (flags & QUADINT) ? VA_ARG8(ap, u64) : (u64)UARG();
            base = HEX;
            if ((flags & ALT) && _uquad != D_08949870)
                flags |= HEXPREFIX;
        nosign:
            sign = '\0';
        number:
            if ((dprec = prec) >= 0)
                flags &= ~ZEROPAD;
            cp = buf + sizeof(buf);
            if (_uquad != D_08949870 || prec != 0) {
                switch (base) {
                case OCT:
                    do {
                        *(char *)--cp = (char)((_uquad & D_08949878) + D_08949880);
                        _uquad >>= 3;
                    } while (_uquad != D_08949870);
                    if ((flags & ALT) && *cp != '0')
                        *(char *)--cp = '0';
                    break;
                case DEC:
                    while (_uquad >= D_08949888) {
                        *(char *)--cp = (char)((_uquad % D_08949888) + D_08949880);
                        _uquad /= D_08949888;
                    }
                    *(char *)--cp = (char)(_uquad + D_08949880);
                    break;
                case HEX:
                    do {
                        *(char *)--cp = xdigs[_uquad & D_08949890];
                        _uquad >>= 4;
                    } while (_uquad != D_08949870);
                    break;
                default:
                    cp = D_08949850;
                    size = libc_cstring_length(cp);
                    goto skipsize;
                }
            }
            if (base == DEC && (flags & GROUPING)) {
                cp = libc_printf_group_thousands(buf, (char *)cp, buf + sizeof(buf), &size);
            } else {
                size = (buf + sizeof(buf)) - cp;
            }
        skipsize:
            break;
        default:
            if (ch == '\0')
                goto done;
            cp = buf;
            *(char *)cp = ch;
            size = 1;
            sign = '\0';
            break;
        }

        fieldsz = dprec > size ? dprec : size;
        realsz = fieldsz;
        if (sign)
            realsz++;
        else if (flags & HEXPREFIX)
            realsz += 2;

        if ((flags & (LADJUST | ZEROPAD)) == 0)
            PAD(width - realsz, D_08949800);

        if (sign) {
            PRINT(&sign, 1);
        } else if (flags & HEXPREFIX) {
            ox[0] = '0';
            ox[1] = ch;
            PRINT(ox, 2);
        }

        if ((flags & (LADJUST | ZEROPAD)) == ZEROPAD)
            PAD(width - realsz, D_08949810);

        PAD(dprec - size, D_08949810);
        PRINT(cp, size);

        if (flags & LADJUST)
            PAD(width - realsz, D_08949800);

        ret += width > realsz ? width : realsz;
    }

done:
    if (!(fp->_flags & 0x200))
        libc_iprintf_buffered_fd_write(fp->_file, NULL, 0, 1);
    return ret;
}
