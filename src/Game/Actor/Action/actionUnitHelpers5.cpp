// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_0206c930(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x03621440u, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_3 = detail::readField<u32>(arg_p0, 0x24);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x28);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
    u32 val_6 = detail::readField<u32>(arg_p0, 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_5);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_7);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_8);
    botw::abi::call<void>(0x0379864cu, val_1, detail::addOffset(stack_buf.ptr(), 0x34));
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, (val_1 + 0x3d4u));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_11);
    u32 gval_12 = detail::readGlobal<u32>(0x1047b444u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    detail::writeField<u8>(stack_buf.ptr(), 0x25, static_cast<u8>(0x1u));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_13);
    botw::abi::call<void>(0x0361fbb8u, gval_12, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x0206c930, &action_helper_0206c930);

f32 action_helper_020b72d8(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x020bbbd8u, arg_p0);
    if (res_1 == 0x0u) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x10);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
        return fval_3;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x024c49e4u, res_1);
        if (res_4 == 0x0u) {
            u32 val_5 = detail::readField<u32>(arg_p0, 0x10);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
            return fval_6;
        } else {
            u8 flag_7 = detail::readField<u8>(detail::globalPtr(res_4), 0x86);
            if (static_cast<u32>(flag_7) == 0x0u) {
                u8 flag_8 = detail::readField<u8>(detail::globalPtr(res_4), 0x85);
                if (static_cast<u32>(flag_8) == 0x0u) {
                    u32 val_9 = detail::readField<u32>(arg_p0, 0x10);
                    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
                    return fval_10;
                } else {
                    return 0.0f;
                }
            } else {
                u32 val_11 = detail::readField<u32>(arg_p0, 0x10);
                f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
                return static_cast<f32>(fval_12 * 0.5f);
            }
        }
    }
}
BOTW_EXPORT(0x020b72d8, &action_helper_020b72d8);

void action_helper_0214fe7c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x2c), val_1);
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_2);
    f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_4);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_3 * 0.00111111114f));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_6);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_5 * 0.00111111114f));
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_10);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_8 * 0.00111111114f));
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    u32 val_12 = detail::readField<u32>(arg_p0, 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_11);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
    botw::abi::call<void>(0x02b74230u, val_9, fval_13);
}
BOTW_EXPORT(0x0214fe7c, &action_helper_0214fe7c);

void action_helper_0238c5d8(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 gfval_1 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_2)));
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_1)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_4);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_6);
    botw::abi::call<void>(0x02b73c60u, arg_u1, detail::addOffset(stack_buf.ptr(), 0x14),
                          0.200000003f);
    botw::abi::call<void>(0x02b744a0u, arg_u1, 0.200000003f);
}
BOTW_EXPORT(0x0238c5d8, &action_helper_0238c5d8);

u32 action_helper_0244682c(void* arg_p0, u32 arg_u1) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x023fe8ecu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x18, 0x0u);
        detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0x100b709cu);
        if (detail::addOffset(arg_p0, 0x20) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x20), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x20), 0x8, -1.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x20), 0x4, 0.0f);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_2 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_2), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_2), 0x8, -1.0f);
                detail::writeField<f32>(detail::globalPtr(res_2), 0x4, 0.0f);
            }
        }
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x023fe8ecu, res_3, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x18, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x1c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x100b709cu);
            if ((res_3 + 0x20u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_3 + 0x20u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_3 + 0x20u)), 0x8, -1.0f);
                detail::writeField<f32>(detail::globalPtr((res_3 + 0x20u)), 0x4, 0.0f);
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_5), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_5), 0x8, -1.0f);
                    detail::writeField<f32>(detail::globalPtr(res_5), 0x4, 0.0f);
                }
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x0244682c, &action_helper_0244682c);

u32 action_helper_0327ff84(void* arg_p0, u32 arg_u1) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0327ee50u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1029ee78u);
        detail::writeField<u32>(arg_p0, 0x18, 0x1029efa8u);
        detail::writeField<u32>(arg_p0, 0x28, 0x0u);
        detail::writeField<u32>(arg_p0, 0x24, 0x0u);
        detail::writeField<u32>(arg_p0, 0x20, 0x0u);
        detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
        if (detail::addOffset(arg_p0, 0x2c) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x2c), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x2c), 0x0, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
            }
        }
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x34u);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x0327ee50u, res_3, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x1029ee78u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x18, 0x1029efa8u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x28, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x24, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x20, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x1c, 0x0u);
            if ((res_3 + 0x2cu) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x2cu)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x2cu)), 0x0, 0x0u);
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                }
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x0327ff84, &action_helper_0327ff84);

u32 action_helper_034fcff4(u32 arg_u0, u32 arg_u1, u32 arg_u2) {
    (void)arg_u0;
    (void)arg_u2;
    u32 res_1 = botw::abi::call<u32>(0x037d36f8u, arg_u1);
    u32 mval_4 = 0u;
    if (res_1 == 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x1046c8b0u);
        u32 res_3 = botw::abi::call<u32>(0x030aa420u, gval_2, res_1);
        mval_4 = res_3;
    }
    u32 res_5 = botw::abi::call<u32>(0x0308e5f8u, 0x20u, res_1, arg_u2);
    u32 mval_7 = 0u;
    if (res_5 == 0x0u) {
        mval_7 = res_5;
    } else {
        u32 res_6 = botw::abi::call<u32>(0x037e591cu, res_5);
        mval_7 = res_6;
    }
    if (!(mval_4 == 0x1u)) {
        u32 gval_8 = detail::readGlobal<u32>(0x1046c8b0u);
        botw::abi::call<void>(0x030aa420u, gval_8, mval_4);
    }
    return mval_7;
}
BOTW_EXPORT(0x034fcff4, &action_helper_034fcff4);

u32 action_helper_020b7d6c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x148);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x140);
    if (static_cast<s32>(val_1) < static_cast<s32>(val_2)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x144);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x140);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x13c);
        detail::writeField<u32>(arg_p0, 0x148, (val_1 + 0x1u));
        u32 mval_6 = 0u;
        if (static_cast<s32>((val_3 + val_1)) < static_cast<s32>(val_4)) {
            mval_6 = (val_3 + val_1);
        } else {
            mval_6 = ((val_3 + val_1) - val_4);
        }
        detail::writeGuest<u32>(val_5 + ((mval_6 << 5u) & 0xffffffe0u), 0x0u);
        detail::writeField<u32>(detail::globalPtr((val_5 + ((mval_6 << 5u) & 0xffffffe0u))), 0x4,
                                detail::guestAddrOf(detail::addOffset(arg_p0, 0xb4)));
        return (val_5 + ((mval_6 << 5u) & 0xffffffe0u));
    } else {
        if (static_cast<s32>(val_1) <= static_cast<s32>(0x0u)) {
            detail::writeField<u32>(nullptr, 0x0, 0x0u);
            detail::writeField<u32>(nullptr, 0x4,
                                    detail::guestAddrOf(detail::addOffset(arg_p0, 0xb4)));
            return 0x0u;
        } else {
            u32 val_7 = detail::readField<u32>(arg_p0, 0x144);
            u32 val_8 = detail::readField<u32>(arg_p0, 0x140);
            detail::writeField<u32>(arg_p0, 0x144, (val_7 + 0x1u));
            u32 val_9 = detail::readField<u32>(arg_p0, 0x148);
            if (!(static_cast<s32>((val_7 + 0x1u)) < static_cast<s32>(val_8))) {
                detail::writeField<u32>(arg_p0, 0x144, 0x0u);
            }
            detail::writeField<u32>(arg_p0, 0x148, (val_9 - 0x1u));
            if (static_cast<s32>((val_9 - 0x1u)) < static_cast<s32>(val_8)) {
                u32 val_10 = detail::readField<u32>(arg_p0, 0x144);
                u32 val_11 = detail::readField<u32>(arg_p0, 0x140);
                u32 val_12 = detail::readField<u32>(arg_p0, 0x13c);
                detail::writeField<u32>(arg_p0, 0x148, ((val_9 - 0x1u) + 0x1u));
                u32 mval_13 = 0u;
                if (static_cast<s32>((val_10 + (val_9 - 0x1u))) < static_cast<s32>(val_11)) {
                    mval_13 = (val_10 + (val_9 - 0x1u));
                } else {
                    mval_13 = ((val_10 + (val_9 - 0x1u)) - val_11);
                }
                detail::writeGuest<u32>(val_12 + ((mval_13 << 5u) & 0xffffffe0u), 0x0u);
                detail::writeField<u32>(
                    detail::globalPtr((val_12 + ((mval_13 << 5u) & 0xffffffe0u))), 0x4,
                    detail::guestAddrOf(detail::addOffset(arg_p0, 0xb4)));
                return (val_12 + ((mval_13 << 5u) & 0xffffffe0u));
            } else {
                detail::writeField<u32>(nullptr, 0x0, 0x0u);
                detail::writeField<u32>(nullptr, 0x4,
                                        detail::guestAddrOf(detail::addOffset(arg_p0, 0xb4)));
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x020b7d6c, &action_helper_020b7d6c);

void action_helper_020bb378(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallAt<void>(arg_p0, 0xc, 0x104);
    botw::abi::call<void>(0x020baa70u, arg_p0);
    botw::abi::call<void>(0x020babd8u, arg_p0);
    u32 res_4 = botw::abi::call<u32>(0x020baef0u, arg_p0);
    u32 gval_5 = detail::readGlobal<u32>(0x1047c258u);
    u32 res_6 = botw::abi::call<u32>(0x020077c4u, res_4);
    u32 val_7 = detail::readField<u32>(
        detail::globalPtr((((res_6 << 2u) & 0xfffffffcu) + 0x10550000u)), -0x5460);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_7);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 mval_9 = 0u;
    if (val_8 >= 0x3u) {
        mval_9 = (gval_5 + 0xd8u);
    } else {
        mval_9 = ((gval_5 + 0xd8u) + ((val_8 << 2u) & 0xfffffffcu));
    }
    u32 val_10 = detail::readField<u32>(detail::globalPtr(mval_9), 0x0);
    f32 fval_11 = detail::readField<f32>(arg_p0, 0x20);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    detail::writeField<f32>(arg_p0, 0x20, static_cast<f32>(fval_11 + fval_12));
}
BOTW_EXPORT(0x020bb378, &action_helper_020bb378);

void action_helper_021eb588(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(static_cast<f32>(fval_2 - 1.0f))) {
        f32 gfval_3 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_4 = detail::readGlobal<f32>(0x10549decu);
        f32 gfval_5 = detail::readGlobal<f32>(0x10549df0u);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_3)));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_4)));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_5)));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_7);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
        botw::abi::call<void>(0x02b74230u, val_6, fval_10);
    } else {
        if (!(!(static_cast<f64>(static_cast<f32>(fval_2 - 1.0f)) >
                static_cast<f64>(1.1920929e-07f)))) {
            f32 gfval_11 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_12 = detail::readGlobal<f32>(0x10549decu);
            f32 gfval_13 = detail::readGlobal<f32>(0x10549df0u);
            u32 val_14 = detail::readField<u32>(arg_p0, 0x0);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_11)));
            u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_12)));
            u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_13)));
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_16);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_17);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_15);
            f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
            botw::abi::call<void>(0x02b74230u, val_14, fval_18);
        }
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
}
BOTW_EXPORT(0x021eb588, &action_helper_021eb588);

u32 action_helper_02221658(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02b62bc8u, val_1);
    if (res_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0x3c);
        u32 mval_6 = 0u;
        if (res_3 != 0x3u) {
            mval_6 = 0x0u;
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0x4c, 0x0u);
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
}
BOTW_EXPORT(0x02221658, &action_helper_02221658);

u32 action_helper_02262a74(void* arg_p0) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x0, 0x10263a00u);
            detail::writeField<u32>(arg_p0, 0x4, 0x10263910u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x10263910u);
            }
        }
        if (detail::addOffset(arg_p0, 0x8) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x8), 0x0, 0x10263a00u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x8), 0x4, 0x10263910u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
            }
        }
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x10u);
        if (!(res_3 == 0x0u)) {
            if (res_3 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
            } else {
                u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_4 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                }
            }
            if ((res_3 + 0x8u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x8u)), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x8u)), 0x4, 0x10263910u);
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x10263910u);
                }
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x02262a74, &action_helper_02262a74);

void action_helper_0226631c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344bac4u, res_2);
        botw::abi::call<void>(0x0344e880u, res_2, 0x0u);
        botw::abi::call<void>(0x0344a2b8u, res_2, 1.0f);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x4c);
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
        if (!(static_cast<u32>(flag_6) != 0x0u)) {
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
            detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_7 & 0xffffffdfu));
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x8u);
            botw::abi::call<void>(0x0344baccu, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        }
    }
}
BOTW_EXPORT(0x0226631c, &action_helper_0226631c);

void action_helper_02324b88(void* arg_p0) {
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x10c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<u32>(flag_4) == static_cast<u32>(gflag_3))) {
        u32 res_5 = detail::vcallAt<u32>(arg_p0, 0xc, 0x10c);
        detail::vcallAt<void>(detail::globalPtr(res_5), 0x4, 0x1c);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_5), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_6, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x02324b88, &action_helper_02324b88);

void action_helper_02327a88(void* arg_p0) {
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x11c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<u32>(flag_4) == static_cast<u32>(gflag_3))) {
        u32 res_5 = detail::vcallAt<u32>(arg_p0, 0xc, 0x11c);
        detail::vcallAt<void>(detail::globalPtr(res_5), 0x4, 0x1c);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_5), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_6, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x02327a88, &action_helper_02327a88);

void action_helper_0235f614(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02d68e38u, val_1, detail::addOffset(arg_p0, 0x2c), 2.0f);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_3);
    detail::vcallWithThis<void>(arg_p0, 0x88, 0x1c, detail::addOffset(arg_p0, 0x84));
    u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x84);
    botw::abi::call<void>(0x02d4ad40u, val_4, val_5, 0x1u, 0.0f);
    botw::abi::call<void>(0x030ea2ccu, arg_p0);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x1ae8, 0.0f);
}
BOTW_EXPORT(0x0235f614, &action_helper_0235f614);

void action_helper_0238f3e0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x84);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (!(val_2 != 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02c1b6c0u, val_3, 0x0u);
        u32 mval_9 = 0u;
        if (res_4 != 0x0u) {
            mval_9 = 0x1u;
        } else {
            u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_6 = botw::abi::call<u32>(0x02c1b5c4u, val_5, 0x0u);
            u32 mval_7 = 0u;
            if (res_6 != 0x0u) {
                mval_7 = 0x1u;
            } else {
                mval_7 = 0x0u;
            }
            mval_9 = mval_7;
        }
        if (!((mval_9 & 0xffu) == 0x0u)) {
            u8 flag_10 = detail::readField<u8>(arg_p0, 0xf5);
            if (!(static_cast<u32>(flag_10) != 0x0u)) {
                u32 val_11 = detail::readField<u32>(arg_p0, 0x0);
                botw::abi::call<void>(0x0383e968u, val_11, 0x100969d4u, 0x2u,
                                      detail::addOffset(arg_p0, 0x108));
            }
        }
        detail::writeField<u8>(arg_p0, 0xf5, static_cast<u8>((mval_9 & 0xffu)));
    }
}
BOTW_EXPORT(0x0238f3e0, &action_helper_0238f3e0);

