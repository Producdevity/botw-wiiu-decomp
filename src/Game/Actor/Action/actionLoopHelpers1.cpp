// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

u32 action_helper_0206d72c(u32 arg_u0, u32 arg_u1, f32 arg_f0) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (arg_u1 == 0x0u) {
        (void)arg_f0;
        while (true) {
            return 0x0u;
        }
        return 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0314dbe4u, arg_u1);
        if (res_2 == 0x0u) {
            u32 res_3 = botw::abi::call<u32>(0x0314dae8u, arg_u1);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, ((res_3 - 0x1u) ^ 0x80000000u));
            f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x8);
            if (static_cast<f64>(arg_f0) < static_cast<f64>(0.0f)) {
                while (true) {
                    return 0x0u;
                }
                return 0x1u;
            }
            if (static_cast<f64>(arg_f0) >
                ((static_cast<f64>(static_cast<f32>((dval_4 - 4503601774854144.0)))) >= 0.0
                     ? (static_cast<f64>(static_cast<f32>((dval_4 - 4503601774854144.0))))
                     : (static_cast<f64>(0.0f)))) {
                while (true) {
                    return 0x0u;
                }
            }
            return 0x1u;
        } else {
            u32 res_7 = botw::abi::call<u32>(0x0314dae8u, arg_u1);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, (res_7 ^ 0x80000000u));
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
            f64 dval_8 = detail::readField<f64>(stack_buf.ptr(), 0x8);
            if (!(static_cast<f64>(arg_f0) < static_cast<f64>(0.0f))) {
                if (static_cast<f64>(arg_f0) >
                    ((static_cast<f64>(static_cast<f32>(
                         static_cast<f32>((dval_8 - 4503601774854144.0)) - 1.1920929e-07f))) >= 0.0
                         ? (static_cast<f64>(static_cast<f32>(
                               static_cast<f32>((dval_8 - 4503601774854144.0)) - 1.1920929e-07f)))
                         : (static_cast<f64>(0.0f)))) {
                    while (true) {
                        return 0x0u;
                    }
                }
                return 0x1u;
            } else {
                while (true) {
                    return 0x0u;
                }
                return 0x1u;
            }
        }
    }
}
BOTW_EXPORT(0x0206d72c, &action_helper_0206d72c);

f32 action_helper_0206d854(u32 arg_u0, u32 arg_u1, f32 arg_f0) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (arg_u1 == 0x0u) {
        return 0.0f;
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0314dae8u, arg_u1);
        if (static_cast<s32>(res_1) > static_cast<s32>(0x0u)) {
            u32 res_2 = botw::abi::call<u32>(0x0314dbe4u, arg_u1);
            f64 dmv_15 = 0.0;
            if (res_2 == 0x0u) {
                u32 res_3 = botw::abi::call<u32>(0x0314dae8u, arg_u1);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, (res_3 ^ 0x80000000u));
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                f64 dmv_6 = 0.0;
                if (!(static_cast<f64>(arg_f0) < static_cast<f64>(0.0f))) {
                    f64 dmv_5 = 0.0;
                    if (!(static_cast<f64>(arg_f0) >
                          ((static_cast<f64>(static_cast<f32>(
                               static_cast<f32>((dval_4 - 4503601774854144.0)) - 1.0f))) >= 0.0
                               ? (static_cast<f64>(static_cast<f32>(
                                     static_cast<f32>((dval_4 - 4503601774854144.0)) - 1.0f)))
                               : (static_cast<f64>(0.0f))))) {
                        dmv_5 = static_cast<f64>(arg_f0);
                    } else {
                        dmv_5 =
                            ((static_cast<f64>(static_cast<f32>(
                                 static_cast<f32>((dval_4 - 4503601774854144.0)) - 1.0f))) >= 0.0
                                 ? (static_cast<f64>(static_cast<f32>(
                                       static_cast<f32>((dval_4 - 4503601774854144.0)) - 1.0f)))
                                 : (static_cast<f64>(0.0f)));
                    }
                    dmv_6 = dmv_5;
                } else {
                    dmv_6 = static_cast<f64>(0.0f);
                }
                dmv_15 = dmv_6;
            } else {
                u32 res_7 = botw::abi::call<u32>(0x0314dae8u, arg_u1);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, (res_7 ^ 0x80000000u));
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                f64 dval_8 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                f32 fmv_12 = 0.0f;
                if (!(static_cast<f64>(arg_f0) < static_cast<f64>(0.0f))) {
                    f32 fmv_10 = 0.0f;
                    if (!(static_cast<f64>(arg_f0) >
                          ((static_cast<f64>(
                               static_cast<f32>(static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                                1.1920929e-07f))) >= 0.0
                               ? (static_cast<f64>(static_cast<f32>(
                                     static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                     1.1920929e-07f)))
                               : (static_cast<f64>(0.0f))))) {
                        fmv_10 = arg_f0;
                    } else {
                        f32 flval_9 = arg_f0;
                        while (true) {
                            if (static_cast<f64>(static_cast<f32>(
                                    flval_9 -
                                    static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                             static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                             1.1920929e-07f))) >= 0.0
                                             ? (static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                                   1.1920929e-07f)))
                                             : (static_cast<f64>(0.0f)))))) >
                                ((static_cast<f64>(static_cast<f32>(
                                     static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                     1.1920929e-07f))) >= 0.0
                                     ? (static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                           1.1920929e-07f)))
                                     : (static_cast<f64>(0.0f)))) {
                                flval_9 = static_cast<f32>(
                                    flval_9 -
                                    static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                             static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                             1.1920929e-07f))) >= 0.0
                                             ? (static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                                   1.1920929e-07f)))
                                             : (static_cast<f64>(0.0f)))));
                                continue;
                            } else {
                                flval_9 = static_cast<f32>(
                                    flval_9 -
                                    static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                             static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                             1.1920929e-07f))) >= 0.0
                                             ? (static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                                   1.1920929e-07f)))
                                             : (static_cast<f64>(0.0f)))));
                                break;
                            }
                        }
                        fmv_10 = flval_9;
                    }
                    fmv_12 = fmv_10;
                } else {
                    f32 flval_11 = arg_f0;
                    while (true) {
                        if (static_cast<f64>(static_cast<f32>(
                                flval_11 +
                                static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                         1.1920929e-07f))) >= 0.0
                                         ? (static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                               1.1920929e-07f)))
                                         : (static_cast<f64>(0.0f)))))) < static_cast<f64>(0.0f)) {
                            flval_11 = static_cast<f32>(
                                flval_11 +
                                static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                         1.1920929e-07f))) >= 0.0
                                         ? (static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                               1.1920929e-07f)))
                                         : (static_cast<f64>(0.0f)))));
                            continue;
                        } else {
                            flval_11 = static_cast<f32>(
                                flval_11 +
                                static_cast<f32>(
                                    ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                         1.1920929e-07f))) >= 0.0
                                         ? (static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>((dval_8 - 4503601774854144.0)) -
                                               1.1920929e-07f)))
                                         : (static_cast<f64>(0.0f)))));
                            break;
                        }
                    }
                    fmv_12 = flval_11;
                }
                dmv_15 = static_cast<f64>(fmv_12);
            }
            return static_cast<f32>(dmv_15);
        } else {
            return 0.0f;
        }
    }
}
BOTW_EXPORT(0x0206d854, &action_helper_0206d854);

void action_helper_02073e24() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4a68, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4a70, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4a64, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4a6c,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x2074870u, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10010000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000c640u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1000c640u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1000c640u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1000c66cu);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x1000c66cu;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1000c66cu;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1000c66cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x1000c66cu;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x2074870u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1000c6e8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1000c6e8u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1000c6e8u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1000c678u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1000c678u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1000c678u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x2074870u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1000c5a8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1000c5a8u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1000c5a8u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1000c5d0u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1000c5d0u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1000c5d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x2074870u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1000c684u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1000c684u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1000c684u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1000c590u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1000c590u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1000c590u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x2074870u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1000c5e0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1000c5e0u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1000c5e0u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1000c608u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1000c608u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1000c608u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x2074870u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1000c614u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1000c614u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1000c614u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1000c59cu);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1000c59cu;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1000c59cu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02073e24, &action_helper_02073e24);

u32 action_helper_0207501c(u32 arg_u0, void* arg_p1) {
    u32 res_1 = detail::vcallAt<u32>(arg_p1, 0xc, 0xc4);
    u32 mval_26 = 0u;
    if (0x0u >= res_1) {
        u32 gval_2 = detail::readGlobal<u32>(0x10486e80u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486e80u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486e84u), 0x0, 0x1000c938u);
        }
        u32 res_3 = detail::vcallAt<u32>(arg_p1, 0xc, 0xc, 0x10486e84u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = detail::guestAddrOf(arg_p1);
        } else {
            mval_4 = 0x0u;
        }
        mval_26 = mval_4;
    } else {
        u32 lval_5 = 0x0u;
        while (true) {
            u32 res_19 = detail::vcallAt<u32>(arg_p1, 0xc, 0xf4, lval_5);
            u32 res_20 = botw::abi::call<u32>(0x0207501cu, arg_u0, res_19);
            if (res_20 != 0x0u) {
                return res_20;
            } else {
                u32 res_21 = detail::vcallAt<u32>(arg_p1, 0xc, 0xc4);
                if ((lval_5 + 0x1u) < res_21) {
                    lval_5 = (lval_5 + 0x1u);
                    continue;
                } else {
                    break;
                }
            }
        }
        u32 gval_22 = detail::readGlobal<u32>(0x10486e80u);
        if (gval_22 != 0x0u) {
        } else {
            detail::writeField<u32>(detail::globalPtr(0x10486e80u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486e84u), 0x0, 0x1000c938u);
        }
        u32 res_24 = detail::vcallAt<u32>(arg_p1, 0xc, 0xc, 0x10486e84u);
        u32 mval_25 = 0u;
        if (res_24 != 0x0u) {
            mval_25 = detail::guestAddrOf(arg_p1);
        } else {
            mval_25 = 0x0u;
        }
        mval_26 = mval_25;
    }
    return mval_26;
}
BOTW_EXPORT(0x0207501c, &action_helper_0207501c);

void action_helper_0207aa88(void* arg_p0, void* arg_p1, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x1b0u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10486f30u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1c);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486f30u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486f34u), 0x0, 0x1000db94u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0x78, 0xc, 0x10486f34u, gval_1);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
                if (!(val_4 == 0x0u)) {
                    botw::abi::call<void>(0x030e5178u, arg_p1,
                                          detail::addOffset(stack_buf.ptr(), 0xe0));
                    detail::copyWords(detail::addOffset(stack_buf.ptr(), 0xb0),
                                      detail::globalPtr(val_4 + 0x1f8u), 12u);
                    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0xd4);
                    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xb4);
                    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_12);
                    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc4);
                    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_13);
                    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_15);
                    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0xe4);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8c, val_16);
                    detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_17);
                    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x38);
                    u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0xf4);
                    detail::writeField<u32>(stack_buf.ptr(), 0x90, val_19);
                    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
                    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x90);
                    detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_20);
                    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
                    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x104);
                    detail::writeField<u32>(stack_buf.ptr(), 0x9c, val_23);
                    detail::writeField<u32>(stack_buf.ptr(), 0x98, val_18);
                    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x98);
                    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x9c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_24);
                    u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x40);
                    detail::writeField<u32>(stack_buf.ptr(), 0x94, val_14);
                    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x94);
                    u32 gval_29 = detail::readGlobal<u32>(0x10549de8u);
                    detail::writeField<u32>(stack_buf.ptr(), 0xa0, val_27);
                    f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0xa0);
                    u32 gval_31 = detail::readGlobal<u32>(0x10549decu);
                    u32 gval_32 = detail::readGlobal<u32>(0x10549df0u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x18, gval_31);
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, gval_29);
                    detail::writeField<u32>(stack_buf.ptr(), 0x1c, gval_32);
                    if (!(!(static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_30),
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f32>(fval_21 * fval_25) +
                                             static_cast<f32>(fval_22 * fval_26)))))) <
                            static_cast<f64>(0.0f)))) {
                        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                                static_cast<f32>(fval_34 * -1.0f));
                        detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                                static_cast<f32>(fval_35 * -1.0f));
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_33)));
                    }
                    botw::abi::call<void>(0x030e31e4u, arg_p1,
                                          detail::addOffset(stack_buf.ptr(), 0x110));
                    u32 res_37 = botw::abi::call<u32>(0x030e3a9cu, arg_p1);
                    f32 fval_38 = detail::readField<f32>(detail::globalPtr(res_37), 0xc);
                    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_38);
                    f32 fval_39 = detail::readField<f32>(detail::globalPtr(res_37), 0x1c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_39);
                    f32 fval_40 = detail::readField<f32>(detail::globalPtr(res_37), 0x2c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_40);
                    botw::abi::call<void>(0x03c6ff74u, detail::addOffset(stack_buf.ptr(), 0xb0),
                                          detail::addOffset(stack_buf.ptr(), 0x140));
                    botw::abi::call<void>(0x03c6fdb4u, detail::addOffset(stack_buf.ptr(), 0x140),
                                          detail::addOffset(stack_buf.ptr(), 0x20),
                                          detail::addOffset(stack_buf.ptr(), 0xa4));
                    f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0xac);
                    u32 gval_44 = detail::readGlobal<u32>(0x10549df4u);
                    u32 gval_45 = detail::readGlobal<u32>(0x10549dfcu);
                    u32 gval_46 = detail::readGlobal<u32>(0x10549df8u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_45);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_44);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_46);
                    if (static_cast<f64>(fval_43) > static_cast<f64>(0.0f)) {
                        f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(fval_47)));
                        detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                static_cast<f32>(fval_48 * -1.0f));
                        detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                static_cast<f32>(fval_49 * -1.0f));
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0x74,
                            static_cast<f32>(static_cast<f32>(fval_48 * -1.0f) * (-(arg_f0))));
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0x78,
                            static_cast<f32>(static_cast<f32>(fval_49 * -1.0f) * (-(arg_f0))));
                        u32 val_50 = detail::readField<u32>(stack_buf.ptr(), 0x74);
                        u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x78);
                        detail::writeField<u32>(stack_buf.ptr(), 0x80, val_50);
                        detail::writeField<f32>(stack_buf.ptr(), 0x7c,
                                                (-(static_cast<f32>((-(fval_47)) * arg_f0))));
                        u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
                        detail::writeField<u32>(stack_buf.ptr(), 0x84, val_51);
                        detail::writeField<u32>(stack_buf.ptr(), 0x88, val_52);
                    } else {
                        f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        detail::writeField<f32>(stack_buf.ptr(), 0x74,
                                                static_cast<f32>(fval_54 * (-(arg_f0))));
                        detail::writeField<f32>(stack_buf.ptr(), 0x78,
                                                static_cast<f32>(fval_55 * (-(arg_f0))));
                        u32 val_56 = detail::readField<u32>(stack_buf.ptr(), 0x74);
                        u32 val_57 = detail::readField<u32>(stack_buf.ptr(), 0x78);
                        detail::writeField<u32>(stack_buf.ptr(), 0x80, val_56);
                        detail::writeField<f32>(stack_buf.ptr(), 0x7c,
                                                (-(static_cast<f32>(fval_53 * arg_f0))));
                        u32 val_58 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
                        detail::writeField<u32>(stack_buf.ptr(), 0x84, val_57);
                        detail::writeField<u32>(stack_buf.ptr(), 0x88, val_58);
                    }
                    f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 gfval_62 = detail::readGlobal<f32>(0x10549ddcu);
                    detail::writeField<f32>(stack_buf.ptr(), 0x48, fval_61);
                    f32 fval_63 = detail::readField<f32>(stack_buf.ptr(), 0x84);
                    f32 gfval_64 = detail::readGlobal<f32>(0x10549de0u);
                    detail::writeField<f32>(stack_buf.ptr(), 0x60, fval_63);
                    detail::writeField<f32>(stack_buf.ptr(), 0x54, gfval_64);
                    f32 gfval_65 = detail::readGlobal<f32>(0x10549de4u);
                    f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    detail::writeField<f32>(stack_buf.ptr(), 0x64, gfval_65);
                    f32 fval_67 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    detail::writeField<f32>(stack_buf.ptr(), 0x6c, fval_66);
                    detail::writeField<f32>(stack_buf.ptr(), 0x44, gfval_62);
                    f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    f32 fval_69 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    detail::writeField<f32>(stack_buf.ptr(), 0x68, fval_68);
                    detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_69);
                    f32 fval_70 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_67);
                    detail::writeField<f32>(stack_buf.ptr(), 0x5c, fval_70);
                    f32 fval_71 = detail::readField<f32>(stack_buf.ptr(), 0x88);
                    f32 fval_72 = detail::readField<f32>(stack_buf.ptr(), 0x80);
                    detail::writeField<f32>(stack_buf.ptr(), 0x70, fval_71);
                    detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_72);
                    botw::abi::call<void>(0x0345cbe8u, val_2,
                                          detail::addOffset(stack_buf.ptr(), 0x44),
                                          detail::addOffset(stack_buf.ptr(), 0x110));
                }
            }
        }
    }
}
BOTW_EXPORT(0x0207aa88, &action_helper_0207aa88);

