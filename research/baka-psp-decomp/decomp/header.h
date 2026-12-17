/* Shared types and declarations for NPJH-50680 v1.01. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s32 vs32;
typedef int s32_bool;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

extern void game_reset_scenario_and_font(void);
extern void scenario_set_launch_parameters(s32, s32, s32, s32);
extern void scenario_start_with_record(s32, s32, s32);

/* Shared P3 types. */
#ifndef P3_SHARED_TYPES_H
#define P3_SHARED_TYPES_H

struct P3Stream;
struct P3StreamObject;
struct P3RnaChild;
struct P3Voice;
struct P3QueryObject;
struct P3CloseObject;
struct P3BranchEntry;

/* 46 matched files */
typedef struct {
    s16 x, y;
} Vec2s16;

/* 34 matched files */
typedef struct {
    f32 x, y, z, w;
} Vec4f;

/* 37 matched files */
typedef struct {
    f32 x, y, z;
} Vec3f;

/* 11 matched files */
typedef struct {
    f32 x, y;
} Vec2f;

/* 6 matched files */
typedef struct {
    s32 x, y, z;
} Vec3s32;

/* 5 matched files */
typedef struct {
    u32 x, y, z;
} Vec3u32;

/* 5 matched files */
typedef struct {
    s32 x, y, z, w;
} Vec4s32;

/* 4 matched files */
typedef struct {
    u16 x, y, z, w;
} Vec4u16;

/* 3 matched files */
typedef struct {
    u16 x, y;
} Vec2u16;

/* 1 matched file */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4fAligned16;

/* 2 matched files */
typedef struct {
    s32 x, y;
} Vec2s32;

/* 1 matched file */
typedef struct {
    s16 x, y, z, w;
} Vec4s16;

/* 1 matched file */
typedef struct {
    s8 x, y;
} Vec2s8;

/* 1 matched file */
typedef struct {
    u32 x, y, z, w;
} Vec4u32;

/* 23 matched files */
typedef struct {
    s32 unk0, unk4, unk8, unkC;
    s32 rest[4];
} P3State0895A458;

/* 22 matched files */
typedef struct {
    u32 a, b;
} P3PairU32;

/* 19 matched files */
typedef struct {
    s32 v[16];
} P3Matrix16S32;

/* 24 matched files */
typedef struct {
    void (*fn)(s32);
    s32 arg;
} P3CallbackS32;

/* 15 matched files */
typedef struct {
    u8 bytes[5680];
} P3Flags5680;

/* 23 matched files */
typedef struct {
    s32 a;
    u32 b;
    s16 x, y, z, pad;
} P3Position3Record;

/* 15 matched files */
typedef struct {
    s32 (*f[26])(s32, s32, s32, s32);
} P3CvOps26;

/* 13 matched files */
typedef struct {
    s32 addr, size;
} P3AddressRange;

/* 14 matched files */
typedef struct {
    s32 a, b, c, d;
} P3QuadS32;

/* 12 matched files */
typedef struct {
    u8 data[40];
} P3Data40;

/* 10 matched files */
typedef struct {
    u32 unused;
    u16 *pc;
    u8 pad[4];
    u8 active, padD, flag;
} P3ScriptCursor;

/* 10 matched files */
typedef struct {
    void (*fn[22])(void);
} P3VoidOps22;

/* 10 matched files */
typedef struct {
    char pad[0x55c];
    s32 unk55c;
    char pad560[0x28];
    s32 unk588;
} P3UtilityState;

/* 10 matched files */
typedef struct {
    s32 type, x[3];
} P3IoKind;

/* 9 matched files */
typedef struct {
    f32 a, b, c, d, e, f;
} P3Tuple6f;

/* 9 matched files */
typedef struct {
    s16 adjust, pad;
    void (*fn)(void *);
} P3AdjustedMethod;

/* 9 matched files */
typedef struct {
    char pad[24];
    P3Tuple6f v;
    char pad30[0xf0];
    P3AdjustedMethod *vt;
} P3TransformObject;

/* 10 matched files */
typedef struct {
    s32 a, b, c, d, e;
    f32 f, g;
    s32 h, i, j;
} P3FloatPairRecord;

/* 9 matched files */
typedef struct {
    u8 pad[0x90];
    void *handle;
} P3HandleAt90;

/* 13 matched files */
typedef struct P3LinkedFrame {
    struct P3LinkedFrame *prev;
    u8 tag;
    u8 pad[3];
    void *data;
    void *object;
    u8 pad2[4];
    u16 state;
    u8 tail[0x5a];
} P3LinkedFrame;

/* 9 matched files */
typedef struct {
    u8 pad[0x18];
    s32 *a18, *a1c, *a20, *a24;
    void *p28;
    s32 n2c, n30, n34, n38;
} P3Collection;

/* 12 matched files */
typedef struct {
    f32 m0, m1, m2, m3, m4, m5, m6, m7, m8, m9, m10, m11, m12, m13, m14, m15;
} P3MatrixFields4f;

/* 12 matched files */
typedef struct {
    void *a;
    P3PairU32 *entries;
    void *c;
    u32 count;
} P3PairTable;

/* 13 matched files */
typedef struct {
    u32 a, b;
    u32 *p;
} P3GuCursor;

/* 9 matched files */
typedef struct {
    u16 a, b;
} P3PairU16;

/* 7 matched files */
typedef struct {
    u16 a, b, offset, count, c, d;
} P3OffsetCountRecord;

/* 7 matched files */
typedef struct {
    u8 pad[0x24];
    u8 f24, f25, f26, f27;
    u8 pad28[6];
    u16 v2e;
    u8 f30;
} P3FlagsAt24;

/* 8 matched files */
typedef struct {
    s32 a, b, c;
} P3TripleS32;

/* 15 matched files */
typedef struct {
    P3CvOps26 *vt;
    s32 handle;
} P3CvFile;

/* 9 matched files */
typedef union {
    f32 f;
    u32 u;
} P3FloatBits;

/* 17 matched files */
typedef struct {
    u32 a, b;
    u32 *commands;
} P3GuCommands;

/* 11 matched files */
typedef struct {
    u8 pad[8];
    u32 *commands;
} P3GuCommandView;

/* 7 matched files */
typedef struct {
    char pad[20];
    u32 flags;
    char pad2[68];
    s32 value;
    f32 scale;
} P3ScaledObject;

/* 6 matched files */
typedef struct {
    void (*f[16])(u8);
    u32 (*f16)(u8);
    u32 (*f17)(void);
} P3ByteOps;

/* 6 matched files */
typedef struct {
    void *p[3];
    void (*destroy)(s32);
} P3DestroyOps;

/* 9 matched files */
typedef struct {
    void *a;
    P3PairU32 *entries;
    u32 *indices;
    u32 count;
} P3IndexedPairTable;

/* 6 matched files */
typedef struct {
    void *a, *b;
    s32 *items;
    u32 count;
} P3IntList;

/* 7 matched files */
typedef struct {
    s32 a, b;
} P3PairS32;

/* 6 matched files */
typedef struct {
    f32 m[16];
} P3Matrix16f;

/* 6 matched files */
typedef struct {
    s32 a, b, c, d, e, f;
} P3Tuple6S32;

/* 7 matched files */
typedef struct {
    s32 a, b, c, d, e;
    f32 x, y;
    s32 f, g, h;
} P3XYFloatRecord;

/* 6 matched files */
typedef struct {
    u8 pad[0xc];
    s16 flags, fd;
    u8 pad10[0x40];
    s32 pos;
    s32 *err;
} P3FilePosition;

/* 11 matched files */
typedef struct {
    s32 (*f[26])();
} P3UntypedOps26;

/* 6 matched files */
typedef struct {
    void (*fn)(void *);
    void *arg;
} P3PointerCallback;

/* 7 matched files */
typedef struct {
    s32 (*fn)(s32);
    s32 arg, extra;
} P3IntCallbackEntry;

/* 6 matched files */
typedef struct {
    void (*f[4])(void *);
} P3PointerOps4;

/* 6 matched files */
typedef struct {
    void *reserved[6];
    void (*read)(struct P3Stream *, s32, s32, void *);
    void (*give)(struct P3Stream *, s32, void *);
    void (*take)(struct P3Stream *, s32, void *);
} P3StreamOps;

/* 6 matched files */
typedef struct {
    s32 active;
    char pad[0x2D0];
    s32 count;
    struct P3Stream *stream;
    char pad2[0x20];
    void *handle;
    char pad3[8];
    s32 volume;
} P3SoundStream;

/* 10 matched files */
typedef struct P3StringTreeNode {
    struct P3StringTreeNode *parent, *child, *next;
    s32 c, d, e, f, g, h;
    char *str;
    s32 j, k, l, m, n, o;
} P3StringTreeNode;

/* 5 matched files */
typedef struct {
    u8 p[0x972];
    s16 value;
    u8 gap[0x49];
    u8 mode;
} P3ModeValue972;

/* 5 matched files */
typedef struct {
    u8 p[0x984];
    u8 r, g, b;
    u8 gap[0x25];
    u16 time;
    u8 gap2[0x10];
    u16 flags;
} P3TimedRgb;

/* 5 matched files */
typedef struct {
    u8 pad[12];
    u16 c, e;
    u8 p[22];
    u16 v26;
    u8 tail[88];
} P3Record128;

/* 5 matched files */
typedef struct {
    u32 lo, hi;
} P3WordHalves;

/* 5 matched files */
typedef struct {
    u8 p0[0x26];
    u16 code;
    u8 p1[7];
    u8 id;
    u8 p2[0x22];
    u8 slot[2];
    u8 p3[6];
    u8 action, active;
    u16 mask, ref;
    u64 times[4];
} P3TimedAction;

/* 6 matched files */
typedef struct {
    s32 a, b;
    s16 x, y;
} P3Position2Record;

/* 5 matched files */
typedef struct {
    u32 v[4];
    s8 a;
    u8 b;
    u16 c;
} P3PresetWords;

/* 5 matched files */
typedef struct {
    s32 handle;
    u8 pad[0x30];
    volatile u16 a, b;
    u8 tail[12];
} P3HandleCounters;

/* 5 matched files */
typedef struct {
    s32 handle;
    char pad[64];
} P3SoundSlot;

