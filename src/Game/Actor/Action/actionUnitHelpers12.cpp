// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_02235ce0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x199c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x19a4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x19a8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x19a0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02235ce0, &action_helper_02235ce0);

void action_helper_0223d340() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1588, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1590,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1594, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x158c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0223d340, &action_helper_0223d340);

u32 action_helper_0223d524(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x38, 0x1c, detail::addOffset(arg_p0, 0x34));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x34);
    return val_1;
}
BOTW_EXPORT(0x0223d524, &action_helper_0223d524);

void action_helper_0223e7dc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1554, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x155c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1560, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1558, 3.40282347e+38f);
}
BOTW_EXPORT(0x0223e7dc, &action_helper_0223e7dc);

void action_helper_0224e658() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6d8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6e0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6e4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6dc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0224e658, &action_helper_0224e658);

void action_helper_0224eae4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6c8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6d0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6d4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6cc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0224eae4, &action_helper_0224eae4);

void action_helper_022524d4() {
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x20,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x24, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x18, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022524d4, &action_helper_022524d4);

void action_helper_02252818() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x0, detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02252818, &action_helper_02252818);

void action_helper_022572f8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x450, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x448,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x444, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x44c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022572f8, &action_helper_022572f8);

void action_helper_022576ac() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x474, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x46c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x468, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x470, 3.40282347e+38f);
}
BOTW_EXPORT(0x022576ac, &action_helper_022576ac);

void action_helper_02257e74() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x484, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x47c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x478, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x480, 3.40282347e+38f);
}
BOTW_EXPORT(0x02257e74, &action_helper_02257e74);

void action_helper_02258f14() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x734, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x72c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x728, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x730, 3.40282347e+38f);
}
BOTW_EXPORT(0x02258f14, &action_helper_02258f14);

void action_helper_0225e874() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xadc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xad4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xad0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xad8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0225e874, &action_helper_0225e874);

void action_helper_0225ec5c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xaec, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xae4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xae0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xae8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0225ec5c, &action_helper_0225ec5c);

void action_helper_0225fe28() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xb24, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xb1c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xb18, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xb20, 3.40282347e+38f);
}
BOTW_EXPORT(0x0225fe28, &action_helper_0225fe28);

void action_helper_02265dec() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1348, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1340,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x133c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1344, 3.40282347e+38f);
}
BOTW_EXPORT(0x02265dec, &action_helper_02265dec);

void action_helper_022666a8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1358, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1350,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x134c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1354, 3.40282347e+38f);
}
BOTW_EXPORT(0x022666a8, &action_helper_022666a8);

void action_helper_0226aa30() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x13c4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x13bc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x13b8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x13c0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0226aa30, &action_helper_0226aa30);

void action_helper_0226df74() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x16cc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x16c4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x16c0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x16c8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0226df74, &action_helper_0226df74);

void action_helper_0226e758() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x16dc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x16d4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x16d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x16d8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0226e758, &action_helper_0226e758);

void action_helper_022707f4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1860, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1858,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1854, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x185c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022707f4, &action_helper_022707f4);

void action_helper_022713b8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x19c0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x19b8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x19b4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x19bc, 3.40282347e+38f);
}
BOTW_EXPORT(0x022713b8, &action_helper_022713b8);

void action_helper_022718bc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x19d0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x19c8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x19c4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x19cc, 3.40282347e+38f);
}
BOTW_EXPORT(0x022718bc, &action_helper_022718bc);

void action_helper_02271d84() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x19e0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x19d8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x19d4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x19dc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02271d84, &action_helper_02271d84);

void action_helper_02274550() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1cb4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1cac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1ca8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1cb0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02274550, &action_helper_02274550);

void action_helper_02279d80() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x236c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2364,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2360, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2368, 3.40282347e+38f);
}
BOTW_EXPORT(0x02279d80, &action_helper_02279d80);

void action_helper_0227aaac() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2500, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x24f8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x24f4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x24fc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0227aaac, &action_helper_0227aaac);