void action_helper_0207d948(u32 arg_u0, u32 arg_u1) {
    if (arg_u1 == 0x1u) {
        botw::abi::call<void>(0x0207d7f4u, arg_u0, 0x1u);
        return;
    } else {
        if (arg_u1 == 0x2u) {
            botw::abi::call<void>(0x0207d7f4u, arg_u0, 0x0u);
            return;
        } else {
            return;
        }
    }
}
BOTW_EXPORT(0x0207d948, &action_helper_0207d948);

void action_helper_02081708() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3f80, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3f88, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3f7c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3f84,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x208212cu, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10010000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000f0c4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1000f0c4u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1000f0c4u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1000f0f0u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x1000f0f0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1000f0f0u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1000f0f0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x1000f0f0u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x208212cu, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1000f16cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1000f16cu);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1000f16cu;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1000f0fcu);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1000f0fcu;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1000f0fcu);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x208212cu, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1000f02cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1000f02cu);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1000f02cu;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1000f054u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1000f054u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1000f054u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x208212cu, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1000f108u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1000f108u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1000f108u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1000f014u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1000f014u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1000f014u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x208212cu, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1000f064u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1000f064u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1000f064u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1000f08cu);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1000f08cu;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1000f08cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x208212cu, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1000f098u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1000f098u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1000f098u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1000f020u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1000f020u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1000f020u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02081708, &action_helper_02081708);

void action_helper_02087e4c() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3acc, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3ad4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3ac8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3ad0,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x20886d0u, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10010000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100104e4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x100104e4u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x100104e4u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10010510u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x10010510u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10010510u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10010510u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x10010510u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x20886d0u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1001058cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1001058cu);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1001058cu;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1001051cu);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1001051cu;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1001051cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x20886d0u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1001044cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1001044cu);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1001044cu;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10010474u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10010474u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10010474u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x20886d0u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10010528u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10010528u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10010528u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10010434u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10010434u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10010434u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x20886d0u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10010484u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10010484u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10010484u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x100104acu);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x100104acu;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x100104acu);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x20886d0u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x100104b8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x100104b8u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x100104b8u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10010440u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10010440u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10010440u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02087e4c, &action_helper_02087e4c);

void action_helper_02090d5c(u32 arg_u0) { botw::abi::call<void>(0x02090d38u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02090d5c, &action_helper_02090d5c);

void action_helper_02090dd0(u32 arg_u0) { botw::abi::call<void>(0x02090d64u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02090dd0, &action_helper_02090dd0);

void action_helper_02090e0c(u32 arg_u0, u32 arg_u1, u32 arg_u2) {
    botw::abi::call<void>(0x02090de0u, (arg_u0 - 0x10u), arg_u1, arg_u2);
}
BOTW_EXPORT(0x02090e0c, &action_helper_02090e0c);

void action_helper_02090e40(u32 arg_u0, u32 arg_u1, u32 arg_u2) {
    botw::abi::call<void>(0x02090e14u, (arg_u0 - 0x10u), arg_u1, arg_u2);
}
BOTW_EXPORT(0x02090e40, &action_helper_02090e40);

void action_helper_020913f8(u32 arg_u0) { botw::abi::call<void>(0x020913ecu, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020913f8, &action_helper_020913f8);

void action_helper_0209146c(u32 arg_u0) { botw::abi::call<void>(0x02091400u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x0209146c, &action_helper_0209146c);

void action_helper_020b9410(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    if (!(arg_u1 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xffffffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x100158bcu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x0u);
        u32 res_1 = botw::abi::call<u32>(0x03180344u, (arg_u1 + 0x4u),
                                         detail::addOffset(stack_buf.ptr(), 0x14));
        u32 mval_60 = 0u;
        f32 fmv_61 = 0.0f;
        if (res_1 == 0x0u) {
            mval_60 = 0x0u;
            fmv_61 = -10000.0f;
        } else {
            u32 lval_2 = 0x0u;
            u32 lval_3 = res_1;
            f32 flval_4 = -10000.0f;
            while (true) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                u32 val_20 = detail::readField<u32>(detail::globalPtr(lval_3), 0x8);
                u32 mval_56 = 0u;
                f32 fmv_58 = 0.0f;
                if (val_20 == 0xffffffffu) {
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                    mval_56 = lval_2;
                    fmv_58 = flval_4;
                } else {
                    u32 val_23 = detail::readField<u32>(detail::globalPtr(lval_3), 0x4);
                    u32 res_24 = botw::abi::call<u32>(0x0378d87cu, val_23);
                    u32 val_26 = detail::readField<u32>(detail::globalPtr(lval_3), 0x4);
                    u32 val_27 = detail::readField<u32>(detail::globalPtr(lval_3), 0x8);
                    u32 res_28 = botw::abi::call<u32>(
                        0x0378d8dcu, val_26, val_27,
                        static_cast<u32>(detail::readField<u8>(detail::globalPtr(lval_3), 0xc)));
                    u32 mval_33 = 0u;
                    if (res_28 == 0x0u) {
                        mval_33 = 0x0u;
                    } else {
                        u32 gval_29 = detail::readGlobal<u32>(0x10485cd8u);
                        if (!(gval_29 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cd8, 0x1u);
                            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc,
                                                    0x1001582cu);
                        }
                        u32 res_30 =
                            detail::vcallAt<u32>(detail::globalPtr(res_28), 0xe8, 0xc, 0x10485cdcu);
                        u32 mval_31 = 0u;
                        if (res_30 != 0x0u) {
                            mval_31 = res_28;
                        } else {
                            mval_31 = 0x0u;
                        }
                        u32 res_32 = botw::abi::call<u32>(
                            0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), mval_31);
                        mval_33 = res_32;
                    }
                    u32 mval_53 = 0u;
                    f32 fmv_54 = 0.0f;
                    if (res_24 == 0x0u) {
                        u32 mval_41 = 0u;
                        f32 fmv_42 = 0.0f;
                        if (mval_33 == 0x0u) {
                            mval_41 = lval_2;
                            fmv_42 = flval_4;
                        } else {
                            u32 res_34 = botw::abi::call<u32>(
                                0x030e825cu, detail::addOffset(stack_buf.ptr(), 0x8));
                            u32 val_35 = detail::readField<u32>(arg_p0, 0x40);
                            u32 mval_39 = 0u;
                            f32 fmv_40 = 0.0f;
                            if (val_35 != res_34) {
                                mval_39 = lval_2;
                                fmv_40 = flval_4;
                            } else {
                                u32 res_36 = botw::abi::call<u32>(
                                    0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
                                f32 fval_37 =
                                    detail::readField<f32>(detail::globalPtr(res_36), 0x1c);
                                f32 fmv_38 = 0.0f;
                                if (!(static_cast<f64>(fval_37) > static_cast<f64>(flval_4))) {
                                    fmv_38 = flval_4;
                                } else {
                                    fmv_38 = fval_37;
                                }
                                mval_39 = 0x1u;
                                fmv_40 = fmv_38;
                            }
                            mval_41 = mval_39;
                            fmv_42 = fmv_40;
                        }
                        mval_53 = mval_41;
                        fmv_54 = fmv_42;
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_24);
                        u32 mval_51 = 0u;
                        f32 fmv_52 = 0.0f;
                        if (mval_33 == 0x0u) {
                            mval_51 = lval_2;
                            fmv_52 = flval_4;
                        } else {
                            u32 res_44 = botw::abi::call<u32>(
                                0x030e825cu, detail::addOffset(stack_buf.ptr(), 0x8));
                            u32 val_45 = detail::readField<u32>(arg_p0, 0x40);
                            u32 mval_49 = 0u;
                            f32 fmv_50 = 0.0f;
                            if (val_45 != res_44) {
                                mval_49 = lval_2;
                                fmv_50 = flval_4;
                            } else {
                                u32 res_46 = botw::abi::call<u32>(
                                    0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
                                f32 fval_47 =
                                    detail::readField<f32>(detail::globalPtr(res_46), 0x1c);
                                f32 fmv_48 = 0.0f;
                                if (!(static_cast<f64>(fval_47) > static_cast<f64>(flval_4))) {
                                    fmv_48 = flval_4;
                                } else {
                                    fmv_48 = fval_47;
                                }
                                mval_49 = 0x1u;
                                fmv_50 = fmv_48;
                            }
                            mval_51 = mval_49;
                            fmv_52 = fmv_50;
                        }
                        mval_53 = mval_51;
                        fmv_54 = fmv_52;
                    }
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                    mval_56 = mval_53;
                    fmv_58 = fmv_54;
                }
                u32 res_59 = botw::abi::call<u32>(0x03180344u, (arg_u1 + 0x4u),
                                                  detail::addOffset(stack_buf.ptr(), 0x14));
                if (res_59 != 0x0u) {
                    lval_2 = mval_56;
                    lval_3 = res_59;
                    flval_4 = fmv_58;
                    continue;
                } else {
                    lval_2 = mval_56;
                    flval_4 = fmv_58;
                    break;
                }
            }
            mval_60 = lval_2;
            fmv_61 = flval_4;
        }
        u8 flag_62 = detail::readField<u8>(arg_p0, 0x138);
        if (!(static_cast<u32>(flag_62) != 0x0u)) {
            detail::writeField<f32>(arg_p0, 0xcc, fmv_61);
            detail::writeField<f32>(arg_p0, 0xd4, 0.0f);
        }
        f32 fval_63 = detail::readField<f32>(arg_p0, 0xcc);
        detail::writeField<u8>(arg_p0, 0x138, static_cast<u8>(mval_60));
        f32 fval_64 = detail::readField<f32>(arg_p0, 0xd4);
        detail::writeField<f32>(arg_p0, 0xcc, fmv_61);
        detail::writeField<f32>(arg_p0, 0xd0, static_cast<f32>(fmv_61 - fval_63));
        detail::writeField<f32>(arg_p0, 0xd4,
                                static_cast<f32>(fval_64 + static_cast<f32>(fmv_61 - fval_63)));
        botw::abi::call<void>(0x03180688u, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
    }
}
BOTW_EXPORT(0x020b9410, &action_helper_020b9410);

u32 action_helper_020c6040(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1b5c4u, val_1, 0x0u);
    if (res_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02c1b68cu, val_3);
        if (static_cast<s32>(res_4) <= static_cast<s32>(0x0u)) {
            return 0x0u;
        } else {
            u32 lval_5 = 0x0u;
            u32 lval_6 = res_4;
            while (true) {
                u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
                u32 res_8 = botw::abi::call<u32>(0x02c1b650u, val_7, lval_5);
                if (res_8 == 0x0u) {
                    if ((lval_6 - 0x1u) != 0x0u) {
                        lval_5 = (lval_5 + 0x1u);
                        lval_6 = (lval_6 - 0x1u);
                        continue;
                    } else {
                        return 0x0u;
                    }
                } else {
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
                    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0xc),
                                          detail::addOffset(stack_buf.ptr(), 0x8), arg_u1,
                                          (res_8 + 0xcu), 0x10549de8u);
                    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    if (static_cast<f64>(fval_10) < static_cast<f64>(1.74532926f)) {
                        if ((lval_6 - 0x1u) != 0x0u) {
                            lval_5 = (lval_5 + 0x1u);
                            lval_6 = (lval_6 - 0x1u);
                            continue;
                        } else {
                            return 0x0u;
                        }
                    } else {
                        return 0x1u;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x020c6040, &action_helper_020c6040);

void action_helper_020d4574() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2430, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2438, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x242c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2434,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x20d4de8u, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10020000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1001a2b0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1001a2b0u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1001a2b0u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1001a2dcu);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x1001a2dcu;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1001a2dcu;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1001a2dcu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x1001a2dcu;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x20d4de8u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1001a38cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1001a38cu);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1001a38cu;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1001a2e8u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1001a2e8u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1001a2e8u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x20d4de8u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1001a2f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1001a2f4u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1001a2f4u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1001a31cu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1001a31cu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1001a31cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x20d4de8u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1001a420u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1001a420u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1001a420u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1001a298u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1001a298u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1001a298u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x20d4de8u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1001a32cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1001a32cu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1001a32cu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1001a354u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1001a354u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1001a354u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x20d4de8u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1001a360u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1001a360u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1001a360u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1001a2a4u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1001a2a4u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1001a2a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x020d4574, &action_helper_020d4574);

void action_helper_020d8f04() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2148, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2174,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2170, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2158, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2114, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2128, 1.0f);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x216c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2138, 0.5f);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2157, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2110, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2154, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2134, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2150, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2130, 0.5f);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2178, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20d4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20d8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x211c, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2118, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20d0, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20dc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x213c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x210c, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20cc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20e0, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2120, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2108, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20c8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20e4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2140, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2104, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20c4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20e8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2124, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2100, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20c0, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20ec, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2144, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20fc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20bc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20f0, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x212c, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20f8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20b8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20f4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x214c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20b4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20b0, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20ac, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20a8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20a4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x20a0, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x209c, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2098, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2094, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2090, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x208c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2088, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2084, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2080, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x207c, 0.0f);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x215c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2168, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2078, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x1049dfccu), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x1049df9cu), 0xc, 0.5f);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2164, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x1049dfccu), 0x0, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x1049dfacu), 0xc, 1.0f);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2160, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x1049dfccu), 0xc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x1049dfccu), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x1049dfbcu), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x201c, 3.40282347e+38f);
    detail::writeField<f32>(detail::globalPtr(0x1049dfbcu), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2020, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<f32>(detail::globalPtr(0x1049dfbcu), 0x0, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x1049dfbcu), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x206c, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2070, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x1049df9cu), 0x0, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x1049df9cu), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x1049dfacu), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2074, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x1049dfacu), 0x0, 0.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2068, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x1049dfacu), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2024, 3.40282347e+38f);
    detail::writeField<f32>(detail::globalPtr(0x1049df9cu), 0x8, 1.0f);
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_19 = 0x1049df9cu;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x20d9970u, 0x104a0000u,
                                  0x1u, 0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1001a9e8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1001a9e8u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x0u;
            u32 lval_6 = 0x1001a9e8u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_6 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_5 = (lval_5 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_5;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1001aa14u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1001aa14u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1001aa14u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_19 = 0x1001aa14u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (!(gval_20 != 0x0u)) {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x20d9970u, 0x10480000u,
                                  0x1u, gval_21, mval_19);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1001aa90u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1001aa90u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x1001aa90u;
            u32 lval_25 = 0x0u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_24 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_25;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_29);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_31 = detail::readGlobal<u8>(0x1001aa20u);
        u32 mval_36 = 0u;
        if (static_cast<u32>(gflag_31) == 0x0u) {
            mval_36 = 0x0u;
        } else {
            u32 lval_32 = 0x0u;
            u32 lval_33 = 0x1001aa20u;
            while (true) {
                u8 flag_35 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_35) != 0x0u) {
                    lval_32 = (lval_32 + 0x1u);
                    lval_33 = (lval_33 + 0x1u);
                    continue;
                } else {
                    lval_32 = (lval_32 + 0x1u);
                    break;
                }
            }
            mval_36 = lval_32;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1001aa20u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_36);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_37 = detail::readGlobal<u32>(0x1048699cu);
    if (!(gval_37 != 0x0u)) {
        u32 gval_38 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_38 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x20d9970u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1001a950u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_40 = detail::readGlobal<u8>(0x1001a950u);
        u32 mval_44 = 0u;
        if (static_cast<u32>(gflag_40) == 0x0u) {
            mval_44 = 0x0u;
        } else {
            u32 lval_41 = 0x0u;
            u32 lval_42 = 0x1001a950u;
            while (true) {
                u8 flag_43 = detail::readGuest<u8>((lval_42 + 0x1u));
                if (static_cast<u32>(flag_43) != 0x0u) {
                    lval_41 = (lval_41 + 0x1u);
                    lval_42 = (lval_42 + 0x1u);
                    continue;
                } else {
                    lval_41 = (lval_41 + 0x1u);
                    lval_42 = (lval_42 + 0x1u);
                    break;
                }
            }
            mval_44 = lval_41;
        }
        u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_44);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_44);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_46);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_48 = detail::readGlobal<u8>(0x1001a978u);
        u32 mval_53 = 0u;
        if (static_cast<u32>(gflag_48) == 0x0u) {
            mval_53 = 0x0u;
        } else {
            u32 lval_49 = 0x1001a978u;
            u32 lval_50 = 0x0u;
            while (true) {
                u8 flag_52 = detail::readGuest<u8>((lval_49 + 0x1u));
                if (static_cast<u32>(flag_52) != 0x0u) {
                    lval_49 = (lval_49 + 0x1u);
                    lval_50 = (lval_50 + 0x1u);
                    continue;
                } else {
                    lval_50 = (lval_50 + 0x1u);
                    break;
                }
            }
            mval_53 = lval_50;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1001a978u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_53);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_54 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_54 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_55 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_55 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_56 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_56 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x20d9970u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1001aa2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_58 = detail::readGlobal<u8>(0x1001aa2cu);
        u32 mval_62 = 0u;
        if (static_cast<u32>(gflag_58) == 0x0u) {
            mval_62 = 0x0u;
        } else {
            u32 lval_59 = 0x0u;
            u32 lval_60 = 0x1001aa2cu;
            while (true) {
                u8 flag_61 = detail::readGuest<u8>((lval_60 + 0x1u));
                if (static_cast<u32>(flag_61) != 0x0u) {
                    lval_59 = (lval_59 + 0x1u);
                    lval_60 = (lval_60 + 0x1u);
                    continue;
                } else {
                    lval_59 = (lval_59 + 0x1u);
                    break;
                }
            }
            mval_62 = lval_59;
        }
        u32 val_63 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_62);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_62);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_63);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_65 = detail::readGlobal<u8>(0x1001a920u);
        u32 mval_69 = 0u;
        if (static_cast<u32>(gflag_65) == 0x0u) {
            mval_69 = 0x0u;
        } else {
            u32 lval_66 = 0x0u;
            u32 lval_67 = 0x1001a920u;
            while (true) {
                u8 flag_68 = detail::readGuest<u8>((lval_67 + 0x1u));
                if (static_cast<u32>(flag_68) != 0x0u) {
                    lval_66 = (lval_66 + 0x1u);
                    lval_67 = (lval_67 + 0x1u);
                    continue;
                } else {
                    lval_66 = (lval_66 + 0x1u);
                    lval_67 = (lval_67 + 0x1u);
                    break;
                }
            }
            mval_69 = lval_66;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1001a920u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_69);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_71 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_71 != 0x0u)) {
        u32 gval_72 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        if (!(gval_72 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a30, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x20d9970u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1001a988u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_74 = detail::readGlobal<u8>(0x1001a988u);
        u32 mval_78 = 0u;
        if (static_cast<u32>(gflag_74) == 0x0u) {
            mval_78 = 0x0u;
        } else {
            u32 lval_75 = 0x0u;
            u32 lval_76 = 0x1001a988u;
            while (true) {
                u8 flag_77 = detail::readGuest<u8>((lval_76 + 0x1u));
                if (static_cast<u32>(flag_77) != 0x0u) {
                    lval_75 = (lval_75 + 0x1u);
                    lval_76 = (lval_76 + 0x1u);
                    continue;
                } else {
                    lval_75 = (lval_75 + 0x1u);
                    lval_76 = (lval_76 + 0x1u);
                    break;
                }
            }
            mval_78 = lval_75;
        }
        u32 val_80 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_78);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_78);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_80);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_82 = detail::readGlobal<u8>(0x1001a9b0u);
        u32 mval_86 = 0u;
        if (static_cast<u32>(gflag_82) == 0x0u) {
            mval_86 = 0x0u;
        } else {
            u32 lval_83 = 0x0u;
            u32 lval_84 = 0x1001a9b0u;
            while (true) {
                u8 flag_85 = detail::readGuest<u8>((lval_84 + 0x1u));
                if (static_cast<u32>(flag_85) != 0x0u) {
                    lval_83 = (lval_83 + 0x1u);
                    lval_84 = (lval_84 + 0x1u);
                    continue;
                } else {
                    lval_83 = (lval_83 + 0x1u);
                    break;
                }
            }
            mval_86 = lval_83;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1001a9b0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_86);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_87 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_87 != 0x0u)) {
        u32 gval_88 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a5c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_88 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a60, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x20d9970u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1001a9bcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_90 = detail::readGlobal<u8>(0x1001a9bcu);
        u32 mval_95 = 0u;
        if (static_cast<u32>(gflag_90) == 0x0u) {
            mval_95 = 0x0u;
        } else {
            u32 lval_91 = 0x0u;
            u32 lval_92 = 0x1001a9bcu;
            while (true) {
                u8 flag_94 = detail::readGuest<u8>((lval_92 + 0x1u));
                if (static_cast<u32>(flag_94) != 0x0u) {
                    lval_91 = (lval_91 + 0x1u);
                    lval_92 = (lval_92 + 0x1u);
                    continue;
                } else {
                    lval_91 = (lval_91 + 0x1u);
                    break;
                }
            }
            mval_95 = lval_91;
        }
        u32 val_96 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_95);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_95);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_96);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_97 = detail::readGlobal<u8>(0x1001a92cu);
        u32 mval_101 = 0u;
        if (static_cast<u32>(gflag_97) == 0x0u) {
            mval_101 = 0x0u;
        } else {
            u32 lval_98 = 0x0u;
            u32 lval_99 = 0x1001a92cu;
            while (true) {
                u8 flag_100 = detail::readGuest<u8>((lval_99 + 0x1u));
                if (static_cast<u32>(flag_100) != 0x0u) {
                    lval_98 = (lval_98 + 0x1u);
                    lval_99 = (lval_99 + 0x1u);
                    continue;
                } else {
                    lval_98 = (lval_98 + 0x1u);
                    break;
                }
            }
            mval_101 = lval_98;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1001a92cu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_101);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x020d8f04, &action_helper_020d8f04);