void action_helper_02433294(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x58);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x5c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(arg_p0, 0x24, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(arg_p0, 0x28, val_4);
    u32 gval_5 = detail::readGlobal<u32>(0x10549dd0u);
    detail::writeField<u32>(arg_p0, 0x2c, gval_5);
    u32 gval_6 = detail::readGlobal<u32>(0x10549dd4u);
    detail::writeField<u32>(arg_p0, 0x30, gval_6);
    u32 gval_7 = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(arg_p0, 0x34, gval_7);
    u32 gval_8 = detail::readGlobal<u32>(0x10549dd0u);
    detail::writeField<u32>(arg_p0, 0x4c, gval_8);
    u32 gval_9 = detail::readGlobal<u32>(0x10549dd4u);
    u32 val_10 = detail::readField<u32>(arg_p0, 0x64);
    detail::writeField<u32>(arg_p0, 0x50, gval_9);
    u32 gval_11 = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u8>(arg_p0, 0x38, static_cast<u8>(0x0u));
    detail::writeField<u32>(arg_p0, 0x54, gval_11);
    u8 flag_12 = detail::readField<u8>(detail::globalPtr(val_10), 0x0);
    detail::writeField<u8>(arg_p0, 0x39, static_cast<u8>(static_cast<u32>(flag_12)));
    botw::abi::call<void>(0x030b0cb8u, detail::addOffset(arg_p0, 0x3c),
                          detail::addOffset(arg_p0, 0x68));
    botw::abi::call<void>(0x030b0cb8u, detail::addOffset(arg_p0, 0x44),
                          detail::addOffset(arg_p0, 0x70));
}
BOTW_EXPORT(0x02433294, &action_helper_02433294);

void action_helper_0247370c(void* arg_p0) {
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x13c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<u32>(flag_4) == static_cast<u32>(gflag_3))) {
        u32 res_5 = detail::vcallAt<u32>(arg_p0, 0xc, 0x13c);
        detail::vcallAt<void>(detail::globalPtr(res_5), 0x4, 0x1c);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_5), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_6, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x0247370c, &action_helper_0247370c);

void action_helper_02bbdd3c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1e0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1e4);
    u32 res_5 = botw::abi::call<u32>(0x02e58adcu, detail::addOffset(arg_p0, 0x238),
                                     detail::addOffset(arg_p0, 0x23c),
                                     detail::readField<f32>(detail::globalPtr(val_1), 0x0),
                                     detail::readField<f32>(detail::globalPtr(val_2), 0x0));
    u32 val_6 = detail::readField<u32>(arg_p0, 0x1f0);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    u32 val_8 = detail::readField<u32>(arg_p0, 0x1f8);
    detail::writeField<f32>(
        arg_p0, 0x240,
        static_cast<f32>(((static_cast<f64>(fval_7)) >= 0.0 ? (static_cast<f64>(fval_7))
                                                            : (static_cast<f64>(0.0f)))));
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    f32 fres_10 =
        botw::abi::call<f32>(0x02e58b34u, res_5, static_cast<f32>(fval_9 * 0.0174532924f));
    u32 val_11 = detail::readField<u32>(arg_p0, 0x1f4);
    detail::writeField<f32>(arg_p0, 0x244, fres_10);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
    detail::writeField<f32>(
        arg_p0, 0x248,
        static_cast<f32>(((static_cast<f64>(fval_12)) >= 0.0 ? (static_cast<f64>(fval_12))
                                                             : (static_cast<f64>(0.0f)))));
}
BOTW_EXPORT(0x02bbdd3c, &action_helper_02bbdd3c);

void action_helper_02ce2594(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x8dc);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x8dc, (val_2 | 0x2u));
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x8ec);
    detail::writeField<u32>(detail::globalPtr(val_3), 0x8ec, (val_4 & 0xfffffffeu));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
    if (!(res_6 == 0x0u)) {
        botw::abi::call<void>(0x0344a3e8u, res_6, 0x1u);
        u32 val_7 = detail::readField<u32>(arg_p0, 0x14);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
        botw::abi::call<void>(0x0344e840u, res_6, fval_8);
    }
    u32 val_10 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_11 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    detail::writeField<f32>(detail::globalPtr(val_11), 0x1ae4, fval_12);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    detail::writeField<f32>(detail::globalPtr(val_11), 0x1ae8, fval_13);
    u32 val_14 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_14);
}
BOTW_EXPORT(0x02ce2594, &action_helper_02ce2594);

void action_helper_02068408(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x2ab);
    if (!(static_cast<u32>(flag_1) != 0x0u)) {
        detail::writeField<u8>(arg_p0, 0x2ab, static_cast<u8>(0x1u));
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        detail::vcallWithThis<void>(arg_p0, 0x740, 0x1c, detail::addOffset(arg_p0, 0x73c));
        botw::abi::call<void>(0x0383e968u, val_2, detail::readField<u32>(arg_p0, 0x73c), 0x2u,
                              detail::addOffset(arg_p0, 0x238));
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        detail::vcallWithThis<void>(arg_p0, 0x78c, 0x1c, detail::addOffset(arg_p0, 0x788));
        botw::abi::call<void>(0x0383e968u, val_6, detail::readField<u32>(arg_p0, 0x788), 0x2u,
                              detail::addOffset(arg_p0, 0x248));
    }
}
BOTW_EXPORT(0x02068408, &action_helper_02068408);

void action_helper_02110e1c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x20);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x24);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x2c);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x28);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_1 * fval_3));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_2 * fval_3));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_6);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_4 * fval_3));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_8);
    botw::abi::call<void>(0x03489708u, val_5, detail::addOffset(stack_buf.ptr(), 0x14),
                          1.1920929e-07f);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x34);
    botw::abi::call<void>(0x03489708u, val_9, detail::addOffset(stack_buf.ptr(), 0x14),
                          1.1920929e-07f);
}
BOTW_EXPORT(0x02110e1c, &action_helper_02110e1c);

u32 action_helper_0218f154(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003abbcu);
    }
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    u32 mval_8 = 0u;
    if (mval_5 == 0x0u) {
        mval_8 = 0x0u;
    } else {
        u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_5), 0x768);
        u32 mval_7 = 0u;
        if (val_6 != 0x9u) {
            mval_7 = 0x0u;
        } else {
            mval_7 = 0x1u;
        }
        mval_8 = mval_7;
    }
    return (mval_8 & 0xffu);
}
BOTW_EXPORT(0x0218f154, &action_helper_0218f154);

u32 action_helper_0219353c(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003b170u);
    }
    if (val_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        if (res_3 == 0x0u) {
            return 0x0u;
        } else {
            if (val_2 != 0x0u) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x894);
                return val_4;
            } else {
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x0219353c, &action_helper_0219353c);

void action_helper_02201dbc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<s32>(val_2) < static_cast<s32>(0x0u))) {
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x58);
        if (!(!(static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f)))) {
            botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x58));
        }
    }
    u32 res_5 = detail::vcallAt<u32>(arg_p0, 0xc, 0x104);
    if (!(res_5 == 0x0u)) {
        u32 res_6 =
            detail::vcallAt<u32>(arg_p0, 0xc, 0x10c, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_6 == 0x0u)) {
            botw::abi::call<void>(0x02201c00u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
        }
    }
}
BOTW_EXPORT(0x02201dbc, &action_helper_02201dbc);

void action_helper_02268638(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    detail::vcallWithThis<void>(arg_p0, 0x34, 0x1c, detail::addOffset(arg_p0, 0x30));
    u32 val_6 = detail::readField<u32>(arg_p0, 0x30);
    u32 res_7 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, val_6);
    if (!(res_7 == 0x0u)) {
        botw::abi::call<void>(0x02c199ecu, res_7, 0x0u);
        botw::abi::call<void>(0x02c1a140u, res_7, 0x0u);
    }
}
BOTW_EXPORT(0x02268638, &action_helper_02268638);

u32 action_helper_022f6ef4(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x1007c680u);
    }
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    u32 mval_8 = 0u;
    if (mval_5 == 0x0u) {
        mval_8 = 0x0u;
    } else {
        u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_5), 0xa0c);
        u32 mval_7 = 0u;
        if (((val_6 >> 16u) & 0x1u) == 0x0u) {
            mval_7 = 0x0u;
        } else {
            mval_7 = 0x1u;
        }
        mval_8 = mval_7;
    }
    return (mval_8 & 0xffu);
}
BOTW_EXPORT(0x022f6ef4, &action_helper_022f6ef4);

void action_helper_02312eb8(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x3a0);
    if (!(res_2 == 0x0u)) {
        if (!(val_4 == 0x0u)) {
            u32 mval_5 = 0u;
            if (arg_u1 == 0x0u) {
                mval_5 = 0x10082e4cu;
            } else {
                mval_5 = 0x10082e40u;
            }
            detail::writeField<u32>(stack_buf.ptr(), 0x8, mval_5);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            u32 res_6 =
                botw::abi::call<u32>(0x034c39fcu, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(static_cast<s32>(res_6) < static_cast<s32>(0x0u))) {
                botw::abi::call<void>(0x0344a830u, res_2, res_6);
            }
        }
    }
}
BOTW_EXPORT(0x02312eb8, &action_helper_02312eb8);

u32 action_helper_023279ec(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x60);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p1, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    u32 val_5 = detail::readField<u32>(arg_p1, 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
    if (!(static_cast<s32>(val_3) >= static_cast<s32>(val_5))) {
        u32 val_7 = detail::readField<u32>(arg_p1, 0xc);
        if (!(val_7 == 0x0u)) {
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
            detail::writeField<u32>(arg_p1, 0xc, val_8);
        }
        if (!(val_7 == 0x0u)) {
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(detail::globalPtr(val_7), 0x0, val_9);
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(detail::globalPtr(val_7), 0x4, val_10);
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(detail::globalPtr(val_7), 0x8, val_11);
        }
        u32 val_12 = detail::readField<u32>(arg_p1, 0x0);
        u32 val_13 = detail::readField<u32>(arg_p1, 0x4);
        if (!(static_cast<s32>(val_12) >= static_cast<s32>(val_13))) {
            u32 val_14 = detail::readField<u32>(arg_p1, 0x8);
            detail::writeGuest<u32>(((val_12 << 2u) & 0xfffffffcu) + val_14, val_7);
            u32 val_15 = detail::readField<u32>(arg_p1, 0x0);
            detail::writeField<u32>(arg_p1, 0x0, (val_15 + 0x1u));
        }
    }
    u32 val_16 = detail::readField<u32>(arg_p0, 0x24);
    u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x0);
    return val_17;
}
BOTW_EXPORT(0x023279ec, &action_helper_023279ec);

void action_helper_0232d5ec(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x3a0);
    if (!(res_2 == 0x0u)) {
        if (!(val_4 == 0x0u)) {
            u32 mval_5 = 0u;
            if (arg_u1 == 0x0u) {
                mval_5 = 0x10086c3cu;
            } else {
                mval_5 = 0x10086c30u;
            }
            detail::writeField<u32>(stack_buf.ptr(), 0x8, mval_5);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            u32 res_6 =
                botw::abi::call<u32>(0x034c39fcu, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(static_cast<s32>(res_6) < static_cast<s32>(0x0u))) {
                botw::abi::call<void>(0x0344a830u, res_2, res_6);
            }
        }
    }
}
BOTW_EXPORT(0x0232d5ec, &action_helper_0232d5ec);

u32 action_helper_0232f854(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x4c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p1, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    u32 val_5 = detail::readField<u32>(arg_p1, 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
    if (!(static_cast<s32>(val_3) >= static_cast<s32>(val_5))) {
        u32 val_7 = detail::readField<u32>(arg_p1, 0xc);
        if (!(val_7 == 0x0u)) {
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
            detail::writeField<u32>(arg_p1, 0xc, val_8);
        }
        if (!(val_7 == 0x0u)) {
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(detail::globalPtr(val_7), 0x0, val_9);
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(detail::globalPtr(val_7), 0x4, val_10);
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(detail::globalPtr(val_7), 0x8, val_11);
        }
        u32 val_12 = detail::readField<u32>(arg_p1, 0x0);
        u32 val_13 = detail::readField<u32>(arg_p1, 0x4);
        if (!(static_cast<s32>(val_12) >= static_cast<s32>(val_13))) {
            u32 val_14 = detail::readField<u32>(arg_p1, 0x8);
            detail::writeGuest<u32>(((val_12 << 2u) & 0xfffffffcu) + val_14, val_7);
            u32 val_15 = detail::readField<u32>(arg_p1, 0x0);
            detail::writeField<u32>(arg_p1, 0x0, (val_15 + 0x1u));
        }
    }
    u32 val_16 = detail::readField<u32>(arg_p0, 0x24);
    u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x0);
    return val_17;
}
BOTW_EXPORT(0x0232f854, &action_helper_0232f854);

void action_helper_02baf1d8(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xcc);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0xd0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    u32 val_5 = detail::readField<u32>(arg_p0, 0xd4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_2 * 0.0174532924f));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_4 * 0.0174532924f));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_6 * 0.0174532924f));
    botw::abi::call<void>(0x020225b4u, arg_p1, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_7 = detail::readField<u32>(arg_p0, 0xc0);
    u32 val_8 = detail::readField<u32>(arg_p0, 0xc8);
    u32 val_9 = detail::readField<u32>(arg_p0, 0xc4);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
    detail::writeField<f32>(arg_p1, 0x1c, fval_11);
    detail::writeField<f32>(arg_p1, 0xc, fval_12);
    detail::writeField<f32>(arg_p1, 0x2c, fval_10);
}
BOTW_EXPORT(0x02baf1d8, &action_helper_02baf1d8);

u32 action_helper_032606bc(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486328u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486328u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x1048632cu), 0x0, 0x10299844u);
    }
    if (val_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x1048632cu);
        if (res_3 == 0x0u) {
            return 0x0u;
        } else {
            if (val_2 == 0x0u) {
                return 0x0u;
            } else {
                return (val_2 + 0x5c4u);
            }
        }
    }
}
BOTW_EXPORT(0x032606bc, &action_helper_032606bc);

u32 action_helper_03267614(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486348u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486348u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864bcu), 0x0, 0x1029a86cu);
    }
    if (val_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864bcu);
        if (res_3 == 0x0u) {
            return 0x0u;
        } else {
            if (val_2 != 0x0u) {
                return (val_2 + 0x6b0u);
            } else {
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x03267614, &action_helper_03267614);

u32 action_helper_0327fd58(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10492974u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10492974u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10492978u), 0x0, 0x1029ee34u);
    }
    if (val_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10492978u);
        if (res_3 == 0x0u) {
            return 0x0u;
        } else {
            if (val_2 != 0x0u) {
                u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x543);
                return static_cast<u32>(flag_4);
            } else {
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x0327fd58, &action_helper_0327fd58);

u32 action_helper_0208f6cc(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1b5c4u, val_1, 0x0u);
    u32 mval_12 = 0u;
    if (res_2 == 0x0u) {
        mval_12 = 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02c1b650u, val_3, 0x0u);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_4), 0xc);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_4), 0x10);
        f32 fval_7 = detail::readField<f32>(arg_p1, 0x0);
        f32 fval_8 = detail::readField<f32>(arg_p1, 0x4);
        f32 fval_9 = detail::readField<f32>(arg_p1, 0x8);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(res_4), 0x14);
        u32 mval_11 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                  static_cast<f64>(fval_9), static_cast<f64>(fval_10),
                  static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_7 * fval_5) +
                                                    static_cast<f32>(fval_8 * fval_6)))))) <
              static_cast<f64>(0.0f))) {
            mval_11 = 0x0u;
        } else {
            mval_11 = 0x1u;
        }
        mval_12 = mval_11;
    }
    return (mval_12 & 0xffu);
}
BOTW_EXPORT(0x0208f6cc, &action_helper_0208f6cc);