/* 5 matched files */
typedef struct {
    u8 pad[0x842];
    s16 previous;
    u16 x, y;
    s8 a, b, c, d;
    u8 pad2[0x25];
    s8 selected, page;
    u8 rest[5];
} P3MenuSelection;

/* 8 matched files */
typedef struct {
    u8 x, type;
    u16 pad;
    void *p;
} P3TypedPointer;

/* 5 matched files */
typedef struct {
    s16 a;
    u8 b, c, d, e;
    s32 f, g, h;
} P3AdxHeader;

/* 11 matched files */
typedef struct {
    P3UntypedOps26 *vt;
    s32 handle;
} P3UntypedFile;

/* 5 matched files */
typedef struct {
    void *a, *handle;
    char work[0x44];
    s32 state;
    s8 flag;
    char pad[3];
    s32 a54, a58, a5C;
} P3HandleWork;

/* 5 matched files */
typedef struct {
    void *x[3];
    void (*close)(struct P3StreamObject *);
} P3CloseOps;

/* 5 matched files */
typedef struct {
    s8 a, kind, b, c;
    void *handle;
    struct P3StreamObject *sj;
    s32 n, pos;
    s32 pad[3];
    s32 a20;
    void *a24;
    s32 a28, a2c, a30;
} P3AdStream;

/* 5 matched files */
typedef struct {
    u8 z;
    s8 active;
    u8 z2;
    s8 count;
    s32 z4;
    void *a, *b;
    void *items[33];
    void *owned;
    u8 pad98[0x118];
    s32 state;
    u8 pad1b4[0x30];
    s32 kind;
} P3ObjectList33;

/* 5 matched files */
typedef struct {
    s32 x[8];
} P3IntArray8;

/* 5 matched files */
typedef struct {
    u8 pad[0x198];
    s32 handle, b, c, pad2;
    s64 value;
} P3HandleValue198;

/* 6 matched files */
typedef struct P3HeapNode {
    u32 unk;
    struct P3HeapNode *next;
    u32 value, lo, hi;
} P3HeapNode;

/* 5 matched files */
typedef struct P3BufferPool {
    struct P3BufferPool *prev;
    char *buffer;
    u32 size, used;
    s8 flag;
    char pad[7];
} P3BufferPool;

/* 5 matched files */
typedef struct P3DataBlock {
    struct P3DataBlock *prev;
    s32 size;
    void *data;
    s8 flag;
} P3DataBlock;

/* 5 matched files */
typedef struct {
    char pad[24];
    s32 offset;
    char pad1[14];
    u16 width, pad2, height;
} P3GridInfo;

/* 5 matched files */
typedef struct {
    s32 pad[3];
    P3GridInfo *a, *b;
} P3GridPair;

/* 7 matched files */
typedef struct {
    void *(*alloc)(s32);
    void *(*calloc)(s32, s32);
    void *other;
    void (*free)(void *);
} P3Allocator;

/* 9 matched files */
typedef struct {
    s32 pad[4];
    u8 *cursor;
    s32 unk;
    u8 *end;
} P3ByteCursor;

/* 4 matched files */
typedef struct {
    s32 base, cursor;
    u8 pad8[4];
    u8 code;
    u8 padD[0x2FC - 0xD];
    u8 text[0xC8C - 0x2FC];
    s32 *offsets;
    s32 xC90, xC94, xC98;
} P3TextCursor;

/* 4 matched files */
typedef struct {
    u8 p[0x957];
    u8 flag;
    u8 q[2];
    s16 n;
} P3Flag957;

/* 4 matched files */
typedef struct {
    u8 p[3];
    u8 state;
} P3StateByte3;

/* 4 matched files */
typedef struct {
    u8 p[0x48];
    s32 (*cb)(void);
} P3Callback48;

/* 4 matched files */
typedef struct {
    s32 value;
} P3IntValue;

/* 4 matched files */
typedef struct {
    u8 pad[0x1D8];
    u16 a, b;
    u8 pad2[0x85];
    u8 flag, timer;
} P3TimerFlags;

/* 4 matched files */
typedef struct {
    u8 bytes[3584];
} P3Flags3584;

/* 4 matched files */
typedef struct {
    u8 p[0x104];
    u8 lo[8], hi[8], flag[8];
} P3ByteBounds8;

/* 4 matched files */
typedef struct {
    void *pad[9];
    s32 (*check)(s32);
} P3MenuCheckOps;

/* 5 matched files */
typedef struct {
    void *pad[18];
    s32 (*read)(void *, s32, s32);
} P3ReadOps;

/* 4 matched files */
typedef struct {
    u32 value, time;
} P3AnimFrame;

/* 4 matched files */
typedef struct {
    P3AnimFrame f[8];
    u32 pad;
    u16 count, loop;
} P3Animation8;

/* 4 matched files */
typedef struct {
    s16 value;
    u8 pad[10];
} P3ShortEntry;

/* 4 matched files */
typedef struct {
    u8 pad[0x120];
    P3ShortEntry entries[16];
} P3ShortTable16;

/* 4 matched files */
typedef struct {
    u8 pad[0x30];
    s16 a, b;
    u8 pad34[3];
    u8 c;
    s16 x, y;
} P3DrawPosition;

/* 4 matched files */
typedef struct {
    s32 zero;
    u32 script;
    s32 x;
    u8 state, padD, flag;
    u8 p[0x1a5 - 15];
    s8 timer;
    u8 p1, mode;
} P3ScriptTimer;

/* 4 matched files */
typedef struct {
    u8 p[0x5c];
    s16 a, b;
    u8 rest[0xb0];
} P3ShortPair5C;

/* 4 matched files */
typedef struct {
    u8 pad[0x418];
    s16 value;
} P3Value418;

/* 4 matched files */
typedef struct {
    u8 pad[0x19c];
    s16 a, b;
    u8 c;
    u8 p1a1[15];
    u8 state, p1b1;
    s16 d, result;
    u8 p1b6[0x750];
    u8 dispatch;
    u8 p907[0x363];
    u8 current;
} P3DispatchState;

/* 4 matched files */
typedef struct {
    u8 p[0x30];
    s16 (*get)(void);
} P3GetShortOps;

/* 4 matched files */
typedef struct {
    u8 p0[0x64];
    u16 a;
    u8 p66[0x4a];
    u16 b;
    u8 pb2[0x4a];
    u8 current;
    u8 pfd[0x21];
    u8 x;
    u8 p11f[15];
    u8 y;
    u8 p12f[0xa5];
    u8 state;
} P3SaveFields;

/* 4 matched files */
typedef struct {
    u8 pad[0xa0];
    u16 n;
} P3CountA0;

/* 4 matched files */
typedef struct {
    u8 pad[0x4e];
    u16 mode;
    u8 pad2[0x12a];
    u16 value;
    u8 pad3[0xa];
    u8 selected, p187, active, p189, a, b;
    u8 pad4[0x90];
    u8 blocked;
} P3SelectionMode;

/* 4 matched files */
typedef struct {
    u8 pad[0x15f6];
    u8 enabled, pad1, mode;
    u8 pad2[7];
    u8 flags[256];
} P3Mode15F6;

/* 4 matched files */
typedef struct {
    u32 unused;
    u16 *pc;
    u8 pad[4];
    u8 active, padD, flag;
    u8 gap[0x18B - 15];
    u8 gate;
    u8 gap2[0xC7C - 0x18C];
    u16 x, y;
} P3ScriptGate;

/* 4 matched files */
typedef struct {
    u32 unused;
    u16 *pc;
    u8 p8[4];
    u8 active, padD, flag;
    u8 pF[6];
    u8 ready;
    u8 p16[0x29a];
    s16 id;
    u8 p2b2[0x9b2];
    u8 b64, b65, b66, b67;
} P3ScriptReady;

/* 4 matched files */
typedef struct {
    u32 unused;
    u16 *pc;
    u8 pad[4];
    u8 active, padD, flag;
    u8 gap[0xc68 - 15];
    u16 wait;
} P3ScriptWait;

/* 4 matched files */
typedef struct {
    u8 pad[0x4c];
    s16 value[8];
} P3ShortValues8;

/* 4 matched files */
typedef struct {
    u32 unused;
    u16 *pc;
    u8 pad8[4];
    u8 active, padD, flag;
    u8 gap[0x1dc - 15];
    u16 id, pad1de;
    u8 a, b, c, d, e, f;
    u16 g;
} P3ScriptId;

/* 4 matched files */
typedef struct {
    u32 unused;
    u16 *pc;
    s16 half8;
    u8 padA[2];
    u8 active, padD, flag;
    u8 padF[9];
    s16 half18;
    u8 pad1A[38];
    s32 word40;
    u8 pad44[8];
    s16 half4C;
    u16 mode;
    u8 pad50[466];
    u8 byte222, byte223;
    u8 pad224[2620];
    u8 byteC60;
} P3ScriptHalfword;

/* 4 matched files */
typedef struct {
    u8 pad[0xc5c];
    u8 state;
    u8 pad2[0xc84 - 0xc5d];
    s32 words[11];
} P3MainStateC5C;

/* 4 matched files */
typedef struct {
    u8 pad[0xb2];
    u16 field;
} P3FieldB2;

/* 4 matched files */
typedef struct {
    void (*p[3])(s32);
    void (*release)(s32);
} P3ReleaseOps;

/* 4 matched files */
typedef struct {
    void *p[18];
    s32 (*read)(void *, s32, s32);
} P3StreamReadOps;

/* 4 matched files */
typedef struct {
    void *p[8];
    s32 (*check)(s32);
} P3CheckOps;

/* 4 matched files */
typedef struct {
    void *p[8];
    void (*call)(void);
} P3CallOps;

/* 4 matched files */
typedef struct {
    void *p[19];
    s32 (*write)(void *, s32, s32);
} P3WriteOps;

/* 4 matched files */
typedef struct {
    s16 count;
    u16 size;
    s32 base;
    s16 (*entries)[2];
    s32 active;
} P3PairBank;

/* 4 matched files */
typedef struct {
    s32 a, offset, b;
    u16 (*items)[2];
    s32 pad[4];
} P3OffsetGroup;

/* 5 matched files */
typedef struct {
    u16 id;
    u8 pad[54];
} P3Item56;