void action_helper_020ddebc(u32 arg_u0) { botw::abi::call<void>(0x020ddeb0u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020ddebc, &action_helper_020ddebc);

void action_helper_020ddedc(u32 arg_u0) { botw::abi::call<void>(0x020ddec4u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020ddedc, &action_helper_020ddedc);

void action_helper_020de3e0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x34);
    u32 mval_2 = 0u;
    if ((val_1 + 0x1u) < 0x2u) {
        mval_2 = (val_1 + 0x1u);
    } else {
        mval_2 = 0x0u;
    }
    detail::writeField<u32>(arg_p0, 0x34, mval_2);
    botw::abi::call<void>(0x020de334u, arg_p0, mval_2);
}
BOTW_EXPORT(0x020de3e0, &action_helper_020de3e0);

void action_helper_020de400(u32 arg_u0) { botw::abi::call<void>(0x020de3e0u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020de400, &action_helper_020de400);

void action_helper_020de8c4(u32 arg_u0) { botw::abi::call<void>(0x020de408u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020de8c4, &action_helper_020de8c4);

void action_helper_020e5790(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xe4);
    if (val_1 == 0x0u) {
        return;
    } else {
        u32 lval_2 = val_1;
        u32 lval_3 = 0x3u;
        u32 lval_4 = 0x0u;
        while (true) {
            u32 val_6 = detail::readGuest<u32>(0x1049ea2cu + lval_4);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_6);
            botw::abi::call<void>(0x034878b0u, lval_2, detail::addOffset(stack_buf.ptr(), 0x8));
            if ((lval_3 - 0x1u) == 0x0u) {
                break;
            } else {
                u32 val_8 = detail::readField<u32>(arg_p0, 0xe4);
                lval_2 = val_8;
                lval_3 = (lval_3 - 0x1u);
                lval_4 = (lval_4 + 0x4u);
                continue;
            }
        }
        return;
    }
}
BOTW_EXPORT(0x020e5790, &action_helper_020e5790);

void action_helper_020fcabc(void* arg_p0) { botw::abi::call<void>(0x020fbb88u, arg_p0); }
BOTW_EXPORT(0x020fcabc, &action_helper_020fcabc);

void action_helper_020fcac0(void* arg_p0) { botw::abi::call<void>(0x020fbff0u, arg_p0); }
BOTW_EXPORT(0x020fcac0, &action_helper_020fcac0);

void action_helper_020fcac4(void* arg_p0) { botw::abi::call<void>(0x020fc170u, arg_p0); }
BOTW_EXPORT(0x020fcac4, &action_helper_020fcac4);

u32 action_helper_02104f60(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x4fc);
    if (val_2 == 0x0u) {
        return 0x1u;
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x28);
        if (val_3 == 0x0u) {
            return 0x1u;
        } else {
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0xc);
            if (static_cast<s32>(val_4) <= static_cast<s32>(0x0u)) {
                return 0x1u;
            } else {
                (void)val_1;
                (void)val_2;
                u32 lval_8 = 0x0u;
                u32 lval_9 = 0x0u;
                u32 lval_10 = val_4;
                while (true) {
                    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                    if (lval_9 >= val_4) {
                        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
                        botw::abi::call<void>(0x03138570u, val_12,
                                              detail::addOffset(stack_buf.ptr(), 0x8));
                        u32 res_14 = botw::abi::call<u32>(0x030e0facu,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        if (res_14 == 0x0u) {
                            if ((lval_10 - 0x1u) != 0x0u) {
                                lval_8 = (lval_8 + 0x4u);
                                lval_9 = (lval_9 + 0x1u);
                                lval_10 = (lval_10 - 0x1u);
                                continue;
                            } else {
                                return 0x1u;
                            }
                        } else {
                            return 0x0u;
                        }
                    } else {
                        u32 val_16 = detail::readGuest<u32>(val_5 + lval_8);
                        botw::abi::call<void>(0x03138570u, val_16,
                                              detail::addOffset(stack_buf.ptr(), 0x8));
                        u32 res_18 = botw::abi::call<u32>(0x030e0facu,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        if (res_18 == 0x0u) {
                            if ((lval_10 - 0x1u) != 0x0u) {
                                lval_8 = (lval_8 + 0x4u);
                                lval_9 = (lval_9 + 0x1u);
                                lval_10 = (lval_10 - 0x1u);
                                continue;
                            } else {
                                return 0x1u;
                            }
                        } else {
                            break;
                        }
                    }
                }
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x02104f60, &action_helper_02104f60);

void action_helper_021057c0() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x99c, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x9a4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x998, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x9a0,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x21063e0u, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10020000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10021ae8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10021ae8u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10021ae8u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10021b14u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x10021b14u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10021b14u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10021b14u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x10021b14u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x21063e0u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10021b90u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10021b90u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10021b90u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10021b20u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10021b20u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10021b20u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x21063e0u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10021a50u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10021a50u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10021a50u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10021a78u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10021a78u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10021a78u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x21063e0u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10021b2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10021b2cu);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10021b2cu;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10021a38u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10021a38u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10021a38u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x21063e0u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10021a88u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10021a88u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10021a88u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10021ab0u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10021ab0u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10021ab0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x21063e0u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10021abcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10021abcu);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10021abcu;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10021a44u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10021a44u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10021a44u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x021057c0, &action_helper_021057c0);

void action_helper_0210da9c(void* arg_p0) { botw::abi::call<void>(0x020f4590u, arg_p0); }
BOTW_EXPORT(0x0210da9c, &action_helper_0210da9c);

void action_helper_0210daa0(void* arg_p0) { botw::abi::call<void>(0x020f4644u, arg_p0); }
BOTW_EXPORT(0x0210daa0, &action_helper_0210daa0);

void action_helper_0210daa4(void* arg_p0) { botw::abi::call<void>(0x020f4648u, arg_p0); }
BOTW_EXPORT(0x0210daa4, &action_helper_0210daa4);

bool action_helper_0210e5e0(void* arg_p0, void* heap) {
    return botw::abi::call<bool>(0x0210da98u, arg_p0, heap);
}
BOTW_EXPORT(0x0210e5e0, &action_helper_0210e5e0);

void action_helper_0210e634(void* arg_p0) { botw::abi::call<void>(0x0210daa0u, arg_p0); }
BOTW_EXPORT(0x0210e634, &action_helper_0210e634);

void action_helper_0210e638(void* arg_p0) { botw::abi::call<void>(0x0210daa4u, arg_p0); }
BOTW_EXPORT(0x0210e638, &action_helper_0210e638);

void action_helper_021154fc() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x540, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x548, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x53c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x544,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x2115f40u, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10020000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100252acu);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x100252acu);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x100252acu;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x100252d8u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x100252d8u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x100252d8u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x100252d8u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x100252d8u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x2115f40u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10025354u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10025354u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10025354u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x100252e4u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x100252e4u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x100252e4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x2115f40u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10025214u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10025214u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10025214u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1002523cu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1002523cu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1002523cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x2115f40u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x100252f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x100252f0u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x100252f0u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x100251fcu);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x100251fcu;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x100251fcu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x2115f40u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1002524cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1002524cu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1002524cu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10025274u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10025274u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10025274u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x2115f40u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10025280u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10025280u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10025280u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10025208u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10025208u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10025208u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x021154fc, &action_helper_021154fc);