u32 action_helper_020e0040(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (arg_u1 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_1 = botw::abi::call<u32>(0x033a2854u, arg_u1);
        if (res_1 == 0x0u) {
            detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
            detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
            botw::abi::call<void>(0x0339e4d4u, detail::addOffset(stack_buf.ptr(), 0x8), arg_u1);
            u32 res_3 = botw::abi::call<u32>(0x030e01e4u, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            return res_3;
        } else {
            return 0x0u;
        }
    }
}
BOTW_EXPORT(0x020e0040, &action_helper_020e0040);

void action_helper_02106c6c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x5c);
    if (static_cast<f64>(fval_1) > static_cast<f64>(0.0f)) {
        botw::abi::call<void>(0x0379241cu, detail::addOffset(arg_p0, 0x5c), -1.0f);
        return;
    } else {
        botw::abi::call<void>(0x02106a18u, arg_p0);
        u32 val_2 = detail::readField<u32>(arg_p0, 0x14);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_3 ^ 0x80000000u));
        f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(arg_p0, 0x5c, static_cast<f32>((dval_4 - 4503601774854144.0)));
        return;
    }
}
BOTW_EXPORT(0x02106c6c, &action_helper_02106c6c);

u32 action_helper_021ead54(void* arg_p0, u32 arg_u1) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1004cfbcu);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
            }
        }
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x28u);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_3, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x1004cfbcu);
            if ((res_3 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x8, 0x0u);
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x8, 0x0u);
                }
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x021ead54, &action_helper_021ead54);

u32 action_helper_022560f0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10263a00u);
    u32 res_2 = botw::abi::call<u32>(0x02953354u, val_1, 0x29u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u);
    if (res_2 == 0x0u) {
        return 0x0u;
    } else {
        f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(arg_p0, 0x50, fval_3);
        detail::writeField<f32>(arg_p0, 0x54, -1.0f);
        detail::writeField<f32>(arg_p0, 0x4c, fval_3);
        detail::writeField<f32>(arg_p0, 0x24, fval_3);
        return 0x1u;
    }
}
BOTW_EXPORT(0x022560f0, &action_helper_022560f0);

void action_helper_022bfab8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    u32 res_5 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, 0x10074428u);
    if (!(res_5 == 0x0u)) {
        botw::abi::call<void>(0x02c19bfcu, res_5);
    }
    u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_7), 0xe8, 0x30c);
    if (!(res_8 == 0x0u)) {
        u8 flag_9 = detail::readField<u8>(arg_p0, 0x59);
        botw::abi::call<void>(0x031983c8u, res_8, static_cast<u32>(flag_9));
    }
}
BOTW_EXPORT(0x022bfab8, &action_helper_022bfab8);

u32 action_helper_0233ea14(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 gval_2 = detail::readGlobal<u32>(0x1048659cu);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x1048659cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487208u), 0x0, 0x10088fb0u);
    }
    if (val_3 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xc, 0x14, 0x10487208u);
        if (res_4 == 0x0u) {
            return 0x0u;
        } else {
            return val_3;
        }
    }
}
BOTW_EXPORT(0x0233ea14, &action_helper_0233ea14);

void action_helper_02400de0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344a3e8u, res_2, 0x1u);
        u32 val_3 = detail::readField<u32>(arg_p0, 0x18);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        botw::abi::call<void>(0x0344e840u, res_2, fval_4);
    }
    detail::vcallWithThis<void>(arg_p0, 0x20, 0x1c, detail::addOffset(arg_p0, 0x1c));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x1c);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_5, 0x0u, 0x0u, 0x0u, -1.0f);
    detail::writeField<u32>(arg_p0, 0x2c, 0x1u);
}
BOTW_EXPORT(0x02400de0, &action_helper_02400de0);

void action_helper_02bceca4(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0x0u) {
        return;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x02c0fba0u, (res_1 + 0xcb4u), 0x100u);
        detail::writeField<u8>(arg_p0, 0xa9, static_cast<u8>(res_2));
        u32 res_3 = botw::abi::call<u32>(0x02c10658u, (res_1 + 0x550u));
        if (res_3 == 0x0u) {
            detail::writeField<u8>(arg_p0, 0xa8, static_cast<u8>(0x0u));
            botw::abi::call<void>(0x02bce9f0u, arg_p0);
            return;
        } else {
            detail::writeField<u8>(arg_p0, 0xa8, static_cast<u8>(0x1u));
            botw::abi::call<void>(0x02bce744u, arg_p0);
            return;
        }
    }
}
BOTW_EXPORT(0x02bceca4, &action_helper_02bceca4);

void action_helper_02bd02cc(u32 arg_u0) {
    botw::abi::call<void>(0x02bd0298u, (arg_u0 + 0x1a8u), 0x2u);
    u32 res_2 = botw::abi::call<u32>(0x02c0378cu, (arg_u0 + 0x10u));
    if (!(res_2 == 0x0u)) {
        u32 res_3 = botw::abi::call<u32>(0x02c0fba0u, (res_2 + 0xcb4u), 0x2u);
        u32 mval_6 = 0u;
        if (res_3 == 0x0u) {
            mval_6 = 0x0u;
        } else {
            u32 res_4 = botw::abi::call<u32>(0x02c0fbb4u, ((res_2 + 0x550u) + 0x760u), 0x2u);
            u32 mval_5 = 0u;
            if (res_4 == 0x0u) {
                mval_5 = 0x0u;
            } else {
                mval_5 = 0x1u;
            }
            mval_6 = mval_5;
        }
        botw::abi::call<void>(0x02bd02a8u, (arg_u0 + 0x1a8u), 0x2u, (mval_6 & 0xffu));
    }
}
BOTW_EXPORT(0x02bd02cc, &action_helper_02bd02cc);

u32 action_helper_02118d3c(void* arg_p0, u32 arg_u1) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02aa9b78u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1002602cu);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
            }
        }
        botw::abi::call<void>(0x0312534cu, detail::addOffset(arg_p0, 0x1c));
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x02aa9b78u, res_3, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x1002602cu);
            if ((res_3 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x4, 0x0u);
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x0u);
                }
            }
            botw::abi::call<void>(0x0312534cu, (res_3 + 0x1cu));
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x02118d3c, &action_helper_02118d3c);

void action_helper_02118ee8(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10026008u);
    botw::abi::call<void>(0x030e9db4u, arg_u0, (arg_u0 + 0x10u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10025ffcu);
    botw::abi::call<void>(0x030e9c7cu, arg_u0, (arg_u0 + 0x14u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10026014u);
    botw::abi::call<void>(0x030e9c7cu, arg_u0, (arg_u0 + 0x18u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02118ee8, &action_helper_02118ee8);

u32 action_helper_022c56bc(void* arg_p0, u32 arg_u1) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x023b9a60u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10075664u);
        if (detail::addOffset(arg_p0, 0x1c) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x1c), 0x4, 0x10263910u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x1c), 0x0, 0x10263a00u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
            }
        }
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x24u);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x023b9a60u, res_3, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x10075664u);
            if ((res_3 + 0x1cu) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x1cu)), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x1cu)), 0x0, 0x10263a00u);
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x10263a00u);
                }
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x022c56bc, &action_helper_022c56bc);

void action_helper_022d5754(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x5a);
    if (!(static_cast<u32>(flag_1) != 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u8>(arg_p0, 0x5a, static_cast<u8>(0x1u));
        u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x0344bafcu, res_3);
            u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
            u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x3a0);
            if (val_6 == 0x0u) {
            } else {
                u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0xd0);
                botw::abi::call<void>(0x034c44a4u, val_6, val_7);
            }
            u32 val_10 = detail::readField<u32>(arg_p0, 0x50);
            u8 flag_11 = detail::readField<u8>(detail::globalPtr(val_10), 0x0);
            if (!(static_cast<u32>(flag_11) != 0x0u)) {
                if (!(val_6 == 0x0u)) {
                    botw::abi::call<void>(0x034c0e98u, val_6);
                }
            }
        }
    }
}
BOTW_EXPORT(0x022d5754, &action_helper_022d5754);

u32 action_helper_02313a44(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x60);
    u32 val_2 = detail::readField<u32>(arg_p1, 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_1);
    u32 val_3 = detail::readField<u32>(arg_p1, 0x0);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x5c);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x64);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_5);
    if (!(static_cast<s32>(val_3) >= static_cast<s32>(val_2))) {
        u32 val_6 = detail::readField<u32>(arg_p1, 0xc);
        if (!(val_6 == 0x0u)) {
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
            detail::writeField<u32>(arg_p1, 0xc, val_7);
        }
        if (!(val_6 == 0x0u)) {
            u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(detail::globalPtr(val_6), 0x0, val_8);
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(detail::globalPtr(val_6), 0x4, val_9);
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(detail::globalPtr(val_6), 0x8, val_10);
        }
        u32 val_11 = detail::readField<u32>(arg_p1, 0x0);
        u32 val_12 = detail::readField<u32>(arg_p1, 0x4);
        if (!(static_cast<s32>(val_11) >= static_cast<s32>(val_12))) {
            u32 val_13 = detail::readField<u32>(arg_p1, 0x8);
            detail::writeGuest<u32>(((val_11 << 2u) & 0xfffffffcu) + val_13, val_6);
            u32 val_14 = detail::readField<u32>(arg_p1, 0x0);
            detail::writeField<u32>(arg_p1, 0x0, (val_14 + 0x1u));
        }
    }
    return 0xffffffffu;
}
BOTW_EXPORT(0x02313a44, &action_helper_02313a44);

void action_helper_0238c37c(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344a890u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0xe8, 0x414);
    if (!(res_5 == 0x0u)) {
        botw::abi::call<void>(0x033053bcu, res_5, arg_u1);
    }
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344ae90u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x0238c37c, &action_helper_0238c37c);

void action_helper_02398694(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x98);
    if (static_cast<u32>(flag_1) == 0x0u) {
        botw::abi::call<void>(0x0241c698u, arg_p0, arg_u1);
        return;
    } else {
        f32 gfval_3 = detail::readGlobal<f32>(0x10549df4u);
        f32 gfval_4 = detail::readGlobal<f32>(0x10549df8u);
        f32 gfval_5 = detail::readGlobal<f32>(0x10549dfcu);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(gfval_3 * 10.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(gfval_4 * 10.0f));
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(gfval_5 * 10.0f));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_6);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
        botw::abi::call<void>(0x03c6fdb4u, (val_8 + 0x1f8u),
                              detail::addOffset(stack_buf.ptr(), 0x14), arg_u1, val_6, 0x10549df4u,
                              val_7, val_9, val_8);
        (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
        return;
    }
}
BOTW_EXPORT(0x02398694, &action_helper_02398694);

u32 action_helper_02425b38(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0378af6cu, val_1);
    u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x100b1778u);
    }
    if (res_2 == 0x0u) {
        return botw::abi::call<u32>(0x03396334u, 0x0u);
    }
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc, 0x10485cdcu);
    if (res_4 == 0x0u) {
        return botw::abi::call<u32>(0x03396334u, 0x0u);
    }
    return botw::abi::call<u32>(0x03396334u, res_2);
}
BOTW_EXPORT(0x02425b38, &action_helper_02425b38);

void action_helper_0245263c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x58);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x5c);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x54);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x60);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_6);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_8 * 0.0174532924f));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    botw::abi::call<void>(0x0243f28cu, detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(arg_p0, 0x40), detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(arg_p0, 0x10));
}
BOTW_EXPORT(0x0245263c, &action_helper_0245263c);

u32 action_helper_02b8f3fc(void* arg_p0, u32 arg_u1) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        botw::abi::call<void>(0x02c03694u, detail::addOffset(arg_p0, 0x10), arg_p0);
        detail::writeField<u32>(arg_p0, 0xc, 0x101b2808u);
        detail::writeField<u32>(arg_p0, 0x14, 0x101b2958u);
        detail::writeField<u32>(arg_p0, 0x20, 0x0u);
        detail::writeField<u32>(arg_p0, 0x18, 0x0u);
        detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
        botw::abi::call<void>(0x02b8f39cu, detail::addOffset(arg_p0, 0x24));
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x28u);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_3, arg_u1);
            botw::abi::call<void>(0x02c03694u, (res_3 + 0x10u), res_3);
            detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x101b2808u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x14, 0x101b2958u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x20, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x18, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_3), 0x1c, 0x0u);
            botw::abi::call<void>(0x02b8f39cu, (res_3 + 0x24u));
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x02b8f3fc, &action_helper_02b8f3fc);

f32 action_helper_02b91be4(void* arg_p0, f32 arg_f0) {
    f32 fmv_1 = 0.0f;
    if (!(static_cast<f64>(std::fabs(arg_f0)) > static_cast<f64>(0.5f))) {
        fmv_1 = std::fabs(arg_f0);
    } else {
        fmv_1 = 0.5f;
    }
    f32 fres_2 = botw::abi::call<f32>(
        0x04210514u, arg_p0,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fmv_1 + fmv_1)),
                                  static_cast<f64>(3.14159274f), -static_cast<f64>(1.57079637f))));
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x164);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x168);
    return static_cast<f32>(
        std::fma(static_cast<f64>(static_cast<f32>(fval_4 - fval_3)),
                 static_cast<f64>(static_cast<f32>(static_cast<f32>(fres_2 + 1.0f) * 0.5f)),
                 static_cast<f64>(fval_3)));
}
BOTW_EXPORT(0x02b91be4, &action_helper_02b91be4);

f32 action_helper_02b945a8(void* arg_p0, f32 arg_f0) {
    f32 fmv_1 = 0.0f;
    if (!(static_cast<f64>(std::fabs(arg_f0)) > static_cast<f64>(0.5f))) {
        fmv_1 = std::fabs(arg_f0);
    } else {
        fmv_1 = 0.5f;
    }
    f32 fres_2 = botw::abi::call<f32>(
        0x04210514u, arg_p0,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fmv_1 + fmv_1)),
                                  static_cast<f64>(3.14159274f), -static_cast<f64>(1.57079637f))));
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x13c);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x140);
    return static_cast<f32>(
        std::fma(static_cast<f64>(static_cast<f32>(fval_4 - fval_3)),
                 static_cast<f64>(static_cast<f32>(static_cast<f32>(fres_2 + 1.0f) * 0.5f)),
                 static_cast<f64>(fval_3)));
}
BOTW_EXPORT(0x02b945a8, &action_helper_02b945a8);

void action_helper_02bc6dc0(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x034c9a98u, arg_u1);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x8u);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0xau);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0xc));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x9u);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x10));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x2u);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x14));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xcu);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x18));
}
BOTW_EXPORT(0x02bc6dc0, &action_helper_02bc6dc0);

