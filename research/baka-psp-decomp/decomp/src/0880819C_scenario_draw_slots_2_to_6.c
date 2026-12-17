typedef struct {u8 pad[0x95C];u8 records[7][104];} State;
extern State dialogue_script_state;
extern void (*D_08957694[])(u8,s16,s16,s32,s32);
void libc_copy_bytes(void*,void*,s32);
void scenario_step_slot_transform(u16,void*);
void slot_set_rgb_override(u8,s32);
void scenario_apply_slot_rotation_offset(u16,s16,void*,void*);
void group7_anim_draw(s32,s32,s32,s32,s32);
void scenario_draw_slots_2_to_6(void) {
 u8 buf[7][24]; u8 *p, *q, *y;
 u8 *src; s32 i,end=0,start=0;
 if(dialogue_script_state.pad[0x1A0]==8){dialogue_script_state.pad[0x1A0]=8;end=480;start=-1;}
 i=2; q=buf[i]; src=dialogue_script_state.records[i]; p=buf[2]; y=p+2;
 do {
 libc_copy_bytes(q,src,24);
 scenario_step_slot_transform((u16)i,q);
 slot_set_rgb_override((u8)i,p[0x10]|(p[0x11]<<8)|(p[0x12]<<16));
 scenario_apply_slot_rotation_offset((u16)i,((s16*)p)[11],q,y);
 D_08957694[dialogue_script_state.pad[0x1A0]]((u8)i,*(s16*)p,((s16*)p)[1],start,end);
 i++;q+=24;src+=104;p+=24;y+=24;
 }while(i<7);
 group7_anim_draw(0,0,0,4,-1);
}