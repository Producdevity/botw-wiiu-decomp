// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_020dca4c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1aa8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1ab0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1ab4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1aac, 3.40282347e+38f);
}
BOTW_EXPORT(0x020dca4c, &action_helper_020dca4c);

void action_helper_020dcfc0(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1001b8e4u);
    botw::abi::call<void>(0x030e9ff4u, arg_u0, (arg_u0 + 0x88u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
}
BOTW_EXPORT(0x020dcfc0, &action_helper_020dcfc0);

void action_helper_020dd230() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1a98, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1aa0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1aa4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1a9c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020dd230, &action_helper_020dd230);

void action_helper_020dd634() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1a88, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1a90,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1a94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1a8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020dd634, &action_helper_020dd634);

void action_helper_020ddc8c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1a78, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1a80,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1a84, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1a7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020ddc8c, &action_helper_020ddc8c);

void action_helper_020ddfac() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1a58, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1a60,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1a64, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1a5c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020ddfac, &action_helper_020ddfac);

void action_helper_020dede0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1a48, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1a50,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1a54, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1a4c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020dede0, &action_helper_020dede0);

void action_helper_020e0c30() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1788, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1790,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1794, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x178c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020e0c30, &action_helper_020e0c30);

void action_helper_020e8f50() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x15a8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x15b0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x15b4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x15ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x020e8f50, &action_helper_020e8f50);

void action_helper_020fa9a0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xbfc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xc04,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xc08, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xc00, 3.40282347e+38f);
}
BOTW_EXPORT(0x020fa9a0, &action_helper_020fa9a0);

void action_helper_020ff2b8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xb88, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xb90,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xb94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xb8c, 3.40282347e+38f);
}
BOTW_EXPORT(0x020ff2b8, &action_helper_020ff2b8);

void action_helper_02100bb4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xb64, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xb6c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0xb70, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0xb68, 3.40282347e+38f);
}
BOTW_EXPORT(0x02100bb4, &action_helper_02100bb4);

f32 action_helper_02103624(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02103584u, detail::addOffset(stack_buf.ptr(), 0x8), arg_p0);
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x64);
    f32 fval_2 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    return static_cast<f32>(fval_2 * fval_1);
}
BOTW_EXPORT(0x02103624, &action_helper_02103624);

void action_helper_021065d8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x988, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x990,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x994, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x98c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021065d8, &action_helper_021065d8);

void action_helper_0210ec30() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x89c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x8a4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x8a8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x8a0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0210ec30, &action_helper_0210ec30);

void action_helper_0211283c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x854, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x85c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x860, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x858, 3.40282347e+38f);
}
BOTW_EXPORT(0x0211283c, &action_helper_0211283c);

void action_helper_02112ff0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x844, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x84c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x850, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x848, 3.40282347e+38f);
}
BOTW_EXPORT(0x02112ff0, &action_helper_02112ff0);

void action_helper_02113500() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x820, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x828,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x82c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x824, 3.40282347e+38f);
}
BOTW_EXPORT(0x02113500, &action_helper_02113500);

void action_helper_021137cc() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x7fc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x804,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x808, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x800, 3.40282347e+38f);
}
BOTW_EXPORT(0x021137cc, &action_helper_021137cc);

void action_helper_02113a5c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x7ec, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x7f4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x7f8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x7f0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02113a5c, &action_helper_02113a5c);

void action_helper_02117c1c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4d4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4dc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4e0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4d8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02117c1c, &action_helper_02117c1c);

void action_helper_021182f0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4c4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4cc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4c8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021182f0, &action_helper_021182f0);

void action_helper_02118710() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4a4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4ac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4b0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4a8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02118710, &action_helper_02118710);

void action_helper_02118b58() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x494, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x49c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x498, 3.40282347e+38f);
}
BOTW_EXPORT(0x02118b58, &action_helper_02118b58);

void action_helper_0211d1fc() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2d0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2d8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2d4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0211d1fc, &action_helper_0211d1fc);

void action_helper_0211dde0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x288, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x290,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x294, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x28c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0211dde0, &action_helper_0211dde0);

void action_helper_02126e7c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x588, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x580,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x57c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x584, 3.40282347e+38f);
}
BOTW_EXPORT(0x02126e7c, &action_helper_02126e7c);

void action_helper_02128cb4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5ac, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5a4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5a8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02128cb4, &action_helper_02128cb4);

