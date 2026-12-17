s32 bit_index_of(s32 unused,s32 bits){s32 i;for(i=0;i<32;i++){if(bits==(1<<i))return i;}return -1;}
s32 cursor_blocked_at_edge(u16 a,s16 b,u16 c,u16 d,u8 e){if(!e){if(a==c&&b<0)return 1;if(a>=d-1&&b>0)return 1;}return 0;}
typedef struct {s16 a,b,c,d,e,f,g,h,i,j;} SmallRecord;
extern SmallRecord ui_scrollbar_slots[8];
void ui_scrollbar_configure(u8 a,u16 b,u16 c,u16 d,u16 e,s16 f,s16 g){if(a<8){SmallRecord*p=&ui_scrollbar_slots[a];p->a=b;p->b=c;p->c=d;p->d=0;p->e=e;p->f=0;p->g=f;p->h=g;p->i=0;p->j=0;}}
extern u8 psp_msg_dialog_params[];
extern void libc_copy_cstring_padded(void*,s32,s32);
void psp_msg_dialog_set_text(s32 a){u8*p=psp_msg_dialog_params;libc_copy_cstring_padded(p+0x3c,a,0x1ff);p[0x23b]=0;}
