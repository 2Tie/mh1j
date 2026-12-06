#include "common.h"
#include "main/motion.h"

AAN* aan_ofs_calc0x125730(AAN_CTR*, s32);
s32 aan_ctr_get0x1257d0(AAN_CTR*, s32);

INCLUDE_ASM("asm/nonmatchings/main/motion", create_plcom_motion0x125340);

INCLUDE_ASM("asm/nonmatchings/main/motion", create_pl_motion0x125470);

INCLUDE_ASM("asm/nonmatchings/main/motion", create_em_motion0x1255c0);

AAN* aan_ofs_calc0x125730(AAN_CTR* data, s32 animidx) {
    AAN_CTR* target_ctr;
    s32 target_anim;
    s32 aan_off;
    u8* out;

    
    out = (u8*)data;
    target_ctr = data + animidx / 100; //the container pointer, top bit for secondary
    target_anim = animidx % 100;
    if (target_anim >= target_ctr->count) { //animation in result?
        return NULL;
    }
    //data head, plus offset gets to table, plus index is pointer to animpair?
    data = (AAN_CTR*)(((AAN**)data + (s32)target_ctr->aan_table / 4));
    aan_off = (s32)((AAN**)data)[target_anim];
    if (aan_off == -1) {
        return NULL;
    }

    out += aan_off;
    return (AAN*)out;
}

s32 aan_ctr_get0x1257d0(AAN_CTR* ctr, s32 which) {
    return (ctr + which)->count;
}

INCLUDE_ASM("asm/nonmatchings/main/motion", calc_ofs_velocity0x1257e0);

INCLUDE_ASM("asm/nonmatchings/main/motion", calc_velocity0x125820);

INCLUDE_ASM("asm/nonmatchings/main/motion", pl_velocity_sub0x125860);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_init0x125920);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_init_b0x125cb0);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_move0x125f10);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_check0x1263f0);

INCLUDE_ASM("asm/nonmatchings/main/motion", em_frame_check0x1264c0);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_check20x126500);

INCLUDE_ASM("asm/nonmatchings/main/motion", em_frame_check20x126550);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_check30x126560);

INCLUDE_ASM("asm/nonmatchings/main/motion", em_frame_check30x1265d0);

INCLUDE_ASM("asm/nonmatchings/main/motion", move0x1265e0);