void action_helper_02116abc() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x520, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x510, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x507, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x51c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x508, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x524, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x518, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x528, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x50c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x514,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_19 = 0u;
    u32 mval_20 = 0u;
    if (gval_1 != 0x0u) {
        mval_19 = 0x104a0000u;
        mval_20 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x2117364u, 0x10480000u,
                                  0x104a0000u, 0x1u, 0x104a0000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10025670u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10025670u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x0u;
            u32 lval_6 = 0x10025670u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_6 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_5;
        }
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_10);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_12 = detail::readGlobal<u8>(0x1002569cu);
        u32 mval_17 = 0u;
        if (static_cast<u32>(gflag_12) == 0x0u) {
            mval_17 = 0x0u;
        } else {
            u32 lval_13 = 0x1002569cu;
            u32 lval_14 = 0x0u;
            while (true) {
                u8 flag_15 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_15) != 0x0u) {
                    lval_13 = (lval_13 + 0x1u);
                    lval_14 = (lval_14 + 0x1u);
                    continue;
                } else {
                    lval_13 = (lval_13 + 0x1u);
                    lval_14 = (lval_14 + 0x1u);
                    break;
                }
            }
            mval_17 = lval_14;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1002569cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_17);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_19 = static_cast<u32>(gflag_12);
        mval_20 = 0x1002569cu;
    }
    u32 gval_21 = detail::readGlobal<u32>(0x1048692cu);
    if (!(gval_21 != 0x0u)) {
        u32 gval_22 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_22 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x2117364u, mval_19, 0x1u,
                                  mval_20, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10025718u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_24 = detail::readGlobal<u8>(0x10025718u);
        u32 mval_30 = 0u;
        if (static_cast<u32>(gflag_24) == 0x0u) {
            mval_30 = 0x0u;
        } else {
            u32 lval_25 = 0x10025718u;
            u32 lval_26 = 0x0u;
            while (true) {
                u8 flag_28 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_28) != 0x0u) {
                    lval_25 = (lval_25 + 0x1u);
                    lval_26 = (lval_26 + 0x1u);
                    continue;
                } else {
                    lval_25 = (lval_25 + 0x1u);
                    lval_26 = (lval_26 + 0x1u);
                    break;
                }
            }
            mval_30 = lval_26;
        }
        u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_30);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_30);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_31);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_33 = detail::readGlobal<u8>(0x100256a8u);
        u32 mval_37 = 0u;
        if (static_cast<u32>(gflag_33) == 0x0u) {
            mval_37 = 0x0u;
        } else {
            u32 lval_34 = 0x0u;
            u32 lval_35 = 0x100256a8u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_35 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_34 = (lval_34 + 0x1u);
                    lval_35 = (lval_35 + 0x1u);
                    continue;
                } else {
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_37 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x100256a8u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_37);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_38 = detail::readGlobal<u32>(0x1048699cu);
    if (!(gval_38 != 0x0u)) {
        u32 gval_39 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_39 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x2117364u, 0x1u,
                                  0x10480000u, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x100255d8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_41 = detail::readGlobal<u8>(0x100255d8u);
        u32 mval_46 = 0u;
        if (static_cast<u32>(gflag_41) == 0x0u) {
            mval_46 = 0x0u;
        } else {
            u32 lval_42 = 0x0u;
            u32 lval_43 = 0x100255d8u;
            while (true) {
                u8 flag_45 = detail::readGuest<u8>((lval_43 + 0x1u));
                if (static_cast<u32>(flag_45) != 0x0u) {
                    lval_42 = (lval_42 + 0x1u);
                    lval_43 = (lval_43 + 0x1u);
                    continue;
                } else {
                    lval_42 = (lval_42 + 0x1u);
                    lval_43 = (lval_43 + 0x1u);
                    break;
                }
            }
            mval_46 = lval_42;
        }
        u32 val_48 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_46);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_46);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_48);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_50 = detail::readGlobal<u8>(0x10025600u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_50) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_51 = 0x0u;
            u32 lval_52 = 0x10025600u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_52 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_51 = (lval_51 + 0x1u);
                    lval_52 = (lval_52 + 0x1u);
                    continue;
                } else {
                    lval_51 = (lval_51 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_51;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10025600u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_56 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_56 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_57 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        u32 mval_59 = 0u;
        if (gval_57 != 0x0u) {
            mval_59 = 0x10480000u;
        } else {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
            mval_59 = 0x2u;
        }
        u32 gval_60 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_60 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x2117364u, mval_59);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x100256b4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_62 = detail::readGlobal<u8>(0x100256b4u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_62) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_63 = 0x0u;
            u32 lval_64 = 0x100256b4u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_64 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_63 = (lval_63 + 0x1u);
                    lval_64 = (lval_64 + 0x1u);
                    continue;
                } else {
                    lval_63 = (lval_63 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_63;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x100255c0u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x0u;
            u32 lval_71 = 0x100255c0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_71 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_70 = (lval_70 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_70;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x100255c0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x2117364u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10025610u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10025610u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10025610u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_82 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_82);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_84 = detail::readGlobal<u8>(0x10025638u);
        u32 mval_88 = 0u;
        if (static_cast<u32>(gflag_84) == 0x0u) {
            mval_88 = 0x0u;
        } else {
            u32 lval_85 = 0x0u;
            u32 lval_86 = 0x10025638u;
            while (true) {
                u8 flag_87 = detail::readGuest<u8>((lval_86 + 0x1u));
                if (static_cast<u32>(flag_87) != 0x0u) {
                    lval_85 = (lval_85 + 0x1u);
                    lval_86 = (lval_86 + 0x1u);
                    continue;
                } else {
                    lval_85 = (lval_85 + 0x1u);
                    break;
                }
            }
            mval_88 = lval_85;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10025638u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_88);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_89 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_89 != 0x0u)) {
        u32 gval_90 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_90 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x2117364u, gval_90);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10025644u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_92 = detail::readGlobal<u8>(0x10025644u);
        u32 mval_96 = 0u;
        if (static_cast<u32>(gflag_92) == 0x0u) {
            mval_96 = 0x0u;
        } else {
            u32 lval_93 = 0x0u;
            u32 lval_94 = 0x10025644u;
            while (true) {
                u8 flag_95 = detail::readGuest<u8>((lval_94 + 0x1u));
                if (static_cast<u32>(flag_95) != 0x0u) {
                    lval_93 = (lval_93 + 0x1u);
                    lval_94 = (lval_94 + 0x1u);
                    continue;
                } else {
                    lval_93 = (lval_93 + 0x1u);
                    break;
                }
            }
            mval_96 = lval_93;
        }
        u32 val_97 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_96);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_96);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_97);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_98 = detail::readGlobal<u8>(0x100255ccu);
        u32 mval_102 = 0u;
        if (static_cast<u32>(gflag_98) == 0x0u) {
            mval_102 = 0x0u;
        } else {
            u32 lval_99 = 0x0u;
            u32 lval_100 = 0x100255ccu;
            while (true) {
                u8 flag_101 = detail::readGuest<u8>((lval_100 + 0x1u));
                if (static_cast<u32>(flag_101) != 0x0u) {
                    lval_99 = (lval_99 + 0x1u);
                    lval_100 = (lval_100 + 0x1u);
                    continue;
                } else {
                    lval_99 = (lval_99 + 0x1u);
                    break;
                }
            }
            mval_102 = lval_99;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x100255ccu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_102);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02116abc, &action_helper_02116abc);

void action_helper_021219d8(void* arg_p0) { botw::abi::call<void>(0x0212192cu, arg_p0); }
BOTW_EXPORT(0x021219d8, &action_helper_021219d8);

void action_helper_02122114(void* arg_p0) { botw::abi::call<void>(0x02122068u, arg_p0); }
BOTW_EXPORT(0x02122114, &action_helper_02122114);

void action_helper_02122918(void* arg_p0) { botw::abi::call<void>(0x0212286cu, arg_p0); }
BOTW_EXPORT(0x02122918, &action_helper_02122918);

void action_helper_02124564(void* arg_p0, void* arg_p1, void* arg_p2) {
    botw::GuestLocal<detail::LocalStorage<0xb0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        detail::copyWords(detail::addOffset(stack_buf.ptr(), 0x44), detail::addOffset(arg_p0, 0x80),
                          9u);
        u32 val_10 = detail::readField<u32>(arg_p0, 0x48);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_11);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        botw::abi::call<void>(0x020344ecu, detail::addOffset(stack_buf.ptr(), 0x68),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x54);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x70);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x68);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x50);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x54);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x88);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x74);
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x78);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x80);
        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x84);
        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x64);
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x50);
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x50);
        detail::writeField<f32>(stack_buf.ptr(), 0x34,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_30), static_cast<f64>(fval_33),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_25), static_cast<f64>(fval_28),
                                        static_cast<f64>(static_cast<f32>(fval_17 * fval_27))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x38,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_31), static_cast<f64>(fval_33),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_26), static_cast<f64>(fval_28),
                                        static_cast<f64>(static_cast<f32>(fval_18 * fval_27))))))));
        f32 fval_37 = detail::readField<f32>(arg_p1, 0x0);
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x5c);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_21), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(fval_12 * fval_13))))))));
        f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        f32 fval_41 = detail::readField<f32>(arg_p1, 0x4);
        f32 fval_42 = detail::readField<f32>(arg_p1, 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_41);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_34), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(fval_14 * fval_13))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x3c,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_33), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_32), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(fval_29 * fval_13))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_30), static_cast<f64>(fval_38),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_25), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(fval_17 * fval_19))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_31), static_cast<f64>(fval_38),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_26), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(fval_18 * fval_19))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_30), static_cast<f64>(fval_35),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_25), static_cast<f64>(fval_24),
                                        static_cast<f64>(static_cast<f32>(fval_17 * fval_23))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_31), static_cast<f64>(fval_35),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_26), static_cast<f64>(fval_24),
                                        static_cast<f64>(static_cast<f32>(fval_18 * fval_23))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_37);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_42);
        if (!(arg_p2 != nullptr)) {
            f32 fval_43 = detail::readField<f32>(arg_p0, 0xc4);
            f32 fval_44 = detail::readField<f32>(arg_p0, 0xc8);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_43);
            f32 fval_45 = detail::readField<f32>(arg_p0, 0xcc);
            detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_44);
            detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_45);
        }
        botw::abi::call<void>(0x03489a80u, val_2, detail::addOffset(stack_buf.ptr(), 0x14),
                              1.1920929e-07f);
    }
}
BOTW_EXPORT(0x02124564, &action_helper_02124564);

u32 action_helper_02124c7c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x58);
    if (val_1 == 0x0u) {
        return 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0378de50u, val_1, 0x0u, 0x0u);
        u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
        if (!(gval_3 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10027714u);
        }
        u32 mval_6 = 0u;
        if (res_2 == 0x0u) {
            mval_6 = 0x0u;
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc, 0x10485cdcu);
            u32 mval_5 = 0u;
            if (res_4 != 0x0u) {
                mval_5 = res_2;
            } else {
                mval_5 = 0x0u;
            }
            mval_6 = mval_5;
        }
        u32 gval_7 = detail::readGlobal<u32>(0x10487aa4u);
        if (!(gval_7 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x10027754u);
        }
        if (mval_6 == 0x0u) {
            return 0x1u;
        } else {
            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(mval_6), 0xe8, 0xc, 0x10487aa0u);
            if (res_8 == 0x0u) {
                return 0x1u;
            } else {
                if (mval_6 == 0x0u) {
                    return 0x1u;
                } else {
                    if ((mval_6 + 0xf04u) == 0x0u) {
                        return 0x1u;
                    } else {
                        u32 lval_9 = 0x18u;
                        u32 lval_10 = 0x0u;
                        while (true) {
                            u32 res_11 =
                                botw::abi::call<u32>(0x02a205e0u, (mval_6 + 0xf04u), lval_10);
                            u32 res_12 = botw::abi::call<u32>(0x0378db34u, res_11);
                            if (res_12 == 0x0u) {
                                if ((lval_9 - 0x1u) != 0x0u) {
                                    lval_9 = (lval_9 - 0x1u);
                                    lval_10 = (lval_10 + 0x1u);
                                    continue;
                                } else {
                                    return 0x1u;
                                }
                            } else {
                                return 0x0u;
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02124c7c, &action_helper_02124c7c);

void action_helper_0212c1b0(void* arg_p0, void* arg_p1, void* arg_p2) {
    botw::GuestLocal<detail::LocalStorage<0xb0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        detail::copyWords(detail::addOffset(stack_buf.ptr(), 0x44), detail::addOffset(arg_p0, 0x6c),
                          9u);
        u32 val_10 = detail::readField<u32>(arg_p0, 0x34);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_11);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        botw::abi::call<void>(0x020344ecu, detail::addOffset(stack_buf.ptr(), 0x68),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x54);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x70);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x68);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x50);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x54);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x88);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x74);
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x78);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x80);
        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x84);
        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x64);
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x50);
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x50);
        detail::writeField<f32>(stack_buf.ptr(), 0x34,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_30), static_cast<f64>(fval_33),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_25), static_cast<f64>(fval_28),
                                        static_cast<f64>(static_cast<f32>(fval_17 * fval_27))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x38,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_31), static_cast<f64>(fval_33),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_26), static_cast<f64>(fval_28),
                                        static_cast<f64>(static_cast<f32>(fval_18 * fval_27))))))));
        f32 fval_37 = detail::readField<f32>(arg_p1, 0x0);
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x5c);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_21), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(fval_12 * fval_13))))))));
        f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        f32 fval_41 = detail::readField<f32>(arg_p1, 0x4);
        f32 fval_42 = detail::readField<f32>(arg_p1, 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_41);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_34), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(fval_14 * fval_13))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x3c,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_33), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_32), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(fval_29 * fval_13))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_30), static_cast<f64>(fval_38),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_25), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(fval_17 * fval_19))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_31), static_cast<f64>(fval_38),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_26), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(fval_18 * fval_19))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_30), static_cast<f64>(fval_35),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_25), static_cast<f64>(fval_24),
                                        static_cast<f64>(static_cast<f32>(fval_17 * fval_23))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_31), static_cast<f64>(fval_35),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_26), static_cast<f64>(fval_24),
                                        static_cast<f64>(static_cast<f32>(fval_18 * fval_23))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_37);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_42);
        if (!(arg_p2 != nullptr)) {
            f32 fval_43 = detail::readField<f32>(arg_p0, 0xb8);
            f32 fval_44 = detail::readField<f32>(arg_p0, 0xbc);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_43);
            f32 fval_45 = detail::readField<f32>(arg_p0, 0xc0);
            detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_44);
            detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_45);
        }
        botw::abi::call<void>(0x03489a80u, val_2, detail::addOffset(stack_buf.ptr(), 0x14),
                              1.1920929e-07f);
    }
}
BOTW_EXPORT(0x0212c1b0, &action_helper_0212c1b0);

void action_helper_02138c0c() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x11cc, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x11c4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x11d0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x11c8,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x2139748u, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10030000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1002a3c8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1002a3c8u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1002a3c8u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1002a3f4u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x1002a3f4u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1002a3f4u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1002a3f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x1002a3f4u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x2139748u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1002a4a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1002a4a4u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1002a4a4u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1002a400u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1002a400u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1002a400u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x2139748u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1002a40cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1002a40cu);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1002a40cu;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1002a434u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1002a434u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1002a434u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x2139748u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1002a538u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1002a538u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1002a538u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1002a3b0u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1002a3b0u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1002a3b0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x2139748u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1002a444u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1002a444u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1002a444u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1002a46cu);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1002a46cu;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1002a46cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x2139748u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1002a478u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1002a478u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1002a478u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1002a3bcu);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1002a3bcu;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1002a3bcu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02138c0c, &action_helper_02138c0c);

