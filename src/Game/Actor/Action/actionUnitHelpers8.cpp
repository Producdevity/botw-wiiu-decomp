// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_02089d64() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3930, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x393c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x392b, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3938,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x392c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3934, 3.40282347e+38f);
}
BOTW_EXPORT(0x02089d64, &action_helper_02089d64);

void action_helper_0208d550(void* arg_p0, u32 arg_u1) {
    detail::writeField<u32>(arg_p0, 0x2c, arg_u1);
    if (!(static_cast<s32>(arg_u1) <= static_cast<s32>(0x0u))) {
        botw::abi::call<void>(0x0208c64cu, arg_p0, 0.0f);
        u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
        detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_2 | 0x20u));
    }
}
BOTW_EXPORT(0x0208d550, &action_helper_0208d550);

void action_helper_0208d5a4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x379c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3798,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x378b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3790, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x378c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3794, 3.40282347e+38f);
}
BOTW_EXPORT(0x0208d5a4, &action_helper_0208d5a4);

void action_helper_0208f95c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x377c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3780, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3777, static_cast<u8>(0xfeu));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3778, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3788, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3784,
                            detail::bitsToFloat(0x7f800000u));
}
BOTW_EXPORT(0x0208f95c, &action_helper_0208f95c);

void action_helper_02090644() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3624, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3620,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3613, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3618, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3614, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x361c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02090644, &action_helper_02090644);

void action_helper_020b1680() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2f24, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2f20,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2f13, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2f18, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2f14, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2f1c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020b1680, &action_helper_020b1680);

void action_helper_020b22dc() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2f10, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2f0c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2eff, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2f04, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2f00, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2f08, 3.40282347e+38f);
}
BOTW_EXPORT(0x020b22dc, &action_helper_020b22dc);

void action_helper_020b3b68() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2efc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2ef8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2eeb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2ef0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2eec, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2ef4, 3.40282347e+38f);
}
BOTW_EXPORT(0x020b3b68, &action_helper_020b3b68);

void action_helper_020b4480() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2ee8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2ee4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2ed7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2edc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2ed8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2ee0, 3.40282347e+38f);
}
BOTW_EXPORT(0x020b4480, &action_helper_020b4480);

void action_helper_020b5f48() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2e94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2e90,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2e83, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2e88, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2e84, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2e8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020b5f48, &action_helper_020b5f48);

void action_helper_020be2c8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2b28, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2b24,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2b17, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2b1c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2b18, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2b20, 3.40282347e+38f);
}
BOTW_EXPORT(0x020be2c8, &action_helper_020be2c8);

void action_helper_020bf3f8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2af4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2af0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2ae3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2ae8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2ae4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2aec, 3.40282347e+38f);
}
BOTW_EXPORT(0x020bf3f8, &action_helper_020bf3f8);

void action_helper_020c0bb4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2ad0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2acc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2abf, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2ac4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2ac0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2ac8, 3.40282347e+38f);
}
BOTW_EXPORT(0x020c0bb4, &action_helper_020c0bb4);

void action_helper_020c137c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2abc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2ab8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2aab, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2ab0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2aac, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2ab4, 3.40282347e+38f);
}
BOTW_EXPORT(0x020c137c, &action_helper_020c137c);

void action_helper_020c19d8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2aa8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2aa4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2a97, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2a9c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2a98, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2aa0, 3.40282347e+38f);
}
BOTW_EXPORT(0x020c19d8, &action_helper_020c19d8);

void action_helper_020c2610() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2a94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2a90,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2a83, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2a88, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2a84, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2a8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020c2610, &action_helper_020c2610);

void action_helper_020c3e80() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x290c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2908,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x28fb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2900, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x28fc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2904, 3.40282347e+38f);
}
BOTW_EXPORT(0x020c3e80, &action_helper_020c3e80);

void action_helper_020c5670() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2794, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2790,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2783, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2788, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2784, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x278c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020c5670, &action_helper_020c5670);

void action_helper_020c5bf4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2780, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x277c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x276f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2774, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2770, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2778, 3.40282347e+38f);
}
BOTW_EXPORT(0x020c5bf4, &action_helper_020c5bf4);

void action_helper_020c7b48() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x261c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2618,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x260b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2610, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x260c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2614, 3.40282347e+38f);
}
BOTW_EXPORT(0x020c7b48, &action_helper_020c7b48);

