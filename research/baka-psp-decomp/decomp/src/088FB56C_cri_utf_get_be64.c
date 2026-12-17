/* identical to cri_utf_get_u64 (matched), with its names changed by decompdecomp */
u64 cri_utf_get_be64(void *arg0, u32 arg1, s32 arg2) {
u8 *rec = *(u8 **)((u8 *)arg0+0x34)+arg2*40;
u64 value=0; u8 *p;
if (rec[9] && arg1 < *(u32 *)((u8 *)arg0+0x30)) {
p=*(u8 **)((u8 *)arg0+0x24)+*(u16 *)((u8 *)arg0+0x2e)*arg1+*(u16 *)(rec+0xa);
return ((u64)p[0]<<56)|((u64)p[1]<<48)|((u64)p[2]<<40)|((u64)p[3]<<32)|((u64)p[4]<<24)|((u64)p[5]<<16)|((u64)p[6]<<8)|p[7];
} if (rec[8]) value=*(u64 *)(rec+0x18); return value;
}