void action_helper_02280f34() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2894, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x288c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2888, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2890, 3.40282347e+38f);
}
BOTW_EXPORT(0x02280f34, &action_helper_02280f34);

void action_helper_022817ac() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28a4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x289c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2898, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28a0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022817ac, &action_helper_022817ac);

void action_helper_022842e8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28c8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28c0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28bc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28c4, 3.40282347e+38f);
}
BOTW_EXPORT(0x022842e8, &action_helper_022842e8);

void action_helper_02285dac() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28ec, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28e4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28e0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28e8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02285dac, &action_helper_02285dac);

void action_helper_022954c4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2918, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2910,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x290c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2914, 3.40282347e+38f);
}
BOTW_EXPORT(0x022954c4, &action_helper_022954c4);

void action_helper_02296e4c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2978, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2970,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x296c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2974, 3.40282347e+38f);
}
BOTW_EXPORT(0x02296e4c, &action_helper_02296e4c);

void action_helper_0229842c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29c4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x29bc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29b8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x29c0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229842c, &action_helper_0229842c);

void action_helper_02298c60() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29d4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x29cc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x29d0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02298c60, &action_helper_02298c60);

void action_helper_02299b48() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29f8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x29f0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29ec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x29f4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02299b48, &action_helper_02299b48);

void action_helper_0229aed8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2a1c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2a14,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2a10, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2a18, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229aed8, &action_helper_0229aed8);

void action_helper_0229c294() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2b7c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2b74,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2b70, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2b78, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229c294, &action_helper_0229c294);

void action_helper_0229c800() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2b8c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2b84,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2b80, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2b88, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229c800, &action_helper_0229c800);

void action_helper_0229dcac() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2bb0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2ba8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2ba4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2bac, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229dcac, &action_helper_0229dcac);

void action_helper_0229edb4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2be8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2be0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2bdc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2be4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229edb4, &action_helper_0229edb4);

void action_helper_0229f99c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2bf8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2bf0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2bec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2bf4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229f99c, &action_helper_0229f99c);

void action_helper_022a19f0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c7c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c74,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c70, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c78, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a19f0, &action_helper_022a19f0);

void action_helper_022ab88c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3688, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3680,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x367c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3684, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ab88c, &action_helper_022ab88c);

void action_helper_022ac0d0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3698, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3690,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x368c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3694, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ac0d0, &action_helper_022ac0d0);

void action_helper_022acae8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x36a8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x36a0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x369c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x36a4, 3.40282347e+38f);
}
BOTW_EXPORT(0x022acae8, &action_helper_022acae8);

void action_helper_022ad988() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3818, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3810,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x380c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3814, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ad988, &action_helper_022ad988);

void action_helper_022c2e70() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c08, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c00,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3bfc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c04, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c2e70, &action_helper_022c2e70);

void action_helper_022c5b94() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c68, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c60,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c5c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c64, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c5b94, &action_helper_022c5b94);

void action_helper_022c8178() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3cb4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3cac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3ca8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3cb0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c8178, &action_helper_022c8178);

void action_helper_022c8510() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3cc4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3cbc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3cb8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3cc0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c8510, &action_helper_022c8510);

void action_helper_022ce490() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43e8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x43e0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x43e4, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ce490, &action_helper_022ce490);

void action_helper_022e0acc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x51fc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x51f4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x51f0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x51f8, 3.40282347e+38f);
}
BOTW_EXPORT(0x022e0acc, &action_helper_022e0acc);

void action_helper_022e0d8c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x520c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5204,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5200, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5208, 3.40282347e+38f);
}
BOTW_EXPORT(0x022e0d8c, &action_helper_022e0d8c);

void action_helper_022e69a0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 gval_2 = detail::readGlobal<u32>(0x10463098u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_2);
    botw::abi::call<void>(0x02c19c50u, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
}
BOTW_EXPORT(0x022e69a0, &action_helper_022e69a0);

