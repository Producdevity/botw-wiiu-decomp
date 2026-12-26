// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_0225e21c(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02306df8u, arg_u0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10064ae8u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x74u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x0225e21c, &action_helper_0225e21c);

void action_helper_0225f110() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xaf0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xaf4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0xb01, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xafc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0xb00, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xaf8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0225f110, &action_helper_0225f110);

void action_helper_0225f600() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xb04, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xb08,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0xb15, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xb10, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0xb14, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xb0c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0225f600, &action_helper_0225f600);

void action_helper_022627b0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xdc4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xdc8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0xdd5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0xdd0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0xdd4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0xdcc, 3.40282347e+38f);
}
BOTW_EXPORT(0x022627b0, &action_helper_022627b0);

void action_helper_02266f8c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    botw::abi::call<void>(0x0370f324u, val_2, 0x45u, 0x0u, 0x0u, 0x0u,
                          detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
}
BOTW_EXPORT(0x02266f8c, &action_helper_02266f8c);

void action_helper_022671ec() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x135c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1360,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x136d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1368, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x136c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1364, 3.40282347e+38f);
}
BOTW_EXPORT(0x022671ec, &action_helper_022671ec);

void action_helper_02268138() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1370, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1374,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x1381, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x137c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x1380, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1378, 3.40282347e+38f);
}
BOTW_EXPORT(0x02268138, &action_helper_02268138);

void action_helper_02268e38() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1384, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1388,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x1395, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1390, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x1394, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x138c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02268e38, &action_helper_02268e38);

void action_helper_0226b420() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x13c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x13cc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x13d9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x13d4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x13d8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x13d0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0226b420, &action_helper_0226b420);

void action_helper_0226d9c8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1694, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1688, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x1699, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x168c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x1698, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1690, 3.40282347e+38f);
}
BOTW_EXPORT(0x0226d9c8, &action_helper_0226d9c8);

void action_helper_0227a56c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x24e0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x24e4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x24f1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x24ec, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x24f0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x24e8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0227a56c, &action_helper_0227a56c);

void action_helper_0227b0f8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2504, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2508,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2515, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2510, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2514, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x250c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0227b0f8, &action_helper_0227b0f8);

void action_helper_0227b918() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2518, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x251c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2529, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2524, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2528, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2520, 3.40282347e+38f);
}
BOTW_EXPORT(0x0227b918, &action_helper_0227b918);

void action_helper_0227bf28() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2560, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2564,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2571, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x256c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2570, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2568, 3.40282347e+38f);
}
BOTW_EXPORT(0x0227bf28, &action_helper_0227bf28);

void action_helper_0227c4e8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2574, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2578,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2585, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2580, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2584, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x257c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0227c4e8, &action_helper_0227c4e8);

void action_helper_0227cae8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2588, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x258c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2599, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2594, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2598, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2590, 3.40282347e+38f);
}
BOTW_EXPORT(0x0227cae8, &action_helper_0227cae8);

void action_helper_0227d178() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x259c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x25a0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x25ad, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x25a8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x25ac, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x25a4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0227d178, &action_helper_0227d178);

void action_helper_0227dbfc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x25c4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x25c8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x25d5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x25d0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x25d4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x25cc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0227dbfc, &action_helper_0227dbfc);

void action_helper_0227f560() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2728, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x272c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2739, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2734, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2738, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2730, 3.40282347e+38f);
}
BOTW_EXPORT(0x0227f560, &action_helper_0227f560);

void action_helper_0228366c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28a8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28ac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x28b9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28b4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x28b8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28b0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0228366c, &action_helper_0228366c);

void action_helper_0228530c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28d8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28d4, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x28dd, static_cast<u8>(0xfeu));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x28dc, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28cc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28d0,
                            detail::bitsToFloat(0x7f800000u));
}
BOTW_EXPORT(0x0228530c, &action_helper_0228530c);

void action_helper_02295d30() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2930, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2934,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2941, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x293c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2940, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2938, 3.40282347e+38f);
}
BOTW_EXPORT(0x02295d30, &action_helper_02295d30);

void action_helper_0229655c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2944, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2948,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2955, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2950, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2954, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x294c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229655c, &action_helper_0229655c);

void action_helper_02297340() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x297c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2980,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x298d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2988, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x298c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2984, 3.40282347e+38f);
}
BOTW_EXPORT(0x02297340, &action_helper_02297340);

void action_helper_02297908() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2990, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2994,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x29a1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x299c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x29a0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2998, 3.40282347e+38f);
}
BOTW_EXPORT(0x02297908, &action_helper_02297908);

