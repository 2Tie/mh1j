#ifndef STRUCTS_H
#define STRUCTS_H

#include "types.h"
#include "common.h"

typedef struct {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} Vec3; // Size: 0x0C

typedef struct {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 w;
    /* 0x06 */ s16 h;
    /* 0x08 */ u32 color;
    /* 0x0C */ s16 u0;
    /* 0x0E */ s16 v0;
    /* 0x10 */ s16 u1;
    /* 0x12 */ s16 v1;
} SPRITE; // size: 0x14 (20)

typedef struct {
    /* 0x00 */ u16 current_state;
    /* 0x02 */ u16 previous_state;
    /* 0x04 */ u16 just_pressed;
    /* 0x06 */ u16 just_released;
    /* 0x08 */ u16 current_sticks;
    /* 0x0A */ u16 last_sticks;
    /* 0x0C */ u16 just_pressed_dir;
    /* 0x0E */ u16 just_released_dir;
    /* 0x10 */ u16 left_stick_angle;
    /* 0x12 */ u16 right_stick_angle;
    /* 0x14 */ u16 left_stick_power;
    /* 0x16 */ u16 right_stick_power;
    /* 0x18 */ u16 held_state;
    /* 0x1A */ u16 held_length;
    /* 0x1C */ u16 connected;
    /* 0x1E */ u16 prior_connected;
    /* 0x20 */ u16 unk;
} PSW; // Size: 0x22

typedef enum {
	PF_NO_ANIM_MOVE = 0x20000
} PLAYER_FLAGS;

typedef enum {
	SW_NONE = 0x0000,
	SW_R3 = 0x0001,
	SW_L3 = 0x0002,
	SW_L2 = 0x0004,
	SW_L1 = 0x0008,
	SW_R2 = 0x0010,
	SW_CIRCLE = 0x0020,
	SW_CROSS = 0x0040,
	SW_R1 = 0x0080,
	SW_TRIANGLE = 0x0100,
	SW_SQUARE = 0x0200,
	SW_D_RIGHT = 0x0400,
	SW_D_LEFT = 0x0800,
	SW_D_DOWN = 0x1000,
	SW_D_UP = 0x2000,
	SW_SELECT = 0x4000,
	SW_START = 0x8000
} SW_BUTTONS;

typedef enum {
	BUTTON_CIRCLE = 0x00,
	BUTTON_CROSS = 0x01,
	BUTTON_TRIANGLE = 0x02,
	BUTTON_SQUARE = 0x03,
	BUTTON_L1 = 0x04,
	BUTTON_L2 = 0x05,
	BUTTON_R1 = 0x06,
	BUTTON_R2 = 0x07,
	BUTTON_START = 0x08,
	BUTTON_SELECT = 0x09,
	BUTTON_LEFT = 0x0A,
	BUTTON_DOWN = 0x0B,
	BUTTON_RIGHT = 0x0C,
	BUTTON_UP = 0x0D,
	BUTTON_R3 = 0x0E,
	BUTTON_L3 = 0x0F,
	BUTTON_ARROW = 0x10,
	BUTTON_LEFT_STICK = 0x11,
	BUTTON_RIGHT_STICK = 0x12,
	BUTTON_DPAD = 0x13,
	//xbox buttons
	BUTTON_B = 0x00,
	BUTTON_A = 0x01,
	BUTTON_Y = 0x02,
	BUTTON_X = 0x03,
	BUTTON_L = 0x04,
	BUTTON_WHITE = 0x05,
	BUTTON_R = 0x06,
	BUTTON_BLACK = 0x07,
	BUTTON_BACK = 0x09
} BUTTON_GLYPH; //from cpit apx files

#define SW_ALL 0xFFFF

typedef enum {
	BIGCHAR_A,
	BIGCHAR_C,
	BIGCHAR_D,
	BIGCHAR_E,
	BIGCHAR_G,
	BIGCHAR_H,
	BIGCHAR_I,
	BIGCHAR_J,
	BIGCHAR_L,
	BIGCHAR_M,
	BIGCHAR_N,
	BIGCHAR_O,
	BIGCHAR_P,
	BIGCHAR_R,
	BIGCHAR_S,
	BIGCHAR_T,
	BIGCHAR_U,
	BIGCHAR_W,
	BIGCHAR_Y,
	BIGCHAR_B,
	BIGCHAR_F,
	BIGCHAR_K,
	BIGCHAR_Q,
	BIGCHAR_V,
	BIGCHAR_SPACE = 252,
	BIGCHAR_SHORTSPACE = 254,
	BIGCHAR_LONGSPACE = 255,
	BIGCHAR_END = 0xFFFF
} BIG_CHAR_GLYPHS;

