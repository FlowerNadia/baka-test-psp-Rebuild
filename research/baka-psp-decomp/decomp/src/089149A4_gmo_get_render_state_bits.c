typedef struct { char pad[0x48]; s32 unk48, unk4C; } Obj149;
void gmo_set_render_override_mask(Obj149 *p,s32 mask,s32 value) { if(p) p->unk4C=(p->unk4C & ~mask)|(mask & value); }
s32 gmo_get_render_state_bits(Obj149 *p) { return p ? p->unk48 : 0; }