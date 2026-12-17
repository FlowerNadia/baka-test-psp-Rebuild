extern s32 cpk_mount_submit_read(void*,s32,s64);extern void cpk_mount_close_loader(void*,s32);extern s32 cpk_mount_get_loader_status(void*);extern s32 cpk_mount_alloc_table_buffer(void*,s32,s32);extern void cpk_mount_free_table_buffer(void*,s32);extern s32 cpk_mount_get_table_buffer(void*,s32);extern void cpk_mount_report_work_shortage(void*);extern u32 cpk_mount_start_table_read(void*,u32,s32);extern u32 cpk_bind_state_1_error_stub(void*);extern u32 cpk_bind_state_2_error_stub(void*);extern void cpk_mount_release_checksum_loader(void*);extern s32 cpk_mount_start_checksum_read(void*,s32);extern s32 cpk_mount_poll_checksum_read(void*,s32);extern u64 cpk_get_toc_size(void*);extern u64 cpk_get_itoc_size(void*);extern u64 cpk_get_gtoc_size(void*);extern s32 cpk_load_toc(void*,void*,s32,void*);extern s32 cpk_load_itoc(void*,void*,s32,void*);extern s32 cpk_load_gtoc(void*,void*,s32,void*,void*);extern s32 cpk_parse_header(void*,void*,s32,void*);extern s32 cpk_get_checksum_enabled(void);extern s32 cri_atomic_exchange_s32(void*,s32);extern void cri_report_error(s32,void*);
extern char D_089528B4[];
extern char D_0895293C[];
extern char D_08952990[];
extern char D_089529E4[];
extern char D_08952A4C[];
extern char D_08952ADC[];
extern char D_08952B08[];

