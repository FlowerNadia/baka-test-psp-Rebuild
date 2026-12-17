extern s32 utf16_replacement_codepoint;
s32 set_utf16_replacement_codepoint(s32 a){s32 old=utf16_replacement_codepoint;utf16_replacement_codepoint=a;return old;}