void action_helper_021313d4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xcf8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xcf0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xcec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xcf4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021313d4, &action_helper_021313d4);

void action_helper_02131bcc() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xe54, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xe4c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xe48, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xe50, 3.40282347e+38f);
}
BOTW_EXPORT(0x02131bcc, &action_helper_02131bcc);

void action_helper_021322f4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xe64, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xe5c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xe58, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xe60, 3.40282347e+38f);
}
BOTW_EXPORT(0x021322f4, &action_helper_021322f4);

void action_helper_0213262c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xe74, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xe6c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xe68, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xe70, 3.40282347e+38f);
}
BOTW_EXPORT(0x0213262c, &action_helper_0213262c);

void action_helper_02133f10() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xfe4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xfdc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xfd8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xfe0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02133f10, &action_helper_02133f10);

void action_helper_0213585c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1168, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1160,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x115c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1164, 3.40282347e+38f);
}
BOTW_EXPORT(0x0213585c, &action_helper_0213585c);

void action_helper_02135df0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1178, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1170,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x116c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1174, 3.40282347e+38f);
}
BOTW_EXPORT(0x02135df0, &action_helper_02135df0);

void action_helper_02136dc8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x119c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1194,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1190, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1198, 3.40282347e+38f);
}
BOTW_EXPORT(0x02136dc8, &action_helper_02136dc8);

void action_helper_021373d4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x11ac, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x11a4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x11a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x11a8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021373d4, &action_helper_021373d4);

void action_helper_0213c684() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x132c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1324,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1320, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1328, 3.40282347e+38f);
}
BOTW_EXPORT(0x0213c684, &action_helper_0213c684);

void action_helper_021406e0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x174c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1744,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1740, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1748, 3.40282347e+38f);
}
BOTW_EXPORT(0x021406e0, &action_helper_021406e0);

void action_helper_02140acc() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x175c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1754,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1750, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1758, 3.40282347e+38f);
}
BOTW_EXPORT(0x02140acc, &action_helper_02140acc);

void action_helper_0214419c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x17a4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x179c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1798, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x17a0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214419c, &action_helper_0214419c);

void action_helper_02146fe0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1fac, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1fa4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1fa0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1fa8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02146fe0, &action_helper_02146fe0);

void action_helper_02148b4c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1fe4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1fdc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1fd8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1fe0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02148b4c, &action_helper_02148b4c);

void action_helper_02148fb8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1ff4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1fec,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1fe8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1ff0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02148fb8, &action_helper_02148fb8);

void action_helper_0214938c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2004, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1ffc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1ff8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2000, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214938c, &action_helper_0214938c);

void action_helper_0214dfa8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2354, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x234c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2348, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2350, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214dfa8, &action_helper_0214dfa8);

void action_helper_0214f990() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2398, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2390,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x238c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2394, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214f990, &action_helper_0214f990);

void action_helper_021514a0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x25b8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x25b0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x25ac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x25b4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021514a0, &action_helper_021514a0);

void action_helper_02151d08() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x25dc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x25d4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x25d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x25d8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02151d08, &action_helper_02151d08);

void action_helper_021545c8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x28b0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x28a8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x28a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x28ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x021545c8, &action_helper_021545c8);

void action_helper_02154f08() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x28c0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x28b8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x28b4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x28bc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02154f08, &action_helper_02154f08);

void action_helper_02156c78() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2a20, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2a18,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2a14, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2a1c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02156c78, &action_helper_02156c78);

void action_helper_02157e94() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2b94, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2b8c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2b88, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2b90, 3.40282347e+38f);
}
BOTW_EXPORT(0x02157e94, &action_helper_02157e94);

void action_helper_021585c0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2ba4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2b9c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2b98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2ba0, 3.40282347e+38f);
}
BOTW_EXPORT(0x021585c0, &action_helper_021585c0);

void action_helper_0215a660() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2fa4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2f9c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2f98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2fa0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0215a660, &action_helper_0215a660);

void action_helper_0215b44c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2fb4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2fac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2fa8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2fb0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0215b44c, &action_helper_0215b44c);

void action_helper_0215ecf4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x3134, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x312c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x3128, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3130, 3.40282347e+38f);
}
BOTW_EXPORT(0x0215ecf4, &action_helper_0215ecf4);