void action_helper_022e9044() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5668, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5660,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x565c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5664, 3.40282347e+38f);
}
BOTW_EXPORT(0x022e9044, &action_helper_022e9044);

void action_helper_022e95bc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5678, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5670,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x566c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5674, 3.40282347e+38f);
}
BOTW_EXPORT(0x022e95bc, &action_helper_022e95bc);

void action_helper_022eca7c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x56d8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x56d0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x56cc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x56d4, 3.40282347e+38f);
}
BOTW_EXPORT(0x022eca7c, &action_helper_022eca7c);

void action_helper_022f2c94() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5a08, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5a00,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x59fc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5a04, 3.40282347e+38f);
}
BOTW_EXPORT(0x022f2c94, &action_helper_022f2c94);

void action_helper_022f86f8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6120, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6118,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6114, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x611c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022f86f8, &action_helper_022f86f8);

void action_helper_022fad74() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6144, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x613c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6138, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6140, 3.40282347e+38f);
}
BOTW_EXPORT(0x022fad74, &action_helper_022fad74);

u32 action_helper_022faf20(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x1c, 0x1c, detail::addOffset(arg_p0, 0x18));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    return val_1;
}
BOTW_EXPORT(0x022faf20, &action_helper_022faf20);

u32 action_helper_022fb334(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x1c, 0x1c, detail::addOffset(arg_p0, 0x18));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    return val_1;
}
BOTW_EXPORT(0x022fb334, &action_helper_022fb334);

void action_helper_022fb6dc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6168, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6160,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x615c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6164, 3.40282347e+38f);
}
BOTW_EXPORT(0x022fb6dc, &action_helper_022fb6dc);

u32 action_helper_022fba68(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x30, 0x1c, detail::addOffset(arg_p0, 0x2c));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x2c);
    return val_1;
}
BOTW_EXPORT(0x022fba68, &action_helper_022fba68);

void action_helper_022fc2f8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6178, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6170,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x616c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6174, 3.40282347e+38f);
}
BOTW_EXPORT(0x022fc2f8, &action_helper_022fc2f8);

u32 action_helper_022fc5ac(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x1c, 0x1c, detail::addOffset(arg_p0, 0x18));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    return val_1;
}
BOTW_EXPORT(0x022fc5ac, &action_helper_022fc5ac);

void action_helper_022fd7b4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x61a8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x61a0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x619c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x61a4, 3.40282347e+38f);
}
BOTW_EXPORT(0x022fd7b4, &action_helper_022fd7b4);

void action_helper_022ff4d8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x61f0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x61e8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x61e4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x61ec, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ff4d8, &action_helper_022ff4d8);

void action_helper_022ff798() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6200, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x61f8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x61f4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x61fc, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ff798, &action_helper_022ff798);

void action_helper_023004dc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6234, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x622c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6228, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6230, 3.40282347e+38f);
}
BOTW_EXPORT(0x023004dc, &action_helper_023004dc);

void action_helper_02300d94() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6254, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x624c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6248, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6250, 3.40282347e+38f);
}
BOTW_EXPORT(0x02300d94, &action_helper_02300d94);

void action_helper_02301258() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6264, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x625c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6258, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6260, 3.40282347e+38f);
}
BOTW_EXPORT(0x02301258, &action_helper_02301258);

void action_helper_02301540() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6274, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x626c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6268, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6270, 3.40282347e+38f);
}
BOTW_EXPORT(0x02301540, &action_helper_02301540);

void action_helper_023019d0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6284, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x627c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6278, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6280, 3.40282347e+38f);
}
BOTW_EXPORT(0x023019d0, &action_helper_023019d0);

void action_helper_02301e7c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6294, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x628c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6288, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6290, 3.40282347e+38f);
}
BOTW_EXPORT(0x02301e7c, &action_helper_02301e7c);

void action_helper_0230207c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x62a4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x629c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6298, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x62a0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0230207c, &action_helper_0230207c);

