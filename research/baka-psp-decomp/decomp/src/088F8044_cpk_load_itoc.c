/* identical to cpk_load_toc (matched), with its names changed by decompdecomp */
extern s32 cpk_parse_itoc(s32,s32,s32);
void cpk_load_itoc(s32 a,s32 b,s32 c){cpk_parse_itoc(b,c,a);}
extern void cpk_itoc_add_work_overhead(s32);
extern s64 cpk_get_itoc_size(void*),cpk_get_gtoc_size(void*);
void cpk_itoc_work_size(void*a){s32 v=0;if(a)v=cpk_get_itoc_size(a);cpk_itoc_add_work_overhead(v);}
extern s32 D_08953F44;extern s32 *cpk_analyzer_version_string;
void cpk_analyzer_init(s32*a){*a=0;cpk_analyzer_version_string=&D_08953F44;}
s32 cpk_gtoc_work_size(void*a){s32 v=0;if(a)v=cpk_get_gtoc_size(a);return v+0x5E8;}