void action_helper_0213dd34() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1488, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1480, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x148c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1484,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x213e928u, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10030000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1002aff8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1002aff8u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1002aff8u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1002b024u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x1002b024u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1002b024u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1002b024u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x1002b024u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x213e928u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1002b0a0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1002b0a0u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1002b0a0u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1002b030u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1002b030u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1002b030u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x213e928u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1002af60u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1002af60u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1002af60u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1002af88u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1002af88u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1002af88u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x213e928u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1002b03cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1002b03cu);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1002b03cu;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1002af48u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1002af48u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1002af48u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x213e928u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1002af98u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1002af98u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1002af98u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1002afc0u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1002afc0u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1002afc0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x213e928u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1002afccu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1002afccu);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1002afccu;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1002af54u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1002af54u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1002af54u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0213dd34, &action_helper_0213dd34);

u32 action_helper_0213f960(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    if (val_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x02c19940u, val_1);
        if (res_2 == 0x0u) {
            return 0x0u;
        } else {
            u32 res_3 = botw::abi::call<u32>(0x02c1998cu, val_1);
            if (static_cast<s32>(0x0u) >= static_cast<s32>(res_3)) {
                return 0x0u;
            } else {
                u32 lval_4 = 0x0u;
                u32 eval_12 = 0u;
                while (true) {
                    u32 res_21 = botw::abi::call<u32>(0x02c19904u, val_1, lval_4);
                    if (res_21 == 0x0u) {
                        if (static_cast<s32>((lval_4 + 0x1u)) < static_cast<s32>(res_3)) {
                            lval_4 = (lval_4 + 0x1u);
                            continue;
                        } else {
                            return 0x0u;
                        }
                    } else {
                        u32 res_22 = botw::abi::call<u32>(0x03396390u, (res_21 + 0x34u));
                        if (res_22 == 0x0u) {
                            if (static_cast<s32>((lval_4 + 0x1u)) < static_cast<s32>(res_3)) {
                                lval_4 = (lval_4 + 0x1u);
                                continue;
                            } else {
                                return 0x0u;
                            }
                        } else {
                            eval_12 = (res_21 + 0x34u);
                            break;
                        }
                    }
                }
                detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                u32 val_23 = detail::readField<u32>(detail::globalPtr(eval_12), 0x4);
                if (val_23 == 0xffffffffu) {
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    u32 res_25 =
                        botw::abi::call<u32>(0x02d3eb38u, detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                    return res_25;
                } else {
                    u32 val_26 = detail::readField<u32>(detail::globalPtr(eval_12), 0x0);
                    u32 res_27 = botw::abi::call<u32>(0x0378d87cu, val_26);
                    u32 val_29 = detail::readField<u32>(detail::globalPtr(eval_12), 0x0);
                    u32 val_30 = detail::readField<u32>(detail::globalPtr(eval_12), 0x4);
                    u32 res_31 = botw::abi::call<u32>(
                        0x0378d8dcu, val_29, val_30,
                        static_cast<u32>(detail::readField<u8>(detail::globalPtr(eval_12), 0x8)));
                    if (!(res_31 == 0x0u)) {
                        u32 gval_32 = detail::readGlobal<u32>(0x10485cd8u);
                        if (!(gval_32 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0,
                                                    0x1002b588u);
                        }
                        u32 res_33 =
                            detail::vcallAt<u32>(detail::globalPtr(res_31), 0xe8, 0xc, 0x10485cdcu);
                        u32 mval_34 = 0u;
                        if (res_33 != 0x0u) {
                            mval_34 = res_31;
                        } else {
                            mval_34 = 0x0u;
                        }
                        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              mval_34);
                    }
                    if (res_27 == 0x0u) {
                        u32 res_36 = botw::abi::call<u32>(0x02d3eb38u,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        return res_36;
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_27);
                        u32 res_38 = botw::abi::call<u32>(0x02d3eb38u,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        return res_38;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0213f960, &action_helper_0213f960);

void action_helper_021405e0(void* arg_p0) { botw::abi::call<void>(0x0213ef70u, arg_p0); }
BOTW_EXPORT(0x021405e0, &action_helper_021405e0);

void action_helper_0214f5cc(u32 arg_u0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_p1 == nullptr)) {
        u32 val_1 = detail::readField<u32>(arg_p1, 0x58);
        if (!(val_1 == 0x0u)) {
            if (static_cast<s32>(val_1) <= static_cast<s32>(0x0u)) {
                botw::abi::call<void>(0x030bb7f0u, detail::addOffset(arg_p1, 0x8));
                botw::abi::call<void>(0x030bb7f8u, detail::addOffset(arg_p1, 0x8));
            } else {
                u32 val_3 = detail::readField<u32>(arg_p1, 0x54);
                if (val_3 == 0x0u) {
                    botw::abi::call<void>(0x030bb7f0u, detail::addOffset(arg_p1, 0x8));
                    botw::abi::call<void>(0x030bb7f8u, detail::addOffset(arg_p1, 0x8));
                } else {
                    u32 val_5 = detail::readField<u32>(arg_p1, 0x5c);
                    f32 fres_6 = botw::abi::call<f32>(0x030bb7f0u, detail::addOffset(arg_p1, 0x8));
                    if ((val_3 - val_5) == 0x0u) {
                    } else {
                        u32 lval_7 = (val_3 - val_5);
                        f32 flval_8 = fres_6;
                        while (true) {
                            u32 val_23 = detail::readField<u32>(detail::globalPtr(lval_7), 0x4);
                            f32 fmv_30 = 0.0f;
                            if (val_23 == 0x0u) {
                                fmv_30 = flval_8;
                            } else {
                                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                                detail::writeField<u8>(stack_buf.ptr(), 0x10,
                                                       static_cast<u8>(0x0u));
                                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                                botw::abi::call<void>(
                                    0x0339e4d4u, detail::addOffset(stack_buf.ptr(), 0x8), val_23);
                                u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                                if (val_25 == 0x0u) {
                                } else {
                                    u32 res_26 = botw::abi::call<u32>(
                                        0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
                                    botw::abi::call<void>(0x02b38984u, (arg_u0 + 0x30u), res_26,
                                                          0x1u);
                                }
                                f32 fres_29 = botw::abi::call<f32>(
                                    0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                                fmv_30 = fres_29;
                            }
                            u32 val_31 =
                                detail::readField<u32>(detail::addOffset(arg_p1, 0x50), 0xc);
                            u32 val_32 =
                                detail::readField<u32>(detail::globalPtr((lval_7 + val_31)), 0x4);
                            u32 mval_33 = 0u;
                            if (val_32 == detail::guestAddrOf(detail::addOffset(arg_p1, 0x50))) {
                                mval_33 = 0x0u;
                            } else {
                                mval_33 = (val_32 - val_31);
                            }
                            if (mval_33 != 0x0u) {
                                lval_7 = mval_33;
                                flval_8 = fmv_30;
                                continue;
                            } else {
                                flval_8 = fmv_30;
                                break;
                            }
                        }
                    }
                    botw::abi::call<void>(0x030bb7f8u, detail::addOffset(arg_p1, 0x8));
                }
            }
        }
    }
}
BOTW_EXPORT(0x0214f5cc, &action_helper_0214f5cc);

void action_helper_0215ba04() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2fc0, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2fb8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2fc4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2fbc,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x215c27cu, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10030000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10030f08u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10030f08u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10030f08u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10030f34u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x10030f34u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10030f34u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10030f34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x10030f34u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x215c27cu, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10030fb0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10030fb0u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10030fb0u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10030f40u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10030f40u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10030f40u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x215c27cu, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10030e70u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10030e70u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10030e70u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10030e98u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10030e98u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10030e98u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x215c27cu, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10030f4cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10030f4cu);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10030f4cu;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10030e58u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10030e58u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10030e58u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x215c27cu, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10030ea8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10030ea8u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10030ea8u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10030ed0u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10030ed0u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10030ed0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x215c27cu, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10030edcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10030edcu);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10030edcu;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10030e64u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10030e64u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10030e64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0215ba04, &action_helper_0215ba04);

void action_helper_021622d8() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3214, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x320c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x3218, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x3210,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x2162b4cu, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10030000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10032674u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10032674u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10032674u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x100326a0u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x100326a0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x100326a0u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x100326a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x100326a0u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x2162b4cu, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10032750u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10032750u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10032750u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x100326acu);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x100326acu;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x100326acu);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x2162b4cu, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x100326b8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x100326b8u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x100326b8u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x100326e0u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x100326e0u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x100326e0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x2162b4cu, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x100327e4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x100327e4u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x100327e4u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1003265cu);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1003265cu;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1003265cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x2162b4cu, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x100326f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x100326f0u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x100326f0u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10032718u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10032718u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10032718u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x2162b4cu, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10032724u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10032724u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10032724u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10032668u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10032668u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10032668u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x021622d8, &action_helper_021622d8);

void action_helper_0216886c() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x40e0, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x40dc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x40e1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x40d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x40d4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x40d8, 3.40282347e+38f);
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x21690f4u, 0x104a0000u,
                                  0x10030000u, 0x104a0000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10033b20u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10033b20u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x0u;
            u32 lval_6 = 0x10033b20u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_6 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_5;
        }
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_10);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_12 = detail::readGlobal<u8>(0x10033b4cu);
        u32 mval_17 = 0u;
        if (static_cast<u32>(gflag_12) == 0x0u) {
            mval_17 = 0x0u;
        } else {
            u32 lval_13 = 0x10033b4cu;
            u32 lval_14 = 0x0u;
            while (true) {
                u8 flag_15 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_15) != 0x0u) {
                    lval_13 = (lval_13 + 0x1u);
                    lval_14 = (lval_14 + 0x1u);
                    continue;
                } else {
                    lval_13 = (lval_13 + 0x1u);
                    lval_14 = (lval_14 + 0x1u);
                    break;
                }
            }
            mval_17 = lval_14;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10033b4cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_17);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_19 = static_cast<u32>(gflag_12);
    }
    u32 gval_21 = detail::readGlobal<u32>(0x1048692cu);
    if (!(gval_21 != 0x0u)) {
        u32 gval_22 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_22 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x21690f4u, mval_19,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10033bc8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_24 = detail::readGlobal<u8>(0x10033bc8u);
        u32 mval_30 = 0u;
        if (static_cast<u32>(gflag_24) == 0x0u) {
            mval_30 = 0x0u;
        } else {
            u32 lval_25 = 0x10033bc8u;
            u32 lval_26 = 0x0u;
            while (true) {
                u8 flag_28 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_28) != 0x0u) {
                    lval_25 = (lval_25 + 0x1u);
                    lval_26 = (lval_26 + 0x1u);
                    continue;
                } else {
                    lval_25 = (lval_25 + 0x1u);
                    lval_26 = (lval_26 + 0x1u);
                    break;
                }
            }
            mval_30 = lval_26;
        }
        u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_30);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_30);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_31);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_33 = detail::readGlobal<u8>(0x10033b58u);
        u32 mval_37 = 0u;
        if (static_cast<u32>(gflag_33) == 0x0u) {
            mval_37 = 0x0u;
        } else {
            u32 lval_34 = 0x0u;
            u32 lval_35 = 0x10033b58u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_35 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_34 = (lval_34 + 0x1u);
                    lval_35 = (lval_35 + 0x1u);
                    continue;
                } else {
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_37 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10033b58u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_37);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_38 = detail::readGlobal<u32>(0x1048699cu);
    if (!(gval_38 != 0x0u)) {
        u32 gval_39 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_39 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x21690f4u, 0x10480000u,
                                  gval_39, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10033a88u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_41 = detail::readGlobal<u8>(0x10033a88u);
        u32 mval_46 = 0u;
        if (static_cast<u32>(gflag_41) == 0x0u) {
            mval_46 = 0x0u;
        } else {
            u32 lval_42 = 0x0u;
            u32 lval_43 = 0x10033a88u;
            while (true) {
                u8 flag_45 = detail::readGuest<u8>((lval_43 + 0x1u));
                if (static_cast<u32>(flag_45) != 0x0u) {
                    lval_42 = (lval_42 + 0x1u);
                    lval_43 = (lval_43 + 0x1u);
                    continue;
                } else {
                    lval_42 = (lval_42 + 0x1u);
                    lval_43 = (lval_43 + 0x1u);
                    break;
                }
            }
            mval_46 = lval_42;
        }
        u32 val_48 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_46);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_46);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_48);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_50 = detail::readGlobal<u8>(0x10033ab0u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_50) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_51 = 0x0u;
            u32 lval_52 = 0x10033ab0u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_52 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_51 = (lval_51 + 0x1u);
                    lval_52 = (lval_52 + 0x1u);
                    continue;
                } else {
                    lval_51 = (lval_51 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_51;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10033ab0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_56 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_56 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_57 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (gval_57 != 0x0u) {
        } else {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x21690f4u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10033b64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10033b64u);
        u32 mval_65 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_65 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10033b64u;
            while (true) {
                u8 flag_64 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_64) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_65 = lval_62;
        }
        u32 val_66 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_65);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_65);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_66);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_68 = detail::readGlobal<u8>(0x10033a70u);
        u32 mval_72 = 0u;
        if (static_cast<u32>(gflag_68) == 0x0u) {
            mval_72 = 0x0u;
        } else {
            u32 lval_69 = 0x0u;
            u32 lval_70 = 0x10033a70u;
            while (true) {
                u8 flag_71 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_71) != 0x0u) {
                    lval_69 = (lval_69 + 0x1u);
                    lval_70 = (lval_70 + 0x1u);
                    continue;
                } else {
                    lval_69 = (lval_69 + 0x1u);
                    break;
                }
            }
            mval_72 = lval_69;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10033a70u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_72);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
    }
    u32 gval_73 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_73 != 0x0u)) {
        u32 gval_74 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_74 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x21690f4u, gval_73,
                                  0x10480000u, 0x1u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10033ac0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_76 = detail::readGlobal<u8>(0x10033ac0u);
        u32 mval_80 = 0u;
        if (static_cast<u32>(gflag_76) == 0x0u) {
            mval_80 = 0x0u;
        } else {
            u32 lval_77 = 0x0u;
            u32 lval_78 = 0x10033ac0u;
            while (true) {
                u8 flag_79 = detail::readGuest<u8>((lval_78 + 0x1u));
                if (static_cast<u32>(flag_79) != 0x0u) {
                    lval_77 = (lval_77 + 0x1u);
                    lval_78 = (lval_78 + 0x1u);
                    continue;
                } else {
                    lval_77 = (lval_77 + 0x1u);
                    break;
                }
            }
            mval_80 = lval_77;
        }
        u32 val_81 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_80);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_80);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_81);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_83 = detail::readGlobal<u8>(0x10033ae8u);
        u32 mval_87 = 0u;
        if (static_cast<u32>(gflag_83) == 0x0u) {
            mval_87 = 0x0u;
        } else {
            u32 lval_84 = 0x0u;
            u32 lval_85 = 0x10033ae8u;
            while (true) {
                u8 flag_86 = detail::readGuest<u8>((lval_85 + 0x1u));
                if (static_cast<u32>(flag_86) != 0x0u) {
                    lval_84 = (lval_84 + 0x1u);
                    lval_85 = (lval_85 + 0x1u);
                    continue;
                } else {
                    lval_84 = (lval_84 + 0x1u);
                    break;
                }
            }
            mval_87 = lval_84;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10033ae8u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_87);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_88 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_88 != 0x0u)) {
        u32 gval_89 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_89 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x21690f4u, gval_89);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10033af4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_91 = detail::readGlobal<u8>(0x10033af4u);
        u32 mval_95 = 0u;
        if (static_cast<u32>(gflag_91) == 0x0u) {
            mval_95 = 0x0u;
        } else {
            u32 lval_92 = 0x0u;
            u32 lval_93 = 0x10033af4u;
            while (true) {
                u8 flag_94 = detail::readGuest<u8>((lval_93 + 0x1u));
                if (static_cast<u32>(flag_94) != 0x0u) {
                    lval_92 = (lval_92 + 0x1u);
                    lval_93 = (lval_93 + 0x1u);
                    continue;
                } else {
                    lval_92 = (lval_92 + 0x1u);
                    break;
                }
            }
            mval_95 = lval_92;
        }
        u32 val_96 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_95);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_95);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_96);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_97 = detail::readGlobal<u8>(0x10033a7cu);
        u32 mval_101 = 0u;
        if (static_cast<u32>(gflag_97) == 0x0u) {
            mval_101 = 0x0u;
        } else {
            u32 lval_98 = 0x0u;
            u32 lval_99 = 0x10033a7cu;
            while (true) {
                u8 flag_100 = detail::readGuest<u8>((lval_99 + 0x1u));
                if (static_cast<u32>(flag_100) != 0x0u) {
                    lval_98 = (lval_98 + 0x1u);
                    lval_99 = (lval_99 + 0x1u);
                    continue;
                } else {
                    lval_98 = (lval_98 + 0x1u);
                    break;
                }
            }
            mval_101 = lval_98;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10033a7cu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_101);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0216886c, &action_helper_0216886c);