void action_helper_02304954() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x642c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6424,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6420, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6428, 3.40282347e+38f);
}
BOTW_EXPORT(0x02304954, &action_helper_02304954);

void action_helper_023053b0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6450, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6448,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6444, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x644c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023053b0, &action_helper_023053b0);

void action_helper_02305f08() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6460, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6458,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6454, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x645c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02305f08, &action_helper_02305f08);

void action_helper_02307940(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344b1dcu, res_2, arg_u1);
    }
}
BOTW_EXPORT(0x02307940, &action_helper_02307940);

void action_helper_0230a3f4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x64fc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x64f4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x64f0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x64f8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0230a3f4, &action_helper_0230a3f4);

u32 action_helper_0230d048(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x1c, 0x1c, detail::addOffset(arg_p0, 0x18));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    return val_1;
}
BOTW_EXPORT(0x0230d048, &action_helper_0230d048);

void action_helper_0230dc28() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x680c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6804,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6800, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6808, 3.40282347e+38f);
}
BOTW_EXPORT(0x0230dc28, &action_helper_0230dc28);

void action_helper_0230e550() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x681c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6814,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6810, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6818, 3.40282347e+38f);
}
BOTW_EXPORT(0x0230e550, &action_helper_0230e550);

void action_helper_0230f4a4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6ac4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6abc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6ab8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6ac0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0230f4a4, &action_helper_0230f4a4);

void action_helper_02317764() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x7c00, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x7bf8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x7bf4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x7bfc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02317764, &action_helper_02317764);

void action_helper_02319334() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x7ff8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x8000,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x7ffc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x7ffc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02319334, &action_helper_02319334);

u32 action_helper_023196c0(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x7c, 0x1c, detail::addOffset(arg_p0, 0x78));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x78);
    return val_1;
}
BOTW_EXPORT(0x023196c0, &action_helper_023196c0);

void action_helper_0231debc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x7420, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x7428,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x742c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x7424, 3.40282347e+38f);
}
BOTW_EXPORT(0x0231debc, &action_helper_0231debc);

void action_helper_023216c8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6c34, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6c3c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6c40, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6c38, 3.40282347e+38f);
}
BOTW_EXPORT(0x023216c8, &action_helper_023216c8);

void action_helper_02321f64() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6ad8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6ae0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6ae4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6adc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02321f64, &action_helper_02321f64);

void action_helper_02329938(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u1 != 0x0u)) {
        botw::abi::call<void>(0x02329340u, arg_u0);
    }
    botw::abi::call<void>(0x02329604u, arg_u0);
}
BOTW_EXPORT(0x02329938, &action_helper_02329938);

void action_helper_023302ac() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x69d4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x69dc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x69e0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x69d8, 3.40282347e+38f);
}
BOTW_EXPORT(0x023302ac, &action_helper_023302ac);

void action_helper_0233b358() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66c4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x66cc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x66c8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0233b358, &action_helper_0233b358);

void action_helper_0233bae8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66b4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x66bc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66c0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x66b8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0233bae8, &action_helper_0233bae8);

void action_helper_0233c2ac() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66a4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x66ac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66b0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x66a8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0233c2ac, &action_helper_0233c2ac);

void action_helper_0233c598() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6694, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x669c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6698, 3.40282347e+38f);
}
BOTW_EXPORT(0x0233c598, &action_helper_0233c598);

void action_helper_0233f58c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6534, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x653c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6540, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6538, 3.40282347e+38f);
}
BOTW_EXPORT(0x0233f58c, &action_helper_0233f58c);

void action_helper_0233f8d4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6524, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x652c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6530, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6528, 3.40282347e+38f);
}
BOTW_EXPORT(0x0233f8d4, &action_helper_0233f8d4);

void action_helper_0233fd88() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6514, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x651c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6520, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6518, 3.40282347e+38f);
}
BOTW_EXPORT(0x0233fd88, &action_helper_0233fd88);

