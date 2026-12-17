s32 cpk_mount_get_file_count(void *, s32);
typedef struct A1 { s32 w[15]; void *p; } A1;
#define W(p,o) (*(s32 *)((char *)(p)+(o)))
s32 cri_binder_fill_bind_info(A1 *a, s32 *b, s32 n) {
 void *p; void *q; s32 count,v; s32 test; void *p4;
 b[0]=a->w[7]; b[1]=a->w[8]; b[2]=a->w[4];
 b[4]=a->w[9]; b[5]=a->w[9]; b[6]=a->w[10]; b[7]=0; b[3]=0;
 switch((u32)a->w[6]) {
 case 3: b[7]=W(a->p,0x1c); break;
 case 5:
 p=a->p; count=W(p,0); test=(n<count)&(n>0); q=*(void **)((char*)p+4);
 if(test) q=(char*)q+n*56;
 b[3]=count;
 if(q) {b[4]=W(q,0x28);b[5]=W(q,0x2c);b[7]=W(q,0x24);}
 else {b[4]=0;b[5]=0;} break;
 case 4: p4=a->p; v=W(p4,0x1d0);b[5]=v;b[7]=W(p4,0x1c);b[3]=cpk_mount_get_file_count((char*)p4+0x20,v);break;
 } return 0;
}