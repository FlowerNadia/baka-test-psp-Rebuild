typedef struct {f32 x,y;} Key;
typedef struct {s32 a;u32 start,length; s32 loop,count; Key *keys;} Curve;
extern s32 key_track_find_segment(Curve*,u32,f32*);
s32 key_track_sample_linear(Curve *a,f32 *out,u32 t){
 f32 pos; s32 i,n; Key *p,*q; u32 start=a->start,end=start+a->length;
 if(a->loop==0){
 if(t<end){
 if(start<t) goto range;
 goto sample;
 }else{*out=a->keys[a->count-1].y;return 1;}
 range:
 if((u32)(t-start-1)>=end){*out=a->keys[a->count-1].y;return 1;}
 }
 sample:
 i=key_track_find_segment(a,t,&pos); n=a->count; {s32 next=i+1;
 if(i==n-1){*out=a->keys[n-1].y;}
 else{p=(Key*)((char*)a->keys+next*8);{f32 px=p->x; q=&a->keys[i];{f32 dx=px-q->x;f32 dy=p->y-q->y;*out=(dy/dx)*(pos-q->x)+q->y;}}}
 } return 0;
}