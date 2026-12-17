/* identical to asset_get_ioctl_input (matched), with its names changed by decompdecomp */
extern char crifs_default_prefix[];
typedef struct { char pad[0x55c]; s32 unk55c; char pad560[0x28]; s32 unk588; } UtilityState;
extern UtilityState gamedata_install_params;
extern s32 gamedata_install_callback_result, gamedata_install_busy_flag;
extern s32 sceUtilityGamedataInstallGetStatus(void);
char *crifs_get_default_prefix(void) { return crifs_default_prefix; }
s32 gamedata_install_get_field_55c(void) { return gamedata_install_params.unk55c; }
s32 gamedata_install_get_secondary_result(void) { return gamedata_install_params.unk588; }
s32 gamedata_install_poll(void) { if ((sceUtilityGamedataInstallGetStatus() | gamedata_install_busy_flag) == 0) return 1; return gamedata_install_callback_result; }