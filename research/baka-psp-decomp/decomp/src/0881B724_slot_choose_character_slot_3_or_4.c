/* Hypothesis: narrow first callee parameter separates argument3 from s32 compare3 CSE; direct final returns should retain two-branch target selector while keeping only saved r. */
typedef struct {u8 pad[0x1a6];u16 id1;u8 pad1[7];u8 kind1;u8 pad2[0x226-0x1b0];u16 id2;u8 pad3[7];u8 kind2;} BState;
typedef struct {u8 pad[0xf9];u8 kind;} BGlobal;
extern BState D_0896AC30;extern BGlobal scenario_session;
extern s32 slot_record_character_id(u8,u16);
s32 slot_choose_character_slot_3_or_4(u16 a){
s32 r=3;u32 v=slot_record_character_id(3,a);u8 k1=D_0896AC30.kind1,k2=D_0896AC30.kind2;
s32 m=k1&255,n=k2&255;if(v==m)return r;
if(v==n)return 4;
if(D_0896AC30.id1==65535)return r;
if(D_0896AC30.id2==65535)return 4;
{ s32 result=3;if(scenario_session.kind==3)result=4;return result;}
}