typedef enum {
	JOB_GREATSWORD = 0,
	JOB_BOWGUN_HEAVY = 1,
	JOB_HAMMER = 2,
	JOB_LANCE = 3,
	JOB_SNS = 4,
	JOB_BOWGUN_LIGHT = 5
} JOBS;

typedef enum {
	EM_RATHIAN = 1,
	EM_FATALIS = 2,
	EM_KELBI = 3,
	EM_MOSSWINE = 4,
	EM_BULLFANGO = 5,
	EM_YIAN_KUT_KU = 6,
	EM_LAO_SHAN_LUNG = 7,
	EM_CEPHADROME = 8,
	EM_FELYNE = 9,
	EM_VEGGIE_ELDER = 10,
	EM_RATHALOS = 11,
	EM_APTONOTH = 12,
	EM_GENPREY = 13,
	EM_DIABLOS = 14,
	EM_KHEZU = 15,
	EM_VELOCIPREY = 16,
	EM_GRAVIOS = 17,
	EM_CART = 18,
	EM_VESPOID = 19,
	EM_GYPCEROS = 20,
	EM_PLESIOTH = 21,
	EM_BASARIOS = 22,
	EM_MELYNX = 23,
	EM_HORNETAUR = 24,
	EM_APCEROS = 25,
	EM_MONOBLOS = 26,
	EM_VELOCIDROME = 27,
	EM_GENDROME = 28,
	EM_ROCK = 29,
	EM_IOPREY = 30,
	EM_IODROME = 31,
	EM_POOGIE = 32,
	EM_KIRIN = 33,
	EM_CEPHALOS = 34
} SPECIES;

typedef struct {
    VEC3 pt1;
    VEC3 pt2;
    f32 rad;
} CAPSULE;

typedef struct {
    VEC3 pos;
    f32 rad;
} SPHERE;

typedef struct {
    VEC3 pt1;
    VEC3 pt2;
    f32 rad;
    VEC3 pts_vec;
    VEC3 origin;
    f32 cap_distance;
} PK;

typedef struct {
    /* 0x00 */ s16 pos_x; //0
    /* 0x02 */ u16 pos_y; //2
    /* 0x04 */ u8 char_px_width; //4
    /* 0x05 */ u8 char_px_height; //5
    /* 0x06 */ u8 char_amt_width; //6
    /* 0x07 */ u8 char_amt_height; //7
    /* 0x08 */ s16 text_pallete; //8
    /* 0x0A */ u16 flags; //10; bottom two bits signify something, and top bit does as well
    /* 0x0C */ u32 unk; //0xC, only checked if top flag bit set?
} FRAME_MESSAGE;

typedef struct {
    /* 0x00 */ u8* memoryblock;
    /* 0x04 */ u8* baseandcap[2];
    /* 0x0C */ u8* frame[2];
    /* 0x14 */ s32 align;
} FL_FMS; // Size: 0x18

typedef struct {
    /* 0x00 */ u8* pFrame;
    /* 0x04 */ s32 heapnum;
} FMS_FRAME; // Size: 0x8

typedef struct {
    /* 0x00 */ u8 areaID;
    /* 0x01 */ u8 flag;
    /* 0x02 */ u8 demoID;
    /* 0x03 */ u8 targetSpecies;
    /* 0x04 */ u8 bgm;
    /* 0x05 */ u8 sfx;
    /* 0x06 */ u8 tutFlag1;
    /* 0x07 */ u8 tutFlag2;
    /* 0x08 */ s32 (*check)(void* demo);
    /* 0x0C */ s32 (*event)(void* demo);
} EVENT_DEMO_DATA; // Size: 0x10

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 state;
    /* 0x02 */ s16 timer;
    /* 0x04 */ s32 (*check)(void* demo);
    /* 0x08 */ s32 (*event)(void* demo);
    /* 0x0C */ EVENT_DEMO_DATA* demo_data;
} ACTIVE_EVENT_DEMO; // Size: 0x10

typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 which;
    /* 0x02 */ u8 pad1;
    /* 0x03 */ u8 pad2;
    /* 0x04 */ ACTIVE_EVENT_DEMO demos[2];
} EVENT_DEMO; // Size: 0x24

typedef struct {
    f32 pos[3];
    f32 target[3];
    f32 pitch;
    f32 yaw;
    f32 roll;
    f32 proj_near;
    f32 proj_far;
    f32 view_angle;
    f32 view_angle_OLD;
    f32 view_roll;
    u32 unk_38;
    u32 unk_3C;
    u32 unk_40;
    u32 unk_44;
    u32 unk_48;
    f32 unk_4C;
} VIEW_WORK;