s32 cpk_bind_step(void *arg0) {
    void *temp_20;
    s32 temp_2;
    s32 sentinel;
    s32 temp_2_3;
    s32 temp_2_4;
    s32 temp_2_5;
    s32 temp_2_6;
    s32 var_19;
    s32 var_3;
    u32 var_17;
    u32 var_5_2;
    u64 temp_ret_8;
    u64 temp_ret_9;
    void *temp_16;
    void *temp_16_2;
    void *temp_16_4;
    void *temp_21;

    temp_20 = arg0 + 0x15C;
    var_19 = 0;
    var_17 = (*(s32*)((u8*)arg0+0x0));
    var_3 = 0;
    if (cri_atomic_exchange_s32(temp_20, 1) == 0) {
        switch (var_17) {
        case 0: case 18: break;
        case 1:
            var_17 = cpk_bind_state_1_error_stub(arg0);
            break;
        case 2:
            var_17 = cpk_bind_state_2_error_stub(arg0);
            break;
        case 3:
            (*(s64*)((u8*)arg0+0x150)) = 0;
            temp_2 = cpk_mount_alloc_table_buffer(arg0, 0, 0x800);
            if(temp_2==0){cri_report_error(0,D_089528B4);var_17=-1U;break;}
            var_5_2=cpk_mount_submit_read(arg0,temp_2,0x800LL); var_17=(var_5_2 == -1U) ? -1U : 4U;
            break;
        case 4:
            sentinel = cpk_mount_get_loader_status(arg0);
            if (sentinel == 2) {
                temp_21 = arg0 + 0x28;
                temp_2_3 = cpk_parse_header(arg0 + 0x20, temp_21, cpk_mount_get_table_buffer(arg0, 0), arg0 + 0x168);
                if (temp_2_3 != 0) {
                    if(temp_2_3==sentinel) cri_report_error(0,D_0895293C);
                    else if(temp_2_3!=3) cri_report_error(0,D_08952990);
                    else if(*(s32*)((u8*)arg0+0x188)) cri_report_error(0,D_089529E4);
                    else cri_report_error(0,D_08952A4C);
                    var_17=-1U; break;
                }
                cpk_mount_free_table_buffer(arg0, 0);
                if ((*(s32*)((u8*)arg0+0x18C)) == 1) {
                    var_17 = 0x12;
                } else {
                    if ((*(s32*)((u8*)arg0+0x198)) == 0) {
                        (*(s32*)((u8*)arg0+0x194)) = 0;
                        goto block_24;
                    }
                    temp_2_3 = cpk_get_checksum_enabled();
                    (*(s32*)((u8*)arg0+0x194)) = 0;
                    if (temp_2_3 != 0) {
                        if (cpk_get_toc_size(temp_21) != 0) {
                            var_17 = 0xB;
                            goto tail;
                        }
                        if (cpk_get_itoc_size(temp_21) == 0) {
                            goto tail;
                        }
                        var_17 = 0xF;
                        goto tail;
                    } else {
block_24:
                        var_17 = 0x11;
tail:
                        var_19 = 1;
                    }
                }
            }
            break;
        case 5:
            var_17 = cpk_mount_start_table_read(arg0, var_17, 0);
            break;
        case 6:
            if (cpk_mount_get_loader_status(arg0) == 2) {
                temp_16 = arg0 + 0x28;
                if (cpk_load_toc(temp_16, arg0 + 0xB8, cpk_mount_get_table_buffer(arg0, 0), arg0 + 0x168) != 1) {
                    if (*(s32*)((u8*)arg0+0x70) != 0) {
                        cri_report_error(0, D_08952ADC);
                    } else {
                        cpk_mount_report_work_shortage(arg0);
                    }
                    var_17 = -1U;
                } else if (cpk_get_itoc_size(temp_16) != 0) {
                    var_17 = 9;
                    var_19 = 1;
                } else if (cpk_get_gtoc_size(temp_16) != 0) {
                    var_17 = 7;
                    var_19 = 1;
                } else {
                    var_17 = 0x12;
                }
            }
            break;
        case 7:
        case7:
            var_17 = cpk_mount_start_table_read(arg0,var_17,1); break;
        case 8:
            if (cpk_mount_get_loader_status(arg0) == 2) {
                if (cpk_load_gtoc(arg0 + 0x28, arg0 + 0xC4, cpk_mount_get_table_buffer(arg0, 1), arg0 + 0x168, arg0 + 0xB8) != 1) {
                    if (*(s32*)((u8*)arg0+0x78) != 0) {
                        cri_report_error(0, D_08952B08);
                    } else {
                        cpk_mount_report_work_shortage(arg0);
                    }
                    var_17 = -1U;
                } else {
                    var_17 = 0x12;
                }
            }
            break;
        case 9:
            var_17 = cpk_mount_start_table_read(arg0,var_17,2); break;
        case 10:
            if (cpk_mount_get_loader_status(arg0) == 2) {
                temp_16_2 = arg0 + 0x28;
                if (cpk_load_itoc(temp_16_2, arg0 + 0x10C, cpk_mount_get_table_buffer(arg0, 2), arg0 + 0x168) != 1) {
                    cpk_mount_report_work_shortage(arg0);
                    var_17 = -1U;
                } else {
                    u64 t5 = cpk_get_gtoc_size(temp_16_2);
                    var_17 = 0x12;
                    if (t5 != 0) {
                        var_17 = 7;
                        goto case7;
                    }
                }
            }
            break;
        case 11:
            var_17=0xC;
            if(cpk_mount_start_checksum_read(arg0,0)==3) {
                var_17 = 0x11;
                var_19=1; break;
            }
            break;
        case 12:
            temp_2_4 = cpk_mount_poll_checksum_read(arg0, 0);
            if (temp_2_4 == 3) {
                var_17 = 0x11;
                var_19 = 1;
            } else if (temp_2_4 == 2) {
                if ((*(s32*)((u8*)arg0+0x194)) != 0) {
                    var_17 = 0x11;
                } else if (cpk_get_itoc_size(arg0 + 0x28) != 0) {
                    var_17 = 0xF;
                } else {
                    var_17 = cpk_get_gtoc_size(arg0 + 0x28) ? 0xD : 0x11;
                }
                var_19 = 1;
            }
            break;
        case 13:
            var_17=0xE; if(cpk_mount_start_checksum_read(arg0,2)==3){var_17=0x11;var_19=1;} break;
        case 14:
            temp_2_5 = cpk_mount_poll_checksum_read(arg0, 2);
            if (temp_2_5 == 3) {
                var_17 = 0x11;
                var_19 = 1;
            } else if (temp_2_5 == 2) {
                var_17 = 0x11;
            }
            break;
        case 15:
            var_17=0x10; if(cpk_mount_start_checksum_read(arg0,1)==3){var_17=0x11;var_19=1;} break;
        case 16:
            temp_2_6 = cpk_mount_poll_checksum_read(arg0, 1);
            if (temp_2_6 == 3) {
                var_17 = 0x11;
                var_19 = 1;
            } else if (temp_2_6 == 2) {
                if ((*(s32*)((u8*)arg0+0x194)) != 0) {
                    var_17 = 0x11;
                } else {
                    var_17 = cpk_get_gtoc_size(arg0 + 0x28) ? 0xD : 0x11;
                }
                var_19 = 1;
            }
            break;
        case 17:
            temp_16_4 = arg0 + 0x28;
            cpk_mount_release_checksum_loader(arg0);
            temp_ret_8 = cpk_get_toc_size(temp_16_4);
            if (temp_ret_8 != 0) {
                var_17 = 5;
            } else {
                temp_ret_9 = cpk_get_itoc_size(temp_16_4);
                var_17 = (temp_ret_9 != 0) ? 9U : var_17;
            }
            var_19=1; break;
        default:
            cpk_mount_close_loader(arg0, 0);
            break;
        }
        sentinel=-1;
        if (var_17 != (u32)sentinel) {
            var_17 = ((cpk_mount_get_loader_status(arg0) ^ 3) == 0) ? sentinel : var_17;
        }
        (*(s32*)((u8*)arg0+0x0)) = var_17;
        cri_atomic_exchange_s32(temp_20, 0);
        var_3 = var_19;
    }
    return var_3;
}