void action_helper_0217a50c(void* arg_p0) { botw::abi::call<void>(0x02176c28u, arg_p0); }
BOTW_EXPORT(0x0217a50c, &action_helper_0217a50c);

void action_helper_0217d240() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5938, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x5930, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x593c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x5934,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x217daf4u, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10030000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100374a8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x100374a8u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x100374a8u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x100374d4u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x100374d4u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x100374d4u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x100374d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x100374d4u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x217daf4u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10037550u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10037550u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10037550u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x100374e0u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x100374e0u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x100374e0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x217daf4u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10037410u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10037410u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10037410u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10037438u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10037438u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10037438u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x217daf4u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x100374ecu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x100374ecu);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x100374ecu;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x100373f8u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x100373f8u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x100373f8u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x217daf4u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10037448u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10037448u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10037448u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10037470u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10037470u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10037470u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x217daf4u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1003747cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1003747cu);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1003747cu;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10037404u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10037404u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10037404u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0217d240, &action_helper_0217d240);

void action_helper_0218064c(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x100, static_cast<u8>(0x1u));
    botw::abi::call<void>(0x021804a0u, arg_p0);
}
BOTW_EXPORT(0x0218064c, &action_helper_0218064c);

void action_helper_02183378(u32 arg_u0) { botw::abi::call<void>(0x020de3e0u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02183378, &action_helper_02183378);

void action_helper_02183380(u32 arg_u0) { botw::abi::call<void>(0x020de408u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02183380, &action_helper_02183380);

void action_helper_0219b924() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7538, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x7530, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x753c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7534,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x219c634u, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10040000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1003c424u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1003c424u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1003c424u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1003c450u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x1003c450u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1003c450u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1003c450u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x1003c450u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x219c634u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1003c4ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1003c4ccu);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1003c4ccu;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1003c45cu);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1003c45cu;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1003c45cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x219c634u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1003c38cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1003c38cu);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1003c38cu;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1003c3b4u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1003c3b4u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1003c3b4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x219c634u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1003c468u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1003c468u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1003c468u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1003c374u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1003c374u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1003c374u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x219c634u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1003c3c4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1003c3c4u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1003c3c4u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1003c3ecu);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1003c3ecu;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1003c3ecu);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x219c634u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1003c3f8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1003c3f8u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1003c3f8u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1003c380u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1003c380u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1003c380u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0219b924, &action_helper_0219b924);

void action_helper_0219cf20() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7558, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x7550, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x755c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x7554,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104a0000u;
        mval_18 = 0x104a0000u;
        mval_19 = 0x104a0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x219d948u, 0x104a0000u,
                                  0x104a0000u, 0x1u, 0x10040000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1003c934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1003c934u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1003c934u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1003c960u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x1003c960u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1003c960u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1003c960u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x1003c960u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x219d948u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1003c9dcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1003c9dcu);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1003c9dcu;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1003c96cu);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1003c96cu;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1003c96cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x219d948u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1003c89cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1003c89cu);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1003c89cu;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1003c8c4u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1003c8c4u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1003c8c4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x219d948u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1003c978u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1003c978u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1003c978u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1003c884u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1003c884u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1003c884u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x219d948u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1003c8d4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1003c8d4u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1003c8d4u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1003c8fcu);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1003c8fcu;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1003c8fcu);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x219d948u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1003c908u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1003c908u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1003c908u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1003c890u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1003c890u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1003c890u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0219cf20, &action_helper_0219cf20);

void action_helper_021afae0() {
    botw::abi::call<void>(0x0200bfecu, 0x1046304cu, 0x2u, 0xcu, 0x21affe4u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x021afae0, &action_helper_021afae0);

void action_helper_021b30c0() {
    botw::abi::call<void>(0x0200bfecu, 0x104a91a8u, 0x1u, 0x34u, 0x21b36d8u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x021b30c0, &action_helper_021b30c0);

void action_helper_021b3ea0() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6e20,
                            detail::bitsToFloat(0x7f800000u));
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6e1c, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6e18, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6e24, 0x0u);
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104b0000u;
        mval_18 = 0x104b0000u;
        mval_19 = 0x104b0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x21b48e8u, 0x104b0000u,
                                  0x104b0000u, 0x1u, 0x104b0000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100407dcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x100407dcu);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x100407dcu;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10040808u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x10040808u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10040808u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10040808u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x10040808u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x21b48e8u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10040884u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10040884u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10040884u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10040814u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10040814u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10040814u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x21b48e8u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10040744u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10040744u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10040744u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1004076cu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1004076cu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1004076cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x21b48e8u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10040820u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10040820u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10040820u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1004072cu);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1004072cu;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1004072cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x21b48e8u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1004077cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1004077cu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1004077cu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x100407a4u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x100407a4u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x100407a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x21b48e8u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x100407b0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x100407b0u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x100407b0u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10040738u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10040738u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10040738u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x021b3ea0, &action_helper_021b3ea0);

void action_helper_021b9e20() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x69d4, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x69dc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x69d0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x69d8,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104b0000u;
        mval_18 = 0x104b0000u;
        mval_19 = 0x104b0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x21ba698u, 0x104b0000u,
                                  0x104b0000u, 0x1u, 0x10040000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10041c7cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10041c7cu);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10041c7cu;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10041ca8u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x10041ca8u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10041ca8u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10041ca8u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x10041ca8u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x21ba698u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10041d24u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10041d24u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10041d24u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10041cb4u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10041cb4u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10041cb4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x21ba698u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10041be4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10041be4u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10041be4u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10041c0cu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10041c0cu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10041c0cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x21ba698u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10041cc0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10041cc0u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10041cc0u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10041bccu);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10041bccu;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10041bccu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x21ba698u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10041c1cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10041c1cu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10041c1cu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10041c44u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10041c44u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10041c44u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x21ba698u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10041c50u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10041c50u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10041c50u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10041bd8u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10041bd8u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10041bd8u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x021b9e20, &action_helper_021b9e20);

void action_helper_021c3dd0() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6754, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x675c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6750, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6758,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104b0000u;
        mval_18 = 0x104b0000u;
        mval_19 = 0x104b0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x21c47f8u, 0x104b0000u,
                                  0x104b0000u, 0x1u, 0x10040000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10043a38u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10043a38u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10043a38u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10043a64u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x10043a64u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10043a64u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10043a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x10043a64u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x21c47f8u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10043ae0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10043ae0u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10043ae0u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10043a70u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10043a70u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10043a70u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x21c47f8u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x100439a0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x100439a0u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x100439a0u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x100439c8u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x100439c8u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x100439c8u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x21c47f8u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10043a7cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10043a7cu);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10043a7cu;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10043988u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10043988u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10043988u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x21c47f8u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x100439d8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x100439d8u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x100439d8u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10043a00u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10043a00u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10043a00u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x21c47f8u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10043a0cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10043a0cu);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10043a0cu;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10043994u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10043994u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10043994u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x021c3dd0, &action_helper_021c3dd0);

void action_helper_021c86ac() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x65c8,
                            detail::bitsToFloat(0x7f800000u));
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x65c4, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x65c0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x65cc, 0x0u);
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104b0000u;
        mval_18 = 0x104b0000u;
        mval_19 = 0x104b0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x21c8f60u, 0x104b0000u,
                                  0x104b0000u, 0x1u, 0x104b0000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10044708u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10044708u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10044708u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10044734u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x10044734u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10044734u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10044734u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x10044734u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x21c8f60u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x100447e4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x100447e4u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x100447e4u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10044740u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10044740u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10044740u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x21c8f60u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1004474cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1004474cu);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1004474cu;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10044774u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10044774u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10044774u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x21c8f60u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10044878u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10044878u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10044878u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x100446f0u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x100446f0u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x100446f0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x21c8f60u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10044784u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10044784u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10044784u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x100447acu);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x100447acu;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x100447acu);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x21c8f60u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x100447b8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x100447b8u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x100447b8u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x100446fcu);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x100446fcu;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x100446fcu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x021c86ac, &action_helper_021c86ac);

void action_helper_021c91ec() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x65b8,
                            detail::bitsToFloat(0x7f800000u));
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x65b4, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x65b0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x65bc, 0x0u);
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104b0000u;
        mval_18 = 0x104b0000u;
        mval_19 = 0x104b0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x21c9aa0u, 0x104b0000u,
                                  0x104b0000u, 0x1u, 0x104b0000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10044a40u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10044a40u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10044a40u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10044a6cu);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x10044a6cu;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10044a6cu;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10044a6cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x10044a6cu;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x21c9aa0u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10044b1cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10044b1cu);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10044b1cu;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10044a78u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10044a78u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10044a78u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x21c9aa0u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10044a84u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10044a84u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10044a84u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10044aacu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10044aacu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10044aacu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x21c9aa0u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10044bb0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10044bb0u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10044bb0u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10044a28u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10044a28u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10044a28u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x21c9aa0u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10044abcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10044abcu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10044abcu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10044ae4u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10044ae4u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10044ae4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x21c9aa0u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10044af0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10044af0u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10044af0u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10044a34u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10044a34u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10044a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x021c91ec, &action_helper_021c91ec);

void action_helper_021d106c() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x60f0, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x60f8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x60ec, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x60f4,
                            detail::bitsToFloat(0x7f800000u));
    u32 mval_17 = 0u;
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (gval_1 != 0x0u) {
        mval_17 = 0x104b0000u;
        mval_18 = 0x104b0000u;
        mval_19 = 0x104b0000u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486904u, 0x5u, 0x8u, 0x21d1918u, 0x104b0000u,
                                  0x104b0000u, 0x1u, 0x10040000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100461acu);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x100461acu);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x100461acu;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x100461d8u);
        u32 mval_15 = 0u;
        u32 mval_16 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
            mval_16 = 0x100461d8u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x100461d8u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
            mval_16 = lval_13;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x100461d8u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
        mval_17 = static_cast<u32>(gflag_11);
        mval_18 = mval_16;
        mval_19 = 0x100461d8u;
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486934u, 0xdu, 0x8u, 0x21d1918u, mval_17,
                                  mval_18, mval_19, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10046288u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10046288u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10046288u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x100461e4u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x100461e4u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x100461e4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869a4u, 0x5u, 0x8u, 0x21d1918u, 0x1u,
                                  0x10480000u, 0x10480000u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x100461f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x100461f0u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x100461f0u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10046218u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10046218u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10046218u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x104869f4u, 0x7u, 0x8u, 0x21d1918u, 0x10480000u,
                                  0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1004631cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1004631cu);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1004631cu;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10046194u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10046194u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10046194u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a34u, 0x5u, 0x8u, 0x21d1918u, gval_74);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10046228u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10046228u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10046228u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10046250u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10046250u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10046250u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0200c00cu, 0x10486a64u, 0x5u, 0x8u, 0x21d1918u, gval_91, 0x1u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1004625cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1004625cu);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1004625cu;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x100461a0u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x100461a0u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x100461a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x021d106c, &action_helper_021d106c);

void action_helper_021dcd10(u32 arg_u0, u32 arg_u1) {
    botw::abi::call<void>(0x021dcc6cu, (arg_u0 - 0x10u), arg_u1);
}
BOTW_EXPORT(0x021dcd10, &action_helper_021dcd10);

void action_helper_021eb79c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x02b746c0u, val_3, 0.99000001f);
        return;
    } else {
        botw::abi::call<void>(0x021eb628u, arg_p0, 0x1u);
        return;
    }
}
BOTW_EXPORT(0x021eb79c, &action_helper_021eb79c);