void action_helper_023404f4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64f0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64f8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64fc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64f4, 3.40282347e+38f);
}
BOTW_EXPORT(0x023404f4, &action_helper_023404f4);

void action_helper_023407d8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64e0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64e8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64ec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64e4, 3.40282347e+38f);
}
BOTW_EXPORT(0x023407d8, &action_helper_023407d8);

void action_helper_02340d80() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64d0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64d8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64d4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02340d80, &action_helper_02340d80);

void action_helper_02341ae0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6498, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64a0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x649c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02341ae0, &action_helper_02341ae0);

void action_helper_02344e28() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6418, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6420,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6424, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x641c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02344e28, &action_helper_02344e28);

void action_helper_023452d0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6408, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6410,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6414, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x640c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023452d0, &action_helper_023452d0);

void action_helper_02346314() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x62a8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x62b0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x62b4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x62ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x02346314, &action_helper_02346314);

void action_helper_0234d3f8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x56e8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x56f0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x56f4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x56ec, 3.40282347e+38f);
}
BOTW_EXPORT(0x0234d3f8, &action_helper_0234d3f8);

void action_helper_0234fa50() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x52e8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x52f0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x52f4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x52ec, 3.40282347e+38f);
}
BOTW_EXPORT(0x0234fa50, &action_helper_0234fa50);

u32 action_helper_0234fddc(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x4c, 0x1c, detail::addOffset(arg_p0, 0x48));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x48);
    return val_1;
}
BOTW_EXPORT(0x0234fddc, &action_helper_0234fddc);

void action_helper_02353b80() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x5288, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x5290,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x5294, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x528c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02353b80, &action_helper_02353b80);

u32 action_helper_02353f0c(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x4c, 0x1c, detail::addOffset(arg_p0, 0x48));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x48);
    return val_1;
}
BOTW_EXPORT(0x02353f0c, &action_helper_02353f0c);

void action_helper_02356240() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4d38, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4d40,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4d44, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4d3c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02356240, &action_helper_02356240);

void action_helper_0235739c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4bd8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4be0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4be4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4bdc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0235739c, &action_helper_0235739c);

void action_helper_023576d4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4bc8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4bd0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4bd4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4bcc, 3.40282347e+38f);
}
BOTW_EXPORT(0x023576d4, &action_helper_023576d4);

void action_helper_02360ca8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4430, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4438,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x443c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4434, 3.40282347e+38f);
}
BOTW_EXPORT(0x02360ca8, &action_helper_02360ca8);

void action_helper_02362774() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x43e8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x43f0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x43f4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x43ec, 3.40282347e+38f);
}
BOTW_EXPORT(0x02362774, &action_helper_02362774);

void action_helper_02362bfc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x43d8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x43e0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x43e4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x43dc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02362bfc, &action_helper_02362bfc);

void action_helper_023661e8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x40bc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x40c4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x40c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x40c0, 3.40282347e+38f);
}
BOTW_EXPORT(0x023661e8, &action_helper_023661e8);

void action_helper_023668f8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x40ac, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x40b4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x40b8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x40b0, 3.40282347e+38f);
}
BOTW_EXPORT(0x023668f8, &action_helper_023668f8);

void action_helper_0236dce4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x38dc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x38e4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x38e8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x38e0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0236dce4, &action_helper_0236dce4);

void action_helper_0236f73c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x38a4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x38ac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x38b0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x38a8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0236f73c, &action_helper_0236f73c);

void action_helper_02371398() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3710, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3718,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x371c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3714, 3.40282347e+38f);
}
BOTW_EXPORT(0x02371398, &action_helper_02371398);

void action_helper_0237175c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3700, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3708,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x370c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3704, 3.40282347e+38f);
}
BOTW_EXPORT(0x0237175c, &action_helper_0237175c);

void action_helper_02375da4() {
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3550,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3554, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3548, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x354c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02375da4, &action_helper_02375da4);