void action_helper_020c8950() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x25d4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x25d0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x25c3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x25c8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x25c4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x25cc, 3.40282347e+38f);
}
BOTW_EXPORT(0x020c8950, &action_helper_020c8950);

void action_helper_020cb1f0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2590, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x258c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x257f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2584, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2580, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2588, 3.40282347e+38f);
}
BOTW_EXPORT(0x020cb1f0, &action_helper_020cb1f0);

void action_helper_020cc6b8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2570, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2574, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x256b, static_cast<u8>(0xfeu));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x256c, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x257c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2578,
                            detail::bitsToFloat(0x7f800000u));
}
BOTW_EXPORT(0x020cc6b8, &action_helper_020cc6b8);

void action_helper_020cd0f4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2568, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2564,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2557, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x255c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2558, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2560, 3.40282347e+38f);
}
BOTW_EXPORT(0x020cd0f4, &action_helper_020cd0f4);

void action_helper_020cdd04() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2554, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2550,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2543, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2548, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2544, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x254c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020cdd04, &action_helper_020cdd04);

void action_helper_020ce520() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2530, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x252c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x251f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2524, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2520, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2528, 3.40282347e+38f);
}
BOTW_EXPORT(0x020ce520, &action_helper_020ce520);

void action_helper_020cefc4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x251c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2518,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x250b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2510, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x250c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2514, 3.40282347e+38f);
}
BOTW_EXPORT(0x020cefc4, &action_helper_020cefc4);

void action_helper_020cf2d0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2508, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2504,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x24f7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24fc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x24f8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2500, 3.40282347e+38f);
}
BOTW_EXPORT(0x020cf2d0, &action_helper_020cf2d0);

void action_helper_020d0684() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x24cc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x24bf, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24c4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x24c0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x24c8, 3.40282347e+38f);
}
BOTW_EXPORT(0x020d0684, &action_helper_020d0684);

void action_helper_020d0e10() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24bc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x24b8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x24ab, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24b0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x24ac, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x24b4, 3.40282347e+38f);
}
BOTW_EXPORT(0x020d0e10, &action_helper_020d0e10);

void action_helper_020d26f4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2474, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2470,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2463, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2468, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2464, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x246c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020d26f4, &action_helper_020d26f4);

void action_helper_020d3568() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2460, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x245c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x244f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2454, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2450, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2458, 3.40282347e+38f);
}
BOTW_EXPORT(0x020d3568, &action_helper_020d3568);

void action_helper_020d3f08() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x244c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2448,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x243b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2440, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x243c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2444, 3.40282347e+38f);
}
BOTW_EXPORT(0x020d3f08, &action_helper_020d3f08);

void action_helper_020e2134() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1748, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1744,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x1737, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x173c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x1738, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1740, 3.40282347e+38f);
}
BOTW_EXPORT(0x020e2134, &action_helper_020e2134);

void action_helper_020e8904() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x15c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x15c4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x15b7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x15bc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x15b8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x15c0, 3.40282347e+38f);
}
BOTW_EXPORT(0x020e8904, &action_helper_020e8904);

void action_helper_020e9e90() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x15a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x15a0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x1593, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1598, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x1594, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x159c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020e9e90, &action_helper_020e9e90);

void action_helper_020ef6cc() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x124c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1248,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x123b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1240, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x123c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1244, 3.40282347e+38f);
}
BOTW_EXPORT(0x020ef6cc, &action_helper_020ef6cc);

void action_helper_020f23b4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xf98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xf94,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xf87, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xf8c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xf88, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xf90, 3.40282347e+38f);
}
BOTW_EXPORT(0x020f23b4, &action_helper_020f23b4);

void action_helper_020f2774() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xf84, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xf80,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xf73, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xf78, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xf74, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xf7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020f2774, &action_helper_020f2774);

void action_helper_020f3588() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xf70, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xf6c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xf5f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xf64, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xf60, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xf68, 3.40282347e+38f);
}
BOTW_EXPORT(0x020f3588, &action_helper_020f3588);

void action_helper_020f864c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xc44, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xc40,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xc33, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xc38, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xc34, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xc3c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020f864c, &action_helper_020f864c);

void action_helper_020f9910() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xc30, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xc2c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xc1f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xc24, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xc20, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xc28, 3.40282347e+38f);
}
BOTW_EXPORT(0x020f9910, &action_helper_020f9910);

void action_helper_020fa70c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xc1c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xc18,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xc0b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xc10, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xc0c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xc14, 3.40282347e+38f);
}
BOTW_EXPORT(0x020fa70c, &action_helper_020fa70c);