void action_helper_02bdf720(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x4c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<f64>(fval_2) < static_cast<f64>(0.0f))) {
        f32 fmv_3 = 0.0f;
        if (!(static_cast<f64>(fval_2) > static_cast<f64>(1.0f))) {
            fmv_3 = fval_2;
        } else {
            fmv_3 = 1.0f;
        }
        f32 fres_4 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fmv_3);
        f32 fval_5 = detail::readField<f32>(arg_p0, 0x118);
        f32 fval_6 = detail::readField<f32>(arg_p0, 0x134);
        detail::writeField<f32>(
            arg_p0, 0x134,
            static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_5 - fval_6)),
                                      static_cast<f64>(fres_4), static_cast<f64>(fval_6))));
    } else {
        f32 fres_7 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), 0.0f);
        f32 fval_8 = detail::readField<f32>(arg_p0, 0x118);
        f32 fval_9 = detail::readField<f32>(arg_p0, 0x134);
        detail::writeField<f32>(
            arg_p0, 0x134,
            static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_8 - fval_9)),
                                      static_cast<f64>(fres_7), static_cast<f64>(fval_9))));
    }
}
BOTW_EXPORT(0x02bdf720, &action_helper_02bdf720);

u32 action_helper_032c0330(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x74);
    u32 val_2 = detail::readField<u32>(arg_p1, 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_1);
    u32 val_3 = detail::readField<u32>(arg_p1, 0x0);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x70);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x78);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_5);
    if (!(static_cast<s32>(val_3) >= static_cast<s32>(val_2))) {
        u32 val_6 = detail::readField<u32>(arg_p1, 0xc);
        if (!(val_6 == 0x0u)) {
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
            detail::writeField<u32>(arg_p1, 0xc, val_7);
        }
        if (!(val_6 == 0x0u)) {
            u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(detail::globalPtr(val_6), 0x0, val_8);
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(detail::globalPtr(val_6), 0x4, val_9);
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(detail::globalPtr(val_6), 0x8, val_10);
        }
        u32 val_11 = detail::readField<u32>(arg_p1, 0x0);
        u32 val_12 = detail::readField<u32>(arg_p1, 0x4);
        if (!(static_cast<s32>(val_11) >= static_cast<s32>(val_12))) {
            u32 val_13 = detail::readField<u32>(arg_p1, 0x8);
            detail::writeGuest<u32>(((val_11 << 2u) & 0xfffffffcu) + val_13, val_6);
            u32 val_14 = detail::readField<u32>(arg_p1, 0x0);
            detail::writeField<u32>(arg_p1, 0x0, (val_14 + 0x1u));
        }
    }
    return 0xffffffffu;
}
BOTW_EXPORT(0x032c0330, &action_helper_032c0330);

void action_helper_032cd754(u32 arg_u0, void* arg_p1, void* arg_p2) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p1, 0x330);
    if (!(val_1 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x102a8a1cu);
        botw::abi::call<void>(0x0398863cu, (arg_u0 + 0xa24u), val_1,
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 val_3 = detail::readField<u32>(arg_p2, 0x330);
    if (!(val_3 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x102a8a18u);
        botw::abi::call<void>(0x0398863cu, (arg_u0 + 0xa44u), val_3,
                              detail::addOffset(stack_buf.ptr(), 0x10));
    }
}
BOTW_EXPORT(0x032cd754, &action_helper_032cd754);

void action_helper_0338f558(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x1046e118u);
    if (gval_1 != 0x0u) {
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e5b4u, 0x2cu, arg_p0, 0x4u);
        if (!(res_2 == 0x0u)) {
            botw::abi::call<void>(0x030a59d4u, res_2, arg_p0, 0x3u);
            detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x102b8498u);
        }
        detail::writeField<u32>(detail::globalPtr(0x10470000u), -0x1ee4, res_2);
        u32 mval_5 = 0u;
        if (res_2 == 0x0u) {
            mval_5 = res_2;
        } else {
            u32 res_4 = botw::abi::call<u32>(0x0338f4c8u, res_2);
            mval_5 = res_4;
        }
        detail::writeField<u32>(detail::globalPtr(0x1046e118u), 0x0, mval_5);
    }
}
BOTW_EXPORT(0x0338f558, &action_helper_0338f558);

void action_helper_020fca24(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        if (!(arg_p0 == nullptr)) {
            if (!(detail::addOffset(arg_p0, 0x54) == nullptr)) {
                u32 val_1 = detail::readField<u32>(arg_p0, 0x5c);
                detail::writeField<u32>(arg_p0, 0x64, 0x100205b4u);
                if (!(val_1 == 0x0u)) {
                    detail::vcallAt<void>(detail::globalPtr(val_1), 0x1c, 0x64,
                                          detail::addOffset(arg_p0, 0x54));
                }
            }
            botw::abi::call<void>(0x030eb73cu, detail::addOffset(arg_p0, 0x4), 0x2u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x020fca24, &action_helper_020fca24);

u32 action_helper_0214aa64(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x60);
    if (static_cast<f64>(fval_1) > static_cast<f64>(1.1920929e-07f)) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x6c));
        f32 fval_2 = detail::readField<f32>(arg_p0, 0x6c);
        if (static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f)) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    }
}
BOTW_EXPORT(0x0214aa64, &action_helper_0214aa64);

void action_helper_021ce128(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x1048688cu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x1048688cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104868f0u), 0x0, 0x1004590cu);
    }
    u32 mval_6 = 0u;
    if (val_2 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104868f0u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_6 = mval_4;
    }
    if (!(mval_6 == 0x0u)) {
        u16 hval_7 = detail::readField<u16>(detail::globalPtr(mval_6), 0x7b4);
        detail::writeField<u16>(detail::globalPtr(mval_6), 0x7b4,
                                static_cast<u16>((static_cast<u32>(hval_7) | 0x20u)));
    }
}
BOTW_EXPORT(0x021ce128, &action_helper_021ce128);

void action_helper_021f780c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02951ce0u, val_1);
    u32 res_3 =
        botw::abi::call<u32>(0x02b74f60u, val_1, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_3 == 0x0u)) {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
        if (!(val_4 == 0x0u)) {
            botw::abi::call<void>(0x03486cd4u, val_4, detail::addOffset(stack_buf.ptr(), 0x8),
                                  0x1u);
            botw::abi::call<void>(0x03489708u, val_4, 0x10549dd0u, 1.1920929e-07f);
        }
        botw::abi::call<void>(0x0339e2fcu, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x021f780c, &action_helper_021f780c);

u32 action_helper_021faa58(u32 arg_u0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x21fa95cu);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10050098u);
    u32 res_1 =
        botw::abi::call<u32>(0x033a5a64u, arg_u1, 0x0u, detail::addOffset(stack_buf.ptr(), 0x8));
    if (res_1 != 0x0u) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x021fa9dcu, arg_u0, arg_u1);
        return 0x1u;
    }
}
BOTW_EXPORT(0x021faa58, &action_helper_021faa58);

u32 action_helper_02299ab8(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    botw::abi::call<void>(0x030bb668u, detail::addOffset(arg_p0, 0x64));
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(arg_p0, 0xa0, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(arg_p0, 0xa4, val_4);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(arg_p0, 0xa8, val_5);
    botw::abi::call<void>(0x030bb69cu, detail::addOffset(arg_p0, 0x64));
    u32 res_7 = botw::abi::call<u32>(0x02b38a18u, detail::addOffset(arg_p0, 0x54), arg_u1, 0x1u);
    u32 mval_9 = 0u;
    if (res_7 == 0x0u) {
        mval_9 = 0x0u;
    } else {
        u32 res_8 = botw::abi::call<u32>(0x0229ae9cu, arg_p0, arg_u1);
        mval_9 = res_8;
    }
    return mval_9;
}
BOTW_EXPORT(0x02299ab8, &action_helper_02299ab8);

u32 action_helper_022ce2dc(void* arg_p0, u32 arg_u1) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0211ba28u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10076f0cu);
        if (detail::addOffset(arg_p0, 0xd4) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0xd4), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0xd4), 0x8, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0xd4), 0x4, 0.0f);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_2 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_2), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_2), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_2), 0x4, 0.0f);
            }
        }
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0xe0u);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x0211ba28u, res_3, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x10076f0cu);
            if ((res_3 + 0xd4u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_3 + 0xd4u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_3 + 0xd4u)), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_3 + 0xd4u)), 0x4, 0.0f);
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_5), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_5), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_5), 0x4, 0.0f);
                }
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x022ce2dc, &action_helper_022ce2dc);

void action_helper_022dad38(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10078148u);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3d0);
    u32 res_3 = botw::abi::call<u32>(0x03171cd8u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x031707d8u, res_3);
    }
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10078140u);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x3d0);
    u32 res_7 = botw::abi::call<u32>(0x03171cd8u, val_6, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_7 == 0x0u)) {
        botw::abi::call<void>(0x031707d8u, res_7);
    }
}
BOTW_EXPORT(0x022dad38, &action_helper_022dad38);

u32 action_helper_0233abb4(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x104868f4u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x10088424u);
    }
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104868f8u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    detail::writeField<u32>(arg_p0, 0x1c, mval_5);
    return 0x1u;
}
BOTW_EXPORT(0x0233abb4, &action_helper_0233abb4);

void action_helper_02357644(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3716640u);
    u32 res_3 = botw::abi::call<u32>(0x0370f324u, val_2, 0x16u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (res_3 == 0x0u) {
        botw::abi::call<void>(0x021e81e0u, arg_p0);
        return;
    } else {
        u8 flag_4 = detail::readField<u8>(arg_p0, 0xb);
        detail::writeField<u8>(arg_p0, 0xb,
                               static_cast<u8>((static_cast<u32>(flag_4) & 0xfffffffbu)));
        return;
    }
}
BOTW_EXPORT(0x02357644, &action_helper_02357644);

void action_helper_023b0610(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x03793c14u, detail::addOffset(arg_p0, 0x48), fval_2);
    botw::abi::call<void>(0x03793ad8u, detail::addOffset(arg_p0, 0x48));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
    if (!(res_6 == 0x0u)) {
        f32 fval_7 = detail::readField<f32>(arg_p0, 0x48);
        f32 fval_8 = detail::readField<f32>(arg_p0, 0x4c);
        f32 fval_9 = detail::readField<f32>(arg_p0, 0x50);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_7 * 30.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_8 * 30.0f));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_10);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_9 * 30.0f));
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_11);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_12);
        botw::abi::call<void>(0x0344afc8u, res_6, detail::addOffset(stack_buf.ptr(), 0x14));
    }
}
BOTW_EXPORT(0x023b0610, &action_helper_023b0610);

void action_helper_023c6e14(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    botw::abi::call<void>(0x0294cbccu, val_1, 0x0u, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_4 = botw::abi::call<u32>(0x03799d7cu, val_3, 0x1u);
    if (!(res_4 == 0x0u)) {
        botw::abi::call<void>(0x031983c8u, res_4, 0x0u);
    }
}
BOTW_EXPORT(0x023c6e14, &action_helper_023c6e14);

void action_helper_023d1e4c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    if (!(val_1 == 0x0u)) {
        botw::abi::call<void>(0x02c1a140u, val_1, 0x0u);
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100a3304u);
        u32 res_4 =
            botw::abi::call<u32>(0x03799dd4u, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_4 == 0x0u)) {
            botw::abi::call<void>(0x03197fb8u, res_4, 0x1u);
            botw::abi::call<void>(0x031983c8u, res_4, 0x0u);
            botw::abi::call<void>(0x03199310u, res_4, 0x0u);
        }
    }
}
BOTW_EXPORT(0x023d1e4c, &action_helper_023d1e4c);

void action_helper_02406c54(void* arg_p0, u32 arg_u1, u32 arg_u2, u32 arg_u3) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf4);
    if (val_1 != 0xffffffffu) {
        botw::abi::call<void>(0x024067e0u, arg_p0, arg_u1, val_1, arg_u2);
        botw::abi::call<void>(0x024067ccu, arg_p0, arg_u1, arg_u3);
        return;
    } else {
        botw::abi::call<void>(0x02407520u, arg_p0, arg_u1, arg_u2, arg_u3);
        return;
    }
}
BOTW_EXPORT(0x02406c54, &action_helper_02406c54);

void action_helper_02430234(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x100b3bf0u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x550);
                if (!(val_4 == 0x0u)) {
                    botw::abi::call<void>(0x02b0b674u, val_4);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02430234, &action_helper_02430234);

u32 action_helper_024693d4(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02182228u, arg_p0);
    if (res_1 != 0x0u) {
        return 0x1u;
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_3 = botw::abi::call<u32>(0x02c1b5c4u, val_2, 0x0u);
        if (res_3 != 0x0u) {
            return 0x1u;
        } else {
            u32 res_4 = botw::abi::call<u32>(0x02c1b6c0u, val_2, 0x0u);
            if (res_4 != 0x0u) {
                return 0x1u;
            } else {
                u32 res_5 = botw::abi::call<u32>(0x02c1b38cu, val_2, 0x0u);
                if (res_5 == 0x0u) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x024693d4, &action_helper_024693d4);

f32 action_helper_02b91cac(void* arg_p0, f32 arg_f0) {
    f32 fmv_1 = 0.0f;
    if (!(static_cast<f64>(std::fabs(arg_f0)) > static_cast<f64>(1.0f))) {
        fmv_1 = std::fabs(arg_f0);
    } else {
        fmv_1 = 1.0f;
    }
    f32 fres_2 = botw::abi::call<f32>(
        0x04210514u, arg_p0,
        static_cast<f32>(std::fma(static_cast<f64>(fmv_1), static_cast<f64>(3.14159274f),
                                  -static_cast<f64>(1.57079637f))));
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x170);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x16c);
    return static_cast<f32>(
        std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                 static_cast<f64>(static_cast<f32>(static_cast<f32>(fres_2 + 1.0f) * 0.5f)),
                 static_cast<f64>(fval_4)));
}
BOTW_EXPORT(0x02b91cac, &action_helper_02b91cac);

f32 action_helper_02b94670(void* arg_p0, f32 arg_f0) {
    f32 fmv_1 = 0.0f;
    if (!(static_cast<f64>(std::fabs(arg_f0)) > static_cast<f64>(1.0f))) {
        fmv_1 = std::fabs(arg_f0);
    } else {
        fmv_1 = 1.0f;
    }
    f32 fres_2 = botw::abi::call<f32>(
        0x04210514u, arg_p0,
        static_cast<f32>(std::fma(static_cast<f64>(fmv_1), static_cast<f64>(3.14159274f),
                                  -static_cast<f64>(1.57079637f))));
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x148);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x144);
    return static_cast<f32>(
        std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                 static_cast<f64>(static_cast<f32>(static_cast<f32>(fres_2 + 1.0f) * 0.5f)),
                 static_cast<f64>(fval_4)));
}
BOTW_EXPORT(0x02b94670, &action_helper_02b94670);

void action_helper_02b96c44(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x1e5, static_cast<u8>(0x2u));
    detail::writeField<f32>(arg_p0, 0x11c, 1.0f);
    detail::writeField<f32>(arg_p0, 0x118, 0.0f);
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0x0u) {
    } else {
        u32 res_2 = botw::abi::call<u32>(0x02c0fbb4u, (res_1 + 0xcb4u), 0x80u);
        if (!(res_2 == 0x0u)) {
            detail::writeField<f32>(arg_p0, 0x11c, 0.0f);
            detail::writeField<u8>(arg_p0, 0x1e5, static_cast<u8>(0x0u));
        }
    }
}
BOTW_EXPORT(0x02b96c44, &action_helper_02b96c44);