void action_helper_02297e58() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x29a8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x29b5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29b0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x29b4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x29ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x02297e58, &action_helper_02297e58);

void action_helper_02299738() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29d8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x29dc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x29e9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29e4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x29e8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x29e0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02299738, &action_helper_02299738);

void action_helper_0229a24c(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x0229897cu, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0229a24c, &action_helper_0229a24c);

void action_helper_0229aaa8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x29fc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2a00,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2a0d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2a08, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2a0c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2a04, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229aaa8, &action_helper_0229aaa8);

void action_helper_0229ade4(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x02297c74u, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0229ade4, &action_helper_0229ade4);

void action_helper_0229ce58() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2b90, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2b94,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2ba1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2b9c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2ba0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2b98, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229ce58, &action_helper_0229ce58);

void action_helper_0229e23c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2bb4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2bb8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2bc5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2bc0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2bc4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2bbc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229e23c, &action_helper_0229e23c);

void action_helper_0229e8a0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2bc8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2bcc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2bd9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2bd4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2bd8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2bd0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0229e8a0, &action_helper_0229e8a0);

void action_helper_022a0328() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2bfc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c00,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2c0d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c08, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2c0c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c04, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a0328, &action_helper_022a0328);

void action_helper_022a071c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c24, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c28,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2c35, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c30, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2c34, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c2c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a071c, &action_helper_022a071c);

void action_helper_022a0aec() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c38, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c3c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2c49, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c44, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2c48, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c40, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a0aec, &action_helper_022a0aec);

void action_helper_022a0fb0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c4c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c50,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2c5d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c58, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2c5c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c54, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a0fb0, &action_helper_022a0fb0);

void action_helper_022a2058() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c80, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c84,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2c91, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2c8c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2c90, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2c88, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a2058, &action_helper_022a2058);

u32 action_helper_022a25dc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 mval_6 = 0u;
    if (static_cast<u32>(flag_2) == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02c1b38cu, val_3, 0x0u);
        u32 mval_5 = 0u;
        if (res_4 == 0x0u) {
            mval_5 = 0x0u;
        } else {
            mval_5 = 0x1u;
        }
        mval_6 = mval_5;
    }
    return (mval_6 & 0xffu);
}
BOTW_EXPORT(0x022a25dc, &action_helper_022a25dc);

void action_helper_022a3170() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2cb4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2ca8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2cb9, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2cac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2cb8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2cb0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a3170, &action_helper_022a3170);

void action_helper_022a3a9c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2cbc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2cc0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2ccd, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2cc8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2ccc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2cc4, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a3a9c, &action_helper_022a3a9c);

void action_helper_022a47b0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2cd0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2cd4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2ce1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2cdc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2ce0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2cd8, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a47b0, &action_helper_022a47b0);

void action_helper_022a5928() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2e34, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2e38,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2e45, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2e40, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2e44, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2e3c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a5928, &action_helper_022a5928);

void action_helper_022a6404() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2e48, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2e4c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2e59, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2e54, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2e58, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2e50, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a6404, &action_helper_022a6404);

void action_helper_022a7148() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2e70, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2e74,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2e81, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2e7c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2e80, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2e78, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a7148, &action_helper_022a7148);

void action_helper_022a7b18() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2e98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2e9c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2ea9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2ea4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2ea8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2ea0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022a7b18, &action_helper_022a7b18);

void action_helper_022b7874(void* arg_p0, void* arg_p1) {
    if (arg_p0 != nullptr) {
        detail::writeField<u32>(arg_p0, 0x4, 0x10263910u);
        u32 val_1 = detail::readField<u32>(arg_p1, 0x0);
        detail::writeField<u32>(arg_p0, 0x0, val_1);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
        if (!(res_2 == 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
            u32 val_3 = detail::readField<u32>(arg_p1, 0x0);
            detail::writeField<u32>(detail::globalPtr(res_2), 0x0, val_3);
        }
    }
}
BOTW_EXPORT(0x022b7874, &action_helper_022b7874);

void action_helper_022bd994() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b74, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3b78,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3b85, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b80, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3b84, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3b7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022bd994, &action_helper_022bd994);

void action_helper_022bedfc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b88, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3b8c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3b99, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b94, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3b98, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3b90, 3.40282347e+38f);
}
BOTW_EXPORT(0x022bedfc, &action_helper_022bedfc);

void action_helper_022bfb5c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3ba8, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b9c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3bad, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3ba0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3bac, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3ba4, 3.40282347e+38f);
}
BOTW_EXPORT(0x022bfb5c, &action_helper_022bfb5c);

void action_helper_022c059c(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x022c059c, &action_helper_022c059c);

