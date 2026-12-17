/* identical to adxb_get_decode_state (matched), with its names changed by decompdecomp */
s32 cri_read_job_get_io_handle(void *p) { return *(s32*)((u8*)p+4); }
void adxb_set_flag_ac(void *p,s32 x) { if(x==0) { *(s32*)((u8*)p+0xAC)=0; return; } *(s32*)((u8*)p+0xAC)=1; }
void adxb_get_version_revision(u8 *p,u8 *a,u8 *b) { *a=p[0xDE]; *b=p[0xDF]; }
void adxb_set_input_chunk(void *p,s32 a,s32 b) {
 if(*(s16*)((u8*)p+0x98)==0) { *(s32*)((u8*)p+0x48)=a; *(s32*)((u8*)p+0x4C)=b / *(s8*)((u8*)p+0xF); }
 else { *(s32*)((u8*)p+0x48)=a; *(s32*)((u8*)p+0x4C)=b / ((*(s8*)((u8*)p+0xD)/8)* *(s8*)((u8*)p+0xE)); }
 *(s32*)((u8*)p+0x74)=0;
 *(s32*)((u8*)p+0xE4)=0; *(s32*)((u8*)p+0x90)=0; *(s32*)((u8*)p+0x94)=0; *(s32*)((u8*)p+0xE8)=0;
}