void action_helper_0237a78c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x328c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3294,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3298, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3290, 3.40282347e+38f);
}
BOTW_EXPORT(0x0237a78c, &action_helper_0237a78c);

void action_helper_0238367c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b50, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2b58,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b5c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2b54, 3.40282347e+38f);
}
BOTW_EXPORT(0x0238367c, &action_helper_0238367c);

void action_helper_02383a78() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b30, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2b38,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b3c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2b34, 3.40282347e+38f);
}
BOTW_EXPORT(0x02383a78, &action_helper_02383a78);

void action_helper_02383de4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b20, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2b28,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b2c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2b24, 3.40282347e+38f);
}
BOTW_EXPORT(0x02383de4, &action_helper_02383de4);

void action_helper_023840d4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b10, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2b18,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b1c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2b14, 3.40282347e+38f);
}
BOTW_EXPORT(0x023840d4, &action_helper_023840d4);

void action_helper_02386f60() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2824, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x282c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2830, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2828, 3.40282347e+38f);
}
BOTW_EXPORT(0x02386f60, &action_helper_02386f60);

void action_helper_023880a8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x26b4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x26bc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x26c0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x26b8, 3.40282347e+38f);
}
BOTW_EXPORT(0x023880a8, &action_helper_023880a8);

void action_helper_0238acac() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x200c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2014,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2018, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2010, 3.40282347e+38f);
}
BOTW_EXPORT(0x0238acac, &action_helper_0238acac);

void action_helper_023909fc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1d24, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1d2c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1d30, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1d28, 3.40282347e+38f);
}
BOTW_EXPORT(0x023909fc, &action_helper_023909fc);

void action_helper_02391500() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1d14, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1d1c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1d20, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1d18, 3.40282347e+38f);
}
BOTW_EXPORT(0x02391500, &action_helper_02391500);

void action_helper_023919d4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1d04, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1d0c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1d10, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1d08, 3.40282347e+38f);
}
BOTW_EXPORT(0x023919d4, &action_helper_023919d4);

void action_helper_02398b78() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1370, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1378,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x137c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1374, 3.40282347e+38f);
}
BOTW_EXPORT(0x02398b78, &action_helper_02398b78);

void action_helper_023994e0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x133c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1344,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1348, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1340, 3.40282347e+38f);
}
BOTW_EXPORT(0x023994e0, &action_helper_023994e0);

void action_helper_0239a278() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x11dc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x11e4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x11e8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x11e0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0239a278, &action_helper_0239a278);

void action_helper_0239a8b0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x11cc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x11d4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x11d8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x11d0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0239a8b0, &action_helper_0239a8b0);

void action_helper_0239c54c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1030, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1038,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x103c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1034, 3.40282347e+38f);
}
BOTW_EXPORT(0x0239c54c, &action_helper_0239c54c);

void action_helper_0239d158() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1010, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1018,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x101c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1014, 3.40282347e+38f);
}
BOTW_EXPORT(0x0239d158, &action_helper_0239d158);

void action_helper_0239dda8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0xfec, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0xff4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0xff8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0xff0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0239dda8, &action_helper_0239dda8);

void action_helper_023a1f78() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0xa88, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0xa90,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0xa94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0xa8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a1f78, &action_helper_023a1f78);

void action_helper_023a2478() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0xa78, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0xa80,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0xa84, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0xa7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a2478, &action_helper_023a2478);

void action_helper_023a272c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0xa68, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0xa70,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0xa74, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0xa6c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a272c, &action_helper_023a272c);

void action_helper_023a4590() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x7a8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x7b0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x7b4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x7ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a4590, &action_helper_023a4590);

void action_helper_023a63a4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x770, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x778,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x77c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x774, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a63a4, &action_helper_023a63a4);

void action_helper_023a6620() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x760, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x768,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x76c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x764, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a6620, &action_helper_023a6620);

void action_helper_023a6d68() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x72c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x734,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x738, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x730, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a6d68, &action_helper_023a6d68);