void action_helper_022c1658() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3bb0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3bb4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3bc1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3bbc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3bc0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3bb8, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c1658, &action_helper_022c1658);

void action_helper_022c21b8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3bc4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3bc8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3bd5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3bd0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3bd4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3bcc, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c21b8, &action_helper_022c21b8);

void action_helper_022c2a64() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3bd8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3bdc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3be9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3be4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3be8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3be0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c2a64, &action_helper_022c2a64);

void action_helper_022c3d24() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c0c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c10,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3c1d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c18, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3c1c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c14, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c3d24, &action_helper_022c3d24);

u32 action_helper_022c4ee0(u32 arg_u0, u32 arg_u1, void* arg_p2) {
    (void)arg_u0;
    (void)arg_u1;
    u32 mval_3 = 0u;
    if (arg_p2 == nullptr) {
        mval_3 = 0x0u;
    } else {
        u32 res_1 = detail::vcallAt<u32>(arg_p2, 0x1c, 0xf4);
        u32 mval_2 = 0u;
        if (res_1 == 0x0u) {
            mval_2 = 0x0u;
        } else {
            mval_2 = 0x1u;
        }
        mval_3 = mval_2;
    }
    return (mval_3 & 0xffu);
}
BOTW_EXPORT(0x022c4ee0, &action_helper_022c4ee0);

void action_helper_022c50d4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c34, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c38,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3c45, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c40, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3c44, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c3c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c50d4, &action_helper_022c50d4);

void action_helper_022c540c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c48, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c4c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3c59, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c54, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3c58, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c50, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c540c, &action_helper_022c540c);

void action_helper_022c5750(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x023b9aecu, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x022c5750, &action_helper_022c5750);

void action_helper_022c587c(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023ba02cu, arg_u0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1007565cu);
    botw::abi::call<void>(0x030e9aa8u, arg_u0, (arg_u0 + 0x1cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x022c587c, &action_helper_022c587c);

void action_helper_022c72a4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c6c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c70,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3c7d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c78, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3c7c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c74, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c72a4, &action_helper_022c72a4);

void action_helper_022c7a20() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3c94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c98,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3ca5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3ca0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3ca4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3c9c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022c7a20, &action_helper_022c7a20);

void action_helper_022cbb2c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x4368, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x436c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x4379, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x4374, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x4378, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x4370, 3.40282347e+38f);
}
BOTW_EXPORT(0x022cbb2c, &action_helper_022cbb2c);

void action_helper_022cbe38() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x437c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x4380,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x438d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x4388, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x438c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x4384, 3.40282347e+38f);
}
BOTW_EXPORT(0x022cbe38, &action_helper_022cbe38);

void action_helper_022cd870() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43b4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x43b8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x43c5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43c0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x43c4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x43bc, 3.40282347e+38f);
}
BOTW_EXPORT(0x022cd870, &action_helper_022cd870);

void action_helper_022ce098() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x43cc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x43d9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43d4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x43d8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x43d0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ce098, &action_helper_022ce098);

void action_helper_022ce36c(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x0211bb00u, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x022ce36c, &action_helper_022ce36c);

void action_helper_022d175c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x468c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x4690,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x469d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x4698, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x469c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x4694, 3.40282347e+38f);
}
BOTW_EXPORT(0x022d175c, &action_helper_022d175c);

void action_helper_022d250c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x46a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x46a4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x46b1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x46ac, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x46b0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x46a8, 3.40282347e+38f);
}
BOTW_EXPORT(0x022d250c, &action_helper_022d250c);

void action_helper_022e4258() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5234, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5238,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5245, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5240, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5244, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x523c, 3.40282347e+38f);
}
BOTW_EXPORT(0x022e4258, &action_helper_022e4258);

void action_helper_022e48b4(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x022e48b4, &action_helper_022e48b4);

void action_helper_022e531c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5248, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x524c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5259, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5254, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5258, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5250, 3.40282347e+38f);
}
BOTW_EXPORT(0x022e531c, &action_helper_022e531c);

void action_helper_022e6dac() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5268, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x525c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x526d, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5260,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x526c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5264, 3.40282347e+38f);
}
BOTW_EXPORT(0x022e6dac, &action_helper_022e6dac);

void action_helper_022ebb3c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x56a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x56a8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x56b5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x56b0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x56b4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x56ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ebb3c, &action_helper_022ebb3c);

void action_helper_022ec760() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x56b8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x56bc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x56c9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x56c4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x56c8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x56c0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ec760, &action_helper_022ec760);

void action_helper_022ee0c4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5850, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5854,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5861, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x585c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5860, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5858, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ee0c4, &action_helper_022ee0c4);

