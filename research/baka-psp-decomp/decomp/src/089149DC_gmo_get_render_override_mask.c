typedef struct { char pad[0x48]; s32 unk48, unk4C, unk50; } Obj149;
s32 gmo_get_render_override_mask(Obj149 *p) { if(!p) return 0; return p->unk4C; }
void gmo_set_render_command_mask(Obj149 *p,s32 mask,s32 value) { s32 inv=~mask; value &= mask; if(p) p->unk50=(p->unk50 & inv)|value; }
void gmo_set_render_override_mask(Obj149 *p,s32 mask,s32 value) { s32 inv=~mask; value &= mask; if(p) p->unk4C=(p->unk4C & inv)|value; }
s32 gmo_get_render_state_bits(Obj149 *p) { if(!p) return 0; return p->unk48; }