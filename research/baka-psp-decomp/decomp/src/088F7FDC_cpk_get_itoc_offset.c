extern s32 cpk_checksum_enabled;
s32 cpk_get_checksum_enabled(void){return cpk_checksum_enabled;}
extern char D_08953F44[];extern char *cpk_analyzer_version_string;
void cpk_analyzer_init(s32 *p){*p=0;cpk_analyzer_version_string=D_08953F44;}
s64 cpk_get_itoc_offset(void *p){return *(s64*)((char*)p+0x28);}
s32 cpk_header_enable_table_checks(void *p){return *(s32*)((char*)p+0x88)=1;}