void action_helper_022ef39c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5878, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x587c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5889, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5884, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5888, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5880, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ef39c, &action_helper_022ef39c);

void action_helper_022f4424() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5b6c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5b70,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5b7d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5b78, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5b7c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5b74, 3.40282347e+38f);
}
BOTW_EXPORT(0x022f4424, &action_helper_022f4424);

void action_helper_022f6c00() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5ee0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5ee4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5ef1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5eec, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5ef0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5ee8, 3.40282347e+38f);
}
BOTW_EXPORT(0x022f6c00, &action_helper_022f6c00);

void action_helper_022f80a8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6100, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6104,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x6111, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x610c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x6110, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6108, 3.40282347e+38f);
}
BOTW_EXPORT(0x022f80a8, &action_helper_022f80a8);

void action_helper_022fa308(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x022fa308, &action_helper_022fa308);

void action_helper_022fad20(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(val_2 == 0x0u)) {
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x0330970cu, val_2, res_3, 1.0f);
        }
    }
}
BOTW_EXPORT(0x022fad20, &action_helper_022fad20);

void action_helper_022fb240() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6148, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x614c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x6159, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6154, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x6158, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6150, 3.40282347e+38f);
}
BOTW_EXPORT(0x022fb240, &action_helper_022fb240);

void action_helper_022fed04() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x61ac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x61b0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x61bd, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x61b8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x61bc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x61b4, 3.40282347e+38f);
}
BOTW_EXPORT(0x022fed04, &action_helper_022fed04);

void action_helper_02307998() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6470, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x646c, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x6475, static_cast<u8>(0xfeu));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x6474, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6464, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6468,
                            detail::bitsToFloat(0x7f800000u));
}
BOTW_EXPORT(0x02307998, &action_helper_02307998);

void action_helper_02307d64(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02307d64, &action_helper_02307d64);

void action_helper_02308190() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6484, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6480, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x6489, static_cast<u8>(0xfeu));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x6488, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6478, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x647c,
                            detail::bitsToFloat(0x7f800000u));
}
BOTW_EXPORT(0x02308190, &action_helper_02308190);

void action_helper_02308978() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x64ac, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x64a8, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x64b1, static_cast<u8>(0xfeu));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x64b0, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x64a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x64a4,
                            detail::bitsToFloat(0x7f800000u));
}
BOTW_EXPORT(0x02308978, &action_helper_02308978);

void action_helper_02309018() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x64b4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x64b8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x64c5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x64c0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x64c4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x64bc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02309018, &action_helper_02309018);

void action_helper_023097b4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x64c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x64cc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x64d9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x64d4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x64d8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x64d0, 3.40282347e+38f);
}
BOTW_EXPORT(0x023097b4, &action_helper_023097b4);

void action_helper_02309c70() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x64dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x64e0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x64ed, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x64e8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x64ec, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x64e4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02309c70, &action_helper_02309c70);

void action_helper_0230cb1c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x669c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x66a0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x66ad, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x66a8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x66ac, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x66a4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0230cb1c, &action_helper_0230cb1c);

void action_helper_02313ad8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x753c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x7540,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x754d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x7548, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x754c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x7544, 3.40282347e+38f);
}
BOTW_EXPORT(0x02313ad8, &action_helper_02313ad8);

void action_helper_02318d2c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x7ff4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x7ff0, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x7ff9, static_cast<u8>(0xfeu));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x7ff8, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x7fe8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x7fec,
                            detail::bitsToFloat(0x7f800000u));
}
BOTW_EXPORT(0x02318d2c, &action_helper_02318d2c);

void action_helper_0232ff00(void* arg_p0, u32 arg_u1) {
    if (arg_u1 != 0x0u) {
        detail::writeField<u32>(detail::globalPtr(arg_u1), 0x4, 0x10263910u);
        u32 val_1 = detail::readField<u32>(arg_p0, 0x44);
        detail::writeField<u32>(detail::globalPtr(arg_u1), 0x0, val_1);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
        if (!(res_2 == 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
            u32 val_3 = detail::readField<u32>(arg_p0, 0x44);
            detail::writeField<u32>(detail::globalPtr(res_2), 0x0, val_3);
        }
    }
}
BOTW_EXPORT(0x0232ff00, &action_helper_0232ff00);

void action_helper_0233067c(void* arg_p0, u32 arg_u1) {
    if (arg_u1 != 0x0u) {
        detail::writeField<u32>(detail::globalPtr(arg_u1), 0x4, 0x10263910u);
        u32 val_1 = detail::readField<u32>(arg_p0, 0x100);
        detail::writeField<u32>(detail::globalPtr(arg_u1), 0x0, val_1);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
        if (!(res_2 == 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
            u32 val_3 = detail::readField<u32>(arg_p0, 0x100);
            detail::writeField<u32>(detail::globalPtr(res_2), 0x0, val_3);
        }
    }
}
BOTW_EXPORT(0x0233067c, &action_helper_0233067c);

void action_helper_02333a8c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6880, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x687c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x686f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6874, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x6870, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6878, 3.40282347e+38f);
}
BOTW_EXPORT(0x02333a8c, &action_helper_02333a8c);

