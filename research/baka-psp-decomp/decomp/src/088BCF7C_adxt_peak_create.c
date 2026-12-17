/* Predict distinct long clear alias lets GCC delay clears independently of source loads, matching target schedule. */
typedef struct {s32 value;u8 pad[12];long zero;} CopyView;
typedef struct {s8 active,flag,channels,pad; s32 a[2],b[2],zero[2];s32 count,rate;f32 gain,other;s32 tail;} AudioSlot;
extern AudioSlot adxt_peak_pool[16];extern f32 D_08956FB8[];extern void adx_lock_type_1(void),adx_unlock_type_1(void);
AudioSlot *adxt_peak_create(s32 n,s32*a,s32*b){s32 av,rem,i,j,value,v0,v1,v2,v3;AudioSlot*p,*scan,*base=adxt_peak_pool;s32 *oa,*ob,*srcA,*srcB,*dstB;for(i=0;i<16;i++){if(!base[i].active)break;}if(i==16)return 0;adx_lock_type_1();p=(AudioSlot*)(i*48+(u32)base);p->channels=n;for(j=0;j<n;j++){oa=p->a;ob=p->b;CopyView*d=(CopyView*)((j<<2)+(u32)oa);d->value=a[j];value=b[j];d->zero=0;ob[j]=value;}
done:{volatile AudioSlot*q=p;q->count=n;q->rate=44100;q->other=D_08956FB8[1];q->active=1;q->flag=0;q->tail=0;q->gain=D_08956FB8[1];}adx_unlock_type_1();return p;}
