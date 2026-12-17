extern void cpk_mount_close_loader(void*,s32);
extern void cpk_mount_free_table_buffer(void*,s32),cpk_close_toc(void*),cpk_close_itoc(void*),cpk_gtoc_release(void*);
void cpk_mount_release_tables(void*);
s32 cri_psp_io_is_read_complete(void*a,s32*b){*b=1;return 0;}
void cpk_mount_begin_close(s32*a){if(*a!=19)cpk_mount_close_loader(a,1);}
void cpk_mount_destroy(void*a){cpk_mount_close_loader(a,0);cpk_mount_release_tables(a);}
#define F(p,o) (*(s32*)((char*)(p)+(o)))
void cpk_mount_release_tables(void*a){
if(F(a,0x14)){cpk_gtoc_release((char*)a+0xC4);cpk_mount_free_table_buffer(a,1);}
if(F(a,0x1C)){cpk_close_itoc((char*)a+0x10C);cpk_mount_free_table_buffer(a,2);}
if(F(a,0xC)){cpk_close_toc((char*)a+0xB8);cpk_mount_free_table_buffer(a,0);if(F(a,0xC))cpk_mount_free_table_buffer(a,0);}
}