void action_helper_023347a4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x686c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6868,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x685b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6860, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x685c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6864, 3.40282347e+38f);
}
BOTW_EXPORT(0x023347a4, &action_helper_023347a4);

void action_helper_0233a568() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66f8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x66f4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x66e7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66ec, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x66e8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x66f0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0233a568, &action_helper_0233a568);

void action_helper_0233af40() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66e4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x66e0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x66d3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66d8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x66d4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x66dc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0233af40, &action_helper_0233af40);

void action_helper_02341238() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64cc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64c8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x64bb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64c0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x64bc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64c4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02341238, &action_helper_02341238);

void action_helper_02341828() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64b8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64b4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x64a7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x64ac, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x64a8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x64b0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02341828, &action_helper_02341828);

void action_helper_023421e0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6494, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6490,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x6483, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6488, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x6484, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x648c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023421e0, &action_helper_023421e0);

void action_helper_02342e24() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6470, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x646c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x645f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6464, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x6460, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6468, 3.40282347e+38f);
}
BOTW_EXPORT(0x02342e24, &action_helper_02342e24);

void action_helper_023437cc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x644c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6448,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x643b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6440, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x643c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6444, 3.40282347e+38f);
}
BOTW_EXPORT(0x023437cc, &action_helper_023437cc);

void action_helper_02344570() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6438, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6434,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x6427, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x642c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x6428, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6430, 3.40282347e+38f);
}
BOTW_EXPORT(0x02344570, &action_helper_02344570);

void action_helper_023458d4(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x023458d4, &action_helper_023458d4);

void action_helper_02357d60(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x034c08f0u, val_2);
    }
    botw::abi::call<void>(0x037afa78u, val_1, 0x2u, 0x1u);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_4 | 0x10u));
}
BOTW_EXPORT(0x02357d60, &action_helper_02357d60);

void action_helper_02359648() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4bb4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4bb0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x4ba3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4ba8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x4ba4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4bac, 3.40282347e+38f);
}
BOTW_EXPORT(0x02359648, &action_helper_02359648);

void action_helper_0235a21c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4ba0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4b9c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x4b8f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4b94, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x4b90, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4b98, 3.40282347e+38f);
}
BOTW_EXPORT(0x0235a21c, &action_helper_0235a21c);

void action_helper_0235cbcc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x48dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x48d8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x48cb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x48d0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x48cc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x48d4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0235cbcc, &action_helper_0235cbcc);

void action_helper_0235d7b8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x48c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x48c4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x48b7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x48bc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x48b8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x48c0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0235d7b8, &action_helper_0235d7b8);

void action_helper_0235df10() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x48b4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x48b0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x48a3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x48a8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x48a4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x48ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x0235df10, &action_helper_0235df10);

void action_helper_0235ea0c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4750, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x474c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x473f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4744, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x4740, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4748, 3.40282347e+38f);
}
BOTW_EXPORT(0x0235ea0c, &action_helper_0235ea0c);

void action_helper_02361798() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x442c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4428,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x441b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4420, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x441c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4424, 3.40282347e+38f);
}
BOTW_EXPORT(0x02361798, &action_helper_02361798);

void action_helper_02363ad4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x423c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4238,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x422b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4230, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x422c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4234, 3.40282347e+38f);
}
BOTW_EXPORT(0x02363ad4, &action_helper_02363ad4);

void action_helper_023681f8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3f58, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3f54,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3f47, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3f4c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3f48, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3f50, 3.40282347e+38f);
}
BOTW_EXPORT(0x023681f8, &action_helper_023681f8);

void action_helper_02369edc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3e94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3e90,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3e83, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3e88, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3e84, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3e8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02369edc, &action_helper_02369edc);

void action_helper_0236d034(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x1cu), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0236d034, &action_helper_0236d034);

void action_helper_0236ec9c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x38d8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x38d4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x38c7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x38cc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x38c8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x38d0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0236ec9c, &action_helper_0236ec9c);

void action_helper_0236f3d4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x38c4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x38c0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x38b3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x38b8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x38b4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x38bc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0236f3d4, &action_helper_0236f3d4);