void action_helper_020fb3f4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xbf8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xbf4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xbe7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xbec, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xbe8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xbf0, 3.40282347e+38f);
}
BOTW_EXPORT(0x020fb3f4, &action_helper_020fb3f4);

void action_helper_020fc55c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xbe4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xbe0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xbd3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xbd8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xbd4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xbdc, 3.40282347e+38f);
}
BOTW_EXPORT(0x020fc55c, &action_helper_020fc55c);

void action_helper_020fcdf8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xbd0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xbcc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xbbf, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xbc4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xbc0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xbc8, 3.40282347e+38f);
}
BOTW_EXPORT(0x020fcdf8, &action_helper_020fcdf8);

void action_helper_020fd6e8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xbbc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xbb8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xbab, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xbb0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xbac, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xbb4, 3.40282347e+38f);
}
BOTW_EXPORT(0x020fd6e8, &action_helper_020fd6e8);

void action_helper_020febf8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xb9c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xba0, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xb97, static_cast<u8>(0xfeu));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xb98, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xba8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xba4,
                            detail::bitsToFloat(0x7f800000u));
}
BOTW_EXPORT(0x020febf8, &action_helper_020febf8);

void action_helper_02100550() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xb84, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xb80,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xb73, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xb78, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xb74, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xb7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02100550, &action_helper_02100550);

void action_helper_02101508() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xb60, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xb5c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xb4f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xb54, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0xb50, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xb58, 3.40282347e+38f);
}
BOTW_EXPORT(0x02101508, &action_helper_02101508);

void action_helper_02106d04() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x984, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x980,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x973, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x978, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x974, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x97c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02106d04, &action_helper_02106d04);

void action_helper_02107d9c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x940, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x93c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x92f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x934, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x930, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x938, 3.40282347e+38f);
}
BOTW_EXPORT(0x02107d9c, &action_helper_02107d9c);

void action_helper_021090f8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x92c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x928,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x91b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x920, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x91c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x924, 3.40282347e+38f);
}
BOTW_EXPORT(0x021090f8, &action_helper_021090f8);

void action_helper_0210d48c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x8f4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x8f0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x8e3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x8e8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x8e4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x8ec, 3.40282347e+38f);
}
BOTW_EXPORT(0x0210d48c, &action_helper_0210d48c);

void action_helper_0210db38() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x8e0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x8dc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x8cf, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x8d4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x8d0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x8d8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0210db38, &action_helper_0210db38);

void action_helper_02110180() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x898, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x894,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x887, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x88c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x888, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x890, 3.40282347e+38f);
}
BOTW_EXPORT(0x02110180, &action_helper_02110180);

void action_helper_021132b0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x840, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x83c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x82f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x834, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x830, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x838, 3.40282347e+38f);
}
BOTW_EXPORT(0x021132b0, &action_helper_021132b0);

void action_helper_02118f7c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x490, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x48c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x47f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x484, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x480, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x488, 3.40282347e+38f);
}
BOTW_EXPORT(0x02118f7c, &action_helper_02118f7c);

void action_helper_0211c320() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x440, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x43c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x42f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x434, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x430, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x438, 3.40282347e+38f);
}
BOTW_EXPORT(0x0211c320, &action_helper_0211c320);

void action_helper_0211db94() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2a8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2a4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x297, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x29c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x298, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2a0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0211db94, &action_helper_0211db94);

void action_helper_0212780c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x58c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x590,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x59d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x598, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x59c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x594, 3.40282347e+38f);
}
BOTW_EXPORT(0x0212780c, &action_helper_0212780c);

void action_helper_0212f2e4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xb5c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xb50, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0xb61, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xb54,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0xb60, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xb58, 3.40282347e+38f);
}
BOTW_EXPORT(0x0212f2e4, &action_helper_0212f2e4);

void action_helper_021305d8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xcd8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xcdc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0xce9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xce4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0xce8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xce0, 3.40282347e+38f);
}
BOTW_EXPORT(0x021305d8, &action_helper_021305d8);

void action_helper_02133e88(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    u32 mval_7 = 0u;
    if (val_2 == 0x0u) {
        mval_7 = val_1;
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
        u32 mval_6 = 0u;
        if (val_3 == 0x0u) {
            mval_6 = val_1;
        } else {
            botw::abi::call<void>(0x034c1264u, val_3, val_2);
            u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
            mval_6 = val_5;
        }
        mval_7 = mval_6;
    }
    botw::abi::call<void>(0x02c1a484u, mval_7);
}
BOTW_EXPORT(0x02133e88, &action_helper_02133e88);