/* 4 matched files */
typedef struct {
    u8 pad[22];
    u16 count;
    P3Item56 *items;
    u16 (*data)[2];
} P3ItemGroup;

/* 4 matched files */
typedef struct {
    u8 pad[0x3a0];
    s16 x, y;
    s32 data;
    u8 mode;
    s8 layer;
    s16 active;
    u8 pad2[7];
    u8 ready;
} P3EventState;

/* 4 matched files */
typedef struct {
    s16 a, b, c, d;
} P3QuadS16;

/* 4 matched files */
typedef struct {
    s8 a, b, c, pad;
    s16 d, e, f, g;
} P3ByteShortRecord;

/* 4 matched files */
typedef struct {
    void *a;
    void *b;
    u32 *indices;
    u32 count;
} P3IndexTable;

/* 4 matched files */
typedef struct {
    s32 pad[3];
    u32 color;
    s16 x, y, z, w;
} P3ColorPosition;

/* 4 matched files */
typedef struct {
    u16 value[4];
} P3QuadValuesU16;

/* 4 matched files */
typedef struct {
    void *a;
    P3QuadValuesU16 *records;
    void *b;
    s32 n;
} P3RecordTable;

/* 4 matched files */
typedef struct {
    u16 id;
    u8 p[6];
    s32 value[5];
} P3IdValues5;

/* 4 matched files */
typedef struct {
    s32 z, w, h;
} P3Dimensions;

/* 4 matched files */
typedef struct {
    u32 z, word;
} P3CommandWord;

/* 4 matched files */
typedef struct {
    u16 a, kind;
    u8 rest[24];
} P3KindMeta28;

/* 4 matched files */
typedef struct {
    u16 id;
    u8 rest[26];
} P3IdRecord28;

/* 5 matched files */
typedef struct {
    u32 a, b, c, count;
} P3CountWords;

/* 4 matched files */
typedef struct {
    s32 a, b;
    s16 x, y, z, pad;
} P3Vertex3s;

/* 4 matched files */
typedef struct {
    f32 f[16];
} P3MatrixFloats;

/* 4 matched files */
typedef struct {
    u32 a, color;
    s16 x, y;
    u32 z;
} P3ColorVertex;

/* 4 matched files */
typedef struct {
    s32 handle;
    u8 pad[40];
    s32 x;
    u8 tail[20];
} P3AudioSlot68;

/* 4 matched files */
typedef struct {
    u8 pad[32];
    s32 flag;
    u8 tail[8];
} P3FlagConfig44;

/* 4 matched files */
typedef struct {
    P3AudioSlot68 slot[12];
    u16 *config;
    u8 pad[268];
    u8 mode, mode2;
    u8 p[6];
    s32 a, b;
} P3AudioSlots12;

/* 4 matched files */
typedef struct {
    s32 handle;
    u8 pad[0x38];
    volatile u8 mode;
    u8 pad2[0x2ff];
    char text[16][16];
    s32 index, unk440, previous, current;
    u8 tail[4];
} P3UiHandleMode;

/* 4 matched files */
typedef struct {
    u8 p[0x444];
    s32 saved, a, b;
} P3SavedValues444;

/* 4 matched files */
typedef struct {
    s32 handle;
    char p[0x30];
    u16 a, b;
    char q[8];
    u8 flag;
    char pad[3];
} P3AudioFlagSlot;

/* 4 matched files */
typedef struct {
    P3AudioFlagSlot slots[12];
    char gap[8];
    volatile s32 enabled;
    char tail[0x104];
    u8 cursor0, cursor1;
} P3AudioEnableState;

/* 4 matched files */
typedef struct {
    s32 handle;
    u8 pad[60];
    u8 active;
    u8 tail[3];
} P3ActiveSlot;

/* 5 matched files */
typedef struct {
    s32 value, other, active;
} P3FadeValue;

/* 4 matched files */
typedef struct {
    u8 p[8];
    f32 value;
    u8 q[6];
    u16 flag;
    u8 r[4];
    s32 enabled;
    u8 t[4];
    u16 w, h, x, y;
} P3FloatConfig;

/* 4 matched files */
typedef struct {
    u16 id;
    u8 p[6];
    s32 size;
    u8 q[4];
    s32 data;
    f32 sx, sy;
} P3ScaleState;

/* 4 matched files */
typedef struct {
    u32 words[9];
} P3InitWords9;

/* 4 matched files */
typedef struct {
    s32 key, active, size, pad;
} P3AllocationEntry;

/* 4 matched files */
typedef struct {
    P3AllocationEntry entry[128];
    s32 used, free, heap, total;
} P3AllocationTable;

/* 4 matched files */
typedef struct {
    void (*p[20])(void);
    s32 (*get)(void);
    void (*rest[6])(void);
} P3GetterOps27;

/* 4 matched files */
typedef struct {
    f32 x, y, dx, dy;
    Vec2s16 pos, target;
    u16 elapsed, duration;
} P3PointMotion;

/* 4 matched files */
typedef struct {
    u8 a[0x58];
    s32 handle;
} P3Handle58;

/* 4 matched files */
typedef struct {
    u8 a[0x2e];
    u8 flag, index;
    u8 b[0xd70];
    u16 mode;
} P3ModeIndex;

/* 4 matched files */
typedef struct {
    u8 pad[0x14];
    f32 x, y;
    u8 tail[12];
} P3Position40;

/* 4 matched files */
typedef struct {
    u8 pad[0x44];
    u8 data[0xfc];
} P3DataBlock44;

/* 4 matched files */
typedef struct {
    s32 pad[5];
    s32 handles[9];
} P3HandleArray9;

/* 4 matched files */
typedef struct {
    u8 bytes[320];
} P3UiBytes320;

/* 4 matched files */
typedef struct {
    u32 a, b, c, d, e;
    f32 f, g;
    u32 h, i, j;
} P3UnsignedFloatRecord;

/* 4 matched files */
typedef struct {
    u8 state, flag, kind, pad;
    P3UnsignedFloatRecord data;
} P3ObjectData;

/* 4 matched files */
typedef struct {
    s32 a, b;
    f32 x, y;
} P3Position2fRecord;

/* 4 matched files */
typedef struct {
    u8 state, type, kind, count;
    u16 v;
    u8 mode, flag;
    u8 list[5];
    u8 pad[0x153c - 13];
    P3XYFloatRecord param;
} P3ModeList;

/* 4 matched files */
typedef struct {
    u8 bytes[0x438];
} P3ObjectBytes438;

/* 4 matched files */
typedef struct {
    u8 state;
    u8 pad[3];
    s16 x, y;
    u8 widget[0x29c];
    u8 buffer[0x60];
} P3WidgetScreen;

/* 4 matched files */
typedef struct {
    u8 pad[13];
    s8 fieldD;
    u8 padE[4];
    u8 busy;
} P3AnimationBusy;

/* 4 matched files */
typedef struct {
    u8 a, b, c, d;
    s16 e, f;
    u8 g, h, i, j, k, l, m, n;
    s16 o, p;
    u8 data[640];
    s16 q, r, x, y;
} P3ObjectFields;

/* 4 matched files */
typedef struct {
    u8 p0[6];
    u8 mode;
    u8 p7[8];
    u8 selection;
    u8 p10[18];
    u8 enabled;
    u8 p23[33];
    u16 *cursor;
    u8 tail[16];
} P3ScriptSelection;

/* 4 matched files */
typedef struct {
    u8 id;
    u8 pad[0x17];
    f32 x, y;
    u8 pad20[6];
    s16 time;
    void *p;
    u8 pad2c[0x10];
} P3TimedFade;

/* 4 matched files */
typedef struct {
    u8 pad0[4];
    u8 flag, cur;
    u8 pad6[0x1a];
    u8 sel, prev;
    u8 pad22[0x1ea];
    P3TimedFade f[2];
} P3SelectionHistory;

/* 4 matched files */
typedef struct {
    u8 p0, state, p2[3], id, p6[0x211 - 6], flag1;
    s16 timer1;
    u8 a1, b1, p216[6];
    s16 hp1;
    u8 p21e[10];
    f32 progress1;
    u8 p22c[0x24d - 0x22c], flag2;
    s16 timer2;
    u8 a2, b2, p252[6];
    s16 hp2;
    u8 p25a[10];
    f32 progress2;
} P3BattleTimers;

/* 4 matched files */
typedef struct {
    u8 pad[18];
    s16 value;
} P3Value12;

/* 4 matched files */
typedef struct {
    u8 p0[14];
    u8 active, frame;
    u8 p10[13];
    u8 tick;
    u8 p1e[12];
    s16 angle;
    u8 p2c[0x21c - 0x2c];
    s16 x, tx;
    u8 p220[0x258 - 0x220];
    s16 y, ty;
    u8 p25c[0x284 - 0x25c];
    u8 small, big, p286;
    s8 dir;
} P3FrameTick;

/* 4 matched files */
typedef struct {
    u8 p[0x20];
    s16 y;
} P3PositionY20;

/* 4 matched files */
typedef struct {
    u8 p[0x4c];
    s32 (*step)(s16 *, s32, s32);
} P3StepOps;

/* 4 matched files */
typedef struct {
    void *p0[5];
    void (*set)(s32);
    s32 (*get)(s32);
    void *p1[12];
    s32 (*test)(void *, s32, s32);
    s32 (*gen)(void);
} P3ValueOps;

/* 4 matched files */
typedef struct {
    s32 value;
    u8 pad4, a5, a6, a7, a8, a9;
    u16 aA;
    u8 aC, aD, aE;
    u8 padF[5];
    f32 f14, f18;
    u8 a1C, a1D, a1E, pad1F;
    u32 a20;
    u16 a24;
} P3ValueFields;

/* 4 matched files */
typedef struct {
    u8 pad[5];
    u8 current, previous;
    u8 pad7[21];
    u8 state, pad1D, id;
} P3EntityHistory;

/* 4 matched files */
typedef struct {
    u8 count, pad[3];
    P3Data40 item[5];
} P3ItemSet5;

/* 4 matched files */
typedef struct {
    s32 id;
    u8 pad[20];
} P3IdRecord24;

/* 4 matched files */
typedef struct {
    u8 count, pad[3];
    P3Data40 items[5];
} P3ItemList5;

