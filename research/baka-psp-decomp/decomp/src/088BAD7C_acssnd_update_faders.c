typedef struct Voice2 Voice2;typedef struct VM2 {void *pad[9];void(*set)(Voice2*,s32);void *reserved;s32(*status)(Voice2*);}VM2;struct Voice2{VM2 *vt;};
extern s32 acsfdr_get_state(void*);extern void criEnvelopeUpdate(void*);extern void acssnd_apply_voice_volume(void*,void*);
void acssnd_update_faders(s32 *p){s32 i;u8 *selected;u8 *row;Voice2 *v;if(p[26]==1||p[55]==1)return;
if(p[27]==1){selected=(u8*)p;selected+=p[4]*12;if(acsfdr_get_state(*(void**)(selected+32))!=1){v=(Voice2*)p[2];if(v->vt->status(v)!=2)return;acssnd_apply_voice_volume(p,(u8*)p+p[4]*12+24);v=(Voice2*)p[2];v->vt->set(v,0);p[27]=0;}}
i=0;if(p[42]>0){row=(u8*)p+32;do{if(*(s8*)(row-4))criEnvelopeUpdate(*(void**)row);i++;row+=12;}while(i<p[42]);}}