void action_helper_0213555c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1144, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1138, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1149, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x113c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1148, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1140, 3.40282347e+38f);
}
BOTW_EXPORT(0x0213555c, &action_helper_0213555c);

void action_helper_021369b0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x117c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1180,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x118d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1188, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x118c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1184, 3.40282347e+38f);
}
BOTW_EXPORT(0x021369b0, &action_helper_021369b0);

void action_helper_02138214() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x11b0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x11b4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x11c1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x11bc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x11c0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x11b8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02138214, &action_helper_02138214);

void action_helper_0213f180() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x15dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x15e0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x15ed, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x15e8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x15ec, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x15e4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0213f180, &action_helper_0213f180);

void action_helper_021405e4(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0213efc0u, arg_u0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1002b820u);
    botw::abi::call<void>(0x030e9b44u, arg_u0, (arg_u0 + 0x58u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x021405e4, &action_helper_021405e4);

void action_helper_021438e4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1784, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1788,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1795, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1790, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1794, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x178c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021438e4, &action_helper_021438e4);

void action_helper_02145784() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1a48, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1a4c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1a59, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1a54, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1a58, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1a50, 3.40282347e+38f);
}
BOTW_EXPORT(0x02145784, &action_helper_02145784);

void action_helper_021475f8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1fbc, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1fb0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1fc1, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1fb4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1fc0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1fb8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021475f8, &action_helper_021475f8);

void action_helper_02148704() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1fd0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1fc4, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1fd5, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1fc8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1fd4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1fcc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02148704, &action_helper_02148704);

void action_helper_0214aaf4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2154, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2158,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x2165, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2160, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x2164, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x215c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214aaf4, &action_helper_0214aaf4);

void action_helper_0214b4d0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2198, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x219c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x21a9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x21a4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x21a8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x21a0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214b4d0, &action_helper_0214b4d0);

void action_helper_0214ca50() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2320, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2324,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x2331, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x232c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x2330, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2328, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214ca50, &action_helper_0214ca50);

void action_helper_0214d594() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2334, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2338,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x2345, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2340, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x2344, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x233c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214d594, &action_helper_0214d594);

void action_helper_0214f178() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2378, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x237c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x2389, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2384, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x2388, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2380, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214f178, &action_helper_0214f178);

void action_helper_021519fc() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x25bc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x25c0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x25cd, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x25c8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x25cc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x25c4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021519fc, &action_helper_021519fc);

void action_helper_0215230c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x25e0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x25e4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x25f1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x25ec, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x25f0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x25e8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0215230c, &action_helper_0215230c);

void action_helper_02157578() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2b74, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2b78,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x2b85, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2b80, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x2b84, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2b7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02157578, &action_helper_02157578);

void action_helper_0215fad0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x3168, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x316c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x3179, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x3174, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x3178, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3170, 3.40282347e+38f);
}
BOTW_EXPORT(0x0215fad0, &action_helper_0215fad0);

void action_helper_0215fecc() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x317c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3180,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x318d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x3188, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x318c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3184, 3.40282347e+38f);
}
BOTW_EXPORT(0x0215fecc, &action_helper_0215fecc);

void action_helper_02160318() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x3190, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3194,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x31a1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x319c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x31a0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3198, 3.40282347e+38f);
}
BOTW_EXPORT(0x02160318, &action_helper_02160318);

void action_helper_02160880() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x31a8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x31b5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31b0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x31b4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x31ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x02160880, &action_helper_02160880);

void action_helper_02161e44(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02161e44, &action_helper_02161e44);

void action_helper_021649a4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x38a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x38a4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x38b1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x38ac, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x38b0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x38a8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021649a4, &action_helper_021649a4);

void action_helper_021708c8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x4da4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x4da8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x4db5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x4db0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x4db4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x4dac, 3.40282347e+38f);
}
BOTW_EXPORT(0x021708c8, &action_helper_021708c8);

void action_helper_02171cf0(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x02175efcu, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02171cf0, &action_helper_02171cf0);

void action_helper_02171dc8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5058, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x505c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x5069, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5064, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x5068, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5060, 3.40282347e+38f);
}
BOTW_EXPORT(0x02171dc8, &action_helper_02171dc8);

void action_helper_02173f14(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x02175efcu, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02173f14, &action_helper_02173f14);