void action_helper_021f548c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0xc, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, -0.100000001f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004ee4cu);
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_2) == 0x0u)) {
        detail::writeField<u8>(stack_buf.ptr(), 0xc, static_cast<u8>(0x1u));
    }
    u32 gval_3 = detail::readGlobal<u32>(0x10486330u);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486330u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486334u), 0x0, 0x1004ee74u);
    }
    if (val_4 == 0x0u) {
        return;
    } else {
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0xe8, 0xc, 0x10486334u);
        if (res_5 == 0x0u) {
            return;
        } else {
            if (val_4 == 0x0u) {
                return;
            } else {
                u32 res_6 = botw::abi::call<u32>(0x021f5438u, arg_p0);
                if (res_6 == 0x0u) {
                    u32 val_7 = detail::readField<u32>(detail::addOffset(arg_p0, 0x10), 0x0);
                    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
                    if (!(static_cast<s32>(val_8) < static_cast<s32>(0x0u))) {
                        botw::abi::call<void>(0x020081acu, val_4, 0x0u,
                                              detail::addOffset(stack_buf.ptr(), 0x10), 0x0u, 0x0u,
                                              detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                    }
                    if (static_cast<s32>(0x1u) < static_cast<s32>(0x4u)) {
                        u32 lval_10 = detail::guestAddrOf(detail::addOffset(arg_p0, 0x14));
                        u32 lval_11 = detail::guestAddrOf(detail::addOffset(arg_p0, 0x10));
                        u32 lval_12 = 0x1u;
                        u32 lval_13 = val_4;
                        while (true) {
                            u32 mval_14 = 0u;
                            if (lval_12 >= 0x4u) {
                                mval_14 = lval_11;
                            } else {
                                mval_14 = lval_10;
                            }
                            u32 val_15 = detail::readField<u32>(detail::globalPtr(mval_14), 0x0);
                            u32 val_16 = detail::readField<u32>(detail::globalPtr(val_15), 0x0);
                            if (!(static_cast<s32>(val_16) < static_cast<s32>(0x0u))) {
                                botw::abi::call<void>(
                                    0x020081acu, lval_13, lval_12,
                                    detail::addOffset(stack_buf.ptr(), 0x10), 0x0u, 0x0u,
                                    detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                            }
                            if (static_cast<s32>((lval_12 + 0x1u)) < static_cast<s32>(0x4u)) {
                                lval_10 = (lval_10 + 0x4u);
                                lval_12 = (lval_12 + 0x1u);
                                continue;
                            } else {
                                return;
                            }
                        }
                    }
                    return;
                } else {
                    botw::abi::call<void>(0x02008214u, val_4, 0x10549dd0u, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x021f548c, &action_helper_021f548c);

void action_helper_021fa884(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(detail::globalPtr(((arg_u0 + 0x3cu) + 0x0u)), 0x0);
    if (!(val_1 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x034878b0u, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x4u);
        botw::abi::call<void>(0x034878b0u, val_1, detail::addOffset(stack_buf.ptr(), 0xc));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xdu);
        botw::abi::call<void>(0x034878b0u, val_1, detail::addOffset(stack_buf.ptr(), 0x10));
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x5u);
        botw::abi::call<void>(0x034878b0u, val_1, detail::addOffset(stack_buf.ptr(), 0x14));
    }
    if (0x0u >= 0x5u) {
        detail::writeField<u8>(detail::globalPtr((arg_u0 + 0x3cu)), 0x4, static_cast<u8>(0x0u));
    } else {
        detail::writeField<u8>(detail::globalPtr(((arg_u0 + 0x3cu) + 0x0u)), 0x4,
                               static_cast<u8>(0x0u));
    }
    if (static_cast<s32>(0x1u) < static_cast<s32>(0x5u)) {
        u32 lval_6 = 0x1u;
        u32 lval_7 = 0x8u;
        u32 lval_8 = 0x0u;
        u32 lval_9 = 0x3u;
        u32 lval_10 = 0x4u;
        u32 lval_11 = 0x5u;
        u32 lval_12 = 0xdu;
        u32 lval_13 = 0x8u;
        u32 lval_14 = (arg_u0 + 0x3cu);
        while (true) {
            u32 mval_17 = 0u;
            u32 mval_18 = 0u;
            u32 mval_19 = 0u;
            u32 mval_20 = 0u;
            u32 mval_21 = 0u;
            u32 mval_22 = 0u;
            u32 mval_23 = 0u;
            if (lval_6 >= 0x5u) {
                mval_17 = lval_14;
                mval_18 = lval_7;
                mval_19 = lval_8;
                mval_20 = lval_9;
                mval_21 = lval_10;
                mval_22 = lval_11;
                mval_23 = lval_12;
            } else {
                mval_17 = (lval_14 + lval_13);
                mval_18 = lval_13;
                mval_19 = 0x0u;
                mval_20 = 0x3u;
                mval_21 = 0x4u;
                mval_22 = 0x5u;
                mval_23 = 0xdu;
            }
            u32 val_24 = detail::readField<u32>(detail::globalPtr(mval_17), 0x0);
            if (!(val_24 == 0x0u)) {
                detail::writeField<u32>(stack_buf.ptr(), 0x8, mval_20);
                botw::abi::call<void>(0x034878b0u, val_24, detail::addOffset(stack_buf.ptr(), 0x8));
                detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_21);
                botw::abi::call<void>(0x034878b0u, val_24, detail::addOffset(stack_buf.ptr(), 0xc));
                detail::writeField<u32>(stack_buf.ptr(), 0x10, mval_23);
                botw::abi::call<void>(0x034878b0u, val_24,
                                      detail::addOffset(stack_buf.ptr(), 0x10));
                detail::writeField<u32>(stack_buf.ptr(), 0x14, mval_22);
                botw::abi::call<void>(0x034878b0u, val_24,
                                      detail::addOffset(stack_buf.ptr(), 0x14));
            }
            if (lval_6 >= 0x5u) {
                detail::writeField<u8>(detail::globalPtr(lval_14), 0x4, static_cast<u8>(mval_19));
            } else {
                detail::writeField<u8>(detail::globalPtr((lval_14 + mval_18)), 0x4,
                                       static_cast<u8>(mval_19));
            }
            if (static_cast<s32>((lval_6 + 0x1u)) < static_cast<s32>(0x5u)) {
                lval_6 = (lval_6 + 0x1u);
                lval_7 = (mval_18 + 0x8u);
                lval_8 = mval_19;
                lval_9 = mval_20;
                lval_10 = mval_21;
                lval_11 = mval_22;
                lval_12 = mval_23;
                lval_13 = (lval_13 + 0x8u);
                continue;
            } else {
                break;
            }
        }
    }
}
BOTW_EXPORT(0x021fa884, &action_helper_021fa884);

u32 action_helper_021fc0c0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c19940u, val_1);
    if (res_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02c1998cu, val_3);
        if (static_cast<s32>(res_4) <= static_cast<s32>(0x0u)) {
            return 0x0u;
        } else {
            u32 lval_5 = 0x0u;
            u32 lval_6 = res_4;
            while (true) {
                u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
                u32 res_8 = botw::abi::call<u32>(0x02c19904u, val_7, lval_5);
                if (res_8 == 0x0u) {
                    if ((lval_6 - 0x1u) != 0x0u) {
                        lval_5 = (lval_5 + 0x1u);
                        lval_6 = (lval_6 - 0x1u);
                        continue;
                    } else {
                        return 0x0u;
                    }
                } else {
                    u32 res_9 = botw::abi::call<u32>(0x03396390u, (res_8 + 0x34u));
                    if (res_9 == 0x0u) {
                        if ((lval_6 - 0x1u) != 0x0u) {
                            lval_5 = (lval_5 + 0x1u);
                            lval_6 = (lval_6 - 0x1u);
                            continue;
                        } else {
                            return 0x0u;
                        }
                    } else {
                        return 0x1u;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x021fc0c0, &action_helper_021fc0c0);

void action_helper_022093e4(void* arg_p0) {
    botw::abi::call<void>(0x0221da14u, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x20);
    u32 gval_3 = detail::readGlobal<u32>(0x10488b20u);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10488b20u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488b24u), 0x0, 0x100536d4u);
    }
    if (val_4 == 0x0u) {
        botw::abi::call<void>(0x0221da90u, arg_p0);
    } else {
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0x0, 0xc, 0x10488b24u);
        if (res_5 == 0x0u) {
            botw::abi::call<void>(0x0221da90u, arg_p0);
        } else {
            if (val_4 == 0x0u) {
                botw::abi::call<void>(0x0221da90u, arg_p0);
            } else {
                u32 lval_6 = 0x12u;
                u32 lval_7 = 0x0u;
                while (true) {
                    u32 val_23 = detail::readField<u32>(detail::globalPtr((val_4 + 0x4u)), 0x0);
                    if ((val_23 & (((lval_7) & 0x20u) ? 0u : ((0x1u) << ((lval_7) & 0x1fu)))) ==
                        0x0u) {
                        if ((lval_6 - 0x1u) != 0x0u) {
                            lval_6 = (lval_6 - 0x1u);
                            lval_7 = (lval_7 + 0x1u);
                            continue;
                        } else {
                            break;
                        }
                    } else {
                        u32 val_24 = detail::readField<u32>(arg_p0, 0x18);
                        const u32 first_bank =
                            detail::readField<u32>(detail::globalPtr(val_24), 0x0);
                        u32 res_26 =
                            botw::abi::call<u32>(0x03794838u, arg_p0, 1u, first_bank + lval_7);
                        if (res_26 == 0x0u) {
                            return;
                        } else {
                            if ((lval_6 - 0x1u) != 0x0u) {
                                lval_6 = (lval_6 - 0x1u);
                                lval_7 = (lval_7 + 0x1u);
                                continue;
                            } else {
                                break;
                            }
                        }
                    }
                }
                botw::abi::call<void>(0x0221da90u, arg_p0);
            }
        }
    }
}
BOTW_EXPORT(0x022093e4, &action_helper_022093e4);

void action_helper_02217c54(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u32 val_3 = detail::readField<u32>(detail::addOffset(arg_p0, 0x38), 0x0);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
    u32 mval_33 = 0u;
    if (static_cast<u32>(flag_4) == static_cast<u32>(gflag_2)) {
        mval_33 = detail::guestAddrOf(arg_p0);
    } else {
        f32 fres_5 = botw::abi::call<f32>(0x02c19c50u, val_1, detail::addOffset(arg_p0, 0x38));
        u32 mval_31 = 0u;
        if (static_cast<s32>(0x1u) < static_cast<s32>(0x3u)) {
            u32 lval_6 = val_1;
            u32 lval_7 = 0x1u;
            u32 lval_8 = detail::guestAddrOf(detail::addOffset(arg_p0, 0x40));
            u32 lval_9 = detail::guestAddrOf(detail::addOffset(arg_p0, 0x38));
            u32 lval_10 = detail::guestAddrOf(arg_p0);
            u32 lval_11 = static_cast<u32>(gflag_2);
            f32 flval_12 = fres_5;
            (void)flval_12;
            while (true) {
                u32 mval_27 = 0u;
                if (lval_7 >= 0x3u) {
                    mval_27 = lval_9;
                } else {
                    mval_27 = lval_8;
                }
                u32 val_28 = detail::readField<u32>(detail::globalPtr(mval_27), 0x0);
                u8 flag_29 = detail::readField<u8>(detail::globalPtr(val_28), 0x0);
                if (static_cast<u32>(flag_29) == lval_11) {
                    break;
                } else {
                    f32 fres_30 = botw::abi::call<f32>(0x02c19c50u, lval_6, mval_27);
                    if (static_cast<s32>((lval_7 + 0x1u)) < static_cast<s32>(0x3u)) {
                        lval_7 = (lval_7 + 0x1u);
                        lval_8 = (lval_8 + 0x8u);
                        flval_12 = fres_30;
                        continue;
                    } else {
                        flval_12 = fres_30;
                        break;
                    }
                }
            }
            mval_31 = lval_10;
        } else {
            mval_31 = detail::guestAddrOf(arg_p0);
        }
        mval_33 = mval_31;
    }
    u32 res_34 = botw::abi::call<u32>(0x02217930u, mval_33);
    if (!(res_34 == 0x0u)) {
        u32 val_35 = detail::readField<u32>(detail::globalPtr(res_34), 0x8);
        detail::writeField<u32>(detail::globalPtr(res_34), 0x8, (val_35 & 0xffffffdfu));
    }
}
BOTW_EXPORT(0x02217c54, &action_helper_02217c54);

u32 action_helper_02218268(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x68);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(val_2) >= static_cast<s32>(0x0u)) {
        return val_2;
    } else {
        return botw::abi::call<u32>(0x02217cf0u, arg_p0);
    }
}
BOTW_EXPORT(0x02218268, &action_helper_02218268);

u32 action_helper_02218304(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x64);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(val_2) >= static_cast<s32>(0x0u)) {
        return val_2;
    } else {
        return botw::abi::call<u32>(0x02217e58u, arg_p0);
    }
}
BOTW_EXPORT(0x02218304, &action_helper_02218304);

void action_helper_022331b0() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x19b0, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x19b8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x19ac, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x19b4,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x2233b38u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1005d558u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1005d558u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1005d558u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1005d584u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1005d584u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1005d584u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x2233b38u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1005d634u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1005d634u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1005d634u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1005d590u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1005d590u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1005d590u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x2233b38u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1005d59cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1005d59cu);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1005d59cu;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1005d5c4u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1005d5c4u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1005d5c4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x2233b38u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1005d6c8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1005d6c8u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1005d6c8u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1005d540u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1005d540u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1005d540u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x2233b38u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1005d5d4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1005d5d4u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1005d5d4u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1005d5fcu);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1005d5fcu;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1005d5fcu);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x2233b38u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1005d608u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1005d608u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1005d608u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1005d54cu);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1005d54cu;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1005d54cu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x022331b0, &action_helper_022331b0);

void action_helper_02253b2c(void* arg_p0) { botw::abi::call<void>(0x02253470u, arg_p0); }
BOTW_EXPORT(0x02253b2c, &action_helper_02253b2c);

void action_helper_02253fac(void* arg_p0) { botw::abi::call<void>(0x02253470u, arg_p0); }
BOTW_EXPORT(0x02253fac, &action_helper_02253fac);

void action_helper_02258654(void* arg_p0) { botw::abi::call<void>(0x02258160u, arg_p0); }
BOTW_EXPORT(0x02258654, &action_helper_02258654);

void action_helper_02258d24(void* arg_p0) { botw::abi::call<void>(0x02258830u, arg_p0); }
BOTW_EXPORT(0x02258d24, &action_helper_02258d24);

bool action_helper_0225953c(void* arg_p0, void* heap) {
    return botw::abi::call<bool>(0x0210da98u, arg_p0, heap);
}
BOTW_EXPORT(0x0225953c, &action_helper_0225953c);

void action_helper_02259540(void* arg_p0) { botw::abi::call<void>(0x0210da9cu, arg_p0); }
BOTW_EXPORT(0x02259540, &action_helper_02259540);

void action_helper_02259544(void* arg_p0) { botw::abi::call<void>(0x0210daa0u, arg_p0); }
BOTW_EXPORT(0x02259544, &action_helper_02259544);

void action_helper_02259548(void* arg_p0) { botw::abi::call<void>(0x0210daa4u, arg_p0); }
BOTW_EXPORT(0x02259548, &action_helper_02259548);