typedef struct {
    /* 0x00 */ f32 diff_r;
    /* 0x04 */ f32 diff_g;
    /* 0x08 */ f32 diff_b;
} RGB; // Size:0x0C

typedef struct {
    s32 v1;
    f32 v2;
    f32 v3;
    f32 v4;
    f32 v5;
    void (*trans)();
    s32 v7;
    s32 v8;
} prim;

typedef struct {
    u8 state; // offset 0x0, size 0x1
    u8 unk01;
    u8 unk02;
    u8 unk03;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0a;
    u32 unk0c;
} FADE_WORK;

typedef struct {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ u8 b1;
    /* 0x09 */ u8 b2;
    /* 0x0A */ u8 b3;
    /* 0x0B */ u8 b4;
} STAGE_FOG; // Size: 0x0C

typedef struct {
	s16 parent_bone;
	s16 is_capsule;
	s16 meat_zone;
	s16 body_group;
	s32 unk_8;
	f32 radius; //capsule
	VEC3 point_1;
	VEC3 point_2;
} HIT_DATA; // size: 0x28

typedef struct {
    /* 0x00 */ u16 item;
    /* 0x02 */ s16 quantity;
} ITEM_SLOT; // Size:0x04

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u16 id;
    u16 unk_4;
} EQUIPMENT;

typedef struct {
    u16 class;
    u16 id;
    u16 upgrade;
} WEAPON_EQP;

typedef enum {
    INIT,
    VIOLENCE,
    CRI,
    ACCESS,
    CAPCOM,
    OPENING,
    TITLE
} DEMO_SCREEN;

typedef struct {
    /* 0x00 */ DEMO_SCREEN screen;
    /* 0x01 */ u8 state;
    /* 0x02 */ u8 playing;
    /* 0x03 */ u8 unk_3[0xA - 0x3];
    /* 0x0A */ u16 timer;
    /* 0x0C */ u8 unk_c[0x10 - 0xC];
    /* 0x10 */ u8 initting;
    /* 0x11 */ u8 unk_11[0x44 - 0x11];
} DEMO_WORK; // size: 0x44 (68)

typedef struct {
	/* 0x00 */ u8 unk_0[0x10];
	/* 0x10 */ s32 unk_10; //pointer to material data? 0x4C each
	/* 0x14 */ u8 unk_14[0x24 - 0x14];
	/* 0x24 */ s32 unk_24; //bones ptr? each 400 bytes each? 0x200 - 0x208 are floats?
	/* 0x28 */ u8 unk_28[0x2C - 0x28];
	/* 0x2C */ s32 clay_count;
	/* 0x30 */ s32* clay_ptr; //pointer to clay? 0x23 ints each?
	/* 0x34 */ u8 unk_34[0x44 - 0x34];
	/* 0x44 */ s32 unk_44; //pointer to first anim blend, with something at 0xd0?
	/* 0x48 */ u8 unk_48[0x54 - 0x48];
	/* 0x54 */ s32 unk_54; //pointer to second anim blend!
	/* 0x58 */ u8 unk_58[0x80 - 0x58];
} MODEL_WORK; // size: 0x80

// Have to add this typedef otherwise compiler complains
// from the recursive typing in PART_WORK
typedef struct PART_WORK PART_WORK;

typedef struct PART_WORK {
    MATRIX unk0;
    MATRIX matrix;
    MATRIX unk80;
    u8 pad1[0xC4 - 0xC0];
    short unkC4;
    u8 pad2[0xCC - 0xC6];
    PART_WORK* unkCC;
    PART_WORK* unkD0;
} PART_WORK; // size: unk

typedef struct {
	/* 0x00 */ u8 unk_0[0x2];
    /* 0x02 */ union{
		JOBS job; 
		SPECIES species; 
		u8 unk_2; //NPC ID?
	};
	
    /* 0x03 */ u8 unk_3[0x10 - 0x3];
    /* 0x10 */ u8 is_monster; // maybe entity_type? 0 player, 1 monster... 3 npc?
    /* 0x11 */ u8 unk_11[0xAC - 0x11];
    /* 0xAC */ f32 pos[3];
} ENTITY; //monster and player have this as the base, not sure how large yet

