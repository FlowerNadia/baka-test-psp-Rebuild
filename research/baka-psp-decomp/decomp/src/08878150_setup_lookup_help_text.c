extern u16 *setup_help_strings[];
static inline u8 remap(s32 a,s32 n){switch(a){case 0:return (u8)n;case 1:return (u8)(n+1);case 2:return (u8)(n+10);case 3:return (u8)(n+11);case 4:return (u8)(n+12);}return (u8)n;}
u16 *setup_lookup_help_text(u8 a,u8 b){s32 n=b;if(a>=5)return setup_help_strings[0];n=remap(a,n);if(n>=21)return setup_help_strings[0];{u16 **p=setup_help_strings+n; return *p;}}