/* 4 matched files */
typedef struct {
    u8 count;
    u8 pad[3];
    P3Data40 entries[4];
    u8 tail[44];
} P3EntryList4;

/* 4 matched files */
typedef struct {
    void *data;
    u8 state, mode;
} P3DataMode;

/* 4 matched files */
typedef struct {
    void *a;
    void *(*alloc)(u32, s32);
    void *b;
    void (*free)(void *);
} P3SizedAllocator;

/* 4 matched files */
typedef union {
    struct {
        void *a, *b, *c;
    } mem;
    u8 bytes[0x878];
} P3MemoryWork;

/* 4 matched files */
typedef struct {
    u8 pad0[8];
    u32 base, other;
    u8 data[0x854];
    u8 mode, state, saved;
    u8 pad867[9];
    u8 a, b, c;
    u8 pad873[2];
    u8 code;
} P3MenuBuffer;

/* 4 matched files */
typedef struct {
    u8 pad[0x10];
    u8 a, b, pad12, c, pad14, flag;
} P3MenuConfig;

/* 4 matched files */
typedef struct {
    u8 pad[0x865];
    u8 state, sub;
    u8 gap[9];
    u8 a;
    s8 b, c;
    u8 gap2[2];
    u8 next;
} P3Substate865;

/* 4 matched files */
typedef struct {
    u8 pad[0x10];
    s8 b, c;
    u8 gap, a;
} P3SharedBytes10;

/* 4 matched files */
typedef struct {
    u8 pad[8];
    s32 word;
} P3Word8;

/* 5 matched files */
typedef struct {
    u8 pad[48];
    s32 (*get)(void);
} P3GetIntOps;

/* 4 matched files */
typedef struct {
    u8 pad[8];
    u8 *buffer;
    u8 pad2[0x865];
    s8 selected, page;
} P3MenuPage;

/* 4 matched files */
typedef struct {
    u8 pad[0x15f2];
    s8 page, selected;
    u8 rest[0x3c];
} P3SavePage;

/* 4 matched files */
typedef struct {
    u8 *cur, *start, *end;
    u8 **node;
    s32 pad[4];
    u8 **map;
} P3ByteDeque;

/* 7 matched files */
typedef struct {
    void (*f[8])(void);
} P3VoidOps8;

/* 4 matched files */
typedef struct {
    u8 pad[0x60];
    u8 toggle, a, b, state;
    u32 pad64, pad68;
    s32 ready;
} P3ToggleState;

/* 4 matched files */
typedef struct {
    s32 (*f[26])(s32);
} P3UnaryOps26;

/* 4 matched files */
typedef struct {
    P3UnaryOps26 *vt;
    s32 handle;
} P3UnaryFile;

/* 4 matched files */
typedef struct {
    u8 pad[0x15F5];
    u8 mode, unk, volume, state;
} P3VolumeMode;

/* 4 matched files */
typedef struct {
    u8 pad0[0x63];
    u8 timer;
    u8 pad1[0x50];
    u8 state, pad2, flag, mode;
    u8 tail[16];
} P3Timer63;

/* 4 matched files */
typedef struct {
    u8 a, b, c, d;
    s32 e;
    u8 pad[8];
    u8 f;
    u8 rest[7];
} P3ByteState24;

/* 4 matched files */
typedef struct {
    u8 pad[0x58];
    s16 x, y;
    u8 gap[2], index, mode;
    u8 data[24];
} P3IndexedPosition;

/* 4 matched files */
typedef struct {
    u8 a, b;
    u16 c;
} P3ByteShortPair;

/* 4 matched files */
typedef struct {
    u8 pad[32];
    s32 v;
} P3Value20;

/* 4 matched files */
typedef struct {
    u8 pad[48];
    P3Value20 *a;
    u8 pad2[12];
    P3Value20 *b;
} P3Value20Pair;

/* 4 matched files */
typedef struct {
    char pad[12];
    s32 v;
} P3Value0C;

/* 4 matched files */
typedef struct {
    char pad[48];
    P3Value0C *a;
    char pad2[12];
    P3Value0C *b;
} P3Value0CPair;

/* 4 matched files */
typedef struct {
    u8 data[56];
    u8 enabled;
    u8 pad[3];
} P3EnabledRecord60;

/* 4 matched files */
typedef struct {
    s32 a, b, c, d, e, pad;
    u16 f, g, h, i;
} P3MixedRecord32;

/* 4 matched files */
typedef struct {
    char pad[0x28];
    void (*fn)(s16, s16 *, s32);
} P3ShortCallbackOps;

/* 4 matched files */
typedef struct {
    u8 data[36];
} P3Data36;

/* 4 matched files */
typedef struct {
    s16 a, b, c, d, e, f, g, h, i, j;
} P3Shorts10;

/* 7 matched files */
typedef struct {
    void *pad[5];
    void (*reset)(void *);
} P3StreamResetOps;

/* 4 matched files */
typedef struct {
    char pad[0x18];
    s32 v18;
    char pad2[0x18];
    s32 v34;
} P3Values1834;

/* 4 matched files */
typedef struct {
    char pad[0x14];
    void *input;
    char pad2[0x26];
    s16 low;
} P3ReloadInput;

/* 4 matched files */
typedef struct {
    char pad[0x10];
    s64 bytes;
    s32 sectors;
} P3SectorReader;

/* 4 matched files */
typedef struct {
    void *pad[3];
    void (*destroy)(void *);
} P3PointerDestroyOps;

/* 4 matched files */
typedef struct {
    P3PointerDestroyOps *vt;
} P3DestroyRef;

/* 4 matched files */
typedef struct {
    s8 pad, state, mode, pad3;
    void *stream;
    u32 pad8;
    void *out;
    u32 pad10;
    P3DestroyRef *ref;
    char pad18[0x5c];
    void *aux;
    char pad78[0x30];
    s8 flag;
} P3AudioStreamState;

/* 4 matched files */
typedef struct {
    u32 pad;
    void *p;
} P3UnsignedPointer;

/* 4 matched files */
typedef struct {
    s8 pad, state;
    s16 pad2;
    void *handle;
} P3AudioHandle;

/* 4 matched files */
typedef struct {
    void *a, *b;
    s8 flags[4];
    s32 c;
    void *d;
    s32 e[10];
    void *sentinel;
    s32 tail[2];
} P3AhxObject;

/* 4 matched files */
typedef struct {
    u8 pad[0x60];
    s32 (*cb)(s32, s32, s32, s32);
} P3Callback60;

/* 7 matched files */
typedef struct {
    s32 unk;
    void (*fn)(void *, s32);
} P3DeviceCallback;

/* 4 matched files */
typedef struct {
    char pad[0x60];
    s32 cb;
} P3DeviceWord60;

/* 4 matched files */
typedef struct {
    char pad[16];
    s32 handle;
    char pad2[24];
    s8 flag;
    char pad3[4];
    s8 mode, ready;
} P3ResetHandle;

/* 4 matched files */
typedef struct {
    s8 active;
    u8 pad[15];
    void *handle;
} P3RnaHandle;

/* 4 matched files */
typedef struct {
    void (*f[5])(struct P3RnaChild *);
    void (*reset)(struct P3RnaChild *);
} P3RnaChildOps;

/* 4 matched files */
typedef struct {
    s8 active, flag, kind, pad;
    char gap[132];
    s32 x, y;
} P3ActivePosition;

/* 4 matched files */
typedef struct {
    s8 pad, kind;
    s8 gap[22];
    s32 x, y;
    void *handle;
    s32 state;
} P3KindPosition;

/* 4 matched files */
typedef struct {
    char pad[0x24];
    void (*stop)(struct P3Voice *, s32);
    char pad28[0x1c];
    void *(*get)(struct P3Voice *);
} P3VoiceOps;

/* 4 matched files */
typedef struct {
    struct P3Voice *voices[0x16];
    s32 init;
    char pad5c[0x40];
    s32 kind;
    char pada0[8];
    s32 count;
} P3VoiceBank22;

/* 4 matched files */
typedef struct {
    s16 state;
    u8 pad[6];
    void *handle;
    u8 rest[232];
} P3StateHandleRecord;

/* 4 matched files */
typedef struct {
    u32 x;
    void *h;
    u32 x8;
    s32 size, pos;
    s32 pad[6];
    s32 v2c, v30;
} P3FileCursor;

/* 4 matched files */
typedef struct {
    s32 a;
    void *p;
} P3SignedPointer;

/* 4 matched files */
typedef struct {
    u32 a, b;
    s32 count;
} P3PartitionCount;

/* 4 matched files */
typedef struct {
    s8 pad, state;
    char gap[38];
    s32 req;
} P3ReadRequest;

/* 4 matched files */
typedef struct {
    void *pad[9];
    s32 (*get)(struct P3QueryObject *, s32);
} P3ObjectGetOps;

/* 4 matched files */
typedef struct {
    char pad[0x94];
    s32 val;
    char pad98[0x12c];
    s32 status, start, end;
} P3RangeStatus;

/* 4 matched files */
typedef struct {
    s8 pad[0x1b4];
    s8 flag, enabled;
    u8 pad1[6];
    s32 phrase;
    u8 pad2[0xd0];
    s32 a, b;
} P3PhraseState;

/* 4 matched files */
typedef struct {
    u8 pad[0x1c4];
    s32 reset;
    u8 pad2[0xbc];
    s32 sample;
    f32 time;
} P3AudioSampleState;

/* 4 matched files */
typedef struct {
    s32 active, stat;
    void *in, *out;
    s32 rest[11];
    s32 a, b;
} P3ReceiveBuffers;

/* 4 matched files */
typedef struct {
    s8 a, b, c, d;
    s32 unit, size, count, pos, bytes, units;
} P3UnitCursor;

/* 4 matched files */
typedef struct {
    s32 pad, state, pad2, value;
} P3StatusValue;

/* 4 matched files */
typedef struct {
    u8 pad[60];
    P3StringTreeNode **head;
} P3NodeRoot;

/* 4 matched files */
typedef struct P3BranchNode {
    s32 x;
    struct P3BranchNode *next, *child;
} P3BranchNode;

/* 4 matched files */
typedef struct {
    s32 pad[6];
    s32 kind, state;
    s32 gap[7];
    void *sub;
} P3BindingState;