typedef struct {
	/* 0x00 */ f32 frame_now;
	/* 0x04 */ f32 frame_delta;
	/* 0x08 */ f32 frame_loop;
	/* 0x0C */ f32 frame_end;
	/* 0x10 */ s32 loops;
	/* 0x14 */ f32 blendframe_now;
	/* 0x18 */ f32 blendframe_delta;
	/* 0x1C */ f32 blendframe_loop;
	/* 0x20 */ f32 blendframe_end;
	/* 0x24 */ s32 blend_loops;
    /* 0x28 */ s32 blending;
    /* 0x2C */ s32 blend_length;
	/* 0x30 */ f32 target_time;
	/* 0x34 */ void** unk_34;
	/* 0x38 */ f32 delta_x;
	/* 0x3C */ f32 delta_y;
	/* 0x40 */ f32 delta_z;
	/* 0x44 */ f32 last_frame;
	/* 0x48 */ s16 unk_48;
	/* 0x4A */ u8 unk_4A[4];
	/* 0x4E */ s16 unk_4E;
} ANIM_LAYER; //size: 0x50

typedef struct {
    /* 0x000 */ u8 unk_0[0x2];
    /* 0x002 */ JOBS job;
    /* 0x003 */ u8 unk_3[0x9];
    /* 0x00C */ u16 player_num;
    /* 0x00E */ u8 unk_E[0x02];
	/* 0x010 */ u8 is_monster;
	/* 0x011 */ u8 gender;
	/* 0x012 */ u8 unk_12;
	/* 0x013 */ u8 unk_13;
    /* 0x014 */ u8 unk_14;
    /* 0x015 */ u8 unk_15;
    /* 0x016 */ u8 unk_16[0x4A];
    /* 0x060 */ MATRIX matrix;
    /* 0x0A0 */ s32 orient[3]; //three s32 angles
    /* 0x0AC */ f32 pos[3];
    /* 0x0B8 */ f32 scale[3];
	/* 0x0C4 */ u8 unk_C4[0x110 - 0xC4];
    /* 0x110 */ PART_WORK* part_ptrs[32];
    /* 0x190 */ u8 unk_190[0xC];
	/* 0x19C */ ANIM_LAYER anim_layers[4];
    /* 0x2DC */ u16 unk_2DC;
    /* 0x2DE */ u8 unk_2DE[0x34C - 0x2DE];
    /* 0x34C */ u8 weapon_id;
    /* 0x34D */ u8 unk_34D;
    /* 0x34E */ u8 hair_type;
    /* 0x34F */ u8 unk_34F[0x352 - 0x34F];
	/* 0x352 */ u8 armor_leg;
	/* 0x353 */ u8 face_type;
	/* 0x354 */ u8 armor_head;
	/* 0x355 */ u8 armor_body;
	/* 0x356 */ u8 armor_arm;
	/* 0x357 */ u8 armor_waist;
	/* 0x358 */ u8 unk_358[0x35E - 0x358];
    /* 0x35E */ WEAPON_EQP weapon;
	// controller inputs
	/* 0x364 */ SW_BUTTONS sw_now;
	/* 0x366 */ SW_BUTTONS sw_last;
	/* 0x368 */ SW_BUTTONS sw_new;
	/* 0x36A */ SW_BUTTONS sw_last_new;
	/* 0x36C */ SW_BUTTONS backup_sw_now;
	/* 0x36E */ SW_BUTTONS backup_sw_last;
	/* 0x370 */ SW_BUTTONS backup_sw_new;
	/* 0x372 */ SW_BUTTONS backup_sw_last_new;
	/* 0x374 */ SW_BUTTONS sw_released;
	/* 0x376 */ u8 unk_376[0x378 - 0x376];
	/* 0x378 */ u16 an_now;
	/* 0x37A */ u16 an_last;
	/* 0x37C */ u16 an_new;
	/* 0x37E */ u16 an_last_new;
	/* 0x380 */ u16 an_ang_left;
	/* 0x382 */ u16 an_ang_right;
	/* 0x384 */ u16 an_pow_left;
	/* 0x386 */ u16 an_pow_right;
	/* 0x388 */ u8 unk_388;
    /* 0x389 */ u8 unk_389[0x1F];
    /* 0x3A8 */ s32 unk_3A8;
    /* 0x3AC */ u8 unk_3AC[0x50C - 0x3AC];
	/* 0x50C */ MODEL_WORK* mdlw;
	/* 0x510 */ u8 unk_510[0x56E - 0x510];
    /* 0x56E */ u8 unk_56E;
    /* 0x56F */ u8 unk_56F[0x5FC - 0x56F];
    /* 0x5FC */ u32 hair_color;
    /* 0x600 */ u8 unk_600[0x4];
    /* 0x604 */ u8 unk_604;
    /* 0x605 */ u8 unk_605[0x10F];
    /* 0x714 */ u8 unk_714;
    /* 0x715 */ u8 unk_715[0x4E];
    /* 0x763 */ u8 sight_timer;
    /* 0x764 */ u8 unk_764;
    /* 0x765 */ u8 unk_765[0x828 - 0x765];
    /* 0x828 */ ITEM_SLOT item_pouch[20];
    /* 0x878 */ void* unk_878_ptr;
    /* 0x87C */ u8 unk_87C[0x46];
    /* 0x8C2 */ u8 unk_8C2;
    /* 0x8C3 */ u8 unk_8C3[0x3];
    /* 0x8C6 */ u8 ojiisan_timer;
    /* 0x8C7 */ u8 unk_8C7;
	/* 0x8C8 */ u8 unk_8C8;
    /* 0x8C9 */ u8 unk_8C9[0x8D3 - 0x8C9];
    /* 0x8D3 */ u8 voice_type;
    /* 0x8D4 */ char hunter_name[18];
    /* 0x8E6 */ u8 unk_8E6[0x8EE - 0x8E6];
    /* 0x8EE */ s16 unk_8EE;
    /* 0x8F0 */ u8 unk_8F0[0x110];
} PLAYER_WORK; // size: 0xA00