f32 action_helper_02b9a0f8(void* arg_p0, f32 arg_f0) {
    f32 fmv_1 = 0.0f;
    if (!(static_cast<f64>(std::fabs(arg_f0)) > static_cast<f64>(1.0f))) {
        fmv_1 = std::fabs(arg_f0);
    } else {
        fmv_1 = 1.0f;
    }
    f32 fres_2 = botw::abi::call<f32>(
        0x04210514u, arg_p0,
        static_cast<f32>(std::fma(static_cast<f64>(fmv_1), static_cast<f64>(3.14159274f),
                                  -static_cast<f64>(1.57079637f))));
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x1dc);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x1d8);
    return static_cast<f32>(
        std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                 static_cast<f64>(static_cast<f32>(static_cast<f32>(fres_2 + 1.0f) * 0.5f)),
                 static_cast<f64>(fval_4)));
}
BOTW_EXPORT(0x02b9a0f8, &action_helper_02b9a0f8);

void action_helper_02bc2284(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        if (arg_p0 == nullptr) {
            detail::writeField<u32>(arg_p0, 0x14, 0x101b80f4u);
            if (!((arg_u1 & 0x1u) == 0x0u)) {
                botw::abi::call<void>(0x0308e6d0u, arg_p0);
            }
        } else {
            if (arg_p0 != nullptr) {
                detail::writeField<u32>(arg_p0, 0x14, 0x101b2958u);
                botw::abi::call<void>(0x030eb73cu, detail::addOffset(arg_p0, 0x4), 0x2u);
                if (!((arg_u1 & 0x1u) == 0x0u)) {
                    botw::abi::call<void>(0x0308e6d0u, arg_p0);
                }
            } else {
                detail::writeField<u32>(arg_p0, 0x14, 0x101b5410u);
                if (!((arg_u1 & 0x1u) == 0x0u)) {
                    botw::abi::call<void>(0x0308e6d0u, arg_p0);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02bc2284, &action_helper_02bc2284);

void action_helper_02bd26c0(void* arg_p0, void* arg_p1) {
    f32 fval_1 = detail::readField<f32>(arg_p1, 0x0);
    if (static_cast<f64>(fval_1) != static_cast<f64>(0.0f)) {
        detail::writeField<f32>(arg_p0, 0x28, 45.0f);
    } else {
        f32 fval_2 = detail::readField<f32>(arg_p1, 0x4);
        if (static_cast<f64>(fval_2) != static_cast<f64>(0.0f)) {
            detail::writeField<f32>(arg_p0, 0x28, 45.0f);
        } else {
            botw::abi::call<void>(0x0379241cu, detail::addOffset(arg_p0, 0x28), -1.0f);
            f32 fval_3 = detail::readField<f32>(arg_p0, 0x28);
            if (!(!(static_cast<f64>(fval_3) < static_cast<f64>(0.0f)))) {
                detail::writeField<f32>(arg_p0, 0x28, 0.0f);
            }
        }
    }
}
BOTW_EXPORT(0x02bd26c0, &action_helper_02bd26c0);

u32 action_helper_02bd9e58(u32 arg_u0) {
    u32 res_1 = botw::abi::call<u32>(0x02c036e4u, (arg_u0 + 0x10u));
    if (res_1 != 0x0u) {
        u32 res_2 = botw::abi::call<u32>(0x02c0fba0u, (res_1 + 0xcb4u), 0x2u);
        u32 mval_5 = 0u;
        if (res_2 == 0x0u) {
            mval_5 = 0x0u;
        } else {
            u32 res_3 = botw::abi::call<u32>(0x02c0fbb4u, ((res_1 + 0x550u) + 0x760u), 0x2u);
            u32 mval_4 = 0u;
            if (res_3 == 0x0u) {
                mval_4 = 0x0u;
            } else {
                mval_4 = 0x1u;
            }
            mval_5 = mval_4;
        }
        return (mval_5 & 0xffu);
    } else {
        return 0x0u;
    }
}
BOTW_EXPORT(0x02bd9e58, &action_helper_02bd9e58);

f32 action_helper_02be7da4(void* arg_p0, f32 arg_f0) {
    f32 fmv_1 = 0.0f;
    if (!(static_cast<f64>(std::fabs(arg_f0)) > static_cast<f64>(1.0f))) {
        fmv_1 = std::fabs(arg_f0);
    } else {
        fmv_1 = 1.0f;
    }
    f32 fres_2 = botw::abi::call<f32>(
        0x04210514u, arg_p0,
        static_cast<f32>(std::fma(static_cast<f64>(fmv_1), static_cast<f64>(3.14159274f),
                                  -static_cast<f64>(1.57079637f))));
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x1a0);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x19c);
    return static_cast<f32>(
        std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                 static_cast<f64>(static_cast<f32>(static_cast<f32>(fres_2 + 1.0f) * 0.5f)),
                 static_cast<f64>(fval_4)));
}
BOTW_EXPORT(0x02be7da4, &action_helper_02be7da4);

void action_helper_02bf2c34(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (arg_p0 != nullptr) {
        detail::writeField<f32>(arg_p0, 0x4c, 0.0f);
        detail::writeField<f32>(arg_p0, 0xc, 0.0f);
        detail::writeField<f32>(arg_p0, 0x38, 0.0f);
        detail::writeField<f32>(arg_p0, 0x20, 0.0f);
        detail::writeField<f32>(arg_p0, 0x2c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x18, 0.0f);
        detail::writeField<f32>(arg_p0, 0x40, 0.0f);
        detail::writeField<f32>(arg_p0, 0x4, 0.0f);
        detail::writeField<f32>(arg_p0, 0x0, 0.0f);
        detail::writeField<f32>(arg_p0, 0x44, 0.0f);
        detail::writeField<f32>(arg_p0, 0x14, 0.0f);
        detail::writeField<f32>(arg_p0, 0x30, 0.0f);
        detail::writeField<f32>(arg_p0, 0x24, 0.0f);
        detail::writeField<f32>(arg_p0, 0x34, 0.0f);
        detail::writeField<f32>(arg_p0, 0x10, 0.0f);
        detail::writeField<f32>(arg_p0, 0x48, 0.0f);
        detail::writeField<f32>(arg_p0, 0x50, 0.0f);
        detail::writeField<f32>(arg_p0, 0x8, 0.0f);
        detail::writeField<f32>(arg_p0, 0x3c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x1c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x28, 0.0f);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x54u);
        if (!(res_1 == 0x0u)) {
            detail::writeField<f32>(detail::globalPtr(res_1), 0x4c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0xc, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x38, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x20, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x2c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x18, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x40, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x0, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x44, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x14, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x30, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x24, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x34, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x10, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x48, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x50, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x8, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x3c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x1c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x28, 0.0f);
        }
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x02bf2c34, &action_helper_02bf2c34);

f32 action_helper_02bf4d9c(void* arg_p0, f32 arg_f0) {
    f32 fmv_1 = 0.0f;
    if (!(static_cast<f64>(std::fabs(arg_f0)) > static_cast<f64>(1.0f))) {
        fmv_1 = std::fabs(arg_f0);
    } else {
        fmv_1 = 1.0f;
    }
    f32 fres_2 = botw::abi::call<f32>(
        0x04210514u, arg_p0,
        static_cast<f32>(std::fma(static_cast<f64>(fmv_1), static_cast<f64>(3.14159274f),
                                  -static_cast<f64>(1.57079637f))));
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x1c4);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x1c0);
    return static_cast<f32>(
        std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                 static_cast<f64>(static_cast<f32>(static_cast<f32>(fres_2 + 1.0f) * 0.5f)),
                 static_cast<f64>(fval_4)));
}
BOTW_EXPORT(0x02bf4d9c, &action_helper_02bf4d9c);

void action_helper_02c67414() {
    detail::writeField<u32>(detail::globalPtr(0x10510000u), 0x4a34, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), 0x4a40, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x10514a1cu), 0x4, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x10514a1cu), 0x0, 0x101c9418u);
    detail::writeField<f32>(detail::globalPtr(0x10510000u), 0x4a38,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(0x10510000u), 0x4a3c, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x10514a24u), 0x4, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x10514a24u), 0x0, 0x101c9424u);
    detail::writeField<u32>(detail::globalPtr(0x10514a2cu), 0x4, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x10514a2cu), 0x0, 0x101c9408u);
}
BOTW_EXPORT(0x02c67414, &action_helper_02c67414);

u32 action_helper_0338f4c8(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        detail::writeField<u32>(arg_p0, 0x14, 0x0u);
        detail::writeField<u32>(arg_p0, 0x10, 0x0u);
        detail::writeField<u32>(arg_p0, 0x28, 0x102b84a8u);
        botw::abi::call<void>(0x04211384u, detail::addOffset(arg_p0, 0x18), 0x8u);
        botw::abi::call<void>(0x04211384u, detail::addOffset(arg_p0, 0x20), 0x8u);
        detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
        detail::writeField<f32>(arg_p0, 0x18, 0.0f);
        detail::writeField<f32>(arg_p0, 0x20, 0.0f);
        detail::writeField<u32>(arg_p0, 0x24, 0x0u);
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
        if (!(res_2 == 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_2), 0x28, 0x102b84a8u);
            botw::abi::call<void>(0x04211384u, (res_2 + 0x18u), 0x8u);
            botw::abi::call<void>(0x04211384u, (res_2 + 0x20u), 0x8u);
            detail::writeField<u32>(detail::globalPtr(res_2), 0x1c, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_2), 0x18, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_2), 0x20, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_2), 0x24, 0x0u);
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x0338f4c8, &action_helper_0338f4c8);

u32 action_helper_0338f864(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x03795650u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xe8, 0x102b84f8u);
        detail::writeField<u32>(arg_p0, 0xf0, 0x102b89b0u);
        detail::writeField<u32>(arg_p0, 0x0, 0x102b89a0u);
        detail::writeField<u32>(arg_p0, 0xec, 0x102b89c8u);
        detail::writeField<u32>(arg_p0, 0x10c, 0x6u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x53cu);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x03795650u, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xe8, 0x102b84f8u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xf0, 0x102b89b0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x102b89a0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xec, 0x102b89c8u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x10c, 0x6u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x0338f864, &action_helper_0338f864);

u32 action_helper_020b9674(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x258);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x250);
    if (static_cast<s32>(val_1) < static_cast<s32>(val_2)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x254);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x250);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x24c);
        detail::writeField<u32>(arg_p0, 0x258, (val_1 + 0x1u));
        u32 mval_6 = 0u;
        if (static_cast<s32>((val_3 + val_1)) < static_cast<s32>(val_4)) {
            mval_6 = (val_3 + val_1);
        } else {
            mval_6 = ((val_3 + val_1) - val_4);
        }
        detail::writeGuest<u32>(val_5 + static_cast<u32>(static_cast<s32>(mval_6) * 12), 0x0u);
        return (val_5 + static_cast<u32>(static_cast<s32>(mval_6) * 12));
    } else {
        if (static_cast<s32>(val_1) <= static_cast<s32>(0x0u)) {
            detail::writeField<u32>(nullptr, 0x0, 0x0u);
            return 0x0u;
        } else {
            u32 val_7 = detail::readField<u32>(arg_p0, 0x254);
            u32 val_8 = detail::readField<u32>(arg_p0, 0x250);
            detail::writeField<u32>(arg_p0, 0x254, (val_7 + 0x1u));
            u32 val_9 = detail::readField<u32>(arg_p0, 0x258);
            if (!(static_cast<s32>((val_7 + 0x1u)) < static_cast<s32>(val_8))) {
                detail::writeField<u32>(arg_p0, 0x254, 0x0u);
            }
            detail::writeField<u32>(arg_p0, 0x258, (val_9 - 0x1u));
            if (static_cast<s32>((val_9 - 0x1u)) < static_cast<s32>(val_8)) {
                u32 val_10 = detail::readField<u32>(arg_p0, 0x254);
                u32 val_11 = detail::readField<u32>(arg_p0, 0x250);
                u32 val_12 = detail::readField<u32>(arg_p0, 0x24c);
                detail::writeField<u32>(arg_p0, 0x258, ((val_9 - 0x1u) + 0x1u));
                u32 mval_13 = 0u;
                if (static_cast<s32>((val_10 + (val_9 - 0x1u))) < static_cast<s32>(val_11)) {
                    mval_13 = (val_10 + (val_9 - 0x1u));
                } else {
                    mval_13 = ((val_10 + (val_9 - 0x1u)) - val_11);
                }
                detail::writeGuest<u32>(val_12 + static_cast<u32>(static_cast<s32>(mval_13) * 12),
                                        0x0u);
                return (val_12 + static_cast<u32>(static_cast<s32>(mval_13) * 12));
            } else {
                detail::writeField<u32>(nullptr, 0x0, 0x0u);
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x020b9674, &action_helper_020b9674);

void action_helper_021120d4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x25c);
    detail::writeField<f32>(arg_p0, 0x20, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x260);
    detail::writeField<f32>(arg_p0, 0x24, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x264);
    detail::writeField<f32>(arg_p0, 0x28, fval_4);
    f32 fmv_8 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                    static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_8 =
            static_cast<f32>(std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                          static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))));
    } else {
        f32 fval_5 = detail::readField<f32>(arg_p0, 0x20);
        f32 fval_6 = detail::readField<f32>(arg_p0, 0x24);
        f32 fval_7 = detail::readField<f32>(arg_p0, 0x28);
        detail::writeField<f32>(
            arg_p0, 0x20,
            static_cast<f32>(
                fval_5 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p0, 0x24,
            static_cast<f32>(
                fval_6 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p0, 0x28,
            static_cast<f32>(
                fval_7 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
        fmv_8 = static_cast<f32>(
            static_cast<f32>(std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                          static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                      static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                    0.5f)));
    }
    detail::writeField<f32>(arg_p0, 0x2c, static_cast<f32>(fmv_8 * 30.0f));
}
BOTW_EXPORT(0x021120d4, &action_helper_021120d4);

u32 action_helper_02118acc(void* arg_p0) {
    const u32 actor = botw::abi::call<u32>(0x0378af6cu, detail::readField<u32>(arg_p0, 0x0));
    if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10025e58u);
    }
    if (actor != 0u && detail::vcallAt<u32>(detail::globalPtr(actor), 0xe8, 0xc, 0x10485cdcu) != 0u)
        return actor;
    return 0u;
}
BOTW_EXPORT(0x02118acc, &action_helper_02118acc);

void action_helper_021338ec(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02951ce0u, val_1);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u16>(arg_p0, 0x54, static_cast<u16>(0xffffffffu));
    detail::writeField<u32>(arg_p0, 0x50, val_4);
    detail::writeField<u16>(arg_p0, 0x56, static_cast<u16>(0xffffffffu));
    u32 res_6 = botw::abi::call<u32>(0x02951ca0u, val_5);
    botw::abi::call<void>(0x03c6fe5cu, res_6, detail::addOffset(arg_p0, 0x74));
    u32 val_7 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
    u32 mval_9 = 0u;
    if (val_8 != 0x1u) {
        mval_9 = 0x0u;
    } else {
        mval_9 = 0x4u;
    }
    detail::writeField<u32>(arg_p0, 0xa4, mval_9);
}
BOTW_EXPORT(0x021338ec, &action_helper_021338ec);

void action_helper_02268858(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    detail::vcallWithThis<void>(arg_p0, 0x34, 0x1c, detail::addOffset(arg_p0, 0x30));
    u32 val_6 = detail::readField<u32>(arg_p0, 0x30);
    u32 res_7 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, val_6);
    if (!(res_7 == 0x0u)) {
        botw::abi::call<void>(0x02c1a140u, res_7, 0x0u);
    }
}
BOTW_EXPORT(0x02268858, &action_helper_02268858);

