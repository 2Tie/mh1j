#include "common.h"

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVSetBaseAddress0x170230);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVGetValue20x170240);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVGetValueLinear0x170300);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVGetValueHermite0x170390);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVGetValueComplex0x170420);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVGetValueLinearShort0x170500);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVGetValueHermiteShort0x1705b0);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVGetValueComplexShort0x170680);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVSeekFcurveKeyLinear0x1707e0);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVSeekFcurveKeyHermite0x170940);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVSeekFcurveKeyComplex0x170aa0);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVSeekFcurveKeyLinearShort0x170c10);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVSeekFcurveKeyHermiteShort0x170da0);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVSeekFcurveKeyComplexShort0x170f30);

INCLUDE_ASM("asm/nonmatchings/lib/AcrSDK/ps2/flps2fcurve", flFCVFcurveInterpolateLinear0x1710e0);

f32 flFCVFcurveInterpolateHermite0x171160(f32 target_time, f32 key1_val, f32 key1_time, f32 key1_r_handle, f32 key2_val, f32 key2_time, f32 key2_l_handle) {
    f32 ret;
    asm("
        mfc1       $t0, %1
        qmtc2.ni   $t0, $vf3 //target time
        mfc1       $t0, %3
        qmtc2.ni   $t0, $vf4 //key1 time
        mfc1       $t0, %6
        qmtc2.ni   $t0, $vf5 //key2 time
        mfc1       $t0, %2
        qmtc2.ni   $t0, $vf6 //key1 val
        mfc1       $t0, %5
        qmtc2.ni   $t0, $vf7 //key2 val
        mfc1       $t0, %4
        qmtc2.ni   $t0, $vf8 //key1 right handle
        mfc1       $t0, %7
        qmtc2.ni   $t0, $vf2 //key2 left handle
    
        vsub.x     $vf9, $vf3, $vf4 //relative time target
        vsub.x     $vf10, $vf5, $vf4 //relative time span
        vdiv       Q, $vf0w, $vf10x //invert?
        vwaitq
        vaddq.x    $vf10, $vf0, Q  //span
        vmul.x     $vf11, $vf10, $vf10 //span squared
        vmul.x     $vf12, $vf9, $vf9 //target squared
    
        vmul.x     $vf13, $vf12, $vf10 //vf13 is t2s1
    
        vmul.x     $vf14, $vf12, $vf9
        vmul.x     $vf14, $vf14, $vf11 //vf14 is t3s2
    
        vaddw.x    $vf1, $vf0, $vf0w
        vadd.x     $vf1, $vf1, $vf1 //2
        vmul.x     $vf15, $vf1, $vf14
        vmul.x     $vf15, $vf15, $vf10 //vf15 is 2t3s3
    
        vaddw.x    $vf1, $vf1, $vf0w //3
        vmul.x     $vf16, $vf1, $vf12
        vmul.x     $vf16, $vf16, $vf11 //3t2s2
    
        vsub.x     $vf17, $vf15, $vf16
        vaddw.x    $vf17, $vf17, $vf0w //h0 is 2t3s3 - 3t2s2 + 1
    
        vmul.x     $vf17, $vf6, $vf17 //h0 * key1 val
    
        vsub.x     $vf18, $vf16, $vf15 //h1 is 3t2s2 - 2t3s3
        
        vmul.x     $vf18, $vf7, $vf18 //h1 * key2 val
        vadd.x     $vf17, $vf17, $vf18 //sum
    
        vsub.x     $vf18, $vf14, $vf13
        vsub.x     $vf18, $vf18, $vf13
        vadd.x     $vf18, $vf18, $vf9 //h2 is t3s2 - 2t2s1 + t
    
        vmul.x     $vf18, $vf8, $vf18 //h2 * key1 right handle
        vadd.x     $vf17, $vf17, $vf18 //sum
    
        vsub.x     $vf18, $vf14, $vf13 //h3 is t3s2 - t2s1
    
        vmul.x     $vf18, $vf2, $vf18 //h3 * key2 left handle
        vadd.x     $vf17, $vf17, $vf18 //sum
    
        qmfc2.ni   $t0, $vf17
        mtc1       $t0, %0 //load back into fpu
        //jr         $ra
    " : "=f"(ret) : "f"(target_time), 
    "f"(key1_val), "f"(key1_time), "f"(key1_r_handle), 
    "f"(key2_val), "f"(key2_time), "f"(key2_l_handle) );
    return ret;
}