typedef struct {
    /* 0x000 */ u8 exists;
    /* 0x001 */ u8 unk_1;
    /* 0x002 */ SPECIES species;
    /* 0x003 */ u8 unk_3[0x10 - 0x3];
    /* 0x010 */ u8 is_monster;
    /* 0x011 */ u8 unk_11[0x60 - 0x11];
    /* 0x060 */ MATRIX matrix;
    /* 0x0A0 */ u8 unk_a0[0xC];
    /* 0x0AC */ f32 pos[3];
    /* 0x0B8 */ u8 unk_0B8[0x2D0]; // 0xB8 might be f32 scale?
    /* 0x388 */ u8 unk_388; // read in F_DragonEscapeCamera
    /* 0x389 */ u8 unk_389[0x736-0x389];
	/* 0x736 */ u8 current_area_id;
	/* 0x737 */ u8 unk_737[0xa10-0x737];
} MONSTER_WORK; // size: 0xa10?

typedef struct {
	/* 0x000 */ u8 unk_0[0x7];
	/* 0x007 */ u8 quest_id;
	/* 0x008 */ u8 unk_8[0x10 - 0x8];
	/* 0x010 */ u32 time_limit_ticks;
	/* 0x014 */ u32 reward_total;
	/* 0x018 */ u32 cart_penalty;
	/* 0x01C */ s16 target_item[4];
	/* 0x024 */ s16 target_item_quantity[4];
	/* 0x02C */ s16 monster_cap_target[2];
	/* 0x030 */ s16 monster_cap_quantity[2];
	/* 0x034 */ s16 monster_lives;
	/* 0x036 */ u8 unk_36[0x3C - 0x36];
	/* 0x03C */ MONSTER_WORK* killed_monster;
	/* 0x040 */ u32 hunt_type_flag;
	/* 0x044 */ u8 unk_40[0x64 - 0x44];
	/* 0x064 */ void* mib_head_ptr;
	/* 0x068 */ u8 unk_68[4];
	/* 0x06C */ void* mib_script_ptr;
	/* 0x070 */ void* mib_text_ptr;
	/* 0x074 */ void* mib_ents_ptr;
	/* 0x078 */ void* mib_mons_ptr;
	/* 0x07C */ void* mib_links_ptr;
	/* 0x080 */ void* mib_origins_ptr;
	/* 0x084 */ void* mib_msg_ptr;
	/* 0x088 */ void* mib_rewards_ptr;
	/* 0x08C */ void* mib_gathering_ptr;
	/* 0x090 */ void* mib_objects_ptr;
	/* 0x094 */ void* mib_header_ptr;
	/* 0x098 */ u8 unk_98[0xAF - 0x98];
	/* 0x0AF */ u8 quest_timer_chunks;
	/* 0x0B0 */ MONSTER_WORK* active_monster;
	/* 0x0B4 */ u8 hunter_ranks[4][2];
	/* 0x0BC */ u8 unk_BC[0x13C - 0xBC];
	/* 0x13C */ u32 break_flags;
	/* 0x140 */ u8 unk_140[4];
	/* 0x144 */ s16 target_monster[2];
	/* 0x148 */ s16 target_monster_quantity[2];
	/* 0x14C */ s16 fatalis_hp;
	/* 0x14E */ u8 mib_level;
	/* 0x14F */ u8 unk_14F[0x190 - 0x14F];
} QUEST_WORK; // size: 0x190

