typedef struct { s32 *out; s32 *remain; s32 used; s32 total; } State;
extern State gmo_command_context;
s32 gmo_commit_command_list(void)
{
    s32 r = 0;
    s32 total = gmo_command_context.total;
    if (total) {
        s32 *rem = gmo_command_context.remain;
        s32 used = gmo_command_context.used;
        s32 *out = gmo_command_context.out;
        r = 1;
        *out = used;
        if (rem) *rem = total - used;
    }
    return r;
}
