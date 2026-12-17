s32 stdio_parse_open_mode(s32 *err,s8 *mode,s32 *out){s32 result,flags;u32 base;s8 second;
switch(mode[0]){case 'r':result=4;flags=0;base=0;break;case 'w':result=8;flags=1;base=0x300;break;case 'a':result=0x108;flags=1;base=result;break;default:*err=22;return 0;}
if(mode[1]=='+'||mode[2]=='+'){result=0x10;flags=2;}
if(mode[1]=='b'||(second=mode[2])=='b')flags|=0x8000;else if(mode[1]=='t'||second=='t')flags|=0x4000;
*out=(u32)flags|base;return result;}