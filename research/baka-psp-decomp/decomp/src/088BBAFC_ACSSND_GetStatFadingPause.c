#define W(p,o) (*(s32*)((u8*)(p)+(o)))
extern void acs_report_error(char*,...);extern char D_0894D270[],D_0894D23C[];
extern s32 acsfdr_set_curve(s32,s32);
void acssnd_add_volume_offset(void*p,s32 n){s32 v=W(p,0xCC)+n;W(p,0xD0)=1;W(p,0xCC)=v;}
void acssnd_set_fade_curve(void*p,s32 n){s32 i=0; s32*q;if(W(p,0xA8)>0){q=(s32*)((u8*)p+0x20);do{i++;acsfdr_set_curve(*q,n);q+=3;}while(i<W(p,0xA8));}}
s32 ACSSND_GetStatFadingPause(void*p){if(!W(p,0x58)){acs_report_error(D_0894D270);return 4;}return W(p,0xDC);}
void ACSSND_PauseFading(void*p,s32 n){if(!W(p,0x58)){acs_report_error(D_0894D23C);return;}W(p,0xDC)=n;}