typedef struct {
	    /* 0x000 */ u8 top_state;
    /* 0x001 */ u8 sub_state;
    /* 0x002 */ u8 game_top_state;
    /* 0x003 */ u8 game_sub_state;
    /* 0x004 */ u16 unk_4;
    /* 0x006 */ u16 unk_6;
    /* 0x008 */ u8 unk_8;
    /* 0x009 */ u8 unk_9;
    /* 0x00A */ u16 unk_A;
    /* 0x00C */ u8 unk_C;
    /* 0x00D */ u8 unk_D;
    /* 0x00E */ u8 unk_E;
    /* 0x00F */ u8 cam_invert_y;
    /* 0x010 */ u8 BGM_flags;
    /* 0x011 */ u8 BGM;
    /* 0x012 */ u8 unk_12;
    /* 0x013 */ u8 unk_13;
    /* 0x014 */ u8 current_area_id;
    /* 0x015 */ u8 area_model;
    /* 0x016 */ u8 unk_16[0x8];
    /* 0x01E */ u16 tick_count;
    /* 0x020 */ u8 pad_0_ack;
    /* 0x021 */ u8 pad_1_ack;
    /* 0x022 */ u8 unk_22[0x3]; // 0x23 allows tasks to run when unset
    /* 0x025 */ u8 current_music;
    /* 0x026 */ s16 music_timer;
    /* 0x028 */ u8 load_monsters[4];
    /* 0x02C */ u16 selected_quest_id;
    /* 0x02E */ u8 fight_music_index;
    /* 0x02F */ u8 camp_area_id;
    /* 0x030 */ u8 unk_30[0x50];
    /* 0x080 */ u8 player_items[4];
    /* 0x084 */ u8 unk_84[0x4];
    /* 0x088 */ u32 mdl_ptrs[4];
    /* 0x089 */ u16 mdl_status[4];
    /* 0x0A0 */ u16 mdl_starts[4];
    /* 0x0A8 */ u32 sub_mdl_ptrs[4];
    /* 0x0B8 */ u16 sub_mdl_status[4];
    /* 0x0C0 */ u16 sub_mdl_starts[4];
    /* 0x0C8 */ u8 unk_C8[0x4];
    /* 0x0CC */ u16 stolen_item_id;
    /* 0x0CE */ u16 stolen_item_quantity;
    /* 0x0D0 */ u8 stolen_item_flag;
    /* 0x0D1 */ u8 my_player_number;
    /* 0x0D2 */ u8 address_id;
    /* 0x0D3 */ u8 number_of_players;
    /* 0x0D4 */ u8 hit_id;
    /* 0x0D5 */ u8 mission_state;
    /* 0x0D6 */ u8 unk_D6[0x52];
    /* 0x128 */ ITEM_SLOT quest_item_box[32];
    /* 0x1A8 */ u32 quest_item_box_taken_flags[2];
    /* 0x1B0 */ u8 unk_1B0[0x1dc - 0x1b0];
	/* 0x1DC */ u8 in_lobby;
	/* 0x1DD */ u8 unk_1DD[0x1e0 - 0x1dd];
    /* 0x1E0 */ u16 current_sound_effect;
    /* 0x1E2 */ u8 unk_1E2[0x4];
	/* 0x1E6 */ u8 unk_1E6;
    /* 0x1E7 */ u8 in_tutorial;
    /* 0x1E8 */ char user_id_1[8];
    /* 0x1F0 */ char user_id_2[8];
    /* 0x1F8 */ char user_id_3[8];
    /* 0x200 */ char user_id_4[8];
    /* 0x208 */ u8 hunter_1_present;
    /* 0x209 */ u8 hunter_2_present;
    /* 0x20A */ u8 hunter_3_present;
    /* 0x20B */ u8 hunter_4_present;
    /* 0x20C */ u8 unk_20C[0x4];
    /* 0x210 */ u8 number_bombs_placed;
    /* 0x211 */ u8 number_meats_placed;
    /* 0x212 */ u8 number_traps_placed;
    /* 0x213 */ u8 unk_213[0x5];
    /* 0x218 */ u16 fatalis_health;
    /* 0x21A */ u8 unk_21A[0x3];
    /* 0x21D */ u8 fort_damage;
    /* 0x21E */ u8 unk_21e;
    /* 0x21F */ bool demo_playing;
    /* 0x220 */ u8 unk_220[0x4];
} GAME_WORK; // size: 0x224