void action_helper_022f7004(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x1007c680u);
    }
    if (val_2 == 0x0u) {
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0xa0c);
                detail::writeField<u32>(detail::globalPtr(val_2), 0xa0c, (val_4 & 0xfffeffffu));
            }
        }
    }
}
BOTW_EXPORT(0x022f7004, &action_helper_022f7004);

void action_helper_02beb448(void* arg_p0, void* arg_p1) {
    f32 fval_1 = detail::readField<f32>(arg_p1, 0x0);
    f32 fres_2 = botw::abi::call<f32>(0x02beb2c8u, arg_p0, fval_1);
    detail::writeField<f32>(arg_p0, 0x2c, fres_2);
    f32 fval_3 = detail::readField<f32>(arg_p1, 0x4);
    f32 fres_4 = botw::abi::call<f32>(0x02beb2e0u, arg_p0, fval_3);
    detail::writeField<f32>(arg_p0, 0x38, fres_4);
    botw::abi::call<void>(0x02beb32cu, arg_p0);
    botw::abi::call<void>(0x02beb398u, arg_p0, detail::readField<f32>(arg_p1, 0x8));
    f32 fval_6 = detail::readField<f32>(arg_p1, 0xc);
    f32 fres_7 = botw::abi::call<f32>(0x02beb310u, arg_p0, fval_6);
    detail::writeField<f32>(arg_p0, 0x34, fres_7);
    botw::abi::call<void>(0x02beb3dcu, arg_p0, detail::readField<f32>(arg_p1, 0x10));
    botw::abi::call<void>(0x02beb420u, arg_p0, detail::readField<f32>(arg_p1, 0x14));
}
BOTW_EXPORT(0x02beb448, &action_helper_02beb448);

f32 action_helper_02beb800(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x134);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x130);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    botw::abi::call<void>(0x02e58adcu, detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0xc),
                          detail::readField<f32>(detail::globalPtr(val_2), 0x0),
                          detail::readField<f32>(detail::globalPtr(val_1), 0x0));
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fmv_8 = 0.0f;
    if (!(static_cast<f64>(arg_f0) < static_cast<f64>(fval_5))) {
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fmv_7 = 0.0f;
        if (!(static_cast<f64>(arg_f0) > static_cast<f64>(fval_6))) {
            fmv_7 = arg_f0;
        } else {
            fmv_7 = fval_6;
        }
        fmv_8 = fmv_7;
    } else {
        fmv_8 = fval_5;
    }
    return fmv_8;
}
BOTW_EXPORT(0x02beb800, &action_helper_02beb800);

void action_helper_032c9dfc(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x14, 0x102a8054u);
        detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
        botw::abi::call<void>(0x0420cd64u, detail::addOffset(arg_p0, 0x20), 0xcu, 0x80u, 0x32c9d94u,
                              0x0u);
        botw::abi::call<void>(0x0385a654u, arg_p0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x032c9dfc, &action_helper_032c9dfc);

void action_helper_032ccffc(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x14, 0x102a87d4u);
        detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
        botw::abi::call<void>(0x0420cd64u, detail::addOffset(arg_p0, 0x20), 0x14u, 0x80u,
                              0x32ccf94u, 0x0u);
        botw::abi::call<void>(0x0385a654u, arg_p0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x032ccffc, &action_helper_032ccffc);

void action_helper_032ce66c(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x14, 0x102a89c0u);
        detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
        botw::abi::call<void>(0x0420cd64u, detail::addOffset(arg_p0, 0x20), 0x14u, 0x80u,
                              0x32ce604u, 0x0u);
        botw::abi::call<void>(0x0385a654u, arg_p0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x032ce66c, &action_helper_032ce66c);

void action_helper_032d0438(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x14, 0x102a8e08u);
        detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
        botw::abi::call<void>(0x0420cd64u, detail::addOffset(arg_p0, 0x20), 0x24u, 0x80u,
                              0x32d03d0u, 0x0u);
        botw::abi::call<void>(0x0385a654u, arg_p0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x032d0438, &action_helper_032d0438);

void action_helper_020f3ab8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (!(val_2 == 0x0u)) {
        u32 res_3 = botw::abi::call<u32>(0x0370e458u, val_2, 0x0u, 0x0u);
        botw::abi::call<void>(0x030b0cb8u, detail::addOffset(arg_p0, 0xc0), res_3);
        detail::vcallWithThis<void>(arg_p0, 0x1c, 0x1c, detail::addOffset(arg_p0, 0x18));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x6c);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x18);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_5, 0x0u, val_6, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x020f3ab8, &action_helper_020f3ab8);

void action_helper_021298c8(void* arg_p0, void* arg_p1, u32 arg_u2, u32 arg_u3) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x0212962cu, arg_p0, arg_u2, arg_u3);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(res_1), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_1), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_4);
    botw::abi::call<void>(0x02129648u, arg_p0, arg_p1, detail::addOffset(stack_buf.ptr(), 0x8));
    u8 flag_5 = detail::readField<u8>(arg_p0, 0x88);
    if (!(static_cast<u32>(flag_5) == 0x0u)) {
        f32 fval_6 = detail::readField<f32>(arg_p1, 0x4);
        detail::writeField<f32>(arg_p1, 0x4, static_cast<f32>(fval_6 + 10.0f));
    }
}
BOTW_EXPORT(0x021298c8, &action_helper_021298c8);

void action_helper_021d5d38(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x78);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        botw::abi::call<void>(0x021d8598u, arg_p0, arg_u1);
        return;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x03794838u, arg_p0, 0u, 0u);
        if (res_3 == 0x0u) {
            botw::abi::call<void>(0x021d8598u, arg_p0, arg_u1);
            return;
        } else {
            botw::abi::call<void>(0x030ea2ccu, arg_p0);
            return;
        }
    }
}
BOTW_EXPORT(0x021d5d38, &action_helper_021d5d38);

void action_helper_02228cf4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x124);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    botw::abi::call<void>(0x0294cbccu, val_1, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02228cf4, &action_helper_02228cf4);

void action_helper_02268af4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    detail::vcallWithThis<void>(arg_p0, 0x34, 0x1c, detail::addOffset(arg_p0, 0x30));
    u32 val_6 = detail::readField<u32>(arg_p0, 0x30);
    u32 res_7 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, val_6);
    if (!(res_7 == 0x0u)) {
        botw::abi::call<void>(0x02c19bfcu, res_7);
    }
}
BOTW_EXPORT(0x02268af4, &action_helper_02268af4);

void action_helper_02299208(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    detail::writeField<u32>(arg_p0, 0x44, 0x1u);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_3) != static_cast<u32>(gflag_2)) {
        detail::vcallWithThis<void>(arg_p0, 0x2c, 0x1c, detail::addOffset(arg_p0, 0x28));
        u32 val_5 = detail::readField<u32>(arg_p0, 0x28);
        botw::abi::call<void>(0x02296894u, arg_p0, val_5, 0x1u);
        return;
    } else {
        botw::abi::call<void>(0x030ea2ccu, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x02299208, &action_helper_02299208);

void action_helper_022a68d4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0234498cu, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_4 == 0x0u)) {
        u32 val_5 = detail::readField<u32>(arg_p0, 0x48);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        detail::vcallAt<void>(arg_p0, 0xc, 0x104, val_6);
    }
}
BOTW_EXPORT(0x022a68d4, &action_helper_022a68d4);

void action_helper_022e6648(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    u32 gval_5 = detail::readGlobal<u32>(0x10463098u);
    u32 res_6 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, gval_5);
    if (!(res_6 == 0x0u)) {
        u32 res_7 = botw::abi::call<u32>(0x03485c18u, res_6);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x03489a80u, res_6, (val_1 + 0x1f8u), 1.1920929e-07f);
        }
    }
}
BOTW_EXPORT(0x022e6648, &action_helper_022e6648);

u32 action_helper_0233eaac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0339eae8u, val_1);
    u32 gval_3 = detail::readGlobal<u32>(0x1048659cu);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x1048659cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487208u), 0x0, 0x10088fb0u);
    }
    u32 mval_6 = 0u;
    if (res_2 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xc, 0x14, 0x10487208u);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = res_2;
        } else {
            mval_5 = 0x0u;
        }
        mval_6 = mval_5;
    }
    return mval_6;
}
BOTW_EXPORT(0x0233eaac, &action_helper_0233eaac);

void action_helper_023fa700(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x0294cbccu, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x0294f828u, val_5, detail::addOffset(arg_p0, 0x30));
}
BOTW_EXPORT(0x023fa700, &action_helper_023fa700);

u32 action_helper_02413cf0(void* arg_p0, u32 arg_u1) {
    u32 mval_8 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02412688u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x74, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0x100adf2cu);
        detail::writeField<u32>(arg_p0, 0x70, 0x0u);
        if (detail::addOffset(arg_p0, 0x78) != nullptr) {
        } else {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x9c));
        mval_8 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0xa8u);
        if (!(res_4 == 0x0u)) {
            botw::abi::call<void>(0x02412688u, res_4, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_4), 0x74, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x100adf2cu);
            detail::writeField<u32>(detail::globalPtr(res_4), 0x70, 0x0u);
            if ((res_4 + 0x78u) != 0x0u) {
            } else {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            botw::abi::call<void>(0x03793f2cu, (res_4 + 0x9cu));
        }
        mval_8 = res_4;
    }
    return mval_8;
}
BOTW_EXPORT(0x02413cf0, &action_helper_02413cf0);

void action_helper_02be672c(void* arg_p0) {
    detail::writeField<f32>(arg_p0, 0x58, 2.25f);
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0x0u) {
    } else {
        u8 flag_2 = detail::readField<u8>(arg_p0, 0x1c2);
        if (static_cast<u32>(flag_2) != 0x2u) {
        } else {
            u32 res_3 = botw::abi::call<u32>(0x02c10cd8u, ((res_1 + 0x550u) + 0x773u), 0x1u);
            if (res_3 == 0x0u) {
            } else {
                u32 res_4 = botw::abi::call<u32>(0x02c10888u, (res_1 + 0x550u));
                if (!(res_4 == 0x0u)) {
                    f32 fval_5 = detail::readField<f32>(detail::globalPtr((res_1 + 0x550u)), 0x748);
                    detail::writeField<f32>(arg_p0, 0x58, fval_5);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02be672c, &action_helper_02be672c);

void action_helper_02bf392c(void* arg_p0) {
    detail::writeField<f32>(arg_p0, 0x58, 2.25f);
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0x0u) {
    } else {
        u8 flag_2 = detail::readField<u8>(arg_p0, 0x1ea);
        if (static_cast<u32>(flag_2) != 0x1u) {
        } else {
            u32 res_3 = botw::abi::call<u32>(0x02c10cd8u, ((res_1 + 0x550u) + 0x773u), 0x1u);
            if (res_3 == 0x0u) {
            } else {
                u32 res_4 = botw::abi::call<u32>(0x02c10888u, (res_1 + 0x550u));
                if (!(res_4 == 0x0u)) {
                    f32 fval_5 = detail::readField<f32>(detail::globalPtr((res_1 + 0x550u)), 0x748);
                    detail::writeField<f32>(arg_p0, 0x58, fval_5);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02bf392c, &action_helper_02bf392c);

u32 action_helper_0208c174(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    u32 gval_2 = detail::readGlobal<u32>(0x10486fbcu);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486fbcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x1048712cu), 0x0, 0x10011148u);
    }
    u32 mval_6 = 0u;
    if (val_3 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc, 0x1048712cu);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = val_3;
        } else {
            mval_5 = 0x0u;
        }
        mval_6 = mval_5;
    }
    return mval_6;
}
BOTW_EXPORT(0x0208c174, &action_helper_0208c174);

u32 action_helper_020ba9ec(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 gval_2 = detail::readGlobal<u32>(0x104872dcu);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104872dcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104872f0u), 0x0, 0x10015ac0u);
    }
    u32 mval_6 = 0u;
    if (val_3 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc, 0x104872f0u);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = val_3;
        } else {
            mval_5 = 0x0u;
        }
        mval_6 = mval_5;
    }
    return mval_6;
}
BOTW_EXPORT(0x020ba9ec, &action_helper_020ba9ec);

u32 action_helper_020bbbd8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 gval_2 = detail::readGlobal<u32>(0x104872dcu);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104872dcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104872f0u), 0x0, 0x10015ac0u);
    }
    u32 mval_6 = 0u;
    if (val_3 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc, 0x104872f0u);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = val_3;
        } else {
            mval_5 = 0x0u;
        }
        mval_6 = mval_5;
    }
    return mval_6;
}
BOTW_EXPORT(0x020bbbd8, &action_helper_020bbbd8);

u32 action_helper_020dd314(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x4, 0x0u);
            detail::writeField<u32>(arg_p0, 0x0, 0x1001b8a4u);
            detail::writeField<u16>(arg_p0, 0xa, static_cast<u16>(0x0u));
            detail::writeField<u32>(arg_p0, 0xc, 0x0u);
            detail::writeField<u16>(arg_p0, 0x8, static_cast<u16>(0x0u));
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x1001b8a4u);
                detail::writeField<u16>(detail::globalPtr(res_1), 0xa, static_cast<u16>(0x0u));
                detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x0u);
                detail::writeField<u16>(detail::globalPtr(res_1), 0x8, static_cast<u16>(0x0u));
            }
        }
        detail::writeField<u32>(arg_p0, 0x0, 0x1001b8bcu);
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x10u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x1001b8a4u);
                detail::writeField<u16>(detail::globalPtr(res_2), 0xa, static_cast<u16>(0x0u));
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
                detail::writeField<u16>(detail::globalPtr(res_2), 0x8, static_cast<u16>(0x0u));
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x1001b8a4u);
                    detail::writeField<u16>(detail::globalPtr(res_3), 0xa, static_cast<u16>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                    detail::writeField<u16>(detail::globalPtr(res_3), 0x8, static_cast<u16>(0x0u));
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x1001b8bcu);
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x020dd314, &action_helper_020dd314);

u32 action_helper_020e3a4c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x30c);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x14);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x19c);
        u32 mval_7 = 0u;
        if (((val_4 >> 4u) & 0x1u) == 0x0u) {
            mval_7 = 0x0u;
        } else {
            u8 flag_5 = detail::readField<u8>(arg_p0, 0xf0);
            u32 mval_6 = 0u;
            if (static_cast<u32>(flag_5) != 0x0u) {
                mval_6 = 0x0u;
            } else {
                mval_6 = 0x1u;
            }
            mval_7 = mval_6;
        }
        return (mval_7 & 0xffu);
    } else {
        return 0x0u;
    }
}
BOTW_EXPORT(0x020e3a4c, &action_helper_020e3a4c);

void action_helper_020e50bc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xe4);
    if (!(val_1 == 0x0u)) {
        botw::abi::call<void>(0x03489708u, val_1, 0x10549dd0u, 1.1920929e-07f);
        u32 val_2 = detail::readField<u32>(arg_p0, 0xe4);
        botw::abi::call<void>(0x03489868u, val_2, 0x10549dd0u, 1.1920929e-07f);
        u32 val_4 = detail::readField<u32>(arg_p0, 0xe4);
        botw::abi::call<void>(0x02c19bfcu, val_4);
    }
}
BOTW_EXPORT(0x020e50bc, &action_helper_020e50bc);

