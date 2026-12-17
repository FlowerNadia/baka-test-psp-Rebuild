typedef struct {f32 x,y;} Key;
typedef struct {s32 v;u32 start,duration;s32 done,count;Key*keys;} Timeline;
static inline u32 adjust(u32 v,u32 flag){switch(flag){case 0:return v;default:return v-1;}}
s32 key_track_find_segment(Timeline*p,u32 time,f32*out,u32 d){
    Key*k;
    f32 t;
    s32 count,r,i;
    u32 start,n;
    start=p->start;
    d=p->duration;
    n=start<time;
    start=time-start;
    count=p->count;
    start=adjust(start,n);
    t=(f32)(start%d)/(f32)d;
    i=0;
    r=0;
    if(i<count){
        k=p->keys;
        do{
            if(k->x<=t){
                r=i;
                i=r+1;
                k++;
            }else break;
        }while(i<count);
    }
    if(out)*out=t;
    return r;
}