void action_helper_02261974(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
    if (val_2 == 0x0u) {
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x58);
        if (val_3 == 0x0u) {
        } else {
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x14);
            if (static_cast<s32>(0x0u) >= static_cast<s32>(val_4)) {
            } else {
                (void)val_2;
                (void)val_4;
                u32 lval_7 = 0x0u;
                u32 lval_8 = 0x0u;
                (void)0u;
                while (true) {
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_3), 0x14);
                    u32 val_12 = detail::readField<u32>(detail::globalPtr(val_3), 0x18);
                    u32 mval_13 = 0u;
                    if (lval_8 >= val_11) {
                        mval_13 = val_12;
                    } else {
                        mval_13 = (val_12 + lval_7);
                    }
                    u32 val_14 = detail::readField<u32>(detail::globalPtr(mval_13), 0x0);
                    botw::abi::call<void>(0x03489294u, val_14, 0x0u);
                    u32 val_16 = detail::readField<u32>(detail::globalPtr(val_3), 0x14);
                    if (static_cast<s32>((lval_8 + 0x1u)) < static_cast<s32>(val_16)) {
                        lval_7 = (lval_7 + 0x4u);
                        lval_8 = (lval_8 + 0x1u);
                        continue;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02261974, &action_helper_02261974);

u32 action_helper_02268d00(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    if (val_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0378af4cu, val_1);
        u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
        if (!(gval_3 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10066974u);
        }
        if (res_2 == 0x0u) {
            return 0x0u;
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc, 0x10485cdcu);
            if (res_4 == 0x0u) {
                return 0x0u;
            } else {
                if (res_2 == 0x0u) {
                    return 0x0u;
                } else {
                    u32 res_5 = botw::abi::call<u32>(0x02c19940u, val_1);
                    if (res_5 == 0x0u) {
                        return 0x0u;
                    } else {
                        u32 res_6 = botw::abi::call<u32>(0x02c1998cu, val_1);
                        if (static_cast<s32>(res_6) <= static_cast<s32>(0x0u)) {
                            return 0x0u;
                        } else {
                            u32 mval_7 = 0u;
                            if (static_cast<s32>(res_6) > static_cast<s32>(0x0u)) {
                                mval_7 = res_6;
                            } else {
                                mval_7 = 0x1u;
                            }
                            u32 lval_8 = 0x0u;
                            u32 lval_9 = mval_7;
                            while (true) {
                                u32 res_10 = botw::abi::call<u32>(0x02c19904u, val_1, lval_8);
                                if (res_10 == 0x0u) {
                                    if ((lval_9 - 0x1u) != 0x0u) {
                                        lval_8 = (lval_8 + 0x1u);
                                        lval_9 = (lval_9 - 0x1u);
                                        continue;
                                    } else {
                                        return 0x0u;
                                    }
                                } else {
                                    u32 res_11 =
                                        botw::abi::call<u32>(0x0378da58u, (res_10 + 0x34u), res_2);
                                    if (res_11 == 0x0u) {
                                        if ((lval_9 - 0x1u) != 0x0u) {
                                            lval_8 = (lval_8 + 0x1u);
                                            lval_9 = (lval_9 - 0x1u);
                                            continue;
                                        } else {
                                            return 0x0u;
                                        }
                                    } else {
                                        return 0x1u;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02268d00, &action_helper_02268d00);

bool action_helper_0226dd1c(void* arg_p0, void* heap) {
    return botw::abi::call<bool>(0x02110a84u, arg_p0, heap);
}
BOTW_EXPORT(0x0226dd1c, &action_helper_0226dd1c);

void action_helper_02270c78(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x3c, 0x1c, detail::addOffset(arg_p0, 0x38));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x38);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    if (static_cast<s32>(0x1u) > static_cast<s32>(0x3u)) {
        return;
    } else {
        u32 lval_2 = 0x1u;
        u32 lval_3 = detail::guestAddrOf(arg_p0);
        f32 flval_4 = -1.0f;
        f32 flval_5 = -1.0f;
        while (true) {
            if (lval_2 == 0x0u) {
                detail::vcallWithThis<void>(detail::globalPtr(lval_3), 0x3c, 0x1c,
                                            (lval_3 + 0x38u));
                u32 val_8 = detail::readField<u32>(detail::globalPtr(lval_3), 0x38);
                botw::abi::call<void>(0x037946f0u, lval_3, val_8, 0x0u, lval_2, 0x0u, flval_5);
                if (static_cast<s32>((lval_2 + 0x1u)) > static_cast<s32>(0x3u)) {
                    break;
                } else {
                    lval_2 = (lval_2 + 0x1u);
                    flval_4 = flval_5;
                    continue;
                }
            } else {
                u32 val_9 = detail::readField<u32>(detail::globalPtr(lval_3), 0x34);
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
                if (lval_2 != val_10) {
                    detail::vcallWithThis<void>(detail::globalPtr(lval_3), 0x44, 0x1c,
                                                (lval_3 + 0x40u));
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(lval_3), 0x40);
                    botw::abi::call<void>(0x037946f0u, lval_3, val_11, 0x1u, lval_2, 0x0u, flval_4);
                    if (static_cast<s32>((lval_2 + 0x1u)) <= static_cast<s32>(0x3u)) {
                        lval_2 = (lval_2 + 0x1u);
                        continue;
                    } else {
                        break;
                    }
                } else {
                    detail::vcallWithThis<void>(detail::globalPtr(lval_3), 0x3c, 0x1c,
                                                (lval_3 + 0x38u));
                    u32 val_12 = detail::readField<u32>(detail::globalPtr(lval_3), 0x38);
                    botw::abi::call<void>(0x037946f0u, lval_3, val_12, 0x0u, lval_2, 0x0u, flval_5);
                    if (static_cast<s32>((lval_2 + 0x1u)) > static_cast<s32>(0x3u)) {
                        break;
                    } else {
                        lval_2 = (lval_2 + 0x1u);
                        flval_4 = flval_5;
                        continue;
                    }
                }
            }
        }
        return;
    }
}
BOTW_EXPORT(0x02270c78, &action_helper_02270c78);

void action_helper_022712c4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023092b0u, arg_p0);
    const u32 actor = detail::readField<u32>(arg_p0, 0x0);
    const u32 as_list = detail::readField<u32>(detail::globalPtr(actor), 0x394);
    if (as_list == 0u)
        return;

    for (u32 slot = 0; slot < 3; ++slot) {
        const u32 blended_slot = detail::readField<u32>(arg_p0, 0x74);
        if (slot != detail::readField<u32>(detail::globalPtr(blended_slot), 0x0)) {
            botw::abi::call<void>(0x037946f0u, arg_p0, 0x10068cb8u, 0x1u, slot, 0x0u, -1.0f);
            continue;
        }

        detail::vcallWithThis<void>(arg_p0, 0x7c, 0x1c, detail::addOffset(arg_p0, 0x78));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, detail::readField<u32>(arg_p0, 0x78));
        botw::abi::call<void>(0x0370dcfcu, as_list, detail::addOffset(stack_buf.ptr(), 0x8), slot,
                              slot, 0x0u, 0x0u);
    }
}
BOTW_EXPORT(0x022712c4, &action_helper_022712c4);

void action_helper_0227171c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (val_2 == 0x0u) {
    } else {
        (void)val_1;
        (void)0x10070000u;
        u32 lval_5 = 0x0u;
        u32 lval_6 = 0x3u;
        while (true) {
            u32 val_9 = detail::readField<u32>(arg_p0, 0x5c);
            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
            if (lval_5 != val_10) {
                botw::abi::call<void>(0x037946f0u, arg_p0, 0x10068e4cu, 0x1u, lval_5, 0x0u, -1.0f);
                if ((lval_6 - 0x1u) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 - 0x1u);
                    continue;
                } else {
                    return;
                }
            } else {
                detail::vcallWithThis<void>(arg_p0, 0x64, 0x1c, detail::addOffset(arg_p0, 0x60));
                u32 val_13 = detail::readField<u32>(arg_p0, 0x60);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_13);
                botw::abi::call<void>(0x0370dcfcu, val_2, detail::addOffset(stack_buf.ptr(), 0x8),
                                      lval_5, lval_5, 0x0u, 0x0u);
                if ((lval_6 - 0x1u) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 - 0x1u);
                    continue;
                } else {
                    break;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0227171c, &action_helper_0227171c);

void action_helper_02271be4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (val_2 == 0x0u) {
    } else {
        (void)val_1;
        (void)0x10070000u;
        u32 lval_5 = 0x0u;
        u32 lval_6 = 0x3u;
        while (true) {
            u32 val_9 = detail::readField<u32>(arg_p0, 0x60);
            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
            if (lval_5 != val_10) {
                botw::abi::call<void>(0x037946f0u, arg_p0, 0x10068fe4u, 0x1u, lval_5, 0x0u, -1.0f);
                if ((lval_6 - 0x1u) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 - 0x1u);
                    continue;
                } else {
                    return;
                }
            } else {
                detail::vcallWithThis<void>(arg_p0, 0x68, 0x1c, detail::addOffset(arg_p0, 0x64));
                u32 val_13 = detail::readField<u32>(arg_p0, 0x64);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_13);
                botw::abi::call<void>(0x0370dcfcu, val_2, detail::addOffset(stack_buf.ptr(), 0x8),
                                      lval_5, lval_5, 0x0u, 0x0u);
                if ((lval_6 - 0x1u) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 - 0x1u);
                    continue;
                } else {
                    break;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02271be4, &action_helper_02271be4);

void action_helper_02274848(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (!(val_2 == 0x0u)) {
        u32 res_3 = botw::abi::call<u32>(0x0370e3bcu, val_2, 0x0u, 0x0u);
        if (!(res_3 == 0x0u)) {
            u32 res_4 = botw::abi::call<u32>(0x0370e458u, val_2, 0x0u, 0x0u);
            detail::vcallAt<void>(detail::globalPtr(res_4), 0x4, 0x1c);
            detail::vcallAt<void>(detail::globalPtr(res_4), 0x4, 0x1c);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
            detail::vcallWithThis<void>(arg_p0, 0x30, 0x1c, detail::addOffset(arg_p0, 0x2c));
            u32 val_6 = detail::readField<u32>(arg_p0, 0x2c);
            if (!(val_5 == val_6)) {
                u32 val_7 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
                u8 gflag_8 = detail::readGlobal<u8>(0x10263a00u);
                u32 lval_9 = val_7;
                u32 lval_10 = (val_6 - 0x1u);
                while (true) {
                    u8 flag_12 = detail::readField<u8>(detail::globalPtr(lval_9), 0x0);
                    u8 flag_13 = detail::readGuest<u8>((lval_10 + 0x1u));
                    if (static_cast<u32>(flag_12) != static_cast<u32>(flag_13)) {
                        break;
                    } else {
                        if (static_cast<u32>(flag_12) == static_cast<u32>(gflag_8)) {
                            return;
                        } else {
                            if (static_cast<u32>(flag_12) >= static_cast<u32>(gflag_8)) {
                                lval_9 = (lval_9 + 0x1u);
                                lval_10 = (lval_10 + 0x1u);
                                continue;
                            } else {
                                break;
                            }
                        }
                    }
                }
                botw::abi::call<void>(0x0370dcf8u, val_2, detail::addOffset(arg_p0, 0x2c), 0x0u,
                                      0x0u, 0x1u, -1.0f, -1.0f);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37162d8u);
                botw::abi::call<void>(0x03712cfcu, val_2, 0x1u, 0x0u,
                                      detail::addOffset(stack_buf.ptr(), 0x8));
                detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3716258u);
                botw::abi::call<void>(0x0370e720u, val_2, 0x0u, 0x0u,
                                      detail::addOffset(stack_buf.ptr(), 0x10));
            }
        }
    }
}
BOTW_EXPORT(0x02274848, &action_helper_02274848);

void action_helper_02278528(u32 arg_u0, u32 arg_u1) {
    botw::abi::call<void>(0x02278408u, (arg_u0 - 0x10u), arg_u1);
}
BOTW_EXPORT(0x02278528, &action_helper_02278528);

u32 action_helper_02289ca0(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p1, 0x28);
    if (val_1 != 0x4u) {
        return 0x0u;
    } else {
        u32 val_2 = detail::readField<u32>(arg_p1, 0x0);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
        if (((val_3 >> 2u) & 0x1u) == 0x0u) {
            u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
            return botw::abi::call<u32>(0x0228984cu, val_4);
        } else {
            return 0x0u;
        }
    }
}
BOTW_EXPORT(0x02289ca0, &action_helper_02289ca0);

u32 action_helper_0228c770(void* arg_p0, u32 arg_u1, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    if (static_cast<f64>(arg_f0) > static_cast<f64>(0.0f)) {
        botw::abi::call<void>(0x033a5f20u, arg_p0);
        botw::abi::call<void>(0x033a5f20u, detail::addOffset(arg_p0, 0x20));
        u32 res_3 = botw::abi::call<u32>(0x033a5e98u, arg_p0);
        if (res_3 != 0x0u) {
            f32 fres_4 = botw::abi::call<f32>(0x033a68ccu, detail::addOffset(stack_buf.ptr(), 0xc),
                                              detail::addOffset(arg_p0, 0x20));
            u32 mval_25 = 0u;
            if (!(static_cast<f64>(arg_f0) > static_cast<f64>(0.0f))) {
                mval_25 = 0x0u;
            } else {
                u32 lval_5 = 0x0u;
                f32 flval_6 = fres_4;
                (void)flval_6;
                f32 flval_7 = arg_f0;
                while (true) {
                    u8 flag_21 = detail::readField<u8>(arg_p0, 0x40);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
                    u32 res_22 = botw::abi::call<u32>(
                        0x033a7408u, arg_p0, detail::addOffset(stack_buf.ptr(), 0xc),
                        static_cast<u32>(
                            static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_21)))),
                        arg_u1, detail::addOffset(stack_buf.ptr(), 0x8));
                    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                    if (((val_23 >> 2u) & 0x1u) != 0x0u) {
                        break;
                    } else {
                        detail::writeField<u8>(arg_p0, 0x40,
                                               static_cast<u8>(static_cast<u32>(
                                                   static_cast<s32>(static_cast<s8>(res_22)))));
                        f32 fres_24 = botw::abi::call<f32>(
                            0x033a6404u, detail::addOffset(stack_buf.ptr(), 0xc),
                            static_cast<u32>(static_cast<s32>(static_cast<s8>(res_22))), 0x0u, 0x0u,
                            flval_7);
                        if (static_cast<f64>(fres_24) > static_cast<f64>(0.0f)) {
                            lval_5 = 0x1u;
                            flval_6 = fres_24;
                            flval_7 = fres_24;
                            continue;
                        } else {
                            lval_5 = 0x1u;
                            flval_6 = fres_24;
                            break;
                        }
                    }
                }
                mval_25 = lval_5;
            }
            botw::abi::call<void>(0x033a60f8u, arg_p0, detail::addOffset(arg_p0, 0x20));
            botw::abi::call<void>(0x033a60f8u, detail::addOffset(arg_p0, 0x20),
                                  detail::addOffset(stack_buf.ptr(), 0xc));
            return mval_25;
        } else {
            detail::vcallAt<void>(arg_p0, 0x44, 0x14);
            return 0x0u;
        }
    } else {
        detail::vcallAt<void>(arg_p0, 0x44, 0x24, arg_u1, 0x0u, arg_f0);
        return 0x1u;
    }
}
BOTW_EXPORT(0x0228c770, &action_helper_0228c770);

void action_helper_02295364(void* arg_p0) { botw::abi::call<void>(0x02285f40u, arg_p0); }
BOTW_EXPORT(0x02295364, &action_helper_02295364);

bool action_helper_0229a2a0(void* arg_p0, void* heap) {
    return botw::abi::call<bool>(0x022989d0u, arg_p0, heap);
}
BOTW_EXPORT(0x0229a2a0, &action_helper_0229a2a0);

void action_helper_0229a320(void* arg_p0) { botw::abi::call<void>(0x02298a80u, arg_p0); }
BOTW_EXPORT(0x0229a320, &action_helper_0229a320);

void action_helper_0229a324(void* arg_p0) { botw::abi::call<void>(0x02298ab4u, arg_p0); }
BOTW_EXPORT(0x0229a324, &action_helper_0229a324);

bool action_helper_0229ae38(void* arg_p0, void* heap) {
    return botw::abi::call<bool>(0x02297cc8u, arg_p0, heap);
}
BOTW_EXPORT(0x0229ae38, &action_helper_0229ae38);

void action_helper_0229ae3c(void* arg_p0) { botw::abi::call<void>(0x02297d30u, arg_p0); }
BOTW_EXPORT(0x0229ae3c, &action_helper_0229ae3c);

void action_helper_0229ae40(void* arg_p0) { botw::abi::call<void>(0x02297dacu, arg_p0); }
BOTW_EXPORT(0x0229ae40, &action_helper_0229ae40);

void action_helper_0229ae44(void* arg_p0) { botw::abi::call<void>(0x02297e00u, arg_p0); }
BOTW_EXPORT(0x0229ae44, &action_helper_0229ae44);

bool action_helper_022a01c0(void* arg_p0, void* heap) {
    return botw::abi::call<bool>(0x02231744u, arg_p0, heap);
}
BOTW_EXPORT(0x022a01c0, &action_helper_022a01c0);

void action_helper_022a02a8(void* arg_p0) { botw::abi::call<void>(0x0223175cu, arg_p0); }
BOTW_EXPORT(0x022a02a8, &action_helper_022a02a8);

void action_helper_022c0f24(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x68);
    botw::abi::call<void>(0x022c0e28u, arg_p0, fval_1);
}
BOTW_EXPORT(0x022c0f24, &action_helper_022c0f24);
} // namespace uking::action