void action_helper_023703cc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x0295163cu, val_1);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0x30c);
    if (!(res_4 == 0x0u)) {
        u8 flag_5 = detail::readField<u8>(arg_p0, 0x24);
        botw::abi::call<void>(0x031983c8u, res_4, static_cast<u32>(flag_5));
    }
}
BOTW_EXPORT(0x023703cc, &action_helper_023703cc);

void action_helper_02370780() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3740, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x373c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x372f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3734, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3730, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3738, 3.40282347e+38f);
}
BOTW_EXPORT(0x02370780, &action_helper_02370780);

void action_helper_02372700() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x36d8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x36cb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36d0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x36cc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x36d4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02372700, &action_helper_02372700);

void action_helper_0237a304() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x32ac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x32a8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x329b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x32a0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x329c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x32a4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0237a304, &action_helper_0237a304);

void action_helper_0237c48c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x30f8, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3104, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x30f3, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3100,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x30f4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x30fc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0237c48c, &action_helper_0237c48c);

void action_helper_0237f270() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2e30, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2e2c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x2e1f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2e24, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x2e20, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2e28, 3.40282347e+38f);
}
BOTW_EXPORT(0x0237f270, &action_helper_0237f270);

void action_helper_0238a384() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x202c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2028,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x201b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2020, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x201c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2024, 3.40282347e+38f);
}
BOTW_EXPORT(0x0238a384, &action_helper_0238a384);

void action_helper_02399068() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x135c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1358,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x134b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1350, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x134c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1354, 3.40282347e+38f);
}
BOTW_EXPORT(0x02399068, &action_helper_02399068);

void action_helper_0239b038() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x11c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x11c4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x11b7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x11bc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x11b8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x11c0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0239b038, &action_helper_0239b038);

void action_helper_0239d6d0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x100c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1008,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0xffb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1000, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0xffc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x1004, 3.40282347e+38f);
}
BOTW_EXPORT(0x0239d6d0, &action_helper_0239d6d0);

void action_helper_023a4a84() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x7a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x7a0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x793, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x798, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x794, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x79c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a4a84, &action_helper_023a4a84);

void action_helper_023a5928() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x790, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x78c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x77f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x784, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x780, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x788, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a5928, &action_helper_023a5928);

void action_helper_023a6a58() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x75c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x758,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x74b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x750, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x74c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x754, 3.40282347e+38f);
}
BOTW_EXPORT(0x023a6a58, &action_helper_023a6a58);

void action_helper_023b2cec() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x50c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x500, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x511, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x504,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x510, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x508, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b2cec, &action_helper_023b2cec);

void action_helper_023b6664() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xac0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xac4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xad1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xacc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xad0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xac8, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b6664, &action_helper_023b6664);

void action_helper_023b78b0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xae4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xae8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xaf5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xaf0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xaf4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xaec, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b78b0, &action_helper_023b78b0);

void action_helper_023b86f0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xaf8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xafc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xb09, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xb04, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xb08, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xb00, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b86f0, &action_helper_023b86f0);

void action_helper_023b8efc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xb0c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xb10,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xb1d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xb18, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xb1c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xb14, 3.40282347e+38f);
}
BOTW_EXPORT(0x023b8efc, &action_helper_023b8efc);

void action_helper_023ba0c0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xb68, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xb6c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xb79, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xb74, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xb78, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xb70, 3.40282347e+38f);
}
BOTW_EXPORT(0x023ba0c0, &action_helper_023ba0c0);

void action_helper_023ba8d4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xb7c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xb80,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xb8d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xb88, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xb8c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xb84, 3.40282347e+38f);
}
BOTW_EXPORT(0x023ba8d4, &action_helper_023ba8d4);

void action_helper_023be8cc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xd28, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xd2c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xd39, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xd34, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xd38, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xd30, 3.40282347e+38f);
}
BOTW_EXPORT(0x023be8cc, &action_helper_023be8cc);

void action_helper_023becec() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xd3c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xd40,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xd4d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xd48, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xd4c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xd44, 3.40282347e+38f);
}
BOTW_EXPORT(0x023becec, &action_helper_023becec);

void action_helper_023bf768() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xd50, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xd54,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xd61, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xd5c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xd60, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xd58, 3.40282347e+38f);
}
BOTW_EXPORT(0x023bf768, &action_helper_023bf768);

void action_helper_023d8d20() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2c2c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x2c30,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x2c3d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2c38, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x2c3c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x2c34, 3.40282347e+38f);
}
BOTW_EXPORT(0x023d8d20, &action_helper_023d8d20);