void action_helper_02174048(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x02175efcu, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02174048, &action_helper_02174048);

void action_helper_0217547c(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x02175efcu, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0217547c, &action_helper_0217547c);

void action_helper_0217a334(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x02175efcu, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0217a334, &action_helper_0217a334);

void action_helper_0217b8a0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x57ac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x57b0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x57bd, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x57b8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x57bc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x57b4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0217b8a0, &action_helper_0217b8a0);

void action_helper_021810e4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5c10, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5c14,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x5c21, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5c1c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x5c20, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5c18, 3.40282347e+38f);
}
BOTW_EXPORT(0x021810e4, &action_helper_021810e4);

void action_helper_021823c0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5d74, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5d78,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x5d85, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5d80, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x5d84, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5d7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021823c0, &action_helper_021823c0);

void action_helper_02182c7c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5d88, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5d8c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x5d99, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5d94, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x5d98, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5d90, 3.40282347e+38f);
}
BOTW_EXPORT(0x02182c7c, &action_helper_02182c7c);

void action_helper_02188db4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x60ac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x60b0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x60bd, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x60b8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x60bc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x60b4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02188db4, &action_helper_02188db4);

void action_helper_0218a454() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6220, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6224,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x6231, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x622c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x6230, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6228, 3.40282347e+38f);
}
BOTW_EXPORT(0x0218a454, &action_helper_0218a454);

void action_helper_0218b874() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6234, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6238,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x6245, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6240, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x6244, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x623c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0218b874, &action_helper_0218b874);

void action_helper_02195968() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6fb4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6fb8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x6fc5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6fc0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x6fc4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6fbc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02195968, &action_helper_02195968);

void action_helper_02196dd4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6fc8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6fcc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x6fd9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6fd4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x6fd8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6fd0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02196dd4, &action_helper_02196dd4);

void action_helper_0219a2e8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x751c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7520,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x752d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x7528, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x752c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7524, 3.40282347e+38f);
}
BOTW_EXPORT(0x0219a2e8, &action_helper_0219a2e8);

void action_helper_021cb9e4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6580, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x658c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x657b, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6588,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x657c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6584, 3.40282347e+38f);
}
BOTW_EXPORT(0x021cb9e4, &action_helper_021cb9e4);

void action_helper_021cd3ec() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6554, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6550,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x6543, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6548, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x6544, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x654c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021cd3ec, &action_helper_021cd3ec);

void action_helper_021ce79c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x63e0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x63dc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x63cf, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x63d4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x63d0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x63d8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ce79c, &action_helper_021ce79c);

void action_helper_021d4008() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f58, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f54,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5f47, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f4c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5f48, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f50, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d4008, &action_helper_021d4008);

void action_helper_021d4648() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f44, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f40,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5f33, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f38, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5f34, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f3c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d4648, &action_helper_021d4648);

void action_helper_021d4e78() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f30, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f2c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5f1f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f24, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5f20, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f28, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d4e78, &action_helper_021d4e78);

void action_helper_021d602c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5ef8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ef4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5ee7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5eec, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5ee8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ef0, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d602c, &action_helper_021d602c);

void action_helper_021d6894() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5ed4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ed0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5ec3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5ec8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5ec4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ecc, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d6894, &action_helper_021d6894);

void action_helper_021d71fc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5ec0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ebc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5eaf, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5eb4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5eb0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5eb8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d71fc, &action_helper_021d71fc);

void action_helper_021d7510() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5eac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ea8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5e9b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5ea0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5e9c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ea4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d7510, &action_helper_021d7510);

void action_helper_021d7aa8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5e98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5e94,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5e87, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5e8c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5e88, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5e90, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d7aa8, &action_helper_021d7aa8);

void action_helper_021d7d9c(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x021d81a8u, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x021d7d9c, &action_helper_021d7d9c);

void action_helper_021d87e8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5e74, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5e70,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5e63, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5e68, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5e64, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5e6c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d87e8, &action_helper_021d87e8);

void action_helper_021d8e80() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5e60, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5e5c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5e4f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5e54, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5e50, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5e58, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d8e80, &action_helper_021d8e80);

void action_helper_021dbc54() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5c94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5c90,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5c83, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5c88, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5c84, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5c8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021dbc54, &action_helper_021dbc54);

void action_helper_021dd398() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5aec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ae8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5adb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5ae0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5adc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ae4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021dd398, &action_helper_021dd398);

void action_helper_021ddc2c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x598c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5988,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x597b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5980, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x597c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5984, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ddc2c, &action_helper_021ddc2c);