typedef struct {
    // total size: 0x64
    u8 unk_00;          // offset 0x0, size 0x1
    u8 unk_01;          // offset 0x1, size 0x1
    u8 current_area_id; // offset 0x2, size 0x1
    u8 unk_03;
    u8 unk_04;
    u8 unk_05;
    u8 unk_06;
    u8 unk_07;
    u16 unk_08;
    u8 unk_0A;
    u8 unk_0B;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    Vec3 origin;
    Vec3 unk_1C;
    Vec3 offset;
    u16 unk_34;
    u8 unk_36;
    u8 unk_37;
    u16 modelwork_index;
    u8 unk_3A;
    u8 unk_3B;
    u8* modelwork_pointer;
    u8 unk_40;
    u8 unk_41;
    u8 unk_42;
    u8 unk_43;
    u8 unk_44;
    u8 unk_45;
    u8 unk_46;
    u8 unk_47;
    u8* area_origins;
    u8 unk_4C;
    u8 unk_4D;
    u8 unk_4E;
    u8 unk_4F;
    u8 unk_50;
    u8 unk_51;
    u8 unk_52;
    u8 unk_53;
    u8 unk_54;
    u8 unk_55;
    u8 unk_56;
    u8 unk_57;
    u8 unk_58;
    u8 unk_59;
    u8 unk_5A;
    u8 unk_5B;
    u8 unk_5C;
    u8 unk_5D;
    u8 unk_5E;
    u8 unk_5F;
    u8 unk_60;
    u8 unk_61;
    u8 unk_62;
    u8 unk_63;
    u8 unk_64;
} STAGE_WORK;

typedef struct {
    /* 0x00 */ u8 unk_0;
    /* 0x01 */ u8 unk_1;
    /* 0x02 */ u8 unk_2;
    /* 0x03 */ u8 unk_3;
    /* 0x04 */ u8 unk_4;
    /* 0x05 */ u8 unk_5;
    /* 0x06 */ u8 unk_6;
    /* 0x07 */ u8 unk_7;
    /* 0x08 */ u8 unk_8;
    /* 0x09 */ u8 unk_9;
    /* 0x0A */ u8 unk_a;
    /* 0x0B */ u8 unk_b;
    /* 0x0B */ u8 unk_c;
    /* 0x0D */ u8 unk_d;
    /* 0x0E */ u8 unk_e;
    /* 0x0F */ u8 unk_f;
    /* 0x10 */ u8 online;
    /* 0x11 */ u8 unk_11;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ u8 unk_14;
    /* 0x15 */ u8 unk_15;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 is_stereo;
    /* 0x18 */ u8 unk_18;
    /* 0x19 */ u8 unk_19;
    /* 0x1A */ u8 game_region;
    /* 0x1B */ u8 unk_1b;
    /* 0x1C */ u8 unk_1c;
    /* 0x1D */ u8 unk_1d;
    /* 0x1E */ u8 unk_1e;
    /* 0x1F */ u8 unk_1f;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27;
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u16 unk_2a;
    /* 0x2C */ u8 unk_2c;
    /* 0x2D */ u8 unk_2d;
    /* 0x2E */ u8 filter_mode;
    /* 0x2F */ u8 view_projection;
    /* 0x30 */ u8 ope_mode;
    /* 0x31 */ u8 aspect_ratio;
    /* 0x32 */ u8 unk_32;
    /* 0x33 */ u8 unk_33;
    /* 0x34 */ u8 in_aq_session;
    /* 0x35 */ u8 busy_loading;
    /* 0x36 */ u8 bgm_volume;
    /* 0x37 */ u8 se_volume;
    /* 0x38 */ u8 unk_38;
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 unk_3a;
    /* 0x3B */ u8 unk_3b;
    /* 0x3C */ u8 mc_access;
    /* 0x3D */ u8 unk_3d;
    /* 0x3E */ u8 unk_3e;
    /* 0x3F */ u8 unk_3f;
    /* 0x40 */ s16 aq_load_timeout;
    /* 0x42 */ u8 unk_42[0x80 - 0x42];
} SYSTEM_WORK; // size: 0x80 (128)

