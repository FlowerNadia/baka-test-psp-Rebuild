extern s32 cri_edat_open_hook;
s32 cri_set_edat_open_hook(s32 a){cri_edat_open_hook=a;return 0;}
extern s32 cpk_mount_align_up_32(s32),cpk_header_work_size(s32),cpk_header_work_block_count(void),cpk_itoc_work_block_count(void),cpk_itoc_work_size(void*,s32);
extern s64 cpk_get_itoc_size(void*);
s32 cpk_mount_header_work_size(s32 a){s32 t=cpk_header_work_size(0x800);t=cpk_mount_align_up_32(t);t+=a;t+=cpk_header_work_block_count()*0x34;t+=0x34;return t;}
s32 cpk_mount_itoc_work_size(void*p,s32 b,s32 c){s32 v,d=c,r;void*q=(char*)p+0x28;if(p){if(cpk_get_itoc_size(q)==0)return 0;v=cpk_itoc_work_size(q,0);d=*(s32*)((char*)p+0x190);}else v=b;r=cpk_mount_align_up_32(v)+d;return r+cpk_itoc_work_block_count()*0x34+0x34;}
extern void cpk_mount_finish_loader_close(void),cpk_mount_release_tables(void*);
void*cpk_mount_poll_close(void*p){if(!p)return 0;cpk_mount_finish_loader_close();if(*(s32*)((char*)p+4)){return p;}cpk_mount_release_tables(p);return 0;}