void action_helper_021de248() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5978, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5974,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5967, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x596c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5968, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5970, 3.40282347e+38f);
}
BOTW_EXPORT(0x021de248, &action_helper_021de248);

void action_helper_021df774() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x57f8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x57f4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x57e7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x57ec, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x57e8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x57f0, 3.40282347e+38f);
}
BOTW_EXPORT(0x021df774, &action_helper_021df774);

void action_helper_021df99c(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x1cu), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x021df99c, &action_helper_021df99c);

void action_helper_021e0308(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x1cu), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x021e0308, &action_helper_021e0308);

void action_helper_021e3070() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54f4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54f0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x54e3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54e8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x54e4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54ec, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e3070, &action_helper_021e3070);

void action_helper_021e4af0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x549c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x548f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5494, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5490, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5498, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e4af0, &action_helper_021e4af0);

void action_helper_021e4d18(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x1cu), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x021e4d18, &action_helper_021e4d18);

void action_helper_021e508c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x548c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5488,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x547b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5480, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x547c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5484, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e508c, &action_helper_021e508c);

void action_helper_021e5408() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5478, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5474,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5467, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x546c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5468, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5470, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e5408, &action_helper_021e5408);

void action_helper_021e60ec() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5444, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5440,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5433, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5438, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5434, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x543c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e60ec, &action_helper_021e60ec);

void action_helper_021e81e0(void* arg_p0) {
    botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x28));
    u32 res_1 = botw::abi::call<u32>(0x0379253cu, detail::addOffset(arg_p0, 0x28), 0.0f);
    if (!(res_1 == 0x0u)) {
        u8 flag_2 = detail::readField<u8>(arg_p0, 0xb);
        detail::writeField<u8>(arg_p0, 0xb, static_cast<u8>((static_cast<u32>(flag_2) | 0x4u)));
    }
}
BOTW_EXPORT(0x021e81e0, &action_helper_021e81e0);

void action_helper_021ea12c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5300, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x52fc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x52ef, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52f4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x52f0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x52f8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ea12c, &action_helper_021ea12c);

void action_helper_021ea844() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52ec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x52e8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x52db, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52e0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x52dc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x52e4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ea844, &action_helper_021ea844);

void action_helper_021eab30() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52d8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x52d4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x52c7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52cc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x52c8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x52d0, 3.40282347e+38f);
}
BOTW_EXPORT(0x021eab30, &action_helper_021eab30);

void action_helper_021eadec(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x021eadec, &action_helper_021eadec);

void action_helper_021eb2b0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52c4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x52c0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x52b3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52b8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x52b4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x52bc, 3.40282347e+38f);
}
BOTW_EXPORT(0x021eb2b0, &action_helper_021eb2b0);

void action_helper_021ec5dc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5278, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5274,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5267, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x526c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5268, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5270, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ec5dc, &action_helper_021ec5dc);

void action_helper_021ed4b8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x50f0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x50ec,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x50df, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x50e4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x50e0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x50e8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ed4b8, &action_helper_021ed4b8);

void action_helper_021edc60() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x50cc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x50c8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x50bb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x50c0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x50bc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x50c4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021edc60, &action_helper_021edc60);

void action_helper_021ee754() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5080, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x507c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x506f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5074, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5070, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5078, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ee754, &action_helper_021ee754);

void action_helper_021f3d14() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4994, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4990,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4983, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4988, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4984, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x498c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021f3d14, &action_helper_021f3d14);

void action_helper_021f5238(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x1cu), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x021f5238, &action_helper_021f5238);

void action_helper_021f8294() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4744, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4740,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4733, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4738, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4734, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x473c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021f8294, &action_helper_021f8294);

void action_helper_021fa3a0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x45ac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x45a8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x459b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x45a0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x459c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x45a4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021fa3a0, &action_helper_021fa3a0);

void action_helper_021fbe04() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4568, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4564,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4557, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x455c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4558, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4560, 3.40282347e+38f);
}
BOTW_EXPORT(0x021fbe04, &action_helper_021fbe04);

void action_helper_021fc184() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4554, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4550,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4543, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4548, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4544, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x454c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021fc184, &action_helper_021fc184);

void action_helper_021fc564() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4540, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x453c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x452f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4534, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4530, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4538, 3.40282347e+38f);
}
BOTW_EXPORT(0x021fc564, &action_helper_021fc564);

