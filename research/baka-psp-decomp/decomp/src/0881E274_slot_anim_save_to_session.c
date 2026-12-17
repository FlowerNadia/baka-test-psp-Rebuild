typedef struct{u8 p0[12];u16 id,cur;u8 p10[20];u16 sub;u8 p26[40];u8 busy;u8 p4f[5];u8 a;u8 p55;u8 b;u8 p57[41];}Slot;
typedef struct{Slot slot[7];s32 a380,a384,a388,a38c;u8 a390,p391[2],a393,p394[36],a3b8,a3b9;}State;
typedef struct{u8 pad[24];u8 *data;u32 x;} Entry;
extern State D_0896AC30;extern Entry D_089722A0[];extern u8 scenario_session[];
void slot_anim_save_to_session(void){s32 i=0;u8*p=(u8*)&D_0896AC30;do{u8 a=p[0x54];u8*q=scenario_session+i;u8 b=p[0x56];q[0x11c]=a;q[0x12c]=b;i++;p+=128;}while(i<7);u8 a=D_0896AC30.a393,b=D_0896AC30.a3b9;scenario_session[0xfa]=a;scenario_session[0xfb]=b;}
void slot_resolve_target_record(s32 a,s32 b){s32 n;b&=65535;a&=255;n=b;u8*p=D_089722A0[a].data;Slot*q=&D_0896AC30.slot[a];if(p){if(n!=65535){u16*r=(u16*)(p+n*56);q->sub=r[1];q->cur=r[0];return;}q->sub=65535;q->cur=n;return;}q->sub=n;q->cur=n;}
s32 slot_can_reuse_image(s32 a,s32 b,s32 c){s32 i=a&255,n=b&65535;Slot*p;if(c&255){if(!D_0896AC30.a3b8&&n==D_0896AC30.slot[i].id)goto yes;goto no;}if(D_0896AC30.a3b8)goto no;p=&D_0896AC30.slot[i];if(p->busy)goto no;if(n==p->id)goto yes;no:return 0;yes:return 1;}
extern s32 slot_decode_step(s32,s32);extern void texture_upload_region(s32,s32),texture_upload_palette(s32,s32);
s32 slot_upload_pending_texture(s32 a){if(D_0896AC30.a384){if(slot_decode_step(a,D_0896AC30.a384)){D_0896AC30.a390=0;texture_upload_region(a,D_0896AC30.a380);texture_upload_palette(a,D_0896AC30.a38c);return 1;}goto no;}return 1;no:return 0;}