void action_helper_020ef8bc(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x94);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x43300000u);
    detail::writeField<u32>(
        stack_buf.ptr(), 0x1c,
        (static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_1)))) ^
         0x80000000u));
    f64 dval_2 = detail::readField<f64>(stack_buf.ptr(), 0x18);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x44);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x4);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x8,
        static_cast<f32>(fval_4 * static_cast<f32>((dval_2 - 4503601774854144.0))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0xc,
        static_cast<f32>(fval_5 * static_cast<f32>((dval_2 - 4503601774854144.0))));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_6);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(arg_p1, 0x0, fval_8);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x10,
        static_cast<f32>(fval_7 * static_cast<f32>((dval_2 - 4503601774854144.0))));
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_9);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_10);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(arg_p1, 0x4, fval_11);
    detail::writeField<f32>(arg_p1, 0x8, fval_12);
}
BOTW_EXPORT(0x020ef8bc, &action_helper_020ef8bc);

u32 action_helper_0216e660(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x4, 0x0u);
            detail::writeField<u32>(arg_p0, 0x8, 0x0u);
            detail::writeField<u32>(arg_p0, 0x0, 0x0u);
            detail::writeField<u32>(arg_p0, 0xc, 0x0u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x0u);
            }
        }
        detail::writeField<u8>(arg_p0, 0x14, static_cast<u8>(0x0u));
        detail::writeField<f32>(arg_p0, 0x10, -1.0f);
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x18u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                }
            }
            detail::writeField<u8>(detail::globalPtr(res_2), 0x14, static_cast<u8>(0x0u));
            detail::writeField<f32>(detail::globalPtr(res_2), 0x10, -1.0f);
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x0216e660, &action_helper_0216e660);

void action_helper_0225f08c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x74);
    if (static_cast<u32>(flag_1) != 0x0u) {
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_3 = botw::abi::call<u32>(0x02953518u, val_2, 0x0u, 0x0u, 0x0u);
        if (res_3 == 0x0u) {
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065130u);
            u32 res_5 = botw::abi::call<u32>(0x0295a810u, val_4, detail::addOffset(arg_p0, 0x6c),
                                             detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u);
            detail::writeField<u8>(arg_p0, 0x74, static_cast<u8>(res_5));
        }
    }
}
BOTW_EXPORT(0x0225f08c, &action_helper_0225f08c);

void action_helper_0227eee4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x43c);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x03797a04u, val_3, 0x4u, 0x0u, 0x0u);
        return;
    } else {
        u8 flag_4 = detail::readField<u8>(detail::globalPtr(res_2), 0x0);
        if (static_cast<u32>(flag_4) != 0x0u) {
            u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
            botw::abi::call<void>(0x03797a04u, val_5, 0x4u, 0x0u, 0x0u);
            return;
        } else {
            u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
            botw::abi::call<void>(0x037970d4u, val_6, 0x0u);
            return;
        }
    }
}
BOTW_EXPORT(0x0227eee4, &action_helper_0227eee4);

void action_helper_022bbfa4(void* arg_p0, f32 arg_f0, f32 arg_f1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x03448b44u, res_2, arg_f0);
        botw::abi::call<void>(0x0344e840u, res_2, arg_f1);
    }
}
BOTW_EXPORT(0x022bbfa4, &action_helper_022bbfa4);

void action_helper_022c57a8(void* arg_p0) {
    botw::abi::call<void>(0x023b9b48u, arg_p0);
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1c);
    detail::writeField<u8>(arg_p0, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    u8 gflag_4 = detail::readGlobal<u8>(0x10263a00u);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_4))) {
        detail::vcallWithThis<void>(arg_p0, 0x20, 0x1c, detail::addOffset(arg_p0, 0x1c));
        u32 val_5 = detail::readField<u32>(arg_p0, 0x1c);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_5, 0x0u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x022c57a8, &action_helper_022c57a8);

void action_helper_022ced1c(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u1 >= 0x10u)) {
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        botw::abi::call<void>(0x022ceb84u, arg_p0, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x800005bu);
        auto* receiver =
            botw::abi::call<void*>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x03799f3cu, val_3, receiver,
                              detail::addOffset(stack_buf.ptr(), 0x14), 0x0u, 0x1u);
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    }
}
BOTW_EXPORT(0x022ced1c, &action_helper_022ced1c);

void action_helper_02413304(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x0241327cu, arg_p0);
    if (res_1 == 0x0u) {
        botw::abi::call<void>(0x023ebd44u, arg_p0);
        return;
    } else {
        detail::vcallWithThis<void>(arg_p0, 0x6c, 0x1c, detail::addOffset(arg_p0, 0x68));
        u32 val_2 = detail::readField<u32>(arg_p0, 0x68);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_2, 0x0u, 0x0u, 0x0u, -1.0f);
        return;
    }
}
BOTW_EXPORT(0x02413304, &action_helper_02413304);

void action_helper_024404e8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037a7f44u, val_1, val_5, val_4);
    if (!(res_6 == 0x0u)) {
        botw::abi::call<void>(0x02c199ecu, res_6, 0x0u);
        botw::abi::call<void>(0x02c1a140u, res_6, 0x0u);
    }
}
BOTW_EXPORT(0x024404e8, &action_helper_024404e8);

f32 action_helper_02b9a040(void* arg_p0, f32 arg_f0) {
    f32 fmv_1 = 0.0f;
    if (!(static_cast<f64>(std::fabs(arg_f0)) > static_cast<f64>(0.284999996f))) {
        fmv_1 = std::fabs(arg_f0);
    } else {
        fmv_1 = 0.284999996f;
    }
    f32 fres_2 = botw::abi::call<f32>(
        0x04210514u, arg_p0,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fmv_1 / 0.284999996f)),
                                  static_cast<f64>(3.14159274f), -static_cast<f64>(1.57079637f))));
    f32 fval_3 = detail::readField<f32>(arg_p0, 0xb4);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0xb8);
    return static_cast<f32>(
        std::fma(static_cast<f64>(static_cast<f32>(fval_4 - fval_3)),
                 static_cast<f64>(static_cast<f32>(static_cast<f32>(fres_2 + 1.0f) * 0.5f)),
                 static_cast<f64>(fval_3)));
}
BOTW_EXPORT(0x02b9a040, &action_helper_02b9a040);

void action_helper_02bafae4(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1f4);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        botw::abi::call<void>(0x02bafa84u, arg_p0, arg_u1);
        return;
    } else {
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        botw::abi::call<void>(0x02e5688cu, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x030e005cu, detail::addOffset(stack_buf.ptr(), 0x8), arg_u1);
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        return;
    }
}
BOTW_EXPORT(0x02bafae4, &action_helper_02bafae4);

void action_helper_02bafb68(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1f4);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        botw::abi::call<void>(0x02e5688cu, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x030e005cu, detail::addOffset(stack_buf.ptr(), 0x8), arg_u1);
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        return;
    } else {
        botw::abi::call<void>(0x02bafa84u, arg_p0, arg_u1);
        return;
    }
}
BOTW_EXPORT(0x02bafb68, &action_helper_02bafb68);

void action_helper_02bd1974(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_1 == 0x0u)) {
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0x55c);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_1), 0x560);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_1), 0x550);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_1), 0x554);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_4 - fval_2));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_5 - fval_3));
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_1), 0x558);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_1), 0x564);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_6 - fval_7));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_9);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_10);
        botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x14));
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(arg_p1, 0x0, fval_11);
    }
}
BOTW_EXPORT(0x02bd1974, &action_helper_02bd1974);

u32 action_helper_02bd98b4(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x4, 0x0u);
            detail::writeField<u32>(arg_p0, 0x0, 0x101baaf4u);
            detail::writeField<u16>(arg_p0, 0xa, static_cast<u16>(0x0u));
            detail::writeField<u32>(arg_p0, 0xc, 0x0u);
            detail::writeField<u16>(arg_p0, 0x8, static_cast<u16>(0x0u));
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x101baaf4u);
                detail::writeField<u16>(detail::globalPtr(res_1), 0xa, static_cast<u16>(0x0u));
                detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x0u);
                detail::writeField<u16>(detail::globalPtr(res_1), 0x8, static_cast<u16>(0x0u));
            }
        }
        detail::writeField<u32>(arg_p0, 0x0, 0x101bab0cu);
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x10u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x101baaf4u);
                detail::writeField<u16>(detail::globalPtr(res_2), 0xa, static_cast<u16>(0x0u));
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
                detail::writeField<u16>(detail::globalPtr(res_2), 0x8, static_cast<u16>(0x0u));
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x101baaf4u);
                    detail::writeField<u16>(detail::globalPtr(res_3), 0xa, static_cast<u16>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                    detail::writeField<u16>(detail::globalPtr(res_3), 0x8, static_cast<u16>(0x0u));
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x101bab0cu);
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x02bd98b4, &action_helper_02bd98b4);

void action_helper_02bde6b0(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_1 == 0x0u)) {
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0x55c);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_1), 0x560);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_1), 0x550);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_1), 0x554);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_4 - fval_2));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_5 - fval_3));
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_1), 0x558);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_1), 0x564);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_6 - fval_7));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_9);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_10);
        botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x14));
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(arg_p1, 0x0, fval_11);
    }
}
BOTW_EXPORT(0x02bde6b0, &action_helper_02bde6b0);

void action_helper_02bde79c(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_1 == 0x0u)) {
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0x55c);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_1), 0x560);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_1), 0x550);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_1), 0x554);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_4 - fval_2));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_5 - fval_3));
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_1), 0x558);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_1), 0x564);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_6 - fval_7));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_9);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_10);
        botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x14));
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(arg_p1, 0x0, fval_11);
    }
}
BOTW_EXPORT(0x02bde79c, &action_helper_02bde79c);

void action_helper_02be5b44(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (arg_p0 != nullptr) {
        detail::writeField<f32>(arg_p0, 0x38, 0.0f);
        detail::writeField<f32>(arg_p0, 0x1c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x40, 0.0f);
        detail::writeField<f32>(arg_p0, 0x30, 0.0f);
        detail::writeField<f32>(arg_p0, 0x14, 0.0f);
        detail::writeField<f32>(arg_p0, 0x0, 0.0f);
        detail::writeField<f32>(arg_p0, 0x28, 0.0f);
        detail::writeField<f32>(arg_p0, 0xc, 0.0f);
        detail::writeField<f32>(arg_p0, 0x8, 0.0f);
        detail::writeField<f32>(arg_p0, 0x24, 0.0f);
        detail::writeField<f32>(arg_p0, 0x4, 0.0f);
        detail::writeField<f32>(arg_p0, 0x10, 0.0f);
        detail::writeField<f32>(arg_p0, 0x2c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x44, 0.0f);
        detail::writeField<f32>(arg_p0, 0x18, 0.0f);
        detail::writeField<f32>(arg_p0, 0x34, 0.0f);
        detail::writeField<f32>(arg_p0, 0x3c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x20, 0.0f);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x48u);
        if (!(res_1 == 0x0u)) {
            detail::writeField<f32>(detail::globalPtr(res_1), 0x38, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x1c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x40, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x30, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x14, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x0, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x28, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0xc, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x8, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x24, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x10, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x2c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x44, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x18, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x34, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x3c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x20, 0.0f);
        }
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x02be5b44, &action_helper_02be5b44);

void action_helper_02bec4f0(u32 arg_u0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02beb8e8u, arg_u0, arg_p1);
    u32 res_2 = botw::abi::call<u32>(0x02e5b520u, res_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        u32 res_3 =
            botw::abi::call<u32>(0x02e5b500u, arg_p1, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_3 == 0x0u)) {
            f32 fres_4 = botw::abi::call<f32>(0x02bec49cu, arg_u0);
            f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_6 = detail::readField<f32>(arg_p1, 0x4);
            detail::writeField<f32>(
                arg_p1, 0x4,
                static_cast<f32>(((static_cast<f64>(static_cast<f32>(
                                      static_cast<f32>(fval_5 + fres_4) - fval_6))) >= 0.0
                                      ? (static_cast<f64>(static_cast<f32>(fval_5 + fres_4)))
                                      : (static_cast<f64>(fval_6)))));
        }
    }
}
BOTW_EXPORT(0x02bec4f0, &action_helper_02bec4f0);

u32 action_helper_02c9c760(void* arg_p0) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x0, 0x0u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x4u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x0u);
            }
        }
        if (detail::addOffset(arg_p0, 0x4) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x4), 0x0, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x4u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
            }
        }
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
        if (!(res_3 == 0x0u)) {
            if (res_3 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
            } else {
                u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                if (!(res_4 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x0u);
                }
            }
            if ((res_3 + 0x4u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x4u)), 0x0, 0x0u);
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                }
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x02c9c760, &action_helper_02c9c760);

u32 action_helper_02084770(void* arg_p0, u32 arg_u1, void* arg_p2) {
    (void)arg_u1;
    f32 fval_1 = detail::readField<f32>(arg_p2, 0x4);
    if (!(static_cast<f64>(fval_1) < static_cast<f64>(0.0f))) {
        return 0x1u;
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x4c);
        (void)detail::readField<f32>(detail::globalPtr(val_2), 0x0);
        f32 fres_4 = botw::abi::call<f32>(0x02034470u, arg_p0,
                                          detail::readField<f32>(detail::globalPtr(val_2), 0x0) *
                                              0.017453292f);
        f32 fval_5 = detail::readField<f32>(arg_p2, 0x0);
        if (!(static_cast<f64>(std::fabs(fval_5)) < static_cast<f64>(fres_4))) {
            return 0x1u;
        } else {
            return 0x0u;
        }
    }
}
BOTW_EXPORT(0x02084770, &action_helper_02084770);

u32 action_helper_020847f0(void* arg_p0, u32 arg_u1, void* arg_p2) {
    (void)arg_u1;
    f32 fval_1 = detail::readField<f32>(arg_p2, 0x4);
    if (!(static_cast<f64>(fval_1) < static_cast<f64>(0.0f))) {
        return 0x1u;
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x50);
        (void)detail::readField<f32>(detail::globalPtr(val_2), 0x0);
        f32 fres_4 = botw::abi::call<f32>(0x02034470u, arg_p0,
                                          detail::readField<f32>(detail::globalPtr(val_2), 0x0) *
                                              0.017453292f);
        f32 fval_5 = detail::readField<f32>(arg_p2, 0x0);
        if (!(static_cast<f64>(std::fabs(fval_5)) < static_cast<f64>(fres_4))) {
            return 0x1u;
        } else {
            return 0x0u;
        }
    }
}
BOTW_EXPORT(0x020847f0, &action_helper_020847f0);

void action_helper_020ba160() {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2e40, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2e4c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2e3f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2e54, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2e44, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2e48, 3.40282347e+38f);
    f32 fres_1 = botw::abi::call<f32>(0x0205495cu, 1.4835298f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2e50, fres_1);
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x020ba160, &action_helper_020ba160);

u32 action_helper_02142a84(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 res_4 = botw::abi::call<u32>(0x0294fcecu, val_1, val_3);
    u32 mval_11 = 0u;
    if (res_4 != 0x0u) {
        mval_11 = 0x1u;
    } else {
        u32 val_5 = detail::readField<u32>(arg_p0, 0x18);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        f32 fres_7 = botw::abi::call<f32>(0x0294fd20u, val_1, val_6);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x34);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
        u32 mval_10 = 0u;
        if (static_cast<f64>(fres_7) > static_cast<f64>(fval_9)) {
            mval_10 = 0x1u;
        } else {
            mval_10 = 0x0u;
        }
        mval_11 = mval_10;
    }
    return (mval_11 & 0xffu);
}
BOTW_EXPORT(0x02142a84, &action_helper_02142a84);