void action_helper_0215f140() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x3144, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x313c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x3138, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3140, 3.40282347e+38f);
}
BOTW_EXPORT(0x0215f140, &action_helper_0215f140);

void action_helper_02160d94() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31c4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x31bc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31b8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x31c0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02160d94, &action_helper_02160d94);

void action_helper_02161c40() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x3208, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3200,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31fc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3204, 3.40282347e+38f);
}
BOTW_EXPORT(0x02161c40, &action_helper_02161c40);

void action_helper_02170580() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x4da0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x4d98,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x4d94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x4d9c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02170580, &action_helper_02170580);

void action_helper_02171d80(void* arg_p0) {
    botw::abi::call<void>(0x02176a28u, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    botw::abi::call<void>(0x02953da0u, val_3, detail::addOffset(arg_p0, 0x38), val_4);
}
BOTW_EXPORT(0x02171d80, &action_helper_02171d80);

void action_helper_0217bd04() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x57cc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x57c4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x57c0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x57c8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0217bd04, &action_helper_0217bd04);

void action_helper_0217c2e8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x57dc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x57d4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x57d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x57d8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0217c2e8, &action_helper_0217c2e8);

void action_helper_0217dccc() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x594c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5944,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5940, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5948, 3.40282347e+38f);
}
BOTW_EXPORT(0x0217dccc, &action_helper_0217dccc);

void action_helper_02180e20() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5c0c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5c04,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5c00, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5c08, 3.40282347e+38f);
}
BOTW_EXPORT(0x02180e20, &action_helper_02180e20);

void action_helper_02183130() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5da8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5da0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5d9c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5da4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02183130, &action_helper_02183130);

void action_helper_02183620() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5db8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5db0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5dac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5db4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02183620, &action_helper_02183620);

void action_helper_02184f74() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5f18, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5f10,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5f0c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5f14, 3.40282347e+38f);
}
BOTW_EXPORT(0x02184f74, &action_helper_02184f74);

void action_helper_0218628c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5f38, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5f30,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5f2c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5f34, 3.40282347e+38f);
}
BOTW_EXPORT(0x0218628c, &action_helper_0218628c);

void action_helper_02187c1c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6098, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6090,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x608c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6094, 3.40282347e+38f);
}
BOTW_EXPORT(0x02187c1c, &action_helper_02187c1c);

void action_helper_021884d4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x60a8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x60a0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x609c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x60a4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021884d4, &action_helper_021884d4);

void action_helper_02189b00() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x621c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6214,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6210, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6218, 3.40282347e+38f);
}
BOTW_EXPORT(0x02189b00, &action_helper_02189b00);

void action_helper_0218e430() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x67b0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x67a8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x67a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x67ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x0218e430, &action_helper_0218e430);

void action_helper_02195380() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6fb0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6fa8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6fa4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6fac, 3.40282347e+38f);
}
BOTW_EXPORT(0x02195380, &action_helper_02195380);

void action_helper_021971f0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6fe8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6fe0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x6fdc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x6fe4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021971f0, &action_helper_021971f0);

void action_helper_0219c884() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x754c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7544,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x7540, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7548, 3.40282347e+38f);
}
BOTW_EXPORT(0x0219c884, &action_helper_0219c884);

void action_helper_0219de14() {
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7564,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x7560, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x756c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7568, 3.40282347e+38f);
}
BOTW_EXPORT(0x0219de14, &action_helper_0219de14);

void action_helper_0219f790() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x76cc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x76c4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x76c0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x76c8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0219f790, &action_helper_0219f790);

void action_helper_021a1760() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x7978, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7970,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x796c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7974, 3.40282347e+38f);
}
BOTW_EXPORT(0x021a1760, &action_helper_021a1760);

void action_helper_021a1d40() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x7988, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7980,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x797c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7984, 3.40282347e+38f);
}
BOTW_EXPORT(0x021a1d40, &action_helper_021a1d40);

void action_helper_021a3ad8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7fec, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7ff4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7ff8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7ff0, 3.40282347e+38f);
}
BOTW_EXPORT(0x021a3ad8, &action_helper_021a3ad8);

void action_helper_021a3f64() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7fdc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7fe4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7fe8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7fe0, 3.40282347e+38f);
}
BOTW_EXPORT(0x021a3f64, &action_helper_021a3f64);

