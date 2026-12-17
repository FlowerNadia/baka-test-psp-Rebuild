#define SCAN_ARG(T) (((T*)++arg2)[-1])
typedef struct ScanFile {u8 *unk0;s32 unk4;} ScanFile;
extern s32 libc_mbtowc_reentrant(void*,u16*,s8*,s32,s32*);
extern s32 stdio_refill(ScanFile*);
extern f32 soft_truncate_f64_to_f32(f64);
extern long libc_strtol(u8*,u8**,s32);
extern s8 *libc_scan_build_scanset(s8*,s8*);
extern f64 libc_atof(u8*);
extern unsigned long libc_strtoul(u8*,u8**,s32);
extern u32 libc_fread(void*,u32,u32,ScanFile*);
extern s32 libc_ungetc(s32,ScanFile*);
extern s8 D_08955E70[];
extern s16 D_08955F78[];
extern void *libc_default_reent;
extern s32 libc_mb_cur_max;
#define temp_30 (D_08955E70+1)
static inline u8 scan_get(ScanFile*p){p->unk4--;return *p->unk0++;}
s32 libc_vfscanf(ScanFile*,s8*,void**);
s32 libc_vfscanf(ScanFile *arg0, s8 *arg1, void **arg2) {
    s8 *var_23=arg1;
    u16 sp0;
    s8 sp4[256];
    u8 sp104[352];
    s32 sp264;
    s32 sp270;
    unsigned long (*sp274)(u8 *, u8 **, s32)=NULL;
    f32 *temp_16_2;
    f64 temp_ret;
    s32 var_21;
    s32 var_22;
    s32 temp_20;
    s32 temp_20_2;
    s32 var_4_2;

    s32 temp_5;
    s32 temp_5_5;
    s32 flags;
#define var_16_2 flags
    s32 literal_index;
    u32 var_16_3;
    s32 var_16_6;
    s32 var_17_2;
    s32 var_19_3;
    s32 var_19_5;
    s32 var_2;
    s32 var_4_5;
    s32 var_4_6;
    s32 var_4_11;
    s8 *var_17_6;
    s8 temp_4_6;
    s8 temp_5_3;
    s8 var_4_14;
    s32 var_4_3;
    u32 temp_19;
    u32 var_17;
    u32 var_19;
    u32 var_19_2;
    u32 var_19_4;
    u8 *temp_17;
    u8 *temp_17_2;
    u8 *temp_4;
    u8 *temp_4_10;
    u8 *var_16_4;
    u8 *var_16_5;
    u8 *var_17_3;
    u8 *var_17_4;
    u8 temp_5_7;
    u8 temp_6;
    void **temp_16;
    void **temp_4_3;
    void **temp_4_4;
    void *var_4;

    sp264 = 0;
    sp270 = 0;
    var_21 = 0;
    var_22 = 0;
    for (;;) {
    var_4 = libc_default_reent;
    temp_20 = libc_mb_cur_max;
    temp_20_2 = libc_mbtowc_reentrant(var_4, &sp0, var_23, temp_20, &sp264);
    var_23 += temp_20_2;
    if (sp0 != 0) {
        if ((temp_20_2 == 1) && (temp_30[sp0] & 8)) {
            var_4_2 = arg0->unk4;
loop_5:
            if ((var_4_2 > 0) || (stdio_refill(arg0) == 0)) {
                temp_4 = arg0->unk0;
                if (temp_30[*temp_4] & 8) {
                    temp_5 = arg0->unk4 - 1;
                    arg0->unk4 = temp_5;
                    arg0->unk0 = temp_4 + 1;
                    var_22 += 1;
                    var_4_2 = temp_5;
                    goto loop_5;
                }
                goto block_231;
            }
            goto scan_done;
        }
        var_16_2 = 0;
        if (sp0 == 0x25) {
            var_19 = 0;
            var_16_2 = 0;
loop_11:
            var_4_3 = *var_23++;
            switch (var_4_3) {
                case 0x25:
                    var_16_2 = 0;
block_15:
 literal_index=0;
 var_17_6=var_23-temp_20_2;
 for(;literal_index<temp_20_2;var_22++,literal_index++,var_17_6++){
  if(arg0->unk4<=0 && stdio_refill(arg0))goto block_233;
  temp_4_10=arg0->unk0;
  if(*temp_4_10!=*var_17_6)goto scan_done;
  arg0->unk4--;
  arg0->unk0=temp_4_10+1;
 }
 goto block_231;
                case 0x2A: var_16_2 |= 8; goto loop_11;
                case 0x6C: var_16_2 |= 1; goto loop_11;
                case 0x4C: var_16_2 |= 2; goto loop_11;
                case 0x68: var_16_2 |= 4; goto loop_11;
                case 0x30: case 0x31: case 0x32: case 0x33: case 0x34:
                case 0x35: case 0x36: case 0x37: case 0x38: case 0x39:
                    var_19 = ((var_19 * 0xA) + var_4_3) - 0x30;
                    goto loop_11;
                case 0x44:
                    var_16_2 |= 1;
                case 0x64:
                    var_17 = 3;
                    var_21 = 0xA;
                    sp274 = (unsigned long (*)(u8*,u8**,s32))libc_strtol;
                    goto block_50;
                case 0x69:
                    var_17 = 3;
                    var_21 = 0;
                    sp274 = (unsigned long (*)(u8*,u8**,s32))libc_strtol;
                    goto block_50;
                case 0x4F:
                    var_16_2 |= 1;
                case 0x6F:
                    var_17 = 3;
                    var_21 = 8;
                    sp274 = libc_strtoul;
                    goto block_50;
                case 0x75:
                    sp274 = libc_strtoul;
                    var_17 = 3;
                    var_21 = 0xA;
                    goto block_51;
                case 0x58:
                case 0x78:
                    var_16_2 |= 0x100;
                    sp274 = libc_strtoul;
                    var_17 = 3;
                    var_21 = 0x10;
                    goto block_51;
                case 0x45: case 0x47: case 0x65: case 0x66: case 0x67:
                    var_17 = 4;
                    goto block_51;
                case 0x73:
                    var_17 = 2;
                    goto block_51;
                case 0x5B:
                    var_23 = libc_scan_build_scanset(sp4, var_23);
                    var_16_2 |= 0x20;
                    var_17 = 1;
                    goto block_51;
                case 0x63:
                    var_16_2 |= 0x20;
                    var_17 = 0;
                    goto block_51;
                case 0x70:
                    var_16_2 |= 0x110;
                    sp274 = libc_strtoul;
                    var_17 = 3;
                    var_21 = 0x10;
                    goto block_51;
                case 0x6E:
if(!(var_16_2&8)){
 if(var_16_2&4)*SCAN_ARG(s16*)=var_22;
 else if(var_16_2&1)*SCAN_ARG(long*)=var_22;
 else *SCAN_ARG(s32*)=var_22;
}
                    goto block_232;
                case 0x0:
                    return -1;
            default:
                if (temp_30[var_4_3] & 1) {
                    var_16_2 |= 1;
                }
                var_17 = 3;
                var_21 = 0xA;
                    sp274 = (unsigned long (*)(u8*,u8**,s32))libc_strtol;
block_50:
block_51:
                if ((arg0->unk4 > 0) || (stdio_refill(arg0) == 0)) {
                    if (!(var_16_2 & 0x20)) {
                        if (temp_30[*arg0->unk0] & 8) {
                            s32 temp_5_2;
loop_55:
                            var_22 += 1;
                            temp_5_2 = arg0->unk4 - 1;
                            arg0->unk4 = temp_5_2;
                            if (temp_5_2 > 0) {
                                arg0->unk0 += 1;
                                goto block_58;
                            }
                            if (stdio_refill(arg0) == 0) {
block_58:
                                if (!(temp_30[*arg0->unk0] & 8)) {
                                    goto block_60;
                                }
                                goto loop_55;
                            }
                            goto block_233;
                        }
                    }
block_60:
                    {
                        switch(var_17) {
                        case 0:
                            if (var_19 == 0) {
                                var_19 = 1;
                            }
                            if (var_16_2 & 8) {
                            var_16_3 = 0;
 for(;;){
  if((u32)arg0->unk4<var_19){
   var_16_3=var_16_3+arg0->unk4; var_19-=arg0->unk4; arg0->unk0+=arg0->unk4;
   if(stdio_refill(arg0)){ if(!var_16_3)goto block_233; break; }
  } else {
   temp_4=arg0->unk0+var_19; arg0->unk4-=var_19; var_16_3+=var_19; arg0->unk0=temp_4; break;
  }
 }
 var_22+=var_16_3;
 goto block_231;
} else {
                                temp_16 = arg2 + 1;
                                temp_19 = libc_fread(temp_16[-1], 1U, var_19, arg0);
                                arg2 = temp_16;
                                if (temp_19 != 0) {
                                    var_22 += temp_19;
                                    var_4_5 = sp270 + 1;
                                    sp270 = var_4_5;
                                    goto block_231;
                                }
                                goto block_233;
}
case 1:
                            temp_5_3 = sp4[*arg0->unk0];
                            if (var_19 == 0) {
                                var_19 = -1U;
                            }
                            if (var_16_2 & 8) {
                            var_17_2 = 0;
                            if (temp_5_3 != 0) {
loop_89:
                                arg0->unk4 -= 1;
                                var_17_2 += 1;
                                var_19 -= 1;
                                arg0->unk0 += 1;
                                if (var_19 != 0) {
                                    if ((arg0->unk4 <= 0) && (stdio_refill(arg0) != 0)) {
                                        if(var_17_2==0)goto block_233;goto block_96;
                                    }
                                    if (sp4[*arg0->unk0] == 0) {
                                        goto block_95;
                                    }
                                    goto loop_89;
                                }
                                goto block_95;
                            }
block_95:
                            if (var_17_2 != 0) {
block_96:
                                var_22 += var_17_2;
                                goto block_231;
                            }
                            goto scan_done;
} else {
                                temp_4_3 = arg2 + 1;
                                var_16_4 = temp_4_3[-1];
                                arg2 = temp_4_3;
                                temp_17 = var_16_4;
                                if (temp_5_3 != 0) {
loop_98:
                                    *var_16_4=scan_get(arg0);
                                    var_19 -= 1;
                                    var_16_4 += 1;
                                    if (var_19 != 0) {
                                        if ((arg0->unk4 <= 0) && (stdio_refill(arg0) != 0)) {
                                            if(var_16_4==temp_17)goto block_233;goto block_104;
                                        }
                                        if (sp4[*arg0->unk0] == 0) {
                                            goto block_104;
                                        }
                                        goto loop_98;
                                    }
                                    goto block_104;
                                }
block_104:
                                var_17_2 = var_16_4 - temp_17;
                                if (var_17_2 != 0) {
                                    *var_16_4 = 0;
                                    sp270 += 1;
                                    goto block_96;
                                }
                                goto scan_done;
}
case 2:
                            temp_5_5 = temp_30[*arg0->unk0] & 8;
                            if (var_19 == 0) {
                                var_19 = -1U;
                            }
                            if (var_16_2 & 8) {
                            var_16_6 = 0;
                            if (temp_5_5 == 0) {
loop_112:
                                arg0->unk4 -= 1;
                                var_16_6 += 1;
                                var_19 -= 1;
                                arg0->unk0 += 1;
                                if ((var_19 != 0) && ((arg0->unk4 > 0) || (stdio_refill(arg0) == 0))) {
                                    if (!(temp_30[*arg0->unk0] & 8)) {
                                        goto loop_112;
                                    }
                                }
                            }
                            var_22 += var_16_6;
                            goto block_231;
} else {
                                temp_4_4 = arg2 + 1;
                                var_16_5 = temp_4_4[-1];
                                arg2 = temp_4_4;
                                temp_17_2 = var_16_5;
                                if (temp_5_5 == 0) {
loop_118:
                                    *var_16_5=scan_get(arg0);
                                    var_19 -= 1;
                                    var_16_5 += 1;
                                    if ((var_19 != 0) && ((arg0->unk4 > 0) || (stdio_refill(arg0) == 0))) {
                                        if (!(temp_30[*arg0->unk0] & 8)) {
                                            goto loop_118;
                                        }
                                    }
                                }
                                *var_16_5 = 0;
                                var_4_5 = sp270 + 1;
                                var_22 += var_16_5 - temp_17_2;
                                sp270 = var_4_5;
                                    goto block_231;
}
case 3:
                            var_19_2 = var_19 - 1;
                            if (var_19_2 >= 0x15DU) {
                                var_19_2 = 0x15C;
                            }
                            var_19_3 = var_19_2 + 1;
                            var_16_2 = var_16_2 | 0x2C0;
                            for (var_17_3 = sp104; var_19_3; var_19_3--) {
 temp_6=*arg0->unk0;
 switch(temp_6) {
 case '0':
  if(!var_21){var_21=8;var_16_2|=0x100;}
  if(var_16_2&0x200) var_16_2&=~0x2C0;
  else var_16_2&=~0x1C0;
  break;
 case '1':case '2':case '3':case '4':case '5':case '6':case '7':
  var_21=D_08955F78[var_21];var_16_2&=~0x1C0;break;
 case '8':case '9':
  var_21=D_08955F78[var_21];if(var_21<9)goto integer_end;
  var_16_2&=~0x1C0;break;
 case 'a':case 'b':case 'c':case 'd':case 'e':case 'f':
 case 'A':case 'B':case 'C':case 'D':case 'E':case 'F':
  if(var_21<11)goto integer_end;var_16_2&=~0x1C0;break;
 case '+':case '-':
  if(!(var_16_2&0x40))goto integer_end;var_16_2&=~0x40;break;
 case 'x':case 'X':
  if(!(var_16_2&0x100)||var_17_3!=sp104+1)goto integer_end;
  var_21=16;var_16_2&=~0x100;break;
 default:goto integer_end;
 }
 *var_17_3++=temp_6;
 if(--arg0->unk4>0) arg0->unk0++;
 else if(stdio_refill(arg0))break;
 }
integer_end:
 var_4_6=var_16_2&0x80;
                            if (var_4_6 != 0) {
                                if ((u32) sp104 < (u32) var_17_3) {
                                    var_17_3--;
                                    libc_ungetc((s32) *(s8*)var_17_3, arg0);
                                }
                                goto scan_done;
                            }
                            temp_4_6 = ((s8*)var_17_3)[-1];
                            if ((temp_4_6 == 0x78) || (temp_4_6 == 0x58)) {
                                var_17_3 -= 1;
                                libc_ungetc((s32) temp_4_6, arg0);
                            }
                            {
                            s32 next_nread = var_22 + (var_17_3 - sp104);
                            if (!(var_16_2 & 8)) {
                                *var_17_3 = 0;
                                var_4_3 = sp274(sp104, NULL, (s32) var_21);
if(var_16_2&0x10)*SCAN_ARG(void**)=(void*)var_4_3;
 else if(var_16_2&4)*SCAN_ARG(s16*)=var_4_3;
 else if(var_16_2&1)*SCAN_ARG(long*)=var_4_3;
 else *SCAN_ARG(s32*)=var_4_3;
                                sp270 += 1;
                            }
                            var_22 = next_nread;
                            }
                            goto block_231;
                        case 4:
                            var_19_4 = var_19 - 1;
                            if (var_19_4 >= 0x15DU) {
                                var_19_4 = 0x15C;
                            }
                            var_19_5 = var_19_4 + 1;
                            var_16_2 = var_16_2 | 0x3C0;
                            for (var_17_4 = sp104; var_19_5; var_19_5--) {
 temp_5_7=*arg0->unk0;
 switch(temp_5_7) {
 case '0':case '1':case '2':case '3':case '4':case '5':case '6':case '7':case '8':case '9':
  var_16_2&=~0xC0;break;
 case '+':case '-':
  if(!(var_16_2&0x40))goto float_end;
  var_16_2&=~0x40;break;
 case '.':
  if(!(var_16_2&0x100))goto float_end;
  var_16_2&=~0x140;break;
 case 'e':case 'E':
  if((var_16_2&0x280)!=0x200)goto float_end;
  var_16_2=(var_16_2&~0x300)|0xC0;break;
 default:goto float_end;
 }
 *var_17_4++=temp_5_7;
 if(--arg0->unk4>0)arg0->unk0++;
 else if(stdio_refill(arg0))break;
 }
float_end:
 var_4_11=var_16_2&0x80;
                            if (var_4_11 != 0) {
                                if (var_16_2 & 0x200) {
                                    if ((u32) sp104 < (u32) var_17_4) {
                                        do {
                                            --var_17_4;
                                            libc_ungetc((s32) *(s8*)var_17_4, arg0);
                                        } while ((u32) sp104 < (u32) var_17_4);
                                    }
                                    goto scan_done;
                                }
                                var_17_4 -= 1;
                                var_4_14 = *(s8*)var_17_4;
                                if ((var_4_14 != 0x65) && (var_4_14 != 0x45)) {
                                    libc_ungetc((s32) var_4_14, arg0);
                                    var_17_4 -= 1;
                                    var_4_14 = *(s8*)var_17_4;
                                }
                                libc_ungetc((s32) var_4_14, arg0);
                            }
                            {
                            s32 float_suppressed=var_16_2 & 8;
                            var_22 += var_17_4 - sp104;
                            if (!float_suppressed) {
                                *var_17_4 = 0;
                                temp_ret = libc_atof(sp104);
if(var_16_2&1)*SCAN_ARG(f64*)=temp_ret;
 else if(var_16_2&2)*SCAN_ARG(long double*)=temp_ret;
 else {temp_16_2=SCAN_ARG(f32*);*temp_16_2=soft_truncate_f64_to_f32(temp_ret);}
                                var_4_5 = sp270 + 1;
                                sp270 = var_4_5;
                                    goto block_231;
                            }
                            }
                            goto block_231;
                        default:goto block_231;
                        }
                    }
                } else {
                    goto block_233;
                }
            }
        } else {
goto block_15;
block_231:
block_232:
            continue;
        }
    } else {
        goto scan_done;
    }
}
scan_done:
 return sp270;
block_233:
                var_2 = -1;
                if (sp270 != 0) {
                    var_2 = sp270;
                }
                return var_2;
}