/* 4 matched files */
typedef struct {
    s32 v[11];
    s32 lock;
} P3DeviceLock;

/* 4 matched files */
typedef struct {
    s32 a, b, c, d;
    u64 off;
    s32 e, f, g;
} P3OffsetInfo;

/* 4 matched files */
typedef struct {
    s32 a, b, c;
    void *data;
    s32 count;
    u16 flags, type;
} P3DeviceRequest;

/* 4 matched files */
typedef struct {
    char pad[0x54];
    void *queue, *pending;
} P3QueueOwner;

/* 4 matched files */
typedef struct {
    u8 pad[0x44];
    s32 h1, h2;
    u8 pad4c[0x58];
    f32 rate;
    s32 status, flag;
} P3RateState;

/* 4 matched files */
typedef struct {
    s32 pad[8];
    s32 busy;
    s32 slots[8];
} P3AsyncSlots;

/* 4 matched files */
typedef struct {
    u8 pad[8];
    u8 hasDefault, hasData;
    u16 offset;
    u8 padC[12];
    f32 value;
    u8 pad1C[12];
} P3DefaultField;

/* 4 matched files */
typedef struct {
    u8 pad[0x24];
    u8 *data;
    u8 pad28[6];
    u16 stride;
    u32 count;
    P3DefaultField *fields;
} P3DefaultTable;

/* 4 matched files */
typedef struct {
    u8 pad[8];
    u8 flag8, flag9;
    u16 offset;
    u8 padC[12];
    s32 value;
    u8 pad1C[12];
} P3OffsetEntry;

/* 4 matched files */
typedef struct {
    u8 pad[0x1c];
    s32 base, unused20;
    u8 *data;
    u8 pad28[6];
    u16 stride;
    u32 count;
    P3OffsetEntry *entries;
} P3BaseData;

/* 4 matched files */
typedef struct P3ExitNode {
    struct P3ExitNode *next;
    void *object;
    void (*callback)();
} P3ExitNode;

/* 4 matched files */
typedef struct {
    u32 a;
    void *start;
    u32 *commands;
} P3GuBuffer;

/* 4 matched files */
typedef struct {
    u32 kind;
    u32 data[7];
} P3FloatParts;

/* 4 matched files */
typedef union {
    f64 value;
    u32 data[4];
} P3DoubleStorage;

/* 6 matched files */
typedef struct {
    u32 a, b;
    u32 *commands;
    u8 pad[0xe4];
    u32 f0, f4;
} P3GuExtended;

/* 8 matched files */
typedef struct P3PoolBlock {
    struct P3PoolBlock *next;
    u16 refs, mask;
    u8 *end, *cursor;
} P3PoolBlock;

/* 4 matched files */
typedef struct {
    char pad[0x18];
    void *a18, *a1c, *a20, *a24, *a28;
    s32 n2c, n30, n34, n38;
} P3PointerCollection;

/* 4 matched files */
typedef struct {
    s32 pad[2];
    void *override;
    s32 gap[3];
    u32 flags;
    s32 children[8];
    s32 count;
} P3OverrideFlags;

/* 4 matched files */
typedef struct {
    u8 pad[0x18];
    u32 flags;
    s32 a[8];
    s32 n;
} P3FlagArray8;

/* 4 matched files */
typedef struct {
    u8 pad[0x20];
    s32 *a;
    s32 pad24, n;
} P3IntBuffer;

/* 4 matched files */
typedef union {
    struct {
        s32 *out, *remain;
        s32 used, total;
        u32 flags;
    } h;
    s32 w[52];
} P3OutputState;

/* 5 matched files */
typedef struct {
    s32 x[4];
    u8 *cur, *start, *end;
    u8 **node, **map;
    u32 cap;
} P3MappedDeque;

/* 4 matched files */
typedef struct {
    s8 v;
} P3SignedByte;

/* 3 matched files */
typedef struct {
    u8 pad[0xa0];
    u16 a, b, c, d;
} P3FourFieldsA0;

/* 3 matched files */
typedef struct {
    u8 pad[12];
    s32 val;
    u8 rest[32];
} P3ValueEntry48;

/* 3 matched files */
typedef struct {
    u16 a, b, w, h;
} P3TextureSize;

/* 3 matched files */
typedef struct {
    u8 p[0x1bc];
    u8 a, b;
    u16 c;
    u8 q[0x38];
    u8 x, y;
    u16 z, w;
} P3InitFields1BC;

/* 3 matched files */
typedef struct {
    u8 p[0x2c4];
    s16 lo[8], hi[8];
    u8 q[0xc64 - 0x2e4];
    u8 a, b;
    u8 r[0xcac - 0xc66];
    s32 x;
} P3Bounds2C4;

/* 3 matched files */
typedef struct {
    u8 pad[0x3e];
    s16 n;
} P3Count3E;

/* 3 matched files */
typedef struct {
    s8 active, enabled;
    u8 id;
    s8 flag;
    u8 frame, tick;
} P3AnimationTick;

/* 3 matched files */
typedef struct {
    u8 pad[0x250];
    u16 id;
} P3ResetId;

/* 3 matched files */
typedef struct {
    u8 p[0x972];
    s16 base;
    u8 p974[0x16];
    s16 target;
    u8 p98c[0x18];
    u16 time, count;
    u8 p9a8[0x15];
    u8 mode;
    u16 flags;
} P3TargetValue972;

/* 4 matched files */
typedef struct {
    s32 unk;
    u16 *p;
    u8 pad[0xE8];
    s16 n;
} P3ShortBufferCount;

/* 3 matched files */
typedef struct {
    s32 a;
    u16 *pc;
    s32 b;
    u8 state, d, flag;
    u8 pad[0x1c1];
    u8 mode, kind, x, y;
    s32 index;
} P3ScriptStateCursor;

/* 3 matched files */
typedef struct {
    u8 p0[0x224];
    s16 a, b;
    u8 p228[0x88];
    s16 c, d;
    u8 p2b4[0x660];
    s16 item;
} P3PairFields224;

/* 4 matched files */
typedef struct {
    s8 pad0[0x2b2];
    s16 selection;
    s8 pad1[0x4b0 - 0x2b4];
    u16 id;
    s8 pad2[0x905 - 0x4b2];
    s8 index, status;
    s8 pad3[4];
    u8 current;
    s8 pad4[8];
    s16 result;
} P3GameMenu;

/* 3 matched files */
typedef struct {
    u8 p0[0x19c];
    s16 a, b;
    u8 state;
    u8 p1[7];
    u8 x, y;
    s16 timer, value, target;
    u8 p2[0xac8];
    u16 saved;
} P3MenuTimer;

/* 3 matched files */
typedef struct {
    u8 p0[0x64];
    u16 cur;
    u8 p1[0x3e];
    u16 flag;
    u8 p2[10];
    u16 end;
} P3CurrentFlags;

/* 3 matched files */
typedef struct {
    u8 pad[0x12];
    u8 current;
    u8 pad2[0x7f1];
    s16 values[256];
} P3InputValues;

/* 3 matched files */
typedef struct {
    s16 count, other;
    s32 base;
    u16 (*data)[2];
    s32 pos;
} P3PairQueue;

/* 3 matched files */
typedef struct {
    u8 bytes[112];
} P3Data112;

/* 3 matched files */
typedef struct {
    s32 value;
    u8 bytes[3580];
} P3ValueBlock3584;

/* 3 matched files */
typedef struct {
    u8 pad[9];
    u8 status;
    u8 pad2[14];
    s32 a, b, c;
    u8 pad3[92];
} P3StatusRecord;

/* 3 matched files */
typedef struct {
    u8 p0[12];
    u16 id, cur;
    u8 p10[20];
    u16 sub;
    u8 p26[40];
    u8 busy;
    u8 p4f[5];
    u8 a, p55, b;
    u8 p57[41];
} P3IndexedSlot;

/* 3 matched files */
typedef struct {
    P3IndexedSlot slot[7];
    s32 a380, a384, a388, a38c;
    u8 a390, p391[2], a393, p394[36], a3b8, a3b9;
} P3SlotSet7;

/* 3 matched files */
typedef struct {
    u8 pad[24];
    u8 *data;
    u32 x;
} P3DataPointer18;

/* 3 matched files */
typedef struct {
    char pad[0x34];
    s32 (*call)(s32, s32);
} P3BinaryCallOps;

/* 3 matched files */
typedef struct {
    s32 packed, color;
    s16 x, y;
    s32 other;
} P3PackedVertex;

/* 3 matched files */
typedef struct {
    u8 pad[0xd0];
    struct {
        u8 pad[11];
        u8 flag;
        u8 tail[4];
    } slots[12];
    u8 rest[12];
    u8 *base;
} P3ResourceFlags;

/* 4 matched files */
typedef struct {
    u32 xy;
    u16 w, h;
} P3PackedRect;

/* 3 matched files */
typedef union {
    struct {
        u16 x, y, w, h;
    } r;
    u64 raw;
} P3RectBits;

/* 3 matched files */
typedef struct {
    s32 a;
    P3PairS32 *pairs;
    s32 *values;
    u32 count;
} P3PairValueTable;

/* 4 matched files */
typedef struct {
    s32 a, b, c;
    u32 count;
} P3DrawCount;

/* 3 matched files */
typedef struct {
    volatile s32 handle;
    u8 pad[64];
} P3VolatileHandle;

/* 3 matched files */
typedef struct {
    P3VolatileHandle rec[12];
    u16 *cfg;
    s32 pad2, value;
    u8 gap[0x441 - 0x33c];
    u8 state, flag;
    u8 gap2[9];
    s32 mode;
} P3AudioConfig12;

/* 3 matched files */
typedef struct {
    s32 handle;
    u8 pad[52];
    s16 level;
    u8 p[2];
    u8 setting;
    u8 q[7];
} P3LevelSlot;

/* 3 matched files */
typedef struct {
    u8 pad[0x34];
    u16 key;
    u8 tail[14];
} P3KeyRecord;

/* 3 matched files */
typedef struct {
    u8 pad[8];
    u16 held, a, pressed, released;
    u8 rest[124];
} P3PadState;

/* 3 matched files */
typedef struct {
    s32 offset;
    u8 pad[16];
    s32 palette;
    u16 has_palette;
    u8 pad1a[6];
    s32 flags;
} P3PaletteTexture;