void action_helper_023a6fe8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x71c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x724,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x728, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x720, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a6fe8, &action_helper_023a6fe8);

void action_helper_023a72f0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x70c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x714,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x718, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x710, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a72f0, &action_helper_023a72f0);

void action_helper_023a77e4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6fc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x704,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x708, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x700, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a77e4, &action_helper_023a77e4);

void action_helper_023a84c0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x5a0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x5a8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x5ac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x5a4, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a84c0, &action_helper_023a84c0);

void action_helper_023a9120() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x430, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x438,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x43c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x434, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a9120, &action_helper_023a9120);

void action_helper_023a9414() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x420, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x428,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x42c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x424, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a9414, &action_helper_023a9414);

void action_helper_023aa098() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2c4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2cc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2c8, 3.40282347e+38f);
}
BOTW_EXPORT(0x023aa098, &action_helper_023aa098);

void action_helper_023aa30c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2bc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2c0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2b8, 3.40282347e+38f);
}
BOTW_EXPORT(0x023aa30c, &action_helper_023aa30c);

void action_helper_023aa804() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2a4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2ac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2a8, 3.40282347e+38f);
}
BOTW_EXPORT(0x023aa804, &action_helper_023aa804);

void action_helper_023aaed4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x294, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x29c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x298, 3.40282347e+38f);
}
BOTW_EXPORT(0x023aaed4, &action_helper_023aaed4);

void action_helper_023abd20() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x138, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x140,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x144, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x13c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023abd20, &action_helper_023abd20);

void action_helper_023af604() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x388, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x380,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x37c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x384, 3.40282347e+38f);
}
BOTW_EXPORT(0x023af604, &action_helper_023af604);

void action_helper_023b4c50() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x908, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x900,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x8fc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x904, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b4c50, &action_helper_023b4c50);

void action_helper_023b5030() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x918, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x910,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x90c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x914, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b5030, &action_helper_023b5030);

void action_helper_023b59d4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x928, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x920,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x91c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x924, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b59d4, &action_helper_023b59d4);

void action_helper_023b5f54() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x938, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x930,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x92c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x934, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b5f54, &action_helper_023b5f54);

void action_helper_023b6184() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x948, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x940,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x93c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x944, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b6184, &action_helper_023b6184);

void action_helper_023b97bc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xb64, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xb5c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xb58, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xb60, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b97bc, &action_helper_023b97bc);

void action_helper_023d9fc8() {
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x2d94,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2d90, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2d9c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x2d98, 3.40282347e+38f);
}
BOTW_EXPORT(0x023d9fc8, &action_helper_023d9fc8);

void action_helper_023da7cc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2dac, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x2da4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2da0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x2da8, 3.40282347e+38f);
}
BOTW_EXPORT(0x023da7cc, &action_helper_023da7cc);

void action_helper_023e58fc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3afc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3af4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3af0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3af8, 3.40282347e+38f);
}
BOTW_EXPORT(0x023e58fc, &action_helper_023e58fc);

void action_helper_023ebd64() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f5c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f54,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f50, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f58, 3.40282347e+38f);
}
BOTW_EXPORT(0x023ebd64, &action_helper_023ebd64);

void action_helper_023f4c8c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x41b4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x41ac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x41a8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x41b0, 3.40282347e+38f);
}
BOTW_EXPORT(0x023f4c8c, &action_helper_023f4c8c);

void action_helper_023f9b94() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4b08, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4b00,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4afc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4b04, 3.40282347e+38f);
}
BOTW_EXPORT(0x023f9b94, &action_helper_023f9b94);

void action_helper_023fdff8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4c7c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4c74,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4c70, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4c78, 3.40282347e+38f);
}
BOTW_EXPORT(0x023fdff8, &action_helper_023fdff8);

void action_helper_023ffe88() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4cb4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4cac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4ca8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4cb0, 3.40282347e+38f);
}
BOTW_EXPORT(0x023ffe88, &action_helper_023ffe88);