void action_helper_021a5b14() {
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7e7c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7e80, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7e74, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7e78, 3.40282347e+38f);
}
BOTW_EXPORT(0x021a5b14, &action_helper_021a5b14);

void action_helper_021a692c() {
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7e6c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7e70, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7e64, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7e68, 3.40282347e+38f);
}
BOTW_EXPORT(0x021a692c, &action_helper_021a692c);

void action_helper_021a6f84() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7e54, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7e5c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7e60, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7e58, 3.40282347e+38f);
}
BOTW_EXPORT(0x021a6f84, &action_helper_021a6f84);

void action_helper_021a7478() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7e44, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7e4c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x7e50, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x7e48, 3.40282347e+38f);
}
BOTW_EXPORT(0x021a7478, &action_helper_021a7478);

void action_helper_021b1bb4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6e74, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6e7c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6e80, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6e78, 3.40282347e+38f);
}
BOTW_EXPORT(0x021b1bb4, &action_helper_021b1bb4);

void action_helper_021b77d0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6b70, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6b78,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6b7c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6b74, 3.40282347e+38f);
}
BOTW_EXPORT(0x021b77d0, &action_helper_021b77d0);

void action_helper_021b7a68() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6b60, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6b68,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6b6c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6b64, 3.40282347e+38f);
}
BOTW_EXPORT(0x021b7a68, &action_helper_021b7a68);

void action_helper_021b7d00() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6b50, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6b58,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6b5c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6b54, 3.40282347e+38f);
}
BOTW_EXPORT(0x021b7d00, &action_helper_021b7d00);

void action_helper_021b990c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x69f0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x69f8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x69fc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x69f4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021b990c, &action_helper_021b990c);

void action_helper_021bac38() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x69c0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x69c8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x69cc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x69c4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021bac38, &action_helper_021bac38);

void action_helper_021bb4e8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x69b0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x69b8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x69bc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x69b4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021bb4e8, &action_helper_021bb4e8);

void action_helper_021bbbc8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x69a0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x69a8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x69ac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x69a4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021bbbc8, &action_helper_021bbbc8);

void action_helper_021bc2a8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6990, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6998,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x699c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6994, 3.40282347e+38f);
}
BOTW_EXPORT(0x021bc2a8, &action_helper_021bc2a8);

void action_helper_021bc88c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6980, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6988,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x698c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6984, 3.40282347e+38f);
}
BOTW_EXPORT(0x021bc88c, &action_helper_021bc88c);

void action_helper_021bda80() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6970, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6978,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x697c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6974, 3.40282347e+38f);
}
BOTW_EXPORT(0x021bda80, &action_helper_021bda80);

void action_helper_021be3b8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6960, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6968,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x696c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6964, 3.40282347e+38f);
}
BOTW_EXPORT(0x021be3b8, &action_helper_021be3b8);

void action_helper_021be81c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6950, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6958,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x695c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6954, 3.40282347e+38f);
}
BOTW_EXPORT(0x021be81c, &action_helper_021be81c);

void action_helper_021bf3e0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6940, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6948,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x694c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6944, 3.40282347e+38f);
}
BOTW_EXPORT(0x021bf3e0, &action_helper_021bf3e0);

void action_helper_021bfcd8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6930, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6938,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x693c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6934, 3.40282347e+38f);
}
BOTW_EXPORT(0x021bfcd8, &action_helper_021bfcd8);

void action_helper_021c10b0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x67d0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x67d8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x67dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x67d4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021c10b0, &action_helper_021c10b0);

void action_helper_021c1a7c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x67c0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x67c8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x67cc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x67c4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021c1a7c, &action_helper_021c1a7c);

void action_helper_021c22b4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x67b0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x67b8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x67bc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x67b4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021c22b4, &action_helper_021c22b4);

void action_helper_021c28d4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6790, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6798,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x679c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6794, 3.40282347e+38f);
}
BOTW_EXPORT(0x021c28d4, &action_helper_021c28d4);

void action_helper_021c2f0c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6770, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6778,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x677c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6774, 3.40282347e+38f);
}
BOTW_EXPORT(0x021c2f0c, &action_helper_021c2f0c);

void action_helper_021c3564() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6760, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6768,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x676c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6764, 3.40282347e+38f);
}
BOTW_EXPORT(0x021c3564, &action_helper_021c3564);

void action_helper_021c52ec() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x65f0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x65f8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x65fc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x65f4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021c52ec, &action_helper_021c52ec);