u32 action_helper_021a16e0(void* arg_p0, void* arg_p1, void* arg_p2) {
    u32 val_1 = detail::readField<u32>(arg_p2, 0x0);
    if (val_1 == 0x0u) {
        return 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03487148u, val_1);
        u32 val_3 = detail::readField<u32>(arg_p0, 0x4);
        if ((val_3 & (((res_2) & 0x20u) ? 0u : ((0x1u) << ((res_2) & 0x1fu)))) == 0x0u) {
            return 0x1u;
        } else {
            detail::writeField<u8>(arg_p1, 0x0, static_cast<u8>(0x1u));
            return 0x0u;
        }
    }
}
BOTW_EXPORT(0x021a16e0, &action_helper_021a16e0);

void action_helper_021d7e44(void* arg_p0) {
    botw::abi::call<void>(0x021d83a0u, arg_p0);
    u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x2c);
    if (!(res_2 != 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(arg_p0, 0xc, 0x24);
        if (!(res_3 != 0x0u)) {
            u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_5 = botw::abi::call<u32>(0x02c1b6c0u, val_4, 0x0u);
            if (!(res_5 == 0x0u)) {
                botw::abi::call<void>(0x030ea2ccu, arg_p0);
            }
        }
    }
}
BOTW_EXPORT(0x021d7e44, &action_helper_021d7e44);

u32 action_helper_021fa95c(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x03487148u, arg_u1);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, res_1);
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, res_1);
    u32 mval_13 = 0u;
    if (val_2 == 0x8u) {
        mval_13 = 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 mval_12 = 0u;
        if (val_3 == 0x2u) {
            mval_12 = 0x0u;
        } else {
            u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 mval_11 = 0u;
            if (val_4 == 0xau) {
                mval_11 = 0x0u;
            } else {
                u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                u32 mval_10 = 0u;
                if (val_5 == 0x9u) {
                    mval_10 = 0x0u;
                } else {
                    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                    u32 mval_9 = 0u;
                    if (val_6 == 0xcu) {
                        mval_9 = 0x0u;
                    } else {
                        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                        u32 mval_8 = 0u;
                        if (val_7 == 0x6u) {
                            mval_8 = 0x0u;
                        } else {
                            mval_8 = 0x1u;
                        }
                        mval_9 = mval_8;
                    }
                    mval_10 = mval_9;
                }
                mval_11 = mval_10;
            }
            mval_12 = mval_11;
        }
        mval_13 = mval_12;
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
    return (mval_13 & 0xffu);
}
BOTW_EXPORT(0x021fa95c, &action_helper_021fa95c);

void action_helper_0224c194(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(arg_p1, 0x0, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        detail::writeField<u32>(arg_p1, 0x4, val_4);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        detail::writeField<u32>(arg_p1, 0x8, val_5);
        return;
    } else {
        u32 gval_6 = detail::readGlobal<u32>(0x10549de8u);
        detail::writeField<u32>(arg_p1, 0x0, gval_6);
        u32 gval_7 = detail::readGlobal<u32>(0x10549decu);
        detail::writeField<u32>(arg_p1, 0x4, gval_7);
        u32 gval_8 = detail::readGlobal<u32>(0x10549df0u);
        detail::writeField<u32>(arg_p1, 0x8, gval_8);
        return;
    }
}
BOTW_EXPORT(0x0224c194, &action_helper_0224c194);

void action_helper_022c1344(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x1c);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        botw::abi::call<void>(0x037940ecu, detail::addOffset(arg_p0, 0x2c), fval_4);
        botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x2c));
        f32 fval_6 = detail::readField<f32>(arg_p0, 0x2c);
        botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_6 * 30.0f));
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(arg_p0, 0x5c));
    }
}
BOTW_EXPORT(0x022c1344, &action_helper_022c1344);

void action_helper_02353b00(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x0370de48u, val_2, 0x1u);
        detail::vcallAt<void>(arg_p1, 0x4, 0x1c);
        u32 val_3 = detail::readField<u32>(arg_p1, 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_3, 0x0u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x02353b00, &action_helper_02353b00);

u32 action_helper_0238c4f8(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x020227f0u, detail::addOffset(stack_buf.ptr(), 0x8), (arg_u0 + 0xccu));
    f32 fval_1 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    u32 mval_9 = 0u;
    if (static_cast<f64>(-0.00100000005f) > static_cast<f64>(fval_1)) {
        mval_9 = 0x0u;
    } else {
        u32 mval_8 = 0u;
        if (static_cast<f64>(fval_1) > static_cast<f64>(0.00100000005f)) {
            mval_8 = 0x0u;
        } else {
            f32 fval_2 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            u32 mval_7 = 0u;
            if (static_cast<f64>(-0.00100000005f) > static_cast<f64>(fval_2)) {
                mval_7 = 0x0u;
            } else {
                u32 mval_6 = 0u;
                if (static_cast<f64>(fval_2) > static_cast<f64>(0.00100000005f)) {
                    mval_6 = 0x0u;
                } else {
                    f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    u32 mval_5 = 0u;
                    if (static_cast<f64>(-0.00100000005f) > static_cast<f64>(fval_3)) {
                        mval_5 = 0x0u;
                    } else {
                        u32 mval_4 = 0u;
                        if (static_cast<f64>(fval_3) > static_cast<f64>(0.00100000005f)) {
                            mval_4 = 0x0u;
                        } else {
                            mval_4 = 0x1u;
                        }
                        mval_5 = mval_4;
                    }
                    mval_6 = mval_5;
                }
                mval_7 = mval_6;
            }
            mval_8 = mval_7;
        }
        mval_9 = mval_8;
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
    return (mval_9 & 0xffu);
}
BOTW_EXPORT(0x0238c4f8, &action_helper_0238c4f8);

void action_helper_023ee554(u32 arg_u0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p1, 0x0);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallAt<void>(arg_p1, 0x4, 0x1c);
        u32 val_4 = detail::readField<u32>(arg_p1, 0x0);
        botw::abi::call<void>(0x037946f0u, arg_u0, val_4, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x023ee554, &action_helper_023ee554);

void action_helper_024184fc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x34);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x38, 0x1c, detail::addOffset(arg_p0, 0x34));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x14);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x30);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x18);
        u32 val_9 = detail::readField<u32>(arg_p0, 0x34);
        u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_9, static_cast<u32>(flag_7), val_6, val_10,
                              -1.0f);
    }
}
BOTW_EXPORT(0x024184fc, &action_helper_024184fc);

void action_helper_0241857c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x3c);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x40, 0x1c, detail::addOffset(arg_p0, 0x3c));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x14);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x30);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x18);
        u32 val_9 = detail::readField<u32>(arg_p0, 0x3c);
        u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_9, static_cast<u32>(flag_7), val_6, val_10,
                              -1.0f);
    }
}
BOTW_EXPORT(0x0241857c, &action_helper_0241857c);

void action_helper_0243ff0c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x03793ad8u, detail::addOffset(arg_p0, 0x5c));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        f32 fval_4 = detail::readField<f32>(arg_p0, 0x5c);
        f32 fval_5 = detail::readField<f32>(arg_p0, 0x60);
        f32 fval_6 = detail::readField<f32>(arg_p0, 0x64);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_4 * 30.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_5 * 30.0f));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_7);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_6 * 30.0f));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
        botw::abi::call<void>(0x0344afc8u, res_3, detail::addOffset(stack_buf.ptr(), 0x14));
    }
}
BOTW_EXPORT(0x0243ff0c, &action_helper_0243ff0c);

void action_helper_0243ff8c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x037940ecu, detail::addOffset(arg_p0, 0x50), fval_2);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x50));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
    if (!(res_6 == 0x0u)) {
        botw::abi::call<void>(0x02b63230u, res_6, detail::addOffset(arg_p0, 0x80));
        f32 fval_7 = detail::readField<f32>(arg_p0, 0x50);
        botw::abi::call<void>(0x03448b44u, res_6, static_cast<f32>(fval_7 * 30.0f));
    }
}
BOTW_EXPORT(0x0243ff8c, &action_helper_0243ff8c);

void action_helper_02445cc4(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    u32 val_3 = detail::readField<u32>(arg_p0, 0xfc);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_6);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_7);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_5);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_8);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_3), 0x4);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_11 - fval_9));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_12 - fval_10));
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_3), 0x8);
    detail::writeField<f32>(arg_p1, 0x4, 0.0f);
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_14 - fval_13));
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(arg_p1, 0x0, val_15);
    detail::writeField<u32>(arg_p1, 0x8, val_16);
}
BOTW_EXPORT(0x02445cc4, &action_helper_02445cc4);

f32 action_helper_02469464(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x64);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (static_cast<s32>(val_2) >= static_cast<s32>(0x0u)) {
        mval_3 = val_2;
    } else {
        mval_3 = 0x0u;
    }
    f32 fres_4 = botw::abi::call<f32>(0x02182304u, arg_p0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (mval_3 ^ 0x80000000u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    f64 dval_5 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    u32 val_6 = detail::readField<u32>(arg_p0, 0x58);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    return static_cast<f32>(
        static_cast<f32>(fres_4 * static_cast<f32>((dval_5 - 4503601774854144.0))) * fval_7);
}
BOTW_EXPORT(0x02469464, &action_helper_02469464);

void action_helper_02b97108(u32 arg_u0, u32 arg_u1) {
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, (arg_u0 + 0x10u));
    if (res_1 == 0x0u) {
        return;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x02c0fbb4u, (res_1 + 0xcb0u), 0x40000u);
        if (res_2 == 0x0u) {
            botw::abi::call<void>(0x02b970b8u, arg_u0, arg_u1);
            return;
        } else {
            botw::abi::call<void>(0x02b97068u, arg_u0, arg_u1);
            return;
        }
    }
}
BOTW_EXPORT(0x02b97108, &action_helper_02b97108);

void action_helper_02ba8d64(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x14, 0x101b2958u);
            botw::abi::call<void>(0x030eb73cu, detail::addOffset(arg_p0, 0x4), 0x2u);
            if (!((arg_u1 & 0x1u) == 0x0u)) {
                botw::abi::call<void>(0x0308e6d0u, arg_p0);
            }
        } else {
            detail::writeField<u32>(arg_p0, 0x14, 0x101b5410u);
            if (!((arg_u1 & 0x1u) == 0x0u)) {
                botw::abi::call<void>(0x0308e6d0u, arg_p0);
            }
        }
    }
}
BOTW_EXPORT(0x02ba8d64, &action_helper_02ba8d64);

void action_helper_02bc4af0(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0x0u) {
        return;
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x188);
        if (val_2 == 0x0u) {
            u8 flag_3 = detail::readField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c);
            detail::writeField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c,
                                   static_cast<u8>((static_cast<u32>(flag_3) | 0x2u)));
            return;
        } else {
            if (val_2 == 0x2u) {
                u8 flag_4 = detail::readField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c);
                detail::writeField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c,
                                       static_cast<u8>((static_cast<u32>(flag_4) | 0x1u)));
                return;
            } else {
                return;
            }
        }
    }
}
BOTW_EXPORT(0x02bc4af0, &action_helper_02bc4af0);

void action_helper_03119aa0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x0370ebdcu, val_2);
    }
    u8 flag_4 = detail::readField<u8>(arg_p0, 0x10);
    if (!(static_cast<u32>(flag_4) == 0x0u)) {
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
        if (!(val_5 == 0x0u)) {
            botw::abi::call<void>(0x034c0988u, val_5);
        }
        u32 res_7 = botw::abi::call<u32>(0x037966a8u, val_1);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x0344bafcu, res_7);
        }
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
        detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_8 & 0xffffffefu));
    }
}
BOTW_EXPORT(0x03119aa0, &action_helper_03119aa0);

void action_helper_03267fa0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x328);
    if (val_2 == 0x0u) {
        botw::abi::call<void>(0x03267eecu, arg_p0);
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x328);
        u32 res_4 = botw::abi::call<u32>(0x03125ad0u, val_3, val_1);
        u32 res_5 = detail::vcallAt<u32>(arg_p0, 0xc, 0x10c);
        if (!(res_4 == res_5)) {
            botw::abi::call<void>(0x03267eb4u, arg_p0);
            botw::abi::call<void>(0x03267eecu, arg_p0);
        }
    }
}
BOTW_EXPORT(0x03267fa0, &action_helper_03267fa0);

void action_helper_034fd108(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x18, 0x102d0d98u);
            botw::abi::call<void>(0x037e58bcu, arg_p0, 0x0u);
            if (!((arg_u1 & 0x1u) == 0x0u)) {
                botw::abi::call<void>(0x0308e6d0u, arg_p0);
            }
        } else {
            detail::writeField<u32>(arg_p0, 0x18, 0x102d0e18u);
            if (!((arg_u1 & 0x1u) == 0x0u)) {
                botw::abi::call<void>(0x0308e6d0u, arg_p0);
            }
        }
    }
}
BOTW_EXPORT(0x034fd108, &action_helper_034fd108);

void action_helper_020dc93c(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x3c, 0x1c, detail::addOffset(arg_p0, 0x38));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x38);
    if (val_2 != 0x0u) {
        detail::vcallWithThis<void>(arg_p0, 0x3c, 0x1c, detail::addOffset(arg_p0, 0x38));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x38);
        u32 res_5 = botw::abi::call<u32>(0x030c5d30u, val_4);
        detail::writeField<u32>(arg_p0, 0x34, res_5);
    } else {
        u32 res_6 = botw::abi::call<u32>(0x030c5d30u, 0x1001b684u);
        detail::writeField<u32>(arg_p0, 0x34, res_6);
    }
}
BOTW_EXPORT(0x020dc93c, &action_helper_020dc93c);

void action_helper_021194d4(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        if (!(arg_u0 == 0x0u)) {
            botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x38u), 0x2u);
            botw::abi::call<void>(0x0378da14u, (arg_u0 + 0x1cu));
            botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x021194d4, &action_helper_021194d4);

u32 action_helper_02175400(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02175ddcu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x84, 0x0u);
        detail::writeField<f32>(arg_p0, 0x88, 0.0f);
        detail::writeField<u32>(arg_p0, 0xc, 0x10036038u);
        detail::writeField<u32>(arg_p0, 0x80, 0x0u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x02175ddcu, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x84, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x88, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x10036038u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x80, 0x0u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x02175400, &action_helper_02175400);

u32 action_helper_0217a2b8(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02175ddcu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x84, 0x0u);
        detail::writeField<f32>(arg_p0, 0x88, 0.0f);
        detail::writeField<u32>(arg_p0, 0xc, 0x100369d4u);
        detail::writeField<u32>(arg_p0, 0x80, 0x0u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x02175ddcu, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x84, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x88, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x100369d4u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x80, 0x0u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x0217a2b8, &action_helper_0217a2b8);

void action_helper_0217a510(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02176d44u, arg_u0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100369c0u);
    botw::abi::call<void>(0x030e9b44u, arg_u0, (arg_u0 + 0x80u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100369c8u);
    botw::abi::call<void>(0x030ea03cu, arg_u0, (arg_u0 + 0x84u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x0217a510, &action_helper_0217a510);
} // namespace uking::action