/* 5 matched files */
typedef struct {
    void *unused;
    s32 (*alloc)(s32, s32, void *);
} P3AllocationOps;

/* 3 matched files */
typedef struct {
    u8 pad[32];
    s32 data;
    u16 kind;
    u8 gap[6];
    s32 flags;
} P3TextureFlags;

/* 3 matched files */
typedef struct {
    u16 w, h;
    s32 data;
    s16 x, y;
} P3SpriteInfo;

/* 3 matched files */
typedef struct {
    void (*init)(s32);
    void (*free)(s32, s32);
    u32 other[8];
} P3HeapOps;

/* 3 matched files */
typedef struct {
    s32 a;
    u8 pad4[4];
    u8 state;
    u8 pad9[3];
    s32 handle;
    u8 pad10[0x7c];
    s32 value, zero;
} P3StateHandle;

/* 3 matched files */
typedef struct {
    s32 v;
    u32 start, duration;
    s32 done, count;
    Vec2f *keys;
} P3Timeline;

/* 3 matched files */
typedef struct {
    s16 off, pad;
    void (*fn)(void *);
} P3OffsetMethod;

/* 3 matched files */
typedef struct {
    s32 pair[16];
    s32 flags;
} P3FlaggedRow;

/* 3 matched files */
typedef struct {
    s8 state, a, b, c;
    u8 id, group, kind, dir;
} P3EntityDirection;

/* 5 matched files */
typedef struct {
    u8 *cur, *first, *last;
    u8 **node;
} P3DequeIterator;

/* 3 matched files */
typedef struct {
    u8 bytes[72];
} P3Data72;

/* 3 matched files */
typedef struct {
    u8 p[0x80];
    u8 flag;
    u8 p81[0xb3];
    s32 handle;
} P3FlagHandle;

/* 3 matched files */
typedef struct {
    u8 pad[0x48];
    s32 (*read)(void *, s32, s32);
} P3ReadBytesOps;

/* 3 matched files */
typedef struct {
    u8 pad[6];
    u8 a, b, index, count;
    u8 p[0x22];
    u16 values[12];
} P3IndexedValues;

/* 3 matched files */
typedef struct {
    void *p[5];
    s32 (*check)(s32);
} P3CheckSlot5;

/* 3 matched files */
typedef struct {
    void *p[5];
    void (*set)(s32);
    s32 (*get)(s32);
    void *q[13];
    s32 (*other)(void);
} P3ValueServices;

/* 3 matched files */
typedef struct {
    u8 a, b, c, d, e, f;
    s16 g;
    u8 h, pad[3];
    s32 x, y, z;
    u8 mode, state;
} P3PositionMode;

/* 3 matched files */
typedef struct {
    u8 p[0x410];
    u8 flag;
    u8 pad[3];
    P3FloatPairRecord data;
} P3PayloadObject;

/* 3 matched files */
typedef struct {
    u8 kind, pad, flag, pad2;
    s32 value;
} P3KindValue;

/* 3 matched files */
typedef struct {
    s8 a, b, c, d;
} P3QuadS8;

/* 3 matched files */
typedef struct {
    u8 pad[0x4a0];
    u8 *ptr;
} P3MenuPointer;

/* 3 matched files */
typedef struct {
    s32 value;
    u8 pad[6];
    u16 shortValue;
} P3StatValue;

/* 4 matched files */
typedef struct {
    u8 pad[0x14];
    void (*seed)(s32);
    s32 (*random)(s32);
    u8 pad1c[0x34];
    s32 (*get)(void);
} P3RandomOps;

/* 3 matched files */
typedef struct {
    u8 state;
    u8 pad1[4];
    u8 done;
    u8 pad6[0x1a];
    u16 count;
    u8 pad22[0x2a];
    void *handle;
    u8 pad50[8];
} P3CompletionState;

/* 3 matched files */
typedef struct {
    u8 pad[0x15f6];
    u8 enabled, pad1, mode;
    u8 pad2[7];
    u8 flags[13];
} P3EnabledModeFlags;

/* 3 matched files */
typedef struct {
    u8 pad[0x3f0];
    s32 first;
    u8 pad2[12];
    s32 second;
} P3ValuePair3F0;

/* 3 matched files */
typedef struct {
    u8 p[8];
    s16 alpha;
    u8 q[2];
    u8 a, b;
    u8 r[0x28 - 0xe];
    s16 factor;
    u8 gap[2];
    u8 flag;
    u8 pad[3];
    s16 x, y;
} P3EffectAlpha;

/* 3 matched files */
typedef struct {
    s32 value;
    u8 pad[11];
    u8 flags;
    u8 gap[4];
    f32 x, y;
    u8 gap2[1];
    u8 counter;
} P3FloatPositionItem;

/* 3 matched files */
typedef struct {
    u8 p[10];
    u16 value;
    u8 state;
    s8 count;
    u8 p2[2];
    u8 slots[4];
    u8 p3[12];
    u8 queue[3];
} P3CountedSlots;

/* 3 matched files */
typedef struct {
    u8 pad[5];
    u8 id, pad6, kind;
    u8 rest[22];
    u8 group;
} P3EntityGroup;

/* 4 matched files */
typedef struct {
    u8 pad[0x14];
    void (*f14)(s32);
    u8 pad18[0x2c];
    s32 (*f44)(void);
} P3FieldCallbacks;

/* 3 matched files */
typedef struct {
    u8 data[0xDFD];
    u8 valid;
    u16 checksum;
} P3SaveBlock;

/* 3 matched files */
typedef struct {
    u16 entries[4][32];
    u16 state;
    u8 bank, count, mode;
    u8 pad[27];
} P3MenuEntries;

/* 3 matched files */
typedef struct {
    u8 pad[0x842];
    s16 previous;
    u16 x, y;
    s8 a, b, c, d;
    u8 pad2[0x19];
    u8 enabled;
    u8 gap[0xc];
    s8 page;
    u8 rest[5];
} P3MenuCoordinates;

/* 3 matched files */
typedef struct {
    u8 pad[28];
    u16 year, month, day;
    u8 rest[46];
} P3DateRecord;

/* 3 matched files */
typedef struct {
    u8 pad[0x60f];
    u8 tick;
    u8 pad2[12];
    s32 value;
} P3TickValue;

/* 3 matched files */
typedef struct {
    u8 pad[0x24];
    u8 f24, f25, f26, f27, f28;
    u8 pad29[5];
    u16 v2e;
} P3FlagsFive24;

/* 3 matched files */
typedef struct {
    u8 pad[0x26];
    u8 x, y;
    u8 pad2[6];
    u16 value;
    u8 rest[0x124];
} P3BytePositionValue;

/* 3 matched files */
typedef struct {
    u8 pad[0x118];
    u16 a, b;
    u8 mid[0x434];
    u8 dst[16];
    u8 mid2[0x82];
    u16 index;
} P3Destination16;

/* 3 matched files */
typedef struct {
    P3Matrix16S32 *base, *end, *saved;
} P3MatrixStack;

/* 3 matched files */
typedef struct {
    void *slots[18];
    s32 (*read)(void *, s32, s32);
    s32 (*write)(void *, s32, s32);
} P3ReadWriteOps;

/* 3 matched files */
typedef struct {
    u8 pad[0x37];
    u8 count;
    u8 pad38[0x614];
    u8 state, blink, timer, flag;
    u8 pad650[6];
    s16 result;
    u8 pad658[2];
    s16 val65A;
    u8 pad65C[0x18];
    s16 values[8];
} P3BlinkState;

/* 3 matched files */
typedef struct {
    u8 pad[0xb0];
    u8 count;
    u8 padb1[19];
    s16 current, previous;
} P3InputHistory;

/* 3 matched files */
typedef struct {
    u8 p0[0x5C];
    u16 value;
    u8 p1[0x56];
    u8 state, flag, mode, choice, p2, flag9;
    u8 p3[2];
    u16 timer;
} P3ModeValue5C;

/* 3 matched files */
typedef struct {
    u8 pad[0xb4];
    u8 state, p5, value;
    u8 p7[2];
    u8 counter;
    u8 pa[2];
    u16 timer;
    u8 tail[10];
} P3StateCountB4;

/* 3 matched files */
typedef struct {
    u8 pad0[0x70];
    u8 flag;
    u8 pad71[3];
    s16 a, b, c;
    u8 pad7a[0x16];
    u8 anim0[12], anim1[12];
    u8 timer[4];
    s16 state;
    u8 rest[26];
} P3UiFields70;

/* 3 matched files */
typedef struct {
    u8 b[0x74];
    s16 alpha;
    u8 pad[6];
    s32 pos;
} P3UiAlphaPosition;

/* 3 matched files */
typedef struct {
    u8 pad[16];
    s32 size;
    void *data;
} P3TextData;

/* 3 matched files */
typedef struct {
    u8 pad[0x58];
    s16 level, scaled;
    u8 pad5c, enabled, phase, pad5f, mode;
    u8 rest[23];
} P3LevelSettings;

/* 3 matched files */
typedef struct {
    u8 pad[0x18];
    u16 count;
    u8 tail[66];
} P3CountRecord18;

/* 3 matched files */
typedef struct {
    u8 pad[8];
    u8 count, value;
    s8 kind;
    u8 flag;
} P3CountKind;

/* 3 matched files */
typedef struct {
    s32 a[3];
    s32 fieldC;
    s16 x, y, z, w;
} P3PositionQuad;

/* 3 matched files */
typedef struct {
    s32 a[3];
    s32 fieldC;
    s32 b[4];
    s32 field20;
    s32 c[3];
} P3WordFields;

/* 3 matched files */
typedef struct {
    u8 p[7];
    u8 index;
    u8 q[20];
} P3Selector;

/* 3 matched files */
typedef struct {
    s32 mask;
    u8 kind[16];
    s32 value[16];
} P3MaskedSlots;

/* 3 matched files */
typedef struct {
    u8 pad[64];
    u16 a, b;
} P3InputPair40;

/* 3 matched files */
typedef struct {
    s16 x, y, z, pad;
    u32 flags;
} P3PositionFlags;

/* 7 matched files */
typedef struct P3ListLink {
    struct P3ListLink *next;
} P3ListLink;

