extern u8 D_089350F0[];
u8 slot1_lookup_palette_param(u16 a){u8 b;if(a>=105)goto fail;b=D_089350F0[a];if(b==255)goto fail;goto success;fail:return 0;success:return b;}