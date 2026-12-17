typedef struct Node { s32 unk; struct Node *next; } Node;
typedef struct { u8 pad[8]; Node *head; u8 padC[12]; s32 value; } Obj;
typedef struct { s32 value, count; } Info;
extern volatile s32 cri_binder_critical_section;
extern void cri_cs_enter(s32), cri_cs_leave(s32);

s32 cri_binder_get_kind_and_child_count(Obj *a, Info *b) {
    s32 r = -1;
    union {u64 wide;struct {Obj *obj;u32 count;} v;} state;state.v.obj=a;state.v.count=0;

    if (b) {
        if (a) {
            *(volatile s32 *)&b->value = state.v.obj->value;
            cri_cs_enter(cri_binder_critical_section);
            a = (Obj*)state.v.obj->head;
            if (a) {
                do {
                    a = (Obj*)((Node*)a)->next;
                    state.v.count++;
                } while (__builtin_expect(a != 0, 0));
            }
            b->count = state.v.count;
            cri_cs_leave(cri_binder_critical_section);
            r = 0;
        } else {
            b->value = 0;
            b->count = 0;
        }
    }
    return r;
}
