typedef struct { u16 tag; u16 offset; s32 size; s32 start; s32 end; } Chunk;
typedef struct { u8 pad[0x10]; s32 resource, unk14, flags; void *items[8]; s32 count,mask,bits,unk48,x,y,z,w,unk5c; f32 f60,f64,f68; } Object;
extern void gmo_material_clear_contents(void);
extern void gmo_material_resolve_pass_flags(Object *);
extern s32 gmo_material_retain_or_clone(Object *,s32);
extern Chunk *gmo_layer_create(Chunk *);
extern void gmo_layer_release(Chunk *);
extern void *gmo_color_pack_rgba_array(void *,void *);
extern void gmo_color_pack_rgba(void *,f32,f32,f32,f32);
extern f32 D_08956CFC;
#define FIELD(t,p,o) (*(t *)((u8 *)(p)+(o)))
#define chunk_size(c) ((s16)(c)->tag<0 ? (c)->size-8 : (c)->end-(c)->offset)
s32 gmo_material_load_chunks(Object *obj, Chunk *file) {
    u8 *end, *data;
    s32 flags, bit, old;
    Chunk *res;
    if (!obj) return 0;
    if (!file) return 0;
    gmo_material_clear_contents();
    end = (u8 *)file + file->size;
    file = ((s16)file->tag < 0) ? (Chunk *)end : (Chunk *)((u8 *)file + file->start);
    while ((u8 *)file < end) {
        data = ((s16)file->tag < 0) ? ((u8 *)file + 8) : ((u8 *)file + file->offset);
        switch (file->tag & 0x7fff) {
        case 9:
            res = gmo_layer_create(file);
            if (!res) return 0;
            flags = 0;
            switch (res->end) {
            case 0x82: flags = 1; break;
            case 0x83: flags = 2; break;
            case 0x84: flags = 4; break;
            case 0x85: flags = 8; break;
            case 0x86: flags = 16; break;
            case 0x87: case 0x88: gmo_layer_release(res); res = 0; break;
            }
            obj->flags |= flags;
            if (res) obj->items[obj->count++] = res;
            break;
        case 0x81:
            bit = 1 << FIELD(s32, data, 0);
            old = obj->bits & ~bit;
            obj->bits = old;
            obj->mask |= bit;
            obj->bits = FIELD(s32, data, 4) ? old | bit : old;
            break;
        case 0x82:
            if (__builtin_expect(chunk_size(file) < 16, 1)) obj->x = FIELD(s32, data, 0);
            else gmo_color_pack_rgba_array(&obj->x, data);
            break;
        case 0x83:
            if (chunk_size(file) < 20) {
                f32 f = FIELD(volatile f32, data, 4);
                s32 y = FIELD(vs32, data, 0);
                obj->f60 = f;
                obj->y = y;
            } else {
                gmo_color_pack_rgba_array(&obj->y, data);
                obj->f60 = FIELD(f32, data, 16);
            }
            break;
        case 0x84:
            if (__builtin_expect(chunk_size(file) < 16, 1)) obj->z = FIELD(s32, data, 0);
            else gmo_color_pack_rgba_array(&obj->z, data);
            break;
        case 0x85:
            if (__builtin_expect(chunk_size(file) < 16, 1)) { obj->w = FIELD(s32, data, 0); obj->flags |= 0x80000000; }
            else { gmo_color_pack_rgba_array(&obj->w, data); obj->flags |= 0x80000000; }
            break;
        case 0x86: gmo_color_pack_rgba(&obj->unk5c, D_08956CFC, D_08956CFC, D_08956CFC, FIELD(f32, data, 0)); break;
        case 0x87: obj->f64 = FIELD(f32, data, 0); break;
        case 0x88: obj->f68 = FIELD(f32, data, 0); break;
        }
        file = (Chunk *)((u8 *)file + file->size);
    }
    if (obj->flags >= 0) obj->w = obj->x;
    gmo_material_resolve_pass_flags(obj);
    obj->resource = gmo_material_retain_or_clone(obj, 0x100);
    return obj->resource != 0;
}
