typedef struct {
    u16 size, refs, format, swizzle, width, height, bits, alignX, alignY, type, a, b;
    s32 tableOffset, dataOffset, total, unknown;
    u16 flag, levels, kind, layers;
} Tex;
typedef struct {
    u8 pad[12];
    Tex *tex;
} Obj;
extern s8 D_08957258[];
extern void *gim_alloc_resource(s32);
extern void gim_free_resource(void *);
extern void gim_texture_refresh_layout(Obj *);

s32 image_allocate_pixels_ex(Obj *obj, s32 format, s32 swizzle, s32 width, s32 height, s32 levels, s32 layers, u8 *data) {
    s32 sizes[8];
    s32 hdr;
    s32 n, bits, maskX, maskY;
    s32 sum, i, w, h, total;
    s32 *sp;
    Tex *t;
    u8 *p;
    u8 **out;

    if (!obj) return 0;
    if ((width < 1) | (height < 1)) return 0;
    if ((width > 512) | (height > 512)) return 0;
    if ((u32)(levels - 1) >= 8) return 0;
    if (layers <= 0) return 0;

    sum = 0;
    h = height;
    n = levels * layers;
    hdr = n * 4 + 63;
    w = width;
    bits = D_08957258[format & 15];
    hdr &= ~15;
    maskX = 15;
    maskY = swizzle ? 7 : 0;
    if (format >= 8) {
        maskY = 3;
        swizzle = 0;
        maskX = 3;
    }

    if (levels > 0) {
        s32 invX = ~maskX, invY = ~maskY;
        sp = sizes;
        i = levels;
        do {
            s32 size = (((bits * w + 7) / 8 + maskX) & invX) * ((h + maskY) & invY);
            *sp++ = size;
            sum += size;
            w = (w + 1) / 2;
            h = (h + 1) / 2;
        } while (--i);
    }

    sum *= layers;
    if (data) sum = 0;
    {
        Tex *old = obj->tex;
        if (old && --old->refs == 0) gim_free_resource(old);
    }
    total = hdr + sum;
    t = gim_alloc_resource(total);
    obj->tex = t;
    if (!t) return 0;

    t->size = 48;
    t->refs = 1;
    t->format = format;
    t->swizzle = swizzle;
    t->width = width;
    t->height = height;
    t->bits = bits;
    t->alignX = maskX + 1;
    t->alignY = maskY + 1;
    t->type = 2;
    t->a = 0;
    t->b = 0;
    t->tableOffset = 48;
    t->dataOffset = hdr;
    t->total = total;
    t->unknown = 0;
    t->flag = 1;
    t->levels = levels;
    t->kind = 3;
    t->layers = layers;

    p = data ? data : (u8 *)t + hdr;
    out = (u8 **)(t + 1);
    {
        s32 j = 0;
        if (n > 0) {
            do {
                *out++ = p;
                p += sizes[j % levels];
                j++;
            } while (j < n);
        }
    }
    gim_texture_refresh_layout(obj);
    return 1;
}