void action_helper_023e8734() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f00, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f04,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3f11, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f0c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3f10, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f08, 3.40282347e+38f);
}
BOTW_EXPORT(0x023e8734, &action_helper_023e8734);

void action_helper_023e907c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f14, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f18,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3f25, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f20, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3f24, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f1c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023e907c, &action_helper_023e907c);

void action_helper_023ea85c(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x023ea85c, &action_helper_023ea85c);

void action_helper_023eb5bc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f3c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f40,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3f4d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f48, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3f4c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f44, 3.40282347e+38f);
}
BOTW_EXPORT(0x023eb5bc, &action_helper_023eb5bc);

void action_helper_023eccfc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f84, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f88,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3f95, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f90, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3f94, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023eccfc, &action_helper_023eccfc);

void action_helper_023ed9ac() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3fd8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3fdc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3fe9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3fe4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3fe8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3fe0, 3.40282347e+38f);
}
BOTW_EXPORT(0x023ed9ac, &action_helper_023ed9ac);

void action_helper_023edea4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3ffc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4000,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x400d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4008, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x400c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4004, 3.40282347e+38f);
}
BOTW_EXPORT(0x023edea4, &action_helper_023edea4);

void action_helper_023f1170(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x0383f578u, detail::addOffset(arg_p0, 0x120), 0x1u);
    if (!(res_1 != 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x0383e968u, val_2, 0x100a8140u, 0x1u,
                              detail::addOffset(arg_p0, 0x120));
    }
}
BOTW_EXPORT(0x023f1170, &action_helper_023f1170);

void action_helper_023f37b8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4170, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4174,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4181, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x417c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4180, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4178, 3.40282347e+38f);
}
BOTW_EXPORT(0x023f37b8, &action_helper_023f37b8);

void action_helper_023f98d0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4ae8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4aec,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4af9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4af4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4af8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4af0, 3.40282347e+38f);
}
BOTW_EXPORT(0x023f98d0, &action_helper_023f98d0);

void action_helper_023faab0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4b0c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4b10,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4b1d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4b18, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4b1c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4b14, 3.40282347e+38f);
}
BOTW_EXPORT(0x023faab0, &action_helper_023faab0);

void action_helper_023feaa0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4c80, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4c84,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4c91, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4c8c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4c90, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4c88, 3.40282347e+38f);
}
BOTW_EXPORT(0x023feaa0, &action_helper_023feaa0);

void action_helper_023fec9c(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x023fec9c, &action_helper_023fec9c);

void action_helper_023ff9e8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4c94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4c98,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4ca5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4ca0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4ca4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4c9c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023ff9e8, &action_helper_023ff9e8);

void action_helper_02401134() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4cc8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4ccc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4cd9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4cd4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4cd8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4cd0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02401134, &action_helper_02401134);

void action_helper_02403c7c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4e70, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4e74,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4e81, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4e7c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4e80, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4e78, 3.40282347e+38f);
}
BOTW_EXPORT(0x02403c7c, &action_helper_02403c7c);

void action_helper_02404d20() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4e84, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4e88,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4e95, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4e90, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4e94, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4e8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02404d20, &action_helper_02404d20);

void action_helper_0240de04() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5a9c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5aa0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5aad, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5aa8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5aac, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5aa4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0240de04, &action_helper_0240de04);

void action_helper_0240e214() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5ab0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5ab4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5ac1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5abc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5ac0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5ab8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0240e214, &action_helper_0240e214);

void action_helper_0240e664() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5ac4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5ac8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5ad5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5ad0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5ad4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5acc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0240e664, &action_helper_0240e664);

void action_helper_0240f774() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5aec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5af0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5afd, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5af8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5afc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5af4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0240f774, &action_helper_0240f774);

void action_helper_02410174() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5b00, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5b04,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5b11, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5b0c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5b10, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5b08, 3.40282347e+38f);
}
BOTW_EXPORT(0x02410174, &action_helper_02410174);

void action_helper_02412270() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5b28, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5b2c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5b39, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5b34, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5b38, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5b30, 3.40282347e+38f);
}
BOTW_EXPORT(0x02412270, &action_helper_02412270);

void action_helper_024135c0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5b64, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5b68,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5b75, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5b70, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5b74, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5b6c, 3.40282347e+38f);
}
BOTW_EXPORT(0x024135c0, &action_helper_024135c0);

void action_helper_02413d78(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x0241272cu, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02413d78, &action_helper_02413d78);

void action_helper_024142c8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5b8c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5b90,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5b9d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5b98, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x5b9c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5b94, 3.40282347e+38f);
}
BOTW_EXPORT(0x024142c8, &action_helper_024142c8);

