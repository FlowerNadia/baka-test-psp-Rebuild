typedef struct Vt7440{u32 pad[9];s32(*query)(void*,s32);}Vt7440;
typedef struct Obj7440{Vt7440*vt;}Obj7440;
typedef struct Buf7440{s32 active;void**obj;s32 a8,aC,a10,total,quarter;void *a1C,*a20,*a24,*a28;}Buf7440;
void ahx_bitreader_bind(Buf7440*a,void**b){s32 x,y;volatile Buf7440*v=a;if(a){v->active=0;v->a8=0;v->aC=0;v->total=0;v->quarter=0;v->a1C=0;v->a20=0;v->a24=0;v->a28=0;v->obj=b;v->a10=0;x=((Vt7440*)*b)->query(b,1);y=x+((Vt7440*)*b)->query(b,0);a->active=1;a->quarter=y/4;a->total=y;a->a1C=0;a->a20=0;a->a28=0;a->a24=0;}}