void action_helper_024006e8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4cc4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4cbc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4cb8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4cc0, 3.40282347e+38f);
}
BOTW_EXPORT(0x024006e8, &action_helper_024006e8);

void action_helper_024033e4() {
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4e64,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4e60, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4e6c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4e68, 3.40282347e+38f);
}
BOTW_EXPORT(0x024033e4, &action_helper_024033e4);

void action_helper_02405318() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4ea4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4e9c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4e98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4ea0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02405318, &action_helper_02405318);

void action_helper_02414c44() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5cfc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5cf4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5cf0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5cf8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02414c44, &action_helper_02414c44);

void action_helper_02415218() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5d0c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5d04,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5d00, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5d08, 3.40282347e+38f);
}
BOTW_EXPORT(0x02415218, &action_helper_02415218);

void action_helper_024193b0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5e94, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5e8c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5e88, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5e90, 3.40282347e+38f);
}
BOTW_EXPORT(0x024193b0, &action_helper_024193b0);

void action_helper_02419690() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5ea4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5e9c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5e98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5ea0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02419690, &action_helper_02419690);

void action_helper_02419904() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5eb4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5eac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5ea8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5eb0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02419904, &action_helper_02419904);

void action_helper_0241a8c4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6014, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x600c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6008, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6010, 3.40282347e+38f);
}
BOTW_EXPORT(0x0241a8c4, &action_helper_0241a8c4);

void action_helper_0241ad4c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6024, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x601c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6018, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6020, 3.40282347e+38f);
}
BOTW_EXPORT(0x0241ad4c, &action_helper_0241ad4c);

void action_helper_0241b19c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6034, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x602c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6028, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6030, 3.40282347e+38f);
}
BOTW_EXPORT(0x0241b19c, &action_helper_0241b19c);

void action_helper_024235e8(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344b168u, res_2, arg_u1);
    }
}
BOTW_EXPORT(0x024235e8, &action_helper_024235e8);

void action_helper_0242b040() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6864, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x685c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6858, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6860, 3.40282347e+38f);
}
BOTW_EXPORT(0x0242b040, &action_helper_0242b040);

void action_helper_0242bc5c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6898, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6890,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x688c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6894, 3.40282347e+38f);
}
BOTW_EXPORT(0x0242bc5c, &action_helper_0242bc5c);

void action_helper_0242e3b8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6a84, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6a7c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6a78, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6a80, 3.40282347e+38f);
}
BOTW_EXPORT(0x0242e3b8, &action_helper_0242e3b8);

void action_helper_0243bca0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x74e0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x74d8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x74d4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x74dc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0243bca0, &action_helper_0243bca0);

void action_helper_02440c88() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7524, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x751c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7518, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7520, 3.40282347e+38f);
}
BOTW_EXPORT(0x02440c88, &action_helper_02440c88);

void action_helper_02444fb4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7878, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7870,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x786c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7874, 3.40282347e+38f);
}
BOTW_EXPORT(0x02444fb4, &action_helper_02444fb4);

void action_helper_024460ec() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x79e8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x79e0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x79dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x79e4, 3.40282347e+38f);
}
BOTW_EXPORT(0x024460ec, &action_helper_024460ec);

void action_helper_02448a84() {
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7b54,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7b50, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7b5c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7b58, 3.40282347e+38f);
}
BOTW_EXPORT(0x02448a84, &action_helper_02448a84);

void action_helper_024491b8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7b6c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7b64,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7b60, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7b68, 3.40282347e+38f);
}
BOTW_EXPORT(0x024491b8, &action_helper_024491b8);

void action_helper_0244a040() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7b90, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7b88,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7b84, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7b8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0244a040, &action_helper_0244a040);

void action_helper_0244a580() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7bb0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7ba8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7ba4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7bac, 3.40282347e+38f);
}
BOTW_EXPORT(0x0244a580, &action_helper_0244a580);
} // namespace uking::action