void action_helper_021c67e8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x65e0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x65e8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x65ec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x65e4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021c67e8, &action_helper_021c67e8);

void action_helper_021ca030() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x65a0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x65a8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x65ac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x65a4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ca030, &action_helper_021ca030);

void action_helper_021ca8ac() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6590, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6598,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x659c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6594, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ca8ac, &action_helper_021ca8ac);

void action_helper_021cd890() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6534, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x653c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6540, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6538, 3.40282347e+38f);
}
BOTW_EXPORT(0x021cd890, &action_helper_021cd890);

void action_helper_021ceb58() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x63c0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x63c8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x63cc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x63c4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ceb58, &action_helper_021ceb58);

void action_helper_021d089c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x60fc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6104,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6108, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6100, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d089c, &action_helper_021d089c);

void action_helper_021d2140() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f8c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f94,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f90, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d2140, &action_helper_021d2140);

void action_helper_021d363c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f7c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f84,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f88, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f80, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d363c, &action_helper_021d363c);

void action_helper_021d38c8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f6c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f74,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f78, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f70, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d38c8, &action_helper_021d38c8);

void action_helper_021d51bc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f10, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f18,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5f1c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5f14, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d51bc, &action_helper_021d51bc);

void action_helper_021d7f1c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5e78, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5e80,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5e84, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5e7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d7f1c, &action_helper_021d7f1c);

void action_helper_021d9234() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5e40, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5e48,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5e4c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5e44, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d9234, &action_helper_021d9234);

void action_helper_021d9f78() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5ce0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ce8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5cec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5ce4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021d9f78, &action_helper_021d9f78);

void action_helper_021dc074() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5c74, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5c7c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5c80, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5c78, 3.40282347e+38f);
}
BOTW_EXPORT(0x021dc074, &action_helper_021dc074);

void action_helper_021dc5cc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5c50, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5c58,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5c5c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5c54, 3.40282347e+38f);
}
BOTW_EXPORT(0x021dc5cc, &action_helper_021dc5cc);

void action_helper_021dca18() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5c40, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5c48,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5c4c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5c44, 3.40282347e+38f);
}
BOTW_EXPORT(0x021dca18, &action_helper_021dca18);

void action_helper_021ded5c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x580c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5814,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5818, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5810, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ded5c, &action_helper_021ded5c);

void action_helper_021df048() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x57fc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5804,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5808, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5800, 3.40282347e+38f);
}
BOTW_EXPORT(0x021df048, &action_helper_021df048);

void action_helper_021e00f4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x57d8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x57e0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x57e4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x57dc, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e00f4, &action_helper_021e00f4);

void action_helper_021e1d8c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5518, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5520,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5524, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x551c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e1d8c, &action_helper_021e1d8c);

void action_helper_021e264c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5508, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5510,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5514, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x550c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e264c, &action_helper_021e264c);

void action_helper_021e29f8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54f8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5500,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5504, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54fc, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e29f8, &action_helper_021e29f8);

void action_helper_021e3514() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54d4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54dc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54e0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54d8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e3514, &action_helper_021e3514);

void action_helper_021e3914() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54c4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54cc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54c8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e3914, &action_helper_021e3914);

void action_helper_021e3d10() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54b4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54bc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54c0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54b8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e3d10, &action_helper_021e3d10);

void action_helper_021e3ff8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54a4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54ac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x54b0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x54a8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e3ff8, &action_helper_021e3ff8);

void action_helper_021e57ec() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5458, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5460,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5464, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x545c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e57ec, &action_helper_021e57ec);

void action_helper_021e5c24() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5448, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5450,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5454, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x544c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e5c24, &action_helper_021e5c24);

void action_helper_021e6570() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5424, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x542c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5430, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5428, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e6570, &action_helper_021e6570);

void action_helper_021e6c60() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5414, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x541c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5420, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5418, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e6c60, &action_helper_021e6c60);

void action_helper_021e720c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5404, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x540c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5410, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5408, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e720c, &action_helper_021e720c);

void action_helper_021e7898() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53f4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x53fc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5400, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x53f8, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e7898, &action_helper_021e7898);

void action_helper_021e8234() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53d0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x53d8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x53d4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e8234, &action_helper_021e8234);

void action_helper_021e8764() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53c0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x53c8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53cc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x53c4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e8764, &action_helper_021e8764);

