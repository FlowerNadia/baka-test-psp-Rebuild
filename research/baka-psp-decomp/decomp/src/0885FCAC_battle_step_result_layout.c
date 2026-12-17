typedef struct {u8 pad[0x48];s32(*up)(void*,s32,s32);s32(*down)(void*,s32,s32);} OpsFC;
typedef struct {u8 pad[0x12];s16 val;} ObjFC;
extern OpsFC D_0893C00C;extern ObjFC D_08B0FEF8;
s32 battle_step_result_layout(void){s32 a,b,c,d,e;
a=D_0893C00C.up((u8*)&D_08B0FEF8+0x28A,16,255)&255;
b=(a+D_0893C00C.down((u8*)&D_08B0FEF8+0x22C,6,-72))&255;
c=(b+D_0893C00C.up((u8*)&D_08B0FEF8+0x268,6,296))&255;
d=(c+D_0893C00C.up((u8*)&D_08B0FEF8+0x28E,4,40))&255;
if(D_08B0FEF8.val<0)e=(d+D_0893C00C.up(&D_08B0FEF8.val,8,0))&255;
else if(D_08B0FEF8.val>0)e=(d+D_0893C00C.down(&D_08B0FEF8.val,8,0))&255;
else e=(d+1)&255;
return e==5;
}