/* 3 matched files */
typedef struct {
    s32 a, b, c;
    s16 flags, fd;
    s32 d, e, f;
    void *self;
    void (*cb[4])(void);
    char pad30[36];
    s32 *error;
} P3IoInit;

/* 6 matched files */
typedef struct {
    P3StreamResetOps *vtable;
} P3ResetStream;

/* 3 matched files */
typedef struct {
    u8 pad[12];
    s16 flags, id;
    u8 pad10[0x40];
    s32 pos;
    void *handle;
} P3AudioPosition;

/* 3 matched files */
typedef struct P3AudioList {
    struct P3AudioList *next;
    s32 count;
    P3AudioPosition *items;
} P3AudioList;

/* 3 matched files */
typedef struct {
    s8 pad0, flag;
    char pad2[0x92];
    void *entry;
} P3AdxtEntry;

/* 3 matched files */
typedef struct {
    u8 pad[3];
    u8 flag;
    s32 pad4[10];
    s32 v2c, v30, v34, v38, v3c, v40, v44;
    u8 pad48[0x58];
    s32 va0, va4, va8, vac;
} P3ResetValues;

/* 3 matched files */
typedef struct {
    s32 pad;
    void *handle;
} P3HandlePointer;

/* 3 matched files */
typedef struct {
    u8 pad0, state;
    u8 pad2[2];
    void *handle;
    s32 pad8;
    void *child;
    u8 pad10[0x32];
    s16 v42, v44;
    u8 pad46[0x4A];
    s32 v90;
} P3ChildHandle;

/* 3 matched files */
typedef union {
    u32 u;
    f32 f;
    struct {
        u32 data : 24;
        u32 cmd : 8;
    } b;
} P3CommandBits;

/* 3 matched files */
typedef struct {
    s8 used, active, flag, channel;
    s16 x4, v6, v8;
    u16 xa;
    void *a, *b;
    u8 pad[0x1080 - 0x14];
    void *c, *d;
} P3OutputChannel;

/* 5 matched files */
typedef struct {
    s32 x0, channels;
    void *children[2];
    void *handle;
    s32 x14[5];
    s32 volume;
} P3RnaChannels;

/* 4 matched files */
typedef struct {
    s8 active;
    char pad1[3];
    s32 channels;
    struct P3RnaChild *children[2];
    void *handle;
    s32 value, x18, total;
    s32 balance[2];
    s32 volume;
    s8 flag2c, count;
    char pad2e[3];
    s8 mode, flag32;
} P3RnaState;

/* 3 matched files */
typedef struct {
    s8 b0, b1, b2, b3;
    s32 x4;
    s64 size;
    s32 count, pos;
    volatile s32 pos2;
    char *buf;
    s32 amount, last;
} P3VolatileFile;

/* 4 matched files */
typedef struct {
    s8 state, active;
    s16 pad;
    s32 count;
    s32 slots[32];
    s32 pad88[2];
    s32 levels[32][2];
} P3ChannelSlots;

/* 3 matched files */
typedef struct {
    void (*pad[3])(struct P3CloseObject *);
    void (*close)(struct P3CloseObject *);
} P3TypedCloseOps;

/* 3 matched files */
typedef struct {
    s8 active, flag;
    char pad[10];
    struct P3CloseObject *a, *b;
} P3ObjectPair;

/* 7 matched files */
typedef struct {
    void (*fn)(s32, char *);
    s32 arg;
} P3LogCallback;

/* 4 matched files */
typedef struct {
    s32 cur, prev, index, old;
    struct {
        s32 value, pad[2];
    } rec[1];
} P3RingRecords;

/* 3 matched files */
typedef struct {
    char pad[0x30];
    struct {
        s32 x, handle;
    } req;
    char pad2[0x20];
    s32 init;
} P3SoundRequest;

/* 3 matched files */
typedef struct {
    s32 x;
    void *p;
} P3CursorPointer;

/* 3 matched files */
typedef struct {
    s8 active;
    char pad[51];
} P3ActiveSlot52;

/* 3 matched files */
typedef struct {
    u32 pad[5];
    s32 reqstart, req, read;
} P3AdxfRequest;

/* 3 matched files */
typedef struct {
    s8 active, flag;
    s16 pad;
    s32 block, size, count, a, b, c;
    char data[28];
} P3BlockSlot;

/* 3 matched files */
typedef struct {
    s8 a, b, c, d;
    s32 unit, size, count, pos, bytes, units;
    s32 extra[7];
} P3UnitCursorExtended;

/* 3 matched files */
typedef struct {
    char a;
    char pad[3];
    s32 b, c, d, e, f;
    char g;
    char pad2[3];
    s32 h, i, j, k;
    void (*cb)(s32, s32);
    s32 x, y;
    void (*cb2)(s32, s32);
    s32 x2, y2;
} P3DualCallback;

/* 3 matched files */
typedef struct {
    s8 mode;
    u8 pad[3];
    s32 sign;
    u8 pad2[28];
    s32 x, y;
} P3SignedPosition;

/* 3 matched files */
typedef struct {
    s32 v0, sema, event, vC, v10;
    s32 *data;
    s32 v18;
    s32 *stamps;
    s32 idx, v24, consumed, v2c, produced, v34, stamp;
} P3EventQueue;

/* 3 matched files */
typedef struct {
    char first;
    char pad[3];
    void *handle;
    s32 x8, xc, size, pos;
    char rest[16];
} P3StreamRange;

/* 4 matched files */
typedef struct {
    char pad[0x3c];
    struct P3BranchEntry **head;
} P3BranchRoot;

/* 3 matched files */
typedef struct {
    u8 p[0x18];
    u8 *text;
    s32 id;
} P3TextEntry;

/* 3 matched files */
typedef struct {
    u8 p[0x18];
    s32 type;
} P3Type18;

/* 3 matched files */
typedef struct {
    s32 kind;
    char pad[48];
    s32 value;
} P3KindValue34;

/* 3 matched files */
typedef struct {
    u32 head;
    u32 pad[3];
    u32 value, pad14;
    s32 kind;
    u32 pad1c[8];
    u32 data;
} P3Binder;

/* 3 matched files */
typedef struct P3LockedNode {
    struct P3LockedNode *parent, *next, *child;
    s32 a, b, owner, state;
    u8 pad[16];
    u8 lock[4];
} P3LockedNode;

/* 3 matched files */
typedef struct {
    s32 kind;
    union {
        s32 number;
        u16 word;
        const char *name;
    } value;
} P3Descriptor;

/* 4 matched files */
typedef struct P3IntLink {
    s32 unk;
    struct P3IntLink *next;
} P3IntLink;

/* 4 matched files */
typedef struct {
    u8 pad[8];
    P3IntLink *head;
    u8 padC[12];
    s32 value;
} P3LinkOwner;

/* 4 matched files */
typedef struct {
    s32 value, count;
} P3ValueCount;

/* 3 matched files */
typedef struct {
    char pad[24];
    s32 kind;
    char pad1[32];
    s32 *sub;
} P3SubPointer;

/* 5 matched files */
typedef struct {
    u32 header[2];
    s32 a, b;
    u64 offset;
    u32 rest[6];
} P3OffsetHeader;

/* 3 matched files */
typedef struct {
    u8 pad[0x148];
    u64 off;
} P3Offset148;

/* 4 matched files */
typedef struct {
    char pad[0x90];
    s32 handle;
    char pad94[8];
    s32 active;
} P3ActiveFile;

/* 3 matched files */
typedef struct {
    char pad[0x38];
    s32 (*cb38)(s32);
    s32 (*cb3C)(s32);
    s32 (*cb40)(s32, s32 *);
} P3CallbackSet;

/* 3 matched files */
typedef struct {
    char pad[0x90];
    s32 handle;
    char pad94[8];
    s32 state;
    char padA0[0x19];
    s8 flag;
} P3StatefulFile;

/* 3 matched files */
typedef struct {
    void *search;
    void *cmp;
} P3SearchOps;

/* 3 matched files */
typedef struct {
    void *(*alloc)(void *, s32);
    void *actx;
    void (*free)(void *, void *);
    void *fctx;
    s32 count;
} P3ContextAllocator;

/* 3 matched files */
typedef struct {
    u8 pad[16];
    void (*cb)(void *);
    void *ctx;
    u8 pad2[24];
    s32 thread, pad34, done, requested;
} P3WorkerState;

/* 3 matched files */
typedef struct {
    s32 (*poll)(s32);
    s32 arg;
    void (*tick)(s32);
    s32 tickarg;
    void (*cb)(s32);
    s32 cbarg, pad18;
    void (*start)(s32);
    s32 startarg;
    void (*finish)(s32);
    s32 finisharg, pad2c;
    void *thread;
    s32 active, done, stop;
} P3TaskCallbacks;

/* 3 matched files */
typedef struct {
    s32 pad;
    void (*cb)(s32);
    s32 ctx;
    s32 padc[3];
    s32 started, done;
} P3TaskProgress;

/* 3 matched files */
typedef struct {
    s32 x, y, id;
} P3PointId;

/* 3 matched files */
typedef struct {
    s16 offset, pad;
    P3PointId *p;
} P3PointRef;

/* 4 matched files */
typedef union {
    f64 d;
    struct {
        u32 lo, hi;
    } w;
} P3DoubleBits;

/* 3 matched files */
typedef struct {
    s32 kind, sign, exp;
    u32 rest[5];
} P3ExponentParts;

/* 3 matched files */
typedef struct {
    s32 kind, sign, exp;
    u32 mant;
} P3FloatMantissa;

/* 3 matched files */
typedef struct {
    char *cursor;
    u32 unused, count;
    u16 flags, pad;
    char *base;
    u32 size;
    char rest[0x3C];
    s32 v54;
} P3FormatFile;

/* 3 matched files */
typedef struct P3IndexedEntry {
    struct P3IndexedEntry *next;
    s32 index, a, b, kind, value;
} P3IndexedEntry;

/* 3 matched files */
typedef struct {
    u8 pad[0x4c];
    P3IndexedEntry **heads;
} P3EntryBuckets;

/* 3 matched files */
typedef union {
    u32 word;
    struct {
        u32 low : 24, high : 4, top : 4;
    } p;
    struct {
        u32 low : 24, top : 8;
    } c;
} P3AddressBits;