void action_helper_021e8ce0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53b0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x53b8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53bc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x53b4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e8ce0, &action_helper_021e8ce0);

void action_helper_021e97a4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x537c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5384,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5388, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5380, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e97a4, &action_helper_021e97a4);

u32 action_helper_021ead14(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x2c, 0x1c, detail::addOffset(arg_p0, 0x28));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    return val_1;
}
BOTW_EXPORT(0x021ead14, &action_helper_021ead14);

void action_helper_021ecbf4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5244, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x524c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5250, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5248, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ecbf4, &action_helper_021ecbf4);

void action_helper_021ed8a8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x50d0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x50d8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x50dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x50d4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ed8a8, &action_helper_021ed8a8);

void action_helper_021f72ec() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x476c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4774,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4778, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4770, 3.40282347e+38f);
}
BOTW_EXPORT(0x021f72ec, &action_helper_021f72ec);

void action_helper_021f9bd8() {
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x45b8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x45bc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x45b0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x45b4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021f9bd8, &action_helper_021f9bd8);

void action_helper_021faec0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x457c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4584,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4588, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4580, 3.40282347e+38f);
}
BOTW_EXPORT(0x021faec0, &action_helper_021faec0);

void action_helper_021fb904() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x456c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4574,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4578, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4570, 3.40282347e+38f);
}
BOTW_EXPORT(0x021fb904, &action_helper_021fb904);

void action_helper_021fcbc4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x450c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4514,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4518, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4510, 3.40282347e+38f);
}
BOTW_EXPORT(0x021fcbc4, &action_helper_021fcbc4);

void action_helper_021feb7c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x40ec, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x40f4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x40f8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x40f0, 3.40282347e+38f);
}
BOTW_EXPORT(0x021feb7c, &action_helper_021feb7c);

u32 action_helper_021feefc(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x2c, 0x1c, detail::addOffset(arg_p0, 0x28));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    return val_1;
}
BOTW_EXPORT(0x021feefc, &action_helper_021feefc);

void action_helper_021ffcd4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3f78, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3f80,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3f84, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3f7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ffcd4, &action_helper_021ffcd4);

u32 action_helper_02200264(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 < 0x1u) {
        return 0x2000u;
    } else {
        if (val_2 == 0x1u) {
            return 0x10u;
        } else {
            if (val_2 == 0x3u) {
                return 0x800u;
            } else {
                return 0x8000u;
            }
        }
    }
}
BOTW_EXPORT(0x02200264, &action_helper_02200264);

void action_helper_022027e8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3cb4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3cbc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3cc0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3cb8, 3.40282347e+38f);
}
BOTW_EXPORT(0x022027e8, &action_helper_022027e8);

void action_helper_02203788() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c50, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3c58,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c5c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3c54, 3.40282347e+38f);
}
BOTW_EXPORT(0x02203788, &action_helper_02203788);

void action_helper_02205dc4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3bf4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3bfc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c00, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3bf8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02205dc4, &action_helper_02205dc4);

void action_helper_02206efc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3bbc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3bc4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3bc8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3bc0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02206efc, &action_helper_02206efc);

void action_helper_02207518() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3bac, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3bb4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3bb8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3bb0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02207518, &action_helper_02207518);

void action_helper_02209584() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3894, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x389c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x38a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3898, 3.40282347e+38f);
}
BOTW_EXPORT(0x02209584, &action_helper_02209584);

void action_helper_0220bfa4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3724, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x372c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3730, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3728, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220bfa4, &action_helper_0220bfa4);

void action_helper_0220c3a4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3714, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x371c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3720, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3718, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220c3a4, &action_helper_0220c3a4);

void action_helper_0220ce58() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x35b4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x35bc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x35c0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x35b8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220ce58, &action_helper_0220ce58);

void action_helper_0220d76c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x357c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3584,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3588, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3580, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220d76c, &action_helper_0220d76c);

void action_helper_0220e22c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3544, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x354c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3550, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3548, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220e22c, &action_helper_0220e22c);

void action_helper_0220e5cc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3534, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x353c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3540, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3538, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220e5cc, &action_helper_0220e5cc);

void action_helper_0220ea8c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3514, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x351c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3520, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3518, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220ea8c, &action_helper_0220ea8c);

void action_helper_0220f13c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3394, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x339c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x33a0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3398, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220f13c, &action_helper_0220f13c);