void action_helper_021fc844() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x452c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4528,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x451b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4520, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x451c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4524, 3.40282347e+38f);
}
BOTW_EXPORT(0x021fc844, &action_helper_021fc844);

void action_helper_021ff1e8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x40e8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x40e4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x40d7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x40dc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x40d8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x40e0, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ff1e8, &action_helper_021ff1e8);

void action_helper_02200f94() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3e24, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3e20,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3e13, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3e18, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3e14, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3e1c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02200f94, &action_helper_02200f94);

void action_helper_02203170() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c80, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3c7c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3c6f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c74, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3c70, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3c78, 3.40282347e+38f);
}
BOTW_EXPORT(0x02203170, &action_helper_02203170);

void action_helper_022043d8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c4c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3c48,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3c3b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c40, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3c3c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3c44, 3.40282347e+38f);
}
BOTW_EXPORT(0x022043d8, &action_helper_022043d8);

void action_helper_02205b48() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c14, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3c10,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3c03, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c08, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3c04, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3c0c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02205b48, &action_helper_02205b48);

void action_helper_022062e8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3bf0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3bec,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3bdf, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3be4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3be0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3be8, 3.40282347e+38f);
}
BOTW_EXPORT(0x022062e8, &action_helper_022062e8);

void action_helper_02206ad0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3bdc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3bd8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3bcb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3bd0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3bcc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3bd4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02206ad0, &action_helper_02206ad0);

void action_helper_022084cc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3a48, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3a44,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3a37, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3a3c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3a38, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3a40, 3.40282347e+38f);
}
BOTW_EXPORT(0x022084cc, &action_helper_022084cc);

void action_helper_0220daf8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3578, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3574,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3567, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x356c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3568, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3570, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220daf8, &action_helper_0220daf8);

void action_helper_0220df94() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3564, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3560,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3553, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3558, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3554, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x355c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220df94, &action_helper_0220df94);

void action_helper_02210774() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x336c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3368,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x335b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3360, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x335c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3364, 3.40282347e+38f);
}
BOTW_EXPORT(0x02210774, &action_helper_02210774);

void action_helper_02211e3c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3328, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3324,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3317, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x331c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3318, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3320, 3.40282347e+38f);
}
BOTW_EXPORT(0x02211e3c, &action_helper_02211e3c);

void action_helper_0221308c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x31a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x31a0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3193, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3198, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3194, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x319c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221308c, &action_helper_0221308c);

void action_helper_02214a24() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2f34, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2f30,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2f23, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2f28, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2f24, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2f2c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02214a24, &action_helper_02214a24);

void action_helper_02215034() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2f20, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2f1c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2f0f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2f14, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2f10, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2f18, 3.40282347e+38f);
}
BOTW_EXPORT(0x02215034, &action_helper_02215034);

void action_helper_02215fc8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e94,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2e87, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e8c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2e88, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e90, 3.40282347e+38f);
}
BOTW_EXPORT(0x02215fc8, &action_helper_02215fc8);

void action_helper_022164d0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e70, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e6c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2e5f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e64, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2e60, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e68, 3.40282347e+38f);
}
BOTW_EXPORT(0x022164d0, &action_helper_022164d0);

void action_helper_02216a88() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e5c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e58,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2e4b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e50, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2e4c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e54, 3.40282347e+38f);
}
BOTW_EXPORT(0x02216a88, &action_helper_02216a88);

void action_helper_02217e84() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e28, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e24,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2e17, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e1c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2e18, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e20, 3.40282347e+38f);
}
BOTW_EXPORT(0x02217e84, &action_helper_02217e84);

void action_helper_02219280() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c90,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2c83, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c88, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2c84, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02219280, &action_helper_02219280);

void action_helper_0221995c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c5c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c58,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2c4b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c50, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2c4c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c54, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221995c, &action_helper_0221995c);

void action_helper_0221b610(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x1cu), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0221b610, &action_helper_0221b610);

void action_helper_0221c934() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x28c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x28c4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x28b7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x28bc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x28b8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x28c0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221c934, &action_helper_0221c934);

void action_helper_0221ed04() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x25c4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x25c0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x25b3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x25b8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x25b4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x25bc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221ed04, &action_helper_0221ed04);

void action_helper_0221fbec() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2460, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x245c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x244f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2454, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2450, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2458, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221fbec, &action_helper_0221fbec);

void action_helper_022200f4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x244c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2448,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x243b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2440, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x243c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2444, 3.40282347e+38f);
}
BOTW_EXPORT(0x022200f4, &action_helper_022200f4);

