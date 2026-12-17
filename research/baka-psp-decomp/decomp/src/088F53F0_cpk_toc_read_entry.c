// Hypothesis: direct error calls let GCC tail-merge logs while keeping original argument register lifetimes and lui a1.
typedef struct {u32 base;u8 pad[92];u16 version;} Header;
typedef struct {s32 rtv;s32 count;s32 header;} Toc;
typedef struct {s32 dir,file,size,extract;u64 offset;s32 id,user,crc;} Info;
extern char D_08953FC4[],D_08953FE8[],D_08953FF0[],D_0895403C[],D_08954048[],D_08954054[],D_08954060[],D_0895406C[],D_08954070[],D_0895407C[];
extern s32 cpk_checksum_enabled;
extern u64 cpk_utf_get_u64_by_name(s32,s32,char*);
extern s32 cpk_utf_get_u32_by_name(s32,s32,char*),cpk_utf_get_string_by_name(s32,s32,char*);
extern void cri_report_error(s32,char*);
s32 cpk_toc_read_entry(Toc *a,Info *b,s32 n){s32 p;p=a->rtv;
if(!p){cri_report_error(0,D_08953FC4);return 0;}if(n>=a->count){cri_report_error(0,D_08953FF0);return 0;}
b->dir=cpk_utf_get_string_by_name(p,n,D_08953FE8);
b->file=cpk_utf_get_string_by_name(p,n,D_0895403C);
b->size=cpk_utf_get_u32_by_name(p,n,D_08954048);
b->extract=cpk_utf_get_u32_by_name(p,n,D_08954054);
if(((Header*)a->header)->version>=8)b->offset=cpk_utf_get_u64_by_name(p,n,D_08954060)+(u64)((Header*)a->header)->base;
else b->offset=cpk_utf_get_u64_by_name(p,n,D_08954060)+0x800;
b->id=cpk_utf_get_u32_by_name(p,n,D_0895406C);
b->user=cpk_utf_get_string_by_name(p,n,D_08954070);
b->crc=cpk_utf_get_u32_by_name(p,n,D_0895407C);
if(b->size==0||cpk_checksum_enabled!=1)b->crc=0;
if(b->size!=0){if(b->extract==0)b->extract=b->size;}return 1;
}