/* 3 matched files */
typedef struct {
    char pad0[0x14];
    u32 flags;
    char pad18[0x10];
    s32 *items;
    char pad2c[0x10];
    s32 count, current;
    f32 value;
    char pad48[0x14];
    s32 sel;
} P3SelectionList;

/* 3 matched files */
typedef struct {
    u8 pad[0x10];
    s32 handle;
    u8 pad14[0x10];
    s32 count;
} P3HandleCount;

/* 3 matched files */
typedef struct {
    u8 pad[0x24];
    P3HandleCount **a24, **a28;
    u8 pad2c[0xC];
    s32 n38, n3c;
    u8 pad40[0x18];
    u32 flags;
} P3NodeCollection;

/* 5 matched files */
typedef struct {
    u32 pad[2];
    u32 *commands;
} P3GuPaddedCommands;

/* 3 matched files */
typedef struct {
    u8 pad[20];
    u32 flags;
    u8 pad2[108];
    s32 x, y;
} P3FlagPosition;

/* 3 matched files */
typedef struct {
    u8 pad[0x14];
    s32 flags;
    u8 pad18[0x78];
    s32 a[3], b[3], c[3];
    u8 padB4[0x18];
    s32 mode;
} P3FlagTriples;

/* 3 matched files */
typedef struct {
    u32 words[16];
} P3MatrixWords16;

/* 3 matched files */
typedef struct {
    s32 x[16];
} P3IntArray16;

/* 3 matched files */
typedef struct {
    s32 pad[3];
    s32 a, b;
    void *owned;
    s32 *extra;
} P3OwnedBuffer;

/* 3 matched files */
typedef struct {
    Vec4s32 a, b;
    s8 flag;
} P3VectorPairFlag;

/* 4 matched files */
typedef struct {
    s8 pad, v;
} P3PaddedByte;

/* 3 matched files */
typedef struct {
    u16 a, b, c;
    u8 d, e;
    u16 f;
    u8 g, h;
} P3MixedShorts;

/* 4 matched files */
typedef struct {
    u8 p[0x122];
    u16 v;
} P3Value122;

/* 3 matched files */
typedef struct {
    u16 a, b, c, d;
} P3QuadU16;

/* 4 matched files */
typedef union {
    struct {
        f32 x, y, z;
    };
    u32 w[3];
} P3VectorWords3f;

/* 3 matched files */
typedef struct {
    s16 adjustment;
    u16 pad;
    void (*fn)(void *);
} P3AdjustmentOps;

/* 3 matched files */
typedef struct {
    u8 pad[0x48];
    s32 (*up)(void *, s32, s32);
    s32 (*down)(void *, s32, s32);
} P3DirectionOps;

/* 3 matched files */
typedef struct {
    u8 pad[0x370];
    u8 *p;
} P3Pointer370;

/* 3 matched files */
typedef struct {
    s32 a, b, c;
    u8 mode, active;
    u8 pad[2];
} P3ModeSlot;

/* 3 matched files */
typedef struct {
    u8 pad[0x48];
    s32 (*get)(void);
} P3Getter48;

/* 4 matched files */
typedef struct {
    u8 pad0[2];
    u8 state;
    u8 pad3[13];
    s32 field10;
    P3ResetStream *obj;
    u8 pad18[38];
    s16 sector;
    u8 pad40[84];
    s32 decoder;
} P3DecoderStream;

/* 5 matched files */
typedef struct {
    void *data;
    s32 count;
} P3DataCount;

/* 3 matched files */
typedef struct {
    union {
        u32 word;
        struct {
            s8 b0, state, b2, b3;
        } bytes;
    } u;
    s32 pad4;
    void *handle;
    u8 padc[0x3d];
    s8 f49, f4a, f4b, f4c, f4d;
} P3HandleFlags;

/* 5 matched files */
typedef struct {
    u32 a, b;
    u32 *list;
} P3GuList;

/* 3 matched files */
typedef struct {
    s32 value;
    char pad[28];
} P3ValueEntry32;

/* 4 matched files */
typedef struct P3RnaChild {
    P3RnaChildOps *vt;
} P3RnaChild;

/* 3 matched files */
typedef struct {
    s8 b0, b1, b2, b3;
    s32 x4;
    s64 size;
    s32 count, pos, pos2;
    char *buf;
    s32 amount, last;
} P3BufferedFile;

/* 3 matched files */
typedef struct P3CloseObject {
    P3TypedCloseOps *vt;
} P3CloseObject;

/* 4 matched files */
typedef struct P3Voice {
    P3VoiceOps *vt;
} P3Voice;

/* 4 matched files */
typedef struct P3QueryVoice {
    struct {
        s32 pad[17];
        s32 (*get)(struct P3QueryVoice *);
    } *vt;
} P3QueryVoice;

/* 4 matched files */
typedef struct {
    s32 x, state;
    void *decoder;
    s16 z;
    s8 channels;
    u8 pad[0x39];
    u16 *src;
    s32 max;
    s32 pad50[3];
    u16 *dst;
    s32 capacity, plane, pos, count, unused, pad74;
    s32 (*get)(void *, s32 *, s32 *, s32 *);
    void *getctx;
    void (*done)(void *, s32, s32);
    void *donectx;
    s32 pad88[2];
    s32 frames, bytes;
} P3AudioWork;

/* 5 matched files */
typedef struct P3StreamObject {
    P3CloseOps *vt;
} P3StreamObject;

/* 4 matched files */
typedef struct P3QueryObject {
    P3ObjectGetOps *v;
} P3QueryObject;

/* 3 matched files */
typedef struct {
    u8 pad[0x210];
    s32 n;
    u32 unk;
    s32 *p;
} P3Data210;

/* 6 matched files */
typedef struct P3Stream {
    P3StreamOps *ops;
} P3Stream;

/* 4 matched files */
typedef struct P3BranchEntry {
    struct P3BranchEntry *prev, *next, *child;
    void (*cb)(struct P3BranchEntry *);
    char pad[0x20];
    s32 kind;
    char pad2[8];
    s32 field3c;
} P3BranchEntry;

/* 5 matched files */
typedef struct P3HandleItem {
    s32 a;
    struct P3HandleItem *next;
    s32 handle;
    char pad[12];
    s32 state;
    char pad2[4];
    s32 field20;
    char pad3[24];
    s32 field3c;
} P3HandleItem;

/* 3 matched files */
typedef struct {
    s32 state;
    u8 pad[0x20];
    s32 key;
    u8 pad28[0xC];
    s32 value;
} P3KeyState;

/* 4 matched files */
typedef struct {
    s32 a, b;
    u64 offset;
} P3SignedOffset;

/* 4 matched files */
typedef struct {
    s32 kind;
    u8 pad[0x144];
    u64 base;
} P3BaseOffset;

/* 3 matched files */
typedef struct {
    u32 a, b, c;
} P3TripleU32;

/* 3 matched files */
typedef struct P3KindLink {
    struct P3KindLink *next;
    u8 kind;
    u8 pad[3];
    s32 handle;
} P3KindLink;

/* 5 matched files */
typedef struct {
    s32 type;
    char *name;
    f64 arg1, arg2, retval;
    s32 err;
} P3MathException;

/* 4 matched files */
typedef union {
    f64 d;
    struct {
        u32 lo;
        s32 hi;
    } w;
} P3SignedDoubleBits;

/* 3 matched files */
typedef struct {
    s32 a, b;
    volatile u32 *commands;
} P3GuVolatileCommands;

/* 3 matched files */
typedef enum {
    P3_CLASS_SNAN,
    P3_CLASS_QNAN,
    P3_CLASS_ZERO,
    P3_CLASS_NUMBER,
    P3_CLASS_INFINITY
} P3FloatClass;

/* 5 matched files */
typedef struct {
    u32 x[2];
    u32 *commands;
} P3GuCommandArray;

/* 3 matched files */
typedef struct {
    u32 x, y;
    u32 *commands;
} P3GuXYCommands;

/* 4 matched files */
typedef struct {
    char pad[24];
    s32 *a, *b, *c, *d, *e;
    s32 na, nb, nc, nd, ne;
} P3IntCollection;

/* 4 matched files */
typedef struct P3OwnedLink {
    struct P3OwnedLink *next;
    struct P3OwnedLink **owner;
} P3OwnedLink;

/* 8 matched files */
typedef struct {
    Vec4f x, y, z, w;
} P3VectorMatrix4f;

/* 3 matched files */
typedef struct {
    s32 pad[2];
    Vec4s32 x, y;
    P3VectorPairFlag p;
} P3VectorPairState;

/* 3 matched files */
typedef struct {
    u32 uv, color;
    s16 x, y, z, pad;
} P3UvColorVertex;

/* 3 matched files */
typedef struct {
    s32 unk;
    u16 *pc;
    s32 u8_v;
    s8 active, pad, flag, pad2;
    u8 more[0x2a7];
    s8 result;
} P3ScriptResult;

/* 3 matched files */
typedef union {
    u64 d;
    struct {
        s32 lo, hi;
    } s;
} P3SignedWordBits;

/* 3 matched files */
typedef struct {
    u8 pad[32];
    s32 first, count;
    u8 pad2[16];
    P3ValueEntry32 entries[16];
} P3EntryWindow;

/* 3 matched files */
typedef struct {
    s8 active, state, flag, pad;
    char p4[24];
    s32 x1c, x20, x24, stream, x2c, x30, x34;
} P3StreamFields;

/* 3 matched files */
typedef struct {
    char pad[0x94];
    s32 interval, last, debt;
    u32 count;
} P3IntervalCounter;

/* 3 matched files */
typedef struct {
    char *ptr;
    s32 cnt, size;
    u16 flags, pad;
    char *base;
    s32 size2;
    s32 a[2];
    void (*cb)(void);
    s32 b[3];
    s32 zero34;
    s32 c[4];
    s32 zero48;
    s32 d[3];
    s32 tail;
} P3FileBuffer;

/* 7 matched files */
typedef struct {
    s8 a, b;
    u16 serial;
    s32 c, d, e;
} P3SerialRecord;

/* 4 matched files */
typedef union {
    u64 q;
    struct {
        s32 a, b;
    } w;
} P3QuadwordBits;

#endif /* P3_SHARED_TYPES_H */