void action_helper_022206e8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2438, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2434,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2427, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x242c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2428, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2430, 3.40282347e+38f);
}
BOTW_EXPORT(0x022206e8, &action_helper_022206e8);

void action_helper_022211a4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2424, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2420,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2413, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2418, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2414, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x241c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022211a4, &action_helper_022211a4);

void action_helper_02221fac() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2410, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x240c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x23ff, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2404, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x2400, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2408, 3.40282347e+38f);
}
BOTW_EXPORT(0x02221fac, &action_helper_02221fac);

void action_helper_022234a8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23d8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x23d4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x23c7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23cc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x23c8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x23d0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022234a8, &action_helper_022234a8);

void action_helper_02223b58() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23b4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x23b0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x23a3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23a8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x23a4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x23ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x02223b58, &action_helper_02223b58);

void action_helper_02226b4c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1f14, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1f10,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1f03, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1f08, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1f04, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1f0c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02226b4c, &action_helper_02226b4c);

void action_helper_02228db0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1e9c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1e98,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1e8b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1e90, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1e8c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1e94, 3.40282347e+38f);
}
BOTW_EXPORT(0x02228db0, &action_helper_02228db0);

void action_helper_0222a444() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1be8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1be4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1bd7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1bdc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1bd8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1be0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0222a444, &action_helper_0222a444);

void action_helper_0222b264() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1bc4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1bc0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1bb3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1bb8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1bb4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1bbc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0222b264, &action_helper_0222b264);

void action_helper_0222e3d4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b90, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1b8c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1b7f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b84, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1b80, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1b88, 3.40282347e+38f);
}
BOTW_EXPORT(0x0222e3d4, &action_helper_0222e3d4);

void action_helper_02231430() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b3c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1b38,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1b2b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b30, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1b2c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1b34, 3.40282347e+38f);
}
BOTW_EXPORT(0x02231430, &action_helper_02231430);

void action_helper_0223cda8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x15a8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x15a4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1597, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x159c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1598, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x15a0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0223cda8, &action_helper_0223cda8);

void action_helper_0223ec50() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1550, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x154c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x153f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1544, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1540, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1548, 3.40282347e+38f);
}
BOTW_EXPORT(0x0223ec50, &action_helper_0223ec50);

void action_helper_022494e8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0xb2c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0xb28,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0xb1b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0xb20, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0xb1c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0xb24, 3.40282347e+38f);
}
BOTW_EXPORT(0x022494e8, &action_helper_022494e8);

void action_helper_0224c140(void* arg_p0, f32 arg_f0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x02b73c60u, res_2, (res_2 + 0x40u), arg_f0);
    }
}
BOTW_EXPORT(0x0224c140, &action_helper_0224c140);

void action_helper_02252ccc(void* arg_p0, u32 arg_u1) {
    u32 res_1 = botw::abi::call<u32>(0x02b786a8u, arg_u1);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b782f4u, val_2, arg_u1, res_1, 0x0u, 0x0u);
}
BOTW_EXPORT(0x02252ccc, &action_helper_02252ccc);

void action_helper_02253800(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02253800, &action_helper_02253800);

void action_helper_02254908() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3f8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3fc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x409, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x404, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x408, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x400, 3.40282347e+38f);
}
BOTW_EXPORT(0x02254908, &action_helper_02254908);

void action_helper_02256188() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x40c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x410,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x41d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x418, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x41c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x414, 3.40282347e+38f);
}
BOTW_EXPORT(0x02256188, &action_helper_02256188);

void action_helper_022594e8(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x020f4538u, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x022594e8, &action_helper_022594e8);

void action_helper_0225954c(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x020f464cu, arg_u0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10063cb4u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x78u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x0225954c, &action_helper_0225954c);

void action_helper_0225ceb4(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd4);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    botw::abi::call<void>(0x0294d048u, val_2, val_3, 0xcu, arg_u1, 0x0u, 0x1u, 0x1u, 0x0u, 1.0f,
                          1.0f);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
}
BOTW_EXPORT(0x0225ceb4, &action_helper_0225ceb4);

void action_helper_0225cf78() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xa98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xa9c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0xaa9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xaa4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0xaa8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xaa0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0225cf78, &action_helper_0225cf78);

void action_helper_0225dc70() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xabc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xac0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0xacd, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xac8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0xacc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xac4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0225dc70, &action_helper_0225dc70);
} // namespace uking::action