void action_helper_02210c08() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x334c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3354,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3358, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3350, 3.40282347e+38f);
}
BOTW_EXPORT(0x02210c08, &action_helper_02210c08);

void action_helper_02211268() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x333c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3344,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3348, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3340, 3.40282347e+38f);
}
BOTW_EXPORT(0x02211268, &action_helper_02211268);

void action_helper_022116ac() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x332c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3334,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3338, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3330, 3.40282347e+38f);
}
BOTW_EXPORT(0x022116ac, &action_helper_022116ac);

void action_helper_022128b8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x31b8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x31c0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x31c4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x31bc, 3.40282347e+38f);
}
BOTW_EXPORT(0x022128b8, &action_helper_022128b8);

void action_helper_02212c08() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x31a8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x31b0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x31b4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x31ac, 3.40282347e+38f);
}
BOTW_EXPORT(0x02212c08, &action_helper_02212c08);

void action_helper_02213850() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3164, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x316c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3170, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3168, 3.40282347e+38f);
}
BOTW_EXPORT(0x02213850, &action_helper_02213850);

void action_helper_022155c4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e9c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2ea4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2ea8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2ea0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022155c4, &action_helper_022155c4);

void action_helper_02217044() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e3c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e44,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e48, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e40, 3.40282347e+38f);
}
BOTW_EXPORT(0x02217044, &action_helper_02217044);

void action_helper_02217390() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e2c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e34,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e38, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e30, 3.40282347e+38f);
}
BOTW_EXPORT(0x02217390, &action_helper_02217390);

void action_helper_02218320() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e08, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e10,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2e14, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2e0c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02218320, &action_helper_02218320);

void action_helper_022195a8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c74, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c7c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c80, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c78, 3.40282347e+38f);
}
BOTW_EXPORT(0x022195a8, &action_helper_022195a8);

void action_helper_02219cd4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c3c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c44,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c48, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c40, 3.40282347e+38f);
}
BOTW_EXPORT(0x02219cd4, &action_helper_02219cd4);

void action_helper_0221a060() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c2c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c34,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c38, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c30, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221a060, &action_helper_0221a060);

void action_helper_0221a350() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c0c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c14,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2c18, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2c10, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221a350, &action_helper_0221a350);

void action_helper_0221abd8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2a8c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2a94,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2a98, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2a90, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221abd8, &action_helper_0221abd8);

void action_helper_0221b3fc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2a7c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2a84,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2a88, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2a80, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221b3fc, &action_helper_0221b3fc);

void action_helper_0221c358() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x28dc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x28e4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x28e8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x28e0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221c358, &action_helper_0221c358);

void action_helper_0221d474() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2748, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2750,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2754, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x274c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221d474, &action_helper_0221d474);

void action_helper_0221d74c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2738, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2740,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2744, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x273c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0221d74c, &action_helper_0221d74c);

void action_helper_02223728() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23b8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x23c0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23c4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x23bc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02223728, &action_helper_02223728);

void action_helper_022255bc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x20ac, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x20b4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x20b8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x20b0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022255bc, &action_helper_022255bc);

void action_helper_02225eb0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x208c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2094,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x2098, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x2090, 3.40282347e+38f);
}
BOTW_EXPORT(0x02225eb0, &action_helper_02225eb0);

void action_helper_02227d48() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1ed0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1ed8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1edc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1ed4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02227d48, &action_helper_02227d48);

void action_helper_02228000() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1ec0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1ec8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1ecc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1ec4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02228000, &action_helper_02228000);

void action_helper_02228434() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1eb0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1eb8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1ebc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1eb4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02228434, &action_helper_02228434);

void action_helper_022286d8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1ea0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1ea8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1eac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1ea4, 3.40282347e+38f);
}
BOTW_EXPORT(0x022286d8, &action_helper_022286d8);

void action_helper_0222f6a8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b50, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1b58,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b5c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1b54, 3.40282347e+38f);
}
BOTW_EXPORT(0x0222f6a8, &action_helper_0222f6a8);

void action_helper_022305cc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b40, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1b48,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b4c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1b44, 3.40282347e+38f);
}
BOTW_EXPORT(0x022305cc, &action_helper_022305cc);

void action_helper_02232d84() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x19bc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x19c4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x19c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x19c0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02232d84, &action_helper_02232d84);
} // namespace uking::action
