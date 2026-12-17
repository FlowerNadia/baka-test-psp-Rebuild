typedef struct Type Type;
typedef struct Entry Entry;
struct Type {
    u8 pad[8];
    void *id;
    s32 x;
    void *info;
};
struct Entry {
    Type *type;
    u8 flags;
    u8 pad[3];
};

extern u8 D_08B27068;
extern s32 runtime_rtti_find_base(s32 *, s32 *, Type *, Type *, s32 *, s32);

s32 runtime_exception_match_handler(Entry *p, Type *t, u8 flags, s32 unused, s32 value, s32 mode, s32 *out, Entry **found) {
    s32 result = 0;
    s32 count = 0;
    s32 kind = flags & 1;
    s32 bits = flags & 6;
    void *special;
    s32 tmp;
    s32 copy;

    *found = 0;
    special = &D_08B27068;

    do {
        s32 ok = 0;
        u8 fl;
        s32 k;
        Type *type;

        copy = value;
        fl = p->flags;
        count++;
        k = fl & 1;

        if (fl & 16) {
            ok = 1;
        } else if (k == kind && ((type = p->type, type == t) || (type->id == t->id && type->id != 0))) {
            if (kind == 0) {
                ok = 1;
            } else if (k == kind && (u32)kind > 0) {
                u8 subset = (u8)(fl & 6);
                if (!(~subset & bits)) {
                    ok = 1;
                }
            }
        }

        if (!ok && k == kind && (kind == 0 || (fl & flags & 6) == bits)) {
            type = p->type;
            if (type->id != 0 && type->id == special && k == kind && k != 0) {
                ok = 1;
            } else if ((kind == 0 || ((u32)kind > 0 && (u32)k > 0)) && t->info && runtime_rtti_find_base(out, &tmp, t, type, &copy, mode)) {
                ok = 1;
                if (out) {
                    *out = tmp;
                }
            }
        }

        if ((u32)ok > 0) {
            result = count;
            *found = p;
            break;
        }
    } while (!(p++->flags & 32));

    return result;
}