void action_helper_02418d6c(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x024178b0u, arg_u0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02418d6c, &action_helper_02418d6c);

void action_helper_0241c6b8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x604c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6050,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x605d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6058, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x605c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6054, 3.40282347e+38f);
}
BOTW_EXPORT(0x0241c6b8, &action_helper_0241c6b8);

void action_helper_0241d838() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x60f8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x60fc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6109, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6104, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6108, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6100, 3.40282347e+38f);
}
BOTW_EXPORT(0x0241d838, &action_helper_0241d838);

void action_helper_0241de70() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x610c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6110,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x611d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6118, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x611c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6114, 3.40282347e+38f);
}
BOTW_EXPORT(0x0241de70, &action_helper_0241de70);

void action_helper_0241f25c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6120, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6124,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6131, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x612c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6130, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6128, 3.40282347e+38f);
}
BOTW_EXPORT(0x0241f25c, &action_helper_0241f25c);

void action_helper_0241f7c0(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0241f7c0, &action_helper_0241f7c0);

void action_helper_0241fa50() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6134, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6138,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6145, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6140, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6144, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x613c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0241fa50, &action_helper_0241fa50);

void action_helper_02420014() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6148, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x614c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6159, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6154, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6158, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6150, 3.40282347e+38f);
}
BOTW_EXPORT(0x02420014, &action_helper_02420014);

void action_helper_024204d8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x615c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6160,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x616d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6168, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x616c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6164, 3.40282347e+38f);
}
BOTW_EXPORT(0x024204d8, &action_helper_024204d8);

void action_helper_024209b8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6170, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6174,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6181, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x617c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6180, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6178, 3.40282347e+38f);
}
BOTW_EXPORT(0x024209b8, &action_helper_024209b8);

void action_helper_02420e48() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6184, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6188,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6195, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6190, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6194, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x618c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02420e48, &action_helper_02420e48);

void action_helper_02422a3c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61bc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x61c0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x61cd, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61c8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x61cc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x61c4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02422a3c, &action_helper_02422a3c);

void action_helper_02426474() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x642c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6430,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x643d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6438, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x643c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6434, 3.40282347e+38f);
}
BOTW_EXPORT(0x02426474, &action_helper_02426474);

void action_helper_02426da4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6440, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6444,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6451, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x644c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6450, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6448, 3.40282347e+38f);
}
BOTW_EXPORT(0x02426da4, &action_helper_02426da4);

void action_helper_024273a4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6454, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6458,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6465, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6460, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6464, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x645c, 3.40282347e+38f);
}
BOTW_EXPORT(0x024273a4, &action_helper_024273a4);

void action_helper_0242859c(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0242859c, &action_helper_0242859c);

void action_helper_0242b704() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6868, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x686c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6879, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6874, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6878, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6870, 3.40282347e+38f);
}
BOTW_EXPORT(0x0242b704, &action_helper_0242b704);

void action_helper_0242f27c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6bd8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6bdc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6be9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6be4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6be8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6be0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0242f27c, &action_helper_0242f27c);

void action_helper_024313e8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6d5c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6d60,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6d6d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6d68, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6d6c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6d64, 3.40282347e+38f);
}
BOTW_EXPORT(0x024313e8, &action_helper_024313e8);

void action_helper_0243a5c4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7338, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x733c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x7349, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7344, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x7348, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7340, 3.40282347e+38f);
}
BOTW_EXPORT(0x0243a5c4, &action_helper_0243a5c4);

void action_helper_0243ab30() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x734c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7350,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x735d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7358, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x735c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7354, 3.40282347e+38f);
}
BOTW_EXPORT(0x0243ab30, &action_helper_0243ab30);

void action_helper_0244056c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7504, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7508,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x7515, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7510, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x7514, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x750c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0244056c, &action_helper_0244056c);

void action_helper_02446c44(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02446c44, &action_helper_02446c44);

void action_helper_02449dc4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7b70, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7b74,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x7b81, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7b7c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x7b80, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x7b78, 3.40282347e+38f);
}
BOTW_EXPORT(0x02449dc4, &action_helper_02449dc4);

void action_helper_024574f0() {
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x77e8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x77e4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x77d7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x77dc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x77d8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x77e0, 3.40282347e+38f);
}
BOTW_EXPORT(0x024574f0, &action_helper_024574f0);

void action_helper_0245ba18() {
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7780, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x777c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x776f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7774, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x7770, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x7778, 3.40282347e+38f);
}
BOTW_EXPORT(0x0245ba18, &action_helper_0245ba18);
} // namespace uking::action