typedef struct {
    // total size: 0x84
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    u16 unk_04;
    u8 unk_06;
    u8 unk_07;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0a;
    u8 unk_0b;
    u8 unk_0c;
    u8 unk_0d;
    u8 unk_0e;
    u8 unk_0f;
    u8 unk_10;
    u8 unk_11;
    u8 unk_12;
    u8 unk_13;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    u8 unk_18;
    u8 unk_19;
    u8 unk_1a;
    u8 unk_1b;
    u8 unk_1c;
    u8 unk_1d;
    u8 unk_1e;
    u8 unk_1f;
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
    u8 unk_23;
    u8 unk_24;
    u8 unk_25;
    u8 unk_26;
    u8 unk_27;
    u8 unk_28;
    u8 unk_29;
    u8 unk_2a;
    u8 unk_2b;
    s32 unk_2c;
    u8 unk_30;
    u8 unk_31;
    u8 unk_32;
    u8 unk_33;
    s32 unk_34;
    s32 unk_38;
    u16 unk_3c;
    u16 unk_3e;
    u8 unk_40;
    u8 unk_41;
    u8 unk_42;
    u8 unk_43;
    u8 unk_44;
    u8 unk_45;
    u8 unk_46;
    u8 unk_47;
    u8 unk_48;
    u8 unk_49;
    u8 unk_4a;
    u8 unk_4b;
    u8 unk_4c;
    u8 unk_4d;
    u8 unk_4e;
    u8 unk_4f;
    u8 unk_50;
    u8 unk_51;
    u8 unk_52;
    u8 unk_53;
    u8 unk_54;
    u8 unk_55;
    u8 unk_56;
    u8 unk_57;
    u8 unk_58;
    u8 unk_59;
    u8 unk_5a;
    u8 unk_5b;
    u8 unk_5c;
    u8 unk_5d;
    u8 unk_5e;
    u8 unk_5f;
    u8 unk_60;
    u8 unk_61;
    u8 unk_62;
    u8 unk_63;
    u8 unk_64;
    u8 unk_65;
    u8 unk_66;
    u8 unk_67;
    u8 unk_68;
    u8 unk_69;
    u8 unk_6a;
    u8 unk_6b;
    u8 unk_6c;
    u8 unk_6d;
    u8 unk_6e;
    u8 unk_6f;
    u8 unk_70;
    u8 unk_71;
    u8 unk_72;
    u8 unk_73;
    u8 unk_74;
    u8 unk_75;
    u8 unk_76;
    u8 unk_77;
    u8 unk_78;
    u8 unk_79;
    u8 unk_7a;
    u8 unk_7b;
    u8 unk_7c;
    u8 unk_7d;
    u8 unk_7e;
    u8 unk_7f;
    u8 unk_80;
    u8 unk_81;
    u8 unk_82;
    u8 unk_83;
} CARD_WORK;

typedef struct {
    /* 0x00 */ u32 attack_bonus;
    /* 0x04 */ f32 speed;
    /* 0x08 */ f32 speed_variance;
    /* 0x0C */ f32 horizontal_deviation;
    /* 0x10 */ f32 vertical_deviation;
    /* 0x14 */ f32 pellet_scale;
} GUN_GROW_UP; // size: 0x18

typedef struct {
    /* 0x00 */ u8 model;
    /* 0x01 */ u8 rarity;
    /* 0x02 */ u8 level;
    /* 0x03 */ u8 reload_delay;
    /* 0x04 */ u32 price;
    /* 0x08 */ u16 attack;
    /* 0x0A */ u8 defense;
    /* 0x0B */ u8 unk_0B;
    /* 0x0C */ char* name;
    /* 0x10 */ u32 ammo_types;
} GUN_DATA; // size: 0x14

typedef struct {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 can_use;
    /* 0x02 */ u8 rarity;
    /* 0x03 */ u8 max_stack;
    /* 0x04 */ u8 flags;
    /* 0x05 */ u8 icon_index;
    /* 0x06 */ u8 color_index;
    /* 0x07 */ u8 unk_07;
    /* 0x08 */ u16 ammo_type;
    /* 0x0A */ u16 sound_effect;
    /* 0x0C */ u16 buy_price;
    /* 0x0E */ u16 sell_sprice;
} ITEM_DATA; // size: 0x10

typedef struct {
    /* 0x00 */ s16 parent_bone;
    /* 0x02 */ s16 is_capsule;
    /* 0x04 */ s16 meat_zone;
    /* 0x06 */ s16 body_group;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ f32 radius;
    /* 0x10 */ f32 point1[3];
    /* 0x1C */ f32 point2[3];
} HITCAPSULE_DATA; // size: 0x28

typedef struct {
    /* 0x00 */ u8 model;
    /* 0x01 */ u8 rarity;
    /* 0x02 */ u8 sharp_curve;
    /* 0x03 */ u8 sharp_max;
    /* 0x04 */ u32 price;
    /* 0x08 */ u16 raw_attack;
    /* 0x0A */ u8 defense;
    /* 0x0B */ u8 fire;
    /* 0x0C */ u8 water;
    /* 0x0D */ u8 thunder;
    /* 0x0E */ u8 dragon;
    /* 0x0F */ u8 poison;
    /* 0x10 */ u8 paralysis;
    /* 0x11 */ u8 sleep;
    /* 0x12 */ u16 sort_order;
    /* 0x14 */ char* name;
} KEN_DATA; // size: 0x18

typedef struct {
    /* 0x00 */ s16 initial_tolerance;
    /* 0x02 */ s16 recover_time;
    /* 0x04 */ s16 recover_amount;
    /* 0x06 */ s16 damage_amount;
    /* 0x08 */ s16 duration;
    /* 0x0A */ s16 damage_time;
    /* 0x0C */ s16 tolerance_increase;
} POISON_EFFICACY; // Size:0x0E

#endif
