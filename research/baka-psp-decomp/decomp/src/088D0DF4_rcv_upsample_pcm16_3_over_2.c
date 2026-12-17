typedef struct { u8 pad[0x14]; s32 count,previous; s16 queue[8]; s32 consumed,produced; } ResampleState;
void rcv_upsample_pcm16_3_over_2(ResampleState *st,s16 *input,s32 *inputCount,s16 *output,s32 *outputCount){
s32 produced=0,pending=st->count,available=*outputCount,previous=st->previous;
s32 take,count,groups,consumed,more,used,twice,next;
s16 *queue=st->queue;
if(available<pending){twice=available;available=0;}else{twice=pending;available-=pending;}
for(;twice>0;twice--){*output++=queue[3-pending];produced++;pending--;}
count=*inputCount;
groups=available/3;
take=count>>1;
more=groups<take;
take=take<=groups?take:groups;
used=take*2;
consumed=used;
produced+=take*3;
for(;take>0;take--){twice=input[0]*2;
output[0]=(previous+twice)/3;
next=input[1];input+=2;
output[2]=next;
output[1]=(twice+next)/3;
previous=next;
output+=3;}
if(pending<=0){
if(more){
twice=input[0]*2;
consumed=used+2;pending=3;
queue[0]=(previous+twice)/3;
next=input[1];
queue[2]=next;
queue[1]=(twice+next)/3;
previous=next;
}else if(count==1){
queue[0]=input[0];
consumed=used+1;pending=1;
previous=input[0];
}
}
st->previous=previous;
st->count=pending;
st->consumed+=consumed;
st->produced+=produced;
*inputCount=consumed;
*outputCount=produced;
}