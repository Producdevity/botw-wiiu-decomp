// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_BikeWarpEffectValueSetter_enter__0206bed8(ksys::act::ai::ActionBase* self,
                                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fmv_3 = 0.0f;
    if (static_cast<f64>(fval_2) > static_cast<f64>(0.0f)) {
        fmv_3 = fval_2;
    } else {
        fmv_3 = 1.0f;
    }
    detail::writeField<f32>(self, 0x18, fmv_3);
    detail::writeField<f32>(self, 0x1c, fmv_3);
    detail::writeField<f32>(self, 0x24, fmv_3);
    detail::writeField<f32>(self, 0x20, -1.0f);
    botw::abi::call<void>(0x0206bd80u, self);
}
BOTW_EXPORT(0x0206bed8, &action_BikeWarpEffectValueSetter_enter__0206bed8);

void action_DgnObjDlcGondolaCreateTag_leave__020754c0(ksys::act::ai::ActionBase* self) {
    u32 lval_1 = 0x5u;
    u32 lval_2 = detail::guestAddrOf(detail::addOffset(self, 0x648));
    while (true) {
        botw::abi::call<void>(0x0378c734u, lval_2);
        if ((lval_1 - 0x1u) != 0x0u) {
            lval_1 = (lval_1 - 0x1u);
            lval_2 = (lval_2 + 0x8u);
            continue;
        } else {
            break;
        }
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x670));
}
BOTW_EXPORT(0x020754c0, &action_DgnObjDlcGondolaCreateTag_leave__020754c0);

void action_MotorcycleRiddenByPlayer_enter__02083e54(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    detail::writeField<u16>(self, 0xfa, static_cast<u16>(0xffffffffu));
    detail::writeField<f32>(self, 0x5c, -1.0f);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    detail::writeField<u16>(self, 0xf8, static_cast<u16>(0xffffffffu));
    detail::writeField<u8>(self, 0xfc, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u16>(self, 0xfe, static_cast<u16>(0x1u));
    detail::writeField<f32>(self, 0x58, 0.0f);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x330);
    if (val_3 == 0x0u) {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        detail::writeField<u16>(self, 0xf6, static_cast<u16>(0xffffffffu));
        detail::writeField<u16>(self, 0xf2, static_cast<u16>(0xffffffffu));
        detail::writeField<u16>(self, 0xf4, static_cast<u16>(0xffffffffu));
        detail::writeField<u16>(self, 0xf0, static_cast<u16>(0xffffffffu));
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0xe8, 0x42c);
        if (!(res_5 == 0x0u)) {
            botw::abi::call<void>(0x0331e314u, res_5);
        }
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000f9b0u);
        u32 res_7 =
            botw::abi::call<u32>(0x03985f28u, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0x18, res_7);
        detail::writeField<u32>(self, 0xf0, res_7);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000f9b8u);
        u32 res_8 =
            botw::abi::call<u32>(0x03985f28u, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, res_8);
        detail::writeField<u32>(self, 0xf4, res_8);
        u32 val_9 = detail::readField<u32>(self, 0x0);
        u32 res_10 = detail::vcallAt<u32>(detail::globalPtr(val_9), 0xe8, 0x42c);
        if (!(res_10 == 0x0u)) {
            botw::abi::call<void>(0x0331e314u, res_10);
        }
    }
    u32 gval_12 = detail::readGlobal<u32>(0x10486d90u);
    u32 val_13 = detail::readField<u32>(self, 0x0);
    if (!(gval_12 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486d90u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486d94u), 0x0, 0x1000f920u);
    }
    u32 mval_16 = 0u;
    if (val_13 == 0x0u) {
        mval_16 = 0x0u;
    } else {
        u32 res_14 = detail::vcallAt<u32>(detail::globalPtr(val_13), 0xe8, 0xc, 0x10486d94u);
        u32 mval_15 = 0u;
        if (res_14 != 0x0u) {
            mval_15 = val_13;
        } else {
            mval_15 = 0x0u;
        }
        mval_16 = mval_15;
    }
    u32 val_17 = detail::readField<u32>(self, 0x0);
    u32 mval_33 = 0u;
    if (mval_16 == 0x0u) {
        detail::writeField<f32>(self, 0x60, 0.0f);
        u32 val_18 = detail::readField<u32>(detail::globalPtr(val_17), 0x388);
        u32 mval_24 = 0u;
        if (val_18 == 0x0u) {
            mval_24 = val_17;
        } else {
            u32 val_19 = detail::readField<u32>(self, 0x44);
            f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
            botw::abi::call<void>(0x03177a70u, detail::addOffset(self, 0x68), fval_20);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x2u);
            botw::abi::call<void>(0x03177af8u, detail::addOffset(self, 0x68),
                                  detail::addOffset(stack_buf.ptr(), 0x10), 0x80u);
            botw::abi::call<void>(0x03177698u, val_18, detail::addOffset(self, 0x68));
            u32 val_23 = detail::readField<u32>(self, 0x0);
            mval_24 = val_23;
        }
        mval_33 = mval_24;
    } else {
        f32 fval_25 = detail::readField<f32>(detail::globalPtr(mval_16), 0xa54);
        detail::writeField<f32>(self, 0x60, fval_25);
        u32 val_26 = detail::readField<u32>(detail::globalPtr(val_17), 0x388);
        u32 mval_32 = 0u;
        if (val_26 == 0x0u) {
            mval_32 = val_17;
        } else {
            u32 val_27 = detail::readField<u32>(self, 0x44);
            f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_27), 0x0);
            botw::abi::call<void>(0x03177a70u, detail::addOffset(self, 0x68), fval_28);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x2u);
            botw::abi::call<void>(0x03177af8u, detail::addOffset(self, 0x68),
                                  detail::addOffset(stack_buf.ptr(), 0x10), 0x80u);
            botw::abi::call<void>(0x03177698u, val_26, detail::addOffset(self, 0x68));
            u32 val_31 = detail::readField<u32>(self, 0x0);
            mval_32 = val_31;
        }
        mval_33 = mval_32;
    }
    u32 val_34 = detail::readField<u32>(detail::globalPtr(mval_33), 0x3a0);
    u32 mval_37 = 0u;
    if (val_34 == 0x0u) {
        mval_37 = mval_33;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x27u);
        botw::abi::call<void>(0x034c0d48u, val_34, detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_36 = detail::readField<u32>(self, 0x0);
        mval_37 = val_36;
    }
    u32 val_38 = detail::readField<u32>(detail::globalPtr(mval_37), 0x3a0);
    u32 res_39 = botw::abi::call<u32>(0x034c4024u, val_38, 0x0u);
    if (res_39 == 0x0u) {
    } else {
        u32 lval_40 = res_39;
        u32 lval_41 = 0x0u;
        while (true) {
            botw::abi::call<void>(0x03474a18u, lval_40, 0x0u);
            u32 val_45 = detail::readField<u32>(self, 0x0);
            u32 val_46 = detail::readField<u32>(detail::globalPtr(val_45), 0x3a0);
            u32 res_47 = botw::abi::call<u32>(0x034c4024u, val_46, (lval_41 + 0x1u));
            if (res_47 != 0x0u) {
                lval_40 = res_47;
                lval_41 = (lval_41 + 0x1u);
                continue;
            } else {
                break;
            }
        }
    }
}
BOTW_EXPORT(0x02083e54, &action_MotorcycleRiddenByPlayer_enter__02083e54);

void action_MotorcycleRiddenByPlayer_leave__02085a78(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x020840c0u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x388);
    u32 mval_6 = 0u;
    if (val_3 == 0x0u) {
        mval_6 = val_2;
    } else {
        botw::abi::call<void>(0x03177734u, val_3);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        mval_6 = val_5;
    }
    u32 gval_8 = detail::readGlobal<u32>(0x10486d90u);
    if (!(gval_8 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486d90u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486d94u), 0x0, 0x1000f920u);
    }
    u32 mval_11 = 0u;
    if (mval_6 == 0x0u) {
        mval_11 = 0x0u;
    } else {
        u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(mval_6), 0xe8, 0xc, 0x10486d94u);
        u32 mval_10 = 0u;
        if (res_9 != 0x0u) {
            mval_10 = mval_6;
        } else {
            mval_10 = 0x0u;
        }
        mval_11 = mval_10;
    }
    if (!(mval_11 == 0x0u)) {
        botw::abi::call<void>(0x0209bb5cu, mval_11);
        detail::writeField<f32>(detail::globalPtr(mval_11), 0xa3c, 0.0f);
        botw::abi::call<void>(0x0209bb00u, mval_11, 0.0f);
        botw::abi::call<void>(0x0209bbacu, mval_11);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(mval_11), 0xb7c);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(mval_11), 0xb78);
        detail::writeField<u32>(detail::globalPtr(mval_11), 0xb7c,
                                ((val_13 | 0x5006u) & 0xffdfffffu));
        detail::writeField<u32>(detail::globalPtr(mval_11), 0xb78, (val_14 & 0xffffffffu));
    }
    u32 val_15 = detail::readField<u32>(self, 0x0);
    u32 res_16 = detail::vcallAt<u32>(detail::globalPtr(val_15), 0xe8, 0x42c);
    if (!(res_16 == 0x0u)) {
        botw::abi::call<void>(0x0331e264u, res_16);
    }
    u32 val_18 = detail::readField<u32>(self, 0x0);
    u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x3a0);
    u32 mval_22 = 0u;
    if (val_19 == 0x0u) {
        mval_22 = val_18;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x27u);
        botw::abi::call<void>(0x034c0df0u, val_19, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_21 = detail::readField<u32>(self, 0x0);
        mval_22 = val_21;
    }
    u32 val_23 = detail::readField<u32>(detail::globalPtr(mval_22), 0x3a0);
    u32 res_24 = botw::abi::call<u32>(0x034c4024u, val_23, 0x0u);
    if (res_24 == 0x0u) {
    } else {
        u32 lval_25 = res_24;
        u32 lval_26 = 0x0u;
        while (true) {
            botw::abi::call<void>(0x03474a18u, lval_25, 0x1u);
            u32 val_30 = detail::readField<u32>(self, 0x0);
            u32 val_31 = detail::readField<u32>(detail::globalPtr(val_30), 0x3a0);
            u32 res_32 = botw::abi::call<u32>(0x034c4024u, val_31, (lval_26 + 0x1u));
            if (res_32 != 0x0u) {
                lval_25 = res_32;
                lval_26 = (lval_26 + 0x1u);
                continue;
            } else {
                break;
            }
        }
    }
}
BOTW_EXPORT(0x02085a78, &action_MotorcycleRiddenByPlayer_leave__02085a78);

void action_PriestBossAimBeamWithAS_calc__02089c7c(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x100);
    if (static_cast<u32>(flag_1) != 0x0u) {
        botw::abi::call<void>(0x02088ddcu, self);
        return;
    } else {
        detail::vcallAt<void>(self, 0xc, 0x104, 0x10010bb8u);
        return;
    }
}
BOTW_EXPORT(0x02089c7c, &action_PriestBossAimBeamWithAS_calc__02089c7c);

void action_WarpEffectValueSetter_enter__020931e0(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fmv_3 = 0.0f;
    if (static_cast<f64>(fval_2) > static_cast<f64>(0.0f)) {
        fmv_3 = fval_2;
    } else {
        fmv_3 = 1.0f;
    }
    detail::writeField<f32>(self, 0x18, fmv_3);
    detail::writeField<f32>(self, 0x1c, fmv_3);
    detail::writeField<f32>(self, 0x24, fmv_3);
    detail::writeField<f32>(self, 0x20, -1.0f);
    botw::abi::call<void>(0x02093174u, self);
}
BOTW_EXPORT(0x020931e0, &action_WarpEffectValueSetter_enter__020931e0);

void action_AreaInOutSendMessage_enter__020deb88(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fres_1 = botw::abi::call<f32>(0x0327eeccu, self);
    detail::writeField<u32>(self, 0x34, 0x0u);
    u32 lval_2 = 0x2u;
    u32 lval_3 = 0x0u;
    f32 flval_4 = fres_1;
    (void)flval_4;
    while (true) {
        f32 fres_6 = botw::abi::call<f32>(0x020de334u, self, lval_3);
        if ((lval_2 - 0x1u) != 0x0u) {
            lval_2 = (lval_2 - 0x1u);
            lval_3 = (lval_3 + 0x1u);
            flval_4 = fres_6;
            continue;
        } else {
            flval_4 = fres_6;
            break;
        }
    }
}
BOTW_EXPORT(0x020deb88, &action_AreaInOutSendMessage_enter__020deb88);

void action_AreaInOutSendMessage_leave__020debec(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x34);
    u32 mval_4 = 0u;
    if (val_1 >= 0x2u) {
        u32 val_2 = detail::readField<u32>(detail::addOffset(self, 0x20), 0x4);
        mval_4 = val_2;
    } else {
        u32 val_3 = detail::readField<u32>(
            detail::globalPtr((detail::guestAddrOf(detail::addOffset(self, 0x20)) +
                               ((val_1 << 3u) & 0xfffffff8u))),
            0x4);
        mval_4 = val_3;
    }
    if (val_1 >= 0x2u) {
        u32 val_5 = detail::readField<u32>(detail::addOffset(self, 0x20), 0x0);
        u32 val_6 = detail::readField<u32>(detail::addOffset(self, 0x20), 0x4);
        if (mval_4 != (val_6 + static_cast<u32>(static_cast<s32>(val_5) * 12))) {
            u32 lval_7 = (val_6 + static_cast<u32>(static_cast<s32>(val_5) * 12));
            (void)lval_7;
            u32 lval_8 = static_cast<u32>(static_cast<s32>(val_5) * 12);
            (void)lval_8;
            u32 lval_9 = val_6;
            (void)lval_9;
            u32 lval_10 = 0x10485cd8u;
            u32 lval_11 = 0x1u;
            u32 lval_12 = val_1;
            u32 lval_13 = detail::guestAddrOf(detail::addOffset(self, 0x20));
            u32 lval_14 = detail::guestAddrOf(self);
            u32 lval_15 = 0x0u;
            u32 lval_16 = 0x10485cdcu;
            u32 lval_17 = mval_4;
            u32 lval_18 = ((val_1 << 3u) & 0xfffffff8u);
            while (true) {
                detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(lval_15));
                detail::writeField<u32>(stack_buf.ptr(), 0xc, lval_15);
                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(lval_15));
                u32 val_21 = detail::readField<u32>(detail::globalPtr(lval_17), 0x4);
                if (val_21 == 0xffffffffu) {
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    detail::vcallAt<void>(detail::globalPtr(lval_14), 0xc, 0x10c,
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                } else {
                    u32 val_25 = detail::readField<u32>(detail::globalPtr(lval_17), 0x0);
                    u32 res_26 = botw::abi::call<u32>(0x0378d87cu, val_25);
                    (void)detail::readField<u8>(detail::globalPtr(lval_17), 0x8);
                    u32 val_28 = detail::readField<u32>(detail::globalPtr(lval_17), 0x0);
                    u32 val_29 = detail::readField<u32>(detail::globalPtr(lval_17), 0x4);
                    u32 res_30 = botw::abi::call<u32>(0x0378d8dcu, val_28, val_29);
                    if (!(res_30 == 0x0u)) {
                        u32 val_31 = detail::readField<u32>(detail::globalPtr(lval_10), 0x0);
                        if (!(val_31 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(lval_10), 0x0, lval_11);
                            detail::writeField<u32>(detail::globalPtr(lval_16), 0x0, 0x1001c060u);
                        }
                        u32 res_32 =
                            detail::vcallAt<u32>(detail::globalPtr(res_30), 0xe8, 0xc, lval_16);
                        u32 mval_33 = 0u;
                        if (res_32 != 0x0u) {
                            mval_33 = res_30;
                        } else {
                            mval_33 = 0x0u;
                        }
                        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              mval_33);
                    }
                    if (res_26 == 0x0u) {
                        detail::vcallAt<void>(detail::globalPtr(lval_14), 0xc, 0x10c,
                                              detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_26);
                        detail::vcallAt<void>(detail::globalPtr(lval_14), 0xc, 0x10c,
                                              detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                    }
                }
                if (lval_12 >= 0x2u) {
                    u32 val_42 = detail::readField<u32>(detail::globalPtr(lval_13), 0x0);
                    u32 val_43 = detail::readField<u32>(detail::globalPtr(lval_13), 0x4);
                    if ((lval_17 + 0xcu) !=
                        (val_43 + static_cast<u32>(static_cast<s32>(val_42) * 12))) {
                        lval_7 = (val_43 + static_cast<u32>(static_cast<s32>(val_42) * 12));
                        lval_8 = static_cast<u32>(static_cast<s32>(val_42) * 12);
                        lval_9 = val_43;
                        lval_17 = (lval_17 + 0xcu);
                        continue;
                    } else {
                        return;
                    }
                } else {
                    u32 val_44 = detail::readGuest<u32>(lval_13 + lval_18);
                    u32 val_45 =
                        detail::readField<u32>(detail::globalPtr((lval_13 + lval_18)), 0x4);
                    if ((lval_17 + 0xcu) !=
                        (val_45 + static_cast<u32>(static_cast<s32>(val_44) * 12))) {
                        lval_7 = (val_45 + static_cast<u32>(static_cast<s32>(val_44) * 12));
                        lval_8 = static_cast<u32>(static_cast<s32>(val_44) * 12);
                        lval_9 = val_45;
                        lval_17 = (lval_17 + 0xcu);
                        continue;
                    } else {
                        break;
                    }
                }
            }
        } else {
        }
    } else {
        u32 val_47 = detail::readGuest<u32>(detail::guestAddrOf(detail::addOffset(self, 0x20)) +
                                            ((val_1 << 3u) & 0xfffffff8u));
        u32 val_48 = detail::readField<u32>(
            detail::globalPtr((detail::guestAddrOf(detail::addOffset(self, 0x20)) +
                               ((val_1 << 3u) & 0xfffffff8u))),
            0x4);
        if (mval_4 != (val_48 + static_cast<u32>(static_cast<s32>(val_47) * 12))) {
            u32 lval_49 = (val_48 + static_cast<u32>(static_cast<s32>(val_47) * 12));
            (void)lval_49;
            u32 lval_50 = static_cast<u32>(static_cast<s32>(val_47) * 12);
            (void)lval_50;
            u32 lval_51 = val_48;
            (void)lval_51;
            u32 lval_52 = 0x10485cd8u;
            u32 lval_53 = 0x1u;
            u32 lval_54 = val_1;
            u32 lval_55 = detail::guestAddrOf(detail::addOffset(self, 0x20));
            u32 lval_56 = detail::guestAddrOf(self);
            u32 lval_57 = 0x0u;
            u32 lval_58 = 0x10485cdcu;
            u32 lval_59 = mval_4;
            u32 lval_60 = ((val_1 << 3u) & 0xfffffff8u);
            while (true) {
                detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(lval_57));
                detail::writeField<u32>(stack_buf.ptr(), 0xc, lval_57);
                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(lval_57));
                u32 val_63 = detail::readField<u32>(detail::globalPtr(lval_59), 0x4);
                if (val_63 == 0xffffffffu) {
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    detail::vcallAt<void>(detail::globalPtr(lval_56), 0xc, 0x10c,
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                } else {
                    u32 val_67 = detail::readField<u32>(detail::globalPtr(lval_59), 0x0);
                    u32 res_68 = botw::abi::call<u32>(0x0378d87cu, val_67);
                    (void)detail::readField<u8>(detail::globalPtr(lval_59), 0x8);
                    u32 val_70 = detail::readField<u32>(detail::globalPtr(lval_59), 0x0);
                    u32 val_71 = detail::readField<u32>(detail::globalPtr(lval_59), 0x4);
                    u32 res_72 = botw::abi::call<u32>(0x0378d8dcu, val_70, val_71);
                    if (!(res_72 == 0x0u)) {
                        u32 val_73 = detail::readField<u32>(detail::globalPtr(lval_52), 0x0);
                        if (!(val_73 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(lval_52), 0x0, lval_53);
                            detail::writeField<u32>(detail::globalPtr(lval_58), 0x0, 0x1001c060u);
                        }
                        u32 res_74 =
                            detail::vcallAt<u32>(detail::globalPtr(res_72), 0xe8, 0xc, lval_58);
                        u32 mval_75 = 0u;
                        if (res_74 != 0x0u) {
                            mval_75 = res_72;
                        } else {
                            mval_75 = 0x0u;
                        }
                        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              mval_75);
                    }
                    if (res_68 == 0x0u) {
                        detail::vcallAt<void>(detail::globalPtr(lval_56), 0xc, 0x10c,
                                              detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_68);
                        detail::vcallAt<void>(detail::globalPtr(lval_56), 0xc, 0x10c,
                                              detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                    }
                }
                if (lval_54 >= 0x2u) {
                    u32 val_84 = detail::readField<u32>(detail::globalPtr(lval_55), 0x0);
                    u32 val_85 = detail::readField<u32>(detail::globalPtr(lval_55), 0x4);
                    if ((lval_59 + 0xcu) !=
                        (val_85 + static_cast<u32>(static_cast<s32>(val_84) * 12))) {
                        lval_49 = (val_85 + static_cast<u32>(static_cast<s32>(val_84) * 12));
                        lval_50 = static_cast<u32>(static_cast<s32>(val_84) * 12);
                        lval_51 = val_85;
                        lval_59 = (lval_59 + 0xcu);
                        continue;
                    } else {
                        return;
                    }
                } else {
                    u32 val_86 = detail::readGuest<u32>(lval_55 + lval_60);
                    u32 val_87 =
                        detail::readField<u32>(detail::globalPtr((lval_55 + lval_60)), 0x4);
                    if ((lval_59 + 0xcu) !=
                        (val_87 + static_cast<u32>(static_cast<s32>(val_86) * 12))) {
                        lval_49 = (val_87 + static_cast<u32>(static_cast<s32>(val_86) * 12));
                        lval_50 = static_cast<u32>(static_cast<s32>(val_86) * 12);
                        lval_51 = val_87;
                        lval_59 = (lval_59 + 0xcu);
                        continue;
                    } else {
                        break;
                    }
                }
            }
        } else {
        }
    }
}
BOTW_EXPORT(0x020debec, &action_AreaInOutSendMessage_leave__020debec);

void action_AssassinBossIronMagicChargeShot_enter__020f12ac(
    ksys::act::ai::ActionBase* self, ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 val_2 = detail::readField<u32>(self, 0x2c);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    if (!(static_cast<s32>(val_2) <= static_cast<s32>(0x0u))) {
        u32 lval_3 = 0x0u;
        while (true) {
            u32 val_4 = detail::readField<u32>(self, 0x30);
            detail::writeGuest<u8>(val_4 + lval_3, static_cast<u8>(0x0u));
            if (static_cast<s32>(val_2) >= static_cast<s32>(0x0u)) {
                lval_3 = (lval_3 + 0x1u);
                continue;
            } else {
                break;
            }
        }
    }
    detail::writeField<u32>(self, 0x34, 0x0u);
}
BOTW_EXPORT(0x020f12ac, &action_AssassinBossIronMagicChargeShot_enter__020f12ac);

bool action_BattleCloseMoveAction_init__0210da98(ksys::act::ai::ActionBase* self,
                                                 sead::Heap* heap) {
    (void)heap;
    return botw::abi::call<bool>(0x020f458cu, self);
}
BOTW_EXPORT(0x0210da98, &action_BattleCloseMoveAction_init__0210da98);

void action_CreateActorInAreaBasic_enter__0214a0c8(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(self, 0x1c);
    detail::writeField<f32>(self, 0x54, fval_2);
    detail::writeField<f32>(self, 0x58, fval_2);
    detail::writeField<f32>(self, 0x5c, -1.0f);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    u32 val_5 = detail::readField<u32>(self, 0x20);
    detail::writeField<f32>(self, 0x60, fval_4);
    detail::writeField<f32>(self, 0x64, fval_4);
    detail::writeField<f32>(self, 0x68, -1.0f);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x6c, fval_6);
    detail::writeField<f32>(self, 0x70, fval_6);
    detail::writeField<f32>(self, 0x74, -1.0f);
    f32 fres_8 = botw::abi::call<f32>(0x0378c734u, detail::addOffset(self, 0x3c));
    u32 mval_20 = 0u;
    u32 mval_21 = 0u;
    f32 fmv_23 = 0.0f;
    if (static_cast<s32>(0x1u) < static_cast<s32>(0x3u)) {
        u32 lval_9 = detail::guestAddrOf(detail::addOffset(self, 0x44));
        u32 lval_10 = detail::guestAddrOf(detail::addOffset(self, 0x3c));
        u32 lval_11 = val_7;
        u32 lval_12 = detail::guestAddrOf(self);
        u32 lval_13 = 0x1u;
        f32 flval_14 = fres_8;
        (void)flval_14;
        f32 flval_15 = -1.0f;
        while (true) {
            u32 mval_18 = 0u;
            if (lval_13 >= 0x3u) {
                mval_18 = lval_10;
            } else {
                mval_18 = lval_9;
            }
            f32 fres_19 = botw::abi::call<f32>(0x0378c734u, mval_18);
            if (static_cast<s32>((lval_13 + 0x1u)) < static_cast<s32>(0x3u)) {
                lval_9 = (lval_9 + 0x8u);
                lval_13 = (lval_13 + 0x1u);
                flval_14 = fres_19;
                continue;
            } else {
                flval_14 = fres_19;
                break;
            }
        }
        mval_20 = lval_11;
        mval_21 = lval_12;
        fmv_23 = flval_15;
    } else {
        mval_20 = val_7;
        mval_21 = detail::guestAddrOf(self);
        fmv_23 = -1.0f;
    }
    u32 val_24 = detail::readField<u32>(detail::globalPtr(mval_21), 0x10);
    detail::writeField<u32>(detail::globalPtr(mval_21), 0x88, 0x0u);
    u32 val_25 = detail::readField<u32>(detail::globalPtr(val_24), 0x0);
    u32 val_26 = detail::readField<u32>(detail::globalPtr(mval_21), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, ((val_25 + 0x1u) ^ 0x80000000u));
    f64 dval_27 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_26), 0x0);
    detail::writeField<f32>(detail::globalPtr(mval_21), 0x84,
                            static_cast<f32>(static_cast<f32>(fval_28 + 2.0f) /
                                             static_cast<f32>((dval_27 - 4503601774854144.0))));
    detail::writeField<f32>(detail::globalPtr(mval_21), 0x78,
                            static_cast<f32>(static_cast<f32>(fval_28 + 2.0f) /
                                             static_cast<f32>((dval_27 - 4503601774854144.0))));
    detail::writeField<f32>(detail::globalPtr(mval_21), 0x7c,
                            static_cast<f32>(static_cast<f32>(fval_28 + 2.0f) /
                                             static_cast<f32>((dval_27 - 4503601774854144.0))));
    detail::writeField<f32>(detail::globalPtr(mval_21), 0x80, fmv_23);
    u32 val_29 = detail::readField<u32>(detail::globalPtr(mval_20), 0x3b0);
    if (!(val_29 == 0x0u)) {
        u32 val_30 = detail::readField<u32>(detail::globalPtr(val_29), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_29), 0x10, (val_30 | 0x40u));
    }
}
BOTW_EXPORT(0x0214a0c8, &action_CreateActorInAreaBasic_enter__0214a0c8);

void action_CreateActorInAreaBasic_leave__0214a288(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fres_2 = botw::abi::call<f32>(0x0378c734u, detail::addOffset(self, 0x3c));
    u32 mval_11 = 0u;
    if (static_cast<s32>(0x1u) < static_cast<s32>(0x3u)) {
        u32 lval_3 = val_1;
        u32 lval_4 = detail::guestAddrOf(detail::addOffset(self, 0x44));
        u32 lval_5 = detail::guestAddrOf(detail::addOffset(self, 0x3c));
        u32 lval_6 = 0x1u;
        f32 flval_7 = fres_2;
        (void)flval_7;
        while (true) {
            u32 mval_9 = 0u;
            if (lval_6 >= 0x3u) {
                mval_9 = lval_5;
            } else {
                mval_9 = lval_4;
            }
            f32 fres_10 = botw::abi::call<f32>(0x0378c734u, mval_9);
            if (static_cast<s32>((lval_6 + 0x1u)) < static_cast<s32>(0x3u)) {
                lval_4 = (lval_4 + 0x8u);
                lval_6 = (lval_6 + 0x1u);
                flval_7 = fres_10;
                continue;
            } else {
                flval_7 = fres_10;
                break;
            }
        }
        mval_11 = lval_3;
    } else {
        mval_11 = val_1;
    }
    u32 val_13 = detail::readField<u32>(detail::globalPtr(mval_11), 0x3b0);
    if (!(val_13 == 0x0u)) {
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_13), 0x10, (val_14 & 0xffffffbfu));
    }
}
BOTW_EXPORT(0x0214a288, &action_CreateActorInAreaBasic_leave__0214a288);

void action_DemoEnemyReset_enter__02156ee0(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1002fff4u);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 res_3 = botw::abi::call<u32>(0x0370d704u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 mval_11 = 0u;
    if (res_3 == 0x0u) {
        botw::abi::call<void>(0x037946f0u, self, 0x1002ffecu, 0x0u, 0x0u, 0x0u, -1.0f);
        u32 gval_5 = detail::readGlobal<u32>(0x10485ce0u);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        if (!(gval_5 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x1002ffd8u);
        }
        mval_11 = val_6;
    } else {
        botw::abi::call<void>(0x037946f0u, self, 0x1002fff4u, 0x1u, 0x0u, 0x0u, -1.0f);
        u32 gval_8 = detail::readGlobal<u32>(0x10485ce0u);
        u32 val_9 = detail::readField<u32>(self, 0x0);
        if (!(gval_8 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x1002ffd8u);
        }
        mval_11 = val_9;
    }
    if (!(mval_11 == 0x0u)) {
        u32 res_13 = detail::vcallAt<u32>(detail::globalPtr(mval_11), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_13 == 0x0u)) {
            if (!(mval_11 == 0x0u)) {
                u32 val_14 = detail::readField<u32>(detail::globalPtr(mval_11), 0x550);
                if (!(val_14 == 0x0u)) {
                    u32 res_15 = botw::abi::call<u32>(0x02b0bd8cu, val_14);
                    if (!(res_15 == 0x0u)) {
                        botw::abi::call<void>(0x02b0bc7cu, val_14);
                    }
                }
                u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(mval_11), 0xe8, 0x4fc);
                if (!(res_17 == 0x0u)) {
                    u32 lval_18 = 0xcu;
                    u32 lval_19 = 0x0u;
                    while (true) {
                        detail::vcallAt<void>(detail::globalPtr(res_17), 0xc, 0x6c, lval_19);
                        if ((lval_18 - 0x1u) != 0x0u) {
                            lval_18 = (lval_18 - 0x1u);
                            lval_19 = (lval_19 + 0x1u);
                            continue;
                        } else {
                            break;
                        }
                    }
                }
                botw::abi::call<void>(0x037985e0u, mval_11,
                                      detail::addOffset(stack_buf.ptr(), 0x10));
                u32 val_36 = detail::readField<u32>(detail::globalPtr(mval_11), 0x3a0);
                if (val_36 == 0x0u) {
                } else {
                    u32 val_37 = detail::readField<u32>(self, 0x0);
                    f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_37), 0x274);
                    botw::abi::call<void>(0x034bfe18u, val_36,
                                          detail::addOffset(stack_buf.ptr(), 0x10), 0x0u, 0x0u,
                                          fval_38);
                }
                botw::abi::call<void>(0x0339e1a4u, mval_11, 0x10549dd0u);
                botw::abi::call<void>(0x0339e0c0u, mval_11, 0x10549dd0u);
            }
        }
    }
    detail::writeField<u8>(self, 0x10, static_cast<u8>(0x1u));
}
BOTW_EXPORT(0x02156ee0, &action_DemoEnemyReset_enter__02156ee0);

bool action_DragonMoveTo_init__0216c4b4(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    if (val_2 == 0x0u) {
        return true;
    } else {
        u32 mval_5 = 0u;
        if (heap != nullptr) {
            mval_5 = detail::guestAddrOf(heap);
        } else {
            u32 gval_3 = detail::readGlobal<u32>(0x1046c8b0u);
            u32 res_4 = botw::abi::call<u32>(0x030aa1acu, gval_3);
            mval_5 = res_4;
        }
        u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(mval_5), 0xc, 0x34, 0x240u, 0x4u);
        u32 mval_25 = 0u;
        if (res_6 == 0x0u) {
            u32 val_7 = detail::readField<u32>(self, 0x8c);
            mval_25 = val_7;
        } else {
            u32 lval_8 = 0x12u;
            u32 lval_9 = 0x0u;
            while (true) {
                if (!((res_6 + lval_9) == 0x0u)) {
                    botw::abi::call<void>(0x039886b4u, (res_6 + lval_9));
                }
                if ((lval_8 - 0x1u) != 0x0u) {
                    lval_8 = (lval_8 - 0x1u);
                    lval_9 = (lval_9 + 0x20u);
                    continue;
                } else {
                    break;
                }
            }
            u32 mval_24 = 0u;
            if (res_6 != 0x0u) {
                detail::writeField<u32>(self, 0x8c, res_6);
                detail::writeField<u32>(self, 0x88, 0x12u);
                mval_24 = res_6;
            } else {
                u32 val_23 = detail::readField<u32>(self, 0x8c);
                mval_24 = val_23;
            }
            mval_25 = mval_24;
        }
        u32 lval_26 = 0x12u;
        u32 lval_27 = 0x0u;
        u32 lval_28 = 0x0u;
        u32 lval_29 = 0x0u;
        u32 lval_30 = mval_25;
        while (true) {
            u32 val_32 = detail::readField<u32>(self, 0x88);
            u32 val_33 = detail::readField<u32>(self, 0x0);
            u32 mval_34 = 0u;
            if (lval_28 >= val_32) {
                mval_34 = lval_30;
            } else {
                mval_34 = (lval_30 + lval_29);
            }
            u32 val_35 = detail::readField<u32>(detail::globalPtr(val_33), 0x330);
            botw::abi::call<void>(0x0398863cu, (mval_34 + 0x4u), val_35, (0x104a47b0u + lval_27));
            if ((lval_26 - 0x1u) == 0x0u) {
                break;
            } else {
                u32 val_37 = detail::readField<u32>(self, 0x8c);
                lval_26 = (lval_26 - 0x1u);
                lval_27 = (lval_27 + 0x8u);
                lval_28 = (lval_28 + 0x1u);
                lval_29 = (lval_29 + 0x20u);
                lval_30 = val_37;
                continue;
            }
        }
        return true;
    }
}
BOTW_EXPORT(0x0216c4b4, &action_DragonMoveTo_init__0216c4b4);

void action_EnemyFortressSimpleAction_calc__0218823c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02225a20u, self);
    u32 val_2 = detail::readField<u32>(self, 0x5c);
    u32 gval_3 = detail::readGlobal<u32>(0x10488178u);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10488178u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x1048817cu), 0x0, 0x10039700u);
    }
    if (val_4 == 0x0u) {
        detail::setFailed(self);
        return;
    } else {
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0x0, 0xc, 0x1048817cu);
        if (res_5 == 0x0u) {
            detail::setFailed(self);
            return;
        } else {
            if (val_4 != 0x0u) {
                u32 val_6 = detail::readField<u32>(self, 0x58);
                u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_7 ^ 0x80000000u));
                f64 dval_8 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                f32 fval_9 = detail::readField<f32>(self, 0x18);
                if (!(static_cast<f64>(fval_9) >
                      static_cast<f64>(static_cast<f32>((dval_8 - 4503601774854144.0))))) {
                } else {
                    if ((val_4 + 0x24u) == (val_4 + 0x224u)) {
                    } else {
                        (void)0x43300000u;
                        (void)(val_7 ^ 0x80000000u);
                        u32 lval_12 = (val_4 + 0x24u);
                        while (true) {
                            u32 res_15 = botw::abi::call<u32>(0x0378db34u, lval_12);
                            if (!(res_15 == 0x0u)) {
                                botw::abi::call<void>(0x02b38a6cu, detail::addOffset(self, 0x24),
                                                      lval_12, 0x1u);
                            }
                            if ((lval_12 + 0x10u) != (val_4 + 0x224u)) {
                                lval_12 = (lval_12 + 0x10u);
                                continue;
                            } else {
                                break;
                            }
                        }
                    }
                }
                return;
            } else {
                detail::setFailed(self);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0218823c, &action_EnemyFortressSimpleAction_calc__0218823c);

void action_EnemyFortressSimpleAction_leave__02188370(ksys::act::ai::ActionBase* self) {
    u32 res_1 = botw::abi::call<u32>(0x030ea310u, self);
    if (!(res_1 != 0x0u)) {
        u32 val_2 = detail::readField<u32>(self, 0x5c);
        u32 gval_3 = detail::readGlobal<u32>(0x10488178u);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
        if (!(gval_3 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10488178u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x1048817cu), 0x0, 0x10039700u);
        }
        if (!(val_4 == 0x0u)) {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0x0, 0xc, 0x1048817cu);
            if (!(res_5 == 0x0u)) {
                if (!(val_4 == 0x0u)) {
                    if (!((val_4 + 0x24u) == (val_4 + 0x224u))) {
                        u32 lval_6 = (val_4 + 0x24u);
                        while (true) {
                            u32 res_22 = botw::abi::call<u32>(0x0378db34u, lval_6);
                            if (!(res_22 == 0x0u)) {
                                botw::abi::call<void>(0x02b38a6cu, detail::addOffset(self, 0x48),
                                                      lval_6, 0x1u);
                            }
                            if ((lval_6 + 0x10u) != (val_4 + 0x224u)) {
                                lval_6 = (lval_6 + 0x10u);
                                continue;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    botw::abi::call<void>(0x02225aacu, self);
}
BOTW_EXPORT(0x02188370, &action_EnemyFortressSimpleAction_leave__02188370);

bool action_EventDisableContactIdle_init__021a145c(ksys::act::ai::ActionBase* self,
                                                   sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x034cecf8u, heap, 0x1u, 0x10549fecu, 0x1u, 0x0u, 0x0u);
    detail::writeField<u32>(self, 0x14, res_1);
    if (res_1 != 0x0u) {
        detail::writeField<u32>(detail::globalPtr(res_1), 0x3c,
                                detail::guestAddrOf(detail::addOffset(self, 0x1c)));
        u32 val_2 = detail::readField<u32>(self, 0x14);
        if (!((val_2 + 0xcu) == (val_2 + 0x14u))) {
            u32 lval_3 = (val_2 + 0xcu);
            while (true) {
                detail::writeField<u32>(detail::globalPtr(lval_3), 0x0, 0xffffffffu);
                if ((lval_3 + 0x4u) != (val_2 + 0x14u)) {
                    lval_3 = (lval_3 + 0x4u);
                    continue;
                } else {
                    break;
                }
            }
        }
        return true;
    } else {
        return false;
    }
}
BOTW_EXPORT(0x021a145c, &action_EventDisableContactIdle_init__021a145c);

void action_EventSetAttentionForbidSale_oneShot__021b9ba0(ksys::act::ai::ActionBase* self,
                                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x1046d3acu);
    u32 res_2 = botw::abi::call<u32>(0x031ca5ecu, gval_1);
    if (!(res_2 == 0x0u)) {
        u32 res_3 = botw::abi::call<u32>(0x0378da88u, res_2);
        if (!(res_3 == 0x0u)) {
            detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x0u);
            detail::writeField<u8>(stack_buf.ptr(), 0x14, static_cast<u8>(0x0u));
            u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x4);
            if (val_4 == 0xffffffffu) {
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
                u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                if (val_6 == 0x0u) {
                    u32 res_7 = botw::abi::call<u32>(0x02e1ab6cu, 0x0u);
                    f32 fres_8 = botw::abi::call<f32>(
                        0x021ba6d8u, detail::addOffset(stack_buf.ptr(), 0x24), 0x0u, 0x20u);
                    u32 mval_40 = 0u;
                    if (static_cast<s32>(res_7) <= static_cast<s32>(0x0u)) {
                        mval_40 = 0x4u;
                    } else {
                        u32 lval_9 = 0x4u;
                        u32 lval_10 = res_7;
                        f32 flval_11 = fres_8;
                        (void)flval_11;
                        while (true) {
                            u32 val_25 = detail::readField<u32>(self, 0x0);
                            u32 res_26 = botw::abi::call<u32>(
                                0x0339b27cu, val_25, detail::addOffset(stack_buf.ptr(), 0x14),
                                detail::addOffset(stack_buf.ptr(), 0x24));
                            u32 mval_31 = 0u;
                            if (lval_9 == 0x0u) {
                                u32 mval_27 = 0u;
                                if (res_26 != 0x1u) {
                                    mval_27 = lval_9;
                                } else {
                                    mval_27 = res_26;
                                }
                                mval_31 = mval_27;
                            } else {
                                u32 mval_30 = 0u;
                                if (lval_9 != 0x2u) {
                                    u32 mval_28 = 0u;
                                    if (lval_9 != 0x4u) {
                                        mval_28 = lval_9;
                                    } else {
                                        mval_28 = res_26;
                                    }
                                    mval_30 = mval_28;
                                } else {
                                    u32 mval_29 = 0u;
                                    if (res_26 != 0x1u) {
                                        mval_29 = lval_9;
                                    } else {
                                        mval_29 = res_26;
                                    }
                                    mval_30 = mval_29;
                                }
                                mval_31 = mval_30;
                            }
                            u32 val_32 = detail::readField<u32>(self, 0x0);
                            detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                            detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                            u32 res_33 = botw::abi::call<u32>(0x03394870u, val_32);
                            u32 val_34 = detail::readField<u32>(self, 0x0);
                            botw::abi::call<void>(0x0339ac84u, val_34,
                                                  detail::addOffset(stack_buf.ptr(), 0x14), res_33,
                                                  detail::addOffset(stack_buf.ptr(), 0x8),
                                                  detail::addOffset(stack_buf.ptr(), 0x24));
                            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x300000eu);
                            botw::abi::call<void>(0x030e0414u,
                                                  detail::addOffset(stack_buf.ptr(), 0x14));
                            botw::abi::call<void>(0x030e9a28u, self);
                            botw::abi::call<void>(0x030dffc0u,
                                                  detail::addOffset(stack_buf.ptr(), 0x14),
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                            f32 fres_39 = botw::abi::call<f32>(
                                0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                            if ((lval_10 - 0x1u) != 0x0u) {
                                lval_9 = mval_31;
                                lval_10 = (lval_10 - 0x1u);
                                flval_11 = fres_39;
                                continue;
                            } else {
                                lval_9 = mval_31;
                                flval_11 = fres_39;
                                break;
                            }
                        }
                        mval_40 = lval_9;
                    }
                    botw::abi::call<void>(0x02e1a470u, mval_40, 0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x14),
                                          0x2u);
                } else {
                    u32 res_43 = botw::abi::call<u32>(
                        0x030e0790u, detail::addOffset(stack_buf.ptr(), 0x14), 0xf2bc0087u);
                    if (res_43 == 0x0u) {
                        u32 res_44 = botw::abi::call<u32>(0x02e1ab6cu, 0x0u);
                        f32 fres_45 = botw::abi::call<f32>(
                            0x021ba6d8u, detail::addOffset(stack_buf.ptr(), 0x24), 0x0u, 0x20u);
                        u32 mval_77 = 0u;
                        if (static_cast<s32>(res_44) <= static_cast<s32>(0x0u)) {
                            mval_77 = 0x4u;
                        } else {
                            u32 lval_46 = 0x4u;
                            u32 lval_47 = res_44;
                            f32 flval_48 = fres_45;
                            (void)flval_48;
                            while (true) {
                                u32 val_62 = detail::readField<u32>(self, 0x0);
                                u32 res_63 = botw::abi::call<u32>(
                                    0x0339b27cu, val_62, detail::addOffset(stack_buf.ptr(), 0x14),
                                    detail::addOffset(stack_buf.ptr(), 0x24));
                                u32 mval_68 = 0u;
                                if (lval_46 == 0x0u) {
                                    u32 mval_64 = 0u;
                                    if (res_63 != 0x1u) {
                                        mval_64 = lval_46;
                                    } else {
                                        mval_64 = res_63;
                                    }
                                    mval_68 = mval_64;
                                } else {
                                    u32 mval_67 = 0u;
                                    if (lval_46 != 0x2u) {
                                        u32 mval_65 = 0u;
                                        if (lval_46 != 0x4u) {
                                            mval_65 = lval_46;
                                        } else {
                                            mval_65 = res_63;
                                        }
                                        mval_67 = mval_65;
                                    } else {
                                        u32 mval_66 = 0u;
                                        if (res_63 != 0x1u) {
                                            mval_66 = lval_46;
                                        } else {
                                            mval_66 = res_63;
                                        }
                                        mval_67 = mval_66;
                                    }
                                    mval_68 = mval_67;
                                }
                                u32 val_69 = detail::readField<u32>(self, 0x0);
                                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                                detail::writeField<u8>(stack_buf.ptr(), 0x10,
                                                       static_cast<u8>(0x0u));
                                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                                u32 res_70 = botw::abi::call<u32>(0x03394870u, val_69);
                                u32 val_71 = detail::readField<u32>(self, 0x0);
                                botw::abi::call<void>(
                                    0x0339ac84u, val_71, detail::addOffset(stack_buf.ptr(), 0x14),
                                    res_70, detail::addOffset(stack_buf.ptr(), 0x8),
                                    detail::addOffset(stack_buf.ptr(), 0x24));
                                detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x300000eu);
                                botw::abi::call<void>(0x030e0414u,
                                                      detail::addOffset(stack_buf.ptr(), 0x14));
                                botw::abi::call<void>(0x030e9a28u, self);
                                botw::abi::call<void>(0x030dffc0u,
                                                      detail::addOffset(stack_buf.ptr(), 0x14),
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                                f32 fres_76 = botw::abi::call<f32>(
                                    0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                                if ((lval_47 - 0x1u) != 0x0u) {
                                    lval_46 = mval_68;
                                    lval_47 = (lval_47 - 0x1u);
                                    flval_48 = fres_76;
                                    continue;
                                } else {
                                    lval_46 = mval_68;
                                    flval_48 = fres_76;
                                    break;
                                }
                            }
                            mval_77 = lval_46;
                        }
                        botw::abi::call<void>(0x02e1a470u, mval_77, 0x0u);
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x14),
                                              0x2u);
                    } else {
                        u32 val_80 = detail::readField<u32>(self, 0x0);
                        u32 res_81 = botw::abi::call<u32>(
                            0x0339b27cu, val_80, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
                        botw::abi::call<void>(0x02e1a470u, res_81, 0x0u);
                        u32 val_83 = detail::readField<u32>(self, 0x0);
                        botw::abi::call<void>(0x0339ac84u, val_83,
                                              detail::addOffset(stack_buf.ptr(), 0x14), 0x0u, 0x0u,
                                              0x0u);
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x14),
                                              0x2u);
                    }
                }
            } else {
                u32 val_85 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
                u32 res_86 = botw::abi::call<u32>(0x0378d87cu, val_85);
                (void)detail::readField<u8>(detail::globalPtr(res_2), 0x8);
                u32 val_88 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
                u32 val_89 = detail::readField<u32>(detail::globalPtr(res_2), 0x4);
                u32 res_90 = botw::abi::call<u32>(0x0378d8dcu, val_88, val_89);
                if (!(res_90 == 0x0u)) {
                    u32 gval_91 = detail::readGlobal<u32>(0x10485cd8u);
                    if (!(gval_91 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10041bbcu);
                    }
                    u32 res_92 =
                        detail::vcallAt<u32>(detail::globalPtr(res_90), 0xe8, 0xc, 0x10485cdcu);
                    u32 mval_93 = 0u;
                    if (res_92 != 0x0u) {
                        mval_93 = res_90;
                    } else {
                        mval_93 = 0x0u;
                    }
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x14),
                                          mval_93);
                }
                if (res_86 == 0x0u) {
                    u32 val_95 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                    if (val_95 == 0x0u) {
                        u32 res_96 = botw::abi::call<u32>(0x02e1ab6cu, 0x0u);
                        f32 fres_97 = botw::abi::call<f32>(
                            0x021ba6d8u, detail::addOffset(stack_buf.ptr(), 0x24), 0x0u, 0x20u);
                        u32 mval_129 = 0u;
                        if (static_cast<s32>(res_96) <= static_cast<s32>(0x0u)) {
                            mval_129 = 0x4u;
                        } else {
                            u32 lval_98 = 0x4u;
                            u32 lval_99 = res_96;
                            f32 flval_100 = fres_97;
                            (void)flval_100;
                            while (true) {
                                u32 val_114 = detail::readField<u32>(self, 0x0);
                                u32 res_115 = botw::abi::call<u32>(
                                    0x0339b27cu, val_114, detail::addOffset(stack_buf.ptr(), 0x14),
                                    detail::addOffset(stack_buf.ptr(), 0x24));
                                u32 mval_120 = 0u;
                                if (lval_98 == 0x0u) {
                                    u32 mval_116 = 0u;
                                    if (res_115 != 0x1u) {
                                        mval_116 = lval_98;
                                    } else {
                                        mval_116 = res_115;
                                    }
                                    mval_120 = mval_116;
                                } else {
                                    u32 mval_119 = 0u;
                                    if (lval_98 != 0x2u) {
                                        u32 mval_117 = 0u;
                                        if (lval_98 != 0x4u) {
                                            mval_117 = lval_98;
                                        } else {
                                            mval_117 = res_115;
                                        }
                                        mval_119 = mval_117;
                                    } else {
                                        u32 mval_118 = 0u;
                                        if (res_115 != 0x1u) {
                                            mval_118 = lval_98;
                                        } else {
                                            mval_118 = res_115;
                                        }
                                        mval_119 = mval_118;
                                    }
                                    mval_120 = mval_119;
                                }
                                u32 val_121 = detail::readField<u32>(self, 0x0);
                                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                                detail::writeField<u8>(stack_buf.ptr(), 0x10,
                                                       static_cast<u8>(0x0u));
                                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                                u32 res_122 = botw::abi::call<u32>(0x03394870u, val_121);
                                u32 val_123 = detail::readField<u32>(self, 0x0);
                                botw::abi::call<void>(
                                    0x0339ac84u, val_123, detail::addOffset(stack_buf.ptr(), 0x14),
                                    res_122, detail::addOffset(stack_buf.ptr(), 0x8),
                                    detail::addOffset(stack_buf.ptr(), 0x24));
                                detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x300000eu);
                                botw::abi::call<void>(0x030e0414u,
                                                      detail::addOffset(stack_buf.ptr(), 0x14));
                                botw::abi::call<void>(0x030e9a28u, self);
                                botw::abi::call<void>(0x030dffc0u,
                                                      detail::addOffset(stack_buf.ptr(), 0x14),
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                                f32 fres_128 = botw::abi::call<f32>(
                                    0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                                if ((lval_99 - 0x1u) != 0x0u) {
                                    lval_98 = mval_120;
                                    lval_99 = (lval_99 - 0x1u);
                                    flval_100 = fres_128;
                                    continue;
                                } else {
                                    lval_98 = mval_120;
                                    flval_100 = fres_128;
                                    break;
                                }
                            }
                            mval_129 = lval_98;
                        }
                        botw::abi::call<void>(0x02e1a470u, mval_129, 0x0u);
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x14),
                                              0x2u);
                    } else {
                        u32 res_132 = botw::abi::call<u32>(
                            0x030e0790u, detail::addOffset(stack_buf.ptr(), 0x14), 0xf2bc0087u);
                        if (res_132 == 0x0u) {
                            u32 res_133 = botw::abi::call<u32>(0x02e1ab6cu, 0x0u);
                            f32 fres_134 = botw::abi::call<f32>(
                                0x021ba6d8u, detail::addOffset(stack_buf.ptr(), 0x24), 0x0u, 0x20u);
                            u32 mval_166 = 0u;
                            if (static_cast<s32>(res_133) <= static_cast<s32>(0x0u)) {
                                mval_166 = 0x4u;
                            } else {
                                u32 lval_135 = 0x4u;
                                u32 lval_136 = res_133;
                                f32 flval_137 = fres_134;
                                (void)flval_137;
                                while (true) {
                                    u32 val_151 = detail::readField<u32>(self, 0x0);
                                    u32 res_152 = botw::abi::call<u32>(
                                        0x0339b27cu, val_151,
                                        detail::addOffset(stack_buf.ptr(), 0x14),
                                        detail::addOffset(stack_buf.ptr(), 0x24));
                                    u32 mval_157 = 0u;
                                    if (lval_135 == 0x0u) {
                                        u32 mval_153 = 0u;
                                        if (res_152 != 0x1u) {
                                            mval_153 = lval_135;
                                        } else {
                                            mval_153 = res_152;
                                        }
                                        mval_157 = mval_153;
                                    } else {
                                        u32 mval_156 = 0u;
                                        if (lval_135 != 0x2u) {
                                            u32 mval_154 = 0u;
                                            if (lval_135 != 0x4u) {
                                                mval_154 = lval_135;
                                            } else {
                                                mval_154 = res_152;
                                            }
                                            mval_156 = mval_154;
                                        } else {
                                            u32 mval_155 = 0u;
                                            if (res_152 != 0x1u) {
                                                mval_155 = lval_135;
                                            } else {
                                                mval_155 = res_152;
                                            }
                                            mval_156 = mval_155;
                                        }
                                        mval_157 = mval_156;
                                    }
                                    u32 val_158 = detail::readField<u32>(self, 0x0);
                                    detail::writeField<u8>(stack_buf.ptr(), 0x8,
                                                           static_cast<u8>(0x0u));
                                    detail::writeField<u8>(stack_buf.ptr(), 0x10,
                                                           static_cast<u8>(0x0u));
                                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                                    u32 res_159 = botw::abi::call<u32>(0x03394870u, val_158);
                                    u32 val_160 = detail::readField<u32>(self, 0x0);
                                    botw::abi::call<void>(0x0339ac84u, val_160,
                                                          detail::addOffset(stack_buf.ptr(), 0x14),
                                                          res_159,
                                                          detail::addOffset(stack_buf.ptr(), 0x8),
                                                          detail::addOffset(stack_buf.ptr(), 0x24));
                                    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x300000eu);
                                    botw::abi::call<void>(0x030e0414u,
                                                          detail::addOffset(stack_buf.ptr(), 0x14));
                                    botw::abi::call<void>(0x030e9a28u, self);
                                    botw::abi::call<void>(0x030dffc0u,
                                                          detail::addOffset(stack_buf.ptr(), 0x14),
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                                    f32 fres_165 = botw::abi::call<f32>(
                                        0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                                    if ((lval_136 - 0x1u) != 0x0u) {
                                        lval_135 = mval_157;
                                        lval_136 = (lval_136 - 0x1u);
                                        flval_137 = fres_165;
                                        continue;
                                    } else {
                                        lval_135 = mval_157;
                                        flval_137 = fres_165;
                                        break;
                                    }
                                }
                                mval_166 = lval_135;
                            }
                            botw::abi::call<void>(0x02e1a470u, mval_166, 0x0u);
                            botw::abi::call<void>(0x031f9d70u,
                                                  detail::addOffset(stack_buf.ptr(), 0x14), 0x2u);
                        } else {
                            u32 val_169 = detail::readField<u32>(self, 0x0);
                            u32 res_170 = botw::abi::call<u32>(
                                0x0339b27cu, val_169, detail::addOffset(stack_buf.ptr(), 0x14),
                                0x0u);
                            botw::abi::call<void>(0x02e1a470u, res_170, 0x0u);
                            u32 val_172 = detail::readField<u32>(self, 0x0);
                            botw::abi::call<void>(0x0339ac84u, val_172,
                                                  detail::addOffset(stack_buf.ptr(), 0x14), 0x0u,
                                                  0x0u, 0x0u);
                            botw::abi::call<void>(0x031f9d70u,
                                                  detail::addOffset(stack_buf.ptr(), 0x14), 0x2u);
                        }
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_86);
                    u32 val_175 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                    if (val_175 == 0x0u) {
                        u32 res_176 = botw::abi::call<u32>(0x02e1ab6cu, 0x0u);
                        f32 fres_177 = botw::abi::call<f32>(
                            0x021ba6d8u, detail::addOffset(stack_buf.ptr(), 0x24), 0x0u, 0x20u);
                        u32 mval_209 = 0u;
                        if (static_cast<s32>(res_176) <= static_cast<s32>(0x0u)) {
                            mval_209 = 0x4u;
                        } else {
                            u32 lval_178 = 0x4u;
                            u32 lval_179 = res_176;
                            f32 flval_180 = fres_177;
                            (void)flval_180;
                            while (true) {
                                u32 val_194 = detail::readField<u32>(self, 0x0);
                                u32 res_195 = botw::abi::call<u32>(
                                    0x0339b27cu, val_194, detail::addOffset(stack_buf.ptr(), 0x14),
                                    detail::addOffset(stack_buf.ptr(), 0x24));
                                u32 mval_200 = 0u;
                                if (lval_178 == 0x0u) {
                                    u32 mval_196 = 0u;
                                    if (res_195 != 0x1u) {
                                        mval_196 = lval_178;
                                    } else {
                                        mval_196 = res_195;
                                    }
                                    mval_200 = mval_196;
                                } else {
                                    u32 mval_199 = 0u;
                                    if (lval_178 != 0x2u) {
                                        u32 mval_197 = 0u;
                                        if (lval_178 != 0x4u) {
                                            mval_197 = lval_178;
                                        } else {
                                            mval_197 = res_195;
                                        }
                                        mval_199 = mval_197;
                                    } else {
                                        u32 mval_198 = 0u;
                                        if (res_195 != 0x1u) {
                                            mval_198 = lval_178;
                                        } else {
                                            mval_198 = res_195;
                                        }
                                        mval_199 = mval_198;
                                    }
                                    mval_200 = mval_199;
                                }
                                u32 val_201 = detail::readField<u32>(self, 0x0);
                                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                                detail::writeField<u8>(stack_buf.ptr(), 0x10,
                                                       static_cast<u8>(0x0u));
                                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                                u32 res_202 = botw::abi::call<u32>(0x03394870u, val_201);
                                u32 val_203 = detail::readField<u32>(self, 0x0);
                                botw::abi::call<void>(
                                    0x0339ac84u, val_203, detail::addOffset(stack_buf.ptr(), 0x14),
                                    res_202, detail::addOffset(stack_buf.ptr(), 0x8),
                                    detail::addOffset(stack_buf.ptr(), 0x24));
                                detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x300000eu);
                                botw::abi::call<void>(0x030e0414u,
                                                      detail::addOffset(stack_buf.ptr(), 0x14));
                                botw::abi::call<void>(0x030e9a28u, self);
                                botw::abi::call<void>(0x030dffc0u,
                                                      detail::addOffset(stack_buf.ptr(), 0x14),
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                                f32 fres_208 = botw::abi::call<f32>(
                                    0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                                if ((lval_179 - 0x1u) != 0x0u) {
                                    lval_178 = mval_200;
                                    lval_179 = (lval_179 - 0x1u);
                                    flval_180 = fres_208;
                                    continue;
                                } else {
                                    lval_178 = mval_200;
                                    flval_180 = fres_208;
                                    break;
                                }
                            }
                            mval_209 = lval_178;
                        }
                        botw::abi::call<void>(0x02e1a470u, mval_209, 0x0u);
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x14),
                                              0x2u);
                    } else {
                        u32 res_212 = botw::abi::call<u32>(
                            0x030e0790u, detail::addOffset(stack_buf.ptr(), 0x14), 0xf2bc0087u);
                        if (res_212 == 0x0u) {
                            u32 res_213 = botw::abi::call<u32>(0x02e1ab6cu, 0x0u);
                            f32 fres_214 = botw::abi::call<f32>(
                                0x021ba6d8u, detail::addOffset(stack_buf.ptr(), 0x24), 0x0u, 0x20u);
                            u32 mval_246 = 0u;
                            if (static_cast<s32>(res_213) <= static_cast<s32>(0x0u)) {
                                mval_246 = 0x4u;
                            } else {
                                u32 lval_215 = 0x4u;
                                u32 lval_216 = res_213;
                                f32 flval_217 = fres_214;
                                (void)flval_217;
                                while (true) {
                                    u32 val_231 = detail::readField<u32>(self, 0x0);
                                    u32 res_232 = botw::abi::call<u32>(
                                        0x0339b27cu, val_231,
                                        detail::addOffset(stack_buf.ptr(), 0x14),
                                        detail::addOffset(stack_buf.ptr(), 0x24));
                                    u32 mval_237 = 0u;
                                    if (lval_215 == 0x0u) {
                                        u32 mval_233 = 0u;
                                        if (res_232 != 0x1u) {
                                            mval_233 = lval_215;
                                        } else {
                                            mval_233 = res_232;
                                        }
                                        mval_237 = mval_233;
                                    } else {
                                        u32 mval_236 = 0u;
                                        if (lval_215 != 0x2u) {
                                            u32 mval_234 = 0u;
                                            if (lval_215 != 0x4u) {
                                                mval_234 = lval_215;
                                            } else {
                                                mval_234 = res_232;
                                            }
                                            mval_236 = mval_234;
                                        } else {
                                            u32 mval_235 = 0u;
                                            if (res_232 != 0x1u) {
                                                mval_235 = lval_215;
                                            } else {
                                                mval_235 = res_232;
                                            }
                                            mval_236 = mval_235;
                                        }
                                        mval_237 = mval_236;
                                    }
                                    u32 val_238 = detail::readField<u32>(self, 0x0);
                                    detail::writeField<u8>(stack_buf.ptr(), 0x8,
                                                           static_cast<u8>(0x0u));
                                    detail::writeField<u8>(stack_buf.ptr(), 0x10,
                                                           static_cast<u8>(0x0u));
                                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                                    u32 res_239 = botw::abi::call<u32>(0x03394870u, val_238);
                                    u32 val_240 = detail::readField<u32>(self, 0x0);
                                    botw::abi::call<void>(0x0339ac84u, val_240,
                                                          detail::addOffset(stack_buf.ptr(), 0x14),
                                                          res_239,
                                                          detail::addOffset(stack_buf.ptr(), 0x8),
                                                          detail::addOffset(stack_buf.ptr(), 0x24));
                                    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x300000eu);
                                    botw::abi::call<void>(0x030e0414u,
                                                          detail::addOffset(stack_buf.ptr(), 0x14));
                                    botw::abi::call<void>(0x030e9a28u, self);
                                    botw::abi::call<void>(0x030dffc0u,
                                                          detail::addOffset(stack_buf.ptr(), 0x14),
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                                    f32 fres_245 = botw::abi::call<f32>(
                                        0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                                    if ((lval_216 - 0x1u) != 0x0u) {
                                        lval_215 = mval_237;
                                        lval_216 = (lval_216 - 0x1u);
                                        flval_217 = fres_245;
                                        continue;
                                    } else {
                                        lval_215 = mval_237;
                                        flval_217 = fres_245;
                                        break;
                                    }
                                }
                                mval_246 = lval_215;
                            }
                            botw::abi::call<void>(0x02e1a470u, mval_246, 0x0u);
                            botw::abi::call<void>(0x031f9d70u,
                                                  detail::addOffset(stack_buf.ptr(), 0x14), 0x2u);
                        } else {
                            u32 val_249 = detail::readField<u32>(self, 0x0);
                            u32 res_250 = botw::abi::call<u32>(
                                0x0339b27cu, val_249, detail::addOffset(stack_buf.ptr(), 0x14),
                                0x0u);
                            botw::abi::call<void>(0x02e1a470u, res_250, 0x0u);
                            u32 val_252 = detail::readField<u32>(self, 0x0);
                            botw::abi::call<void>(0x0339ac84u, val_252,
                                                  detail::addOffset(stack_buf.ptr(), 0x14), 0x0u,
                                                  0x0u, 0x0u);
                            botw::abi::call<void>(0x031f9d70u,
                                                  detail::addOffset(stack_buf.ptr(), 0x14), 0x2u);
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x021b9ba0, &action_EventSetAttentionForbidSale_oneShot__021b9ba0);

void action_Flint_calc__021d3cf0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c19788u, val_1);
    if (res_2 == 0x0u) {
    } else {
        u32 res_3 = botw::abi::call<u32>(0x02c197d4u, val_1);
        if (static_cast<s32>(res_3) <= static_cast<s32>(0x0u)) {
        } else {
            (void)0x10040000u;
            (void)0x10040000u;
            u32 lval_6 = 0x0u;
            u32 lval_7 = res_3;
            while (true) {
                u32 res_10 = botw::abi::call<u32>(0x02c1974cu, val_1, lval_6);
                if (!(res_10 == 0x0u)) {
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(res_10), 0x1c);
                    if (!((val_11 & 0x3fu) != 0x4u)) {
                        u32 gval_12 = detail::readGlobal<u32>(0x10549dd4u);
                        u32 gval_13 = detail::readGlobal<u32>(0x10549dd8u);
                        detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_12);
                        detail::writeField<u32>(stack_buf.ptr(), 0x14, gval_13);
                        u32 gval_14 = detail::readGlobal<u32>(0x10549dd0u);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_14);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, 15.0f);
                        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
                        f32 fval_15 = detail::readField<f32>(detail::globalPtr(res_10), 0x0);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_15);
                        f32 fval_16 = detail::readField<f32>(detail::globalPtr(res_10), 0x4);
                        u32 val_17 = detail::readField<u32>(self, 0x10);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_16);
                        f32 fval_18 = detail::readField<f32>(detail::globalPtr(res_10), 0x8);
                        u32 val_19 = detail::readField<u32>(self, 0x14);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_18);
                        f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_20);
                        f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_21);
                        botw::abi::call<void>(0x0362a05cu, detail::addOffset(stack_buf.ptr(), 0x8));
                    }
                }
                if ((lval_7 - 0x1u) != 0x0u) {
                    lval_6 = (lval_6 + 0x1u);
                    lval_7 = (lval_7 - 0x1u);
                    continue;
                } else {
                    break;
                }
            }
        }
    }
}
BOTW_EXPORT(0x021d3cf0, &action_Flint_calc__021d3cf0);

void action_ForkAnimalASPlay_calc__021e7fac(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (val_2 != 0x0u) {
        detail::vcallAt<void>(self, 0xc, 0x104);
        u32 res_4 = botw::abi::call<u32>(0x0370e458u, val_2, 0x0u, 0x0u);
        detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
        detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
        u32 val_7 = detail::readField<u32>(self, 0x20);
        detail::vcallAt<void>(detail::globalPtr(res_4), 0x4, 0x1c);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
        if (val_7 == val_9) {
            u32 res_10 = botw::abi::call<u32>(0x03794838u, self);
            if (!(res_10 == 0x0u)) {
                botw::abi::call<void>(0x021e7e80u, self);
                detail::setFinished(self);
            }
            return;
        } else {
            u32 val_12 = detail::readField<u32>(self, 0x20);
            u32 val_13 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
            u8 gflag_14 = detail::readGlobal<u8>(0x10263a00u);
            u32 lval_15 = (val_13 - 0x1u);
            u32 lval_16 = (val_12 - 0x1u);
            while (true) {
                u8 flag_17 = detail::readGuest<u8>((lval_16 + 0x1u));
                u8 flag_18 = detail::readGuest<u8>((lval_15 + 0x1u));
                if (static_cast<u32>(flag_17) != static_cast<u32>(flag_18)) {
                    return;
                } else {
                    if (static_cast<u32>(flag_17) == static_cast<u32>(gflag_14)) {
                        lval_15 = (lval_15 + 0x1u);
                        lval_16 = (lval_16 + 0x1u);
                        break;
                    } else {
                        if (static_cast<u32>(flag_17) >= static_cast<u32>(gflag_14)) {
                            lval_15 = (lval_15 + 0x1u);
                            lval_16 = (lval_16 + 0x1u);
                            continue;
                        } else {
                            return;
                        }
                    }
                }
            }
            u32 res_19 = botw::abi::call<u32>(0x03794838u, self);
            if (!(res_19 == 0x0u)) {
                botw::abi::call<void>(0x021e7e80u, self);
                detail::setFinished(self);
            }
            return;
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x021e7fac, &action_ForkAnimalASPlay_calc__021e7fac);

void action_ForkASTrgGolemChemicalReset_calc__021ee618(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02953498u, val_1);
    if (res_2 == 0x0u) {
    } else {
        u32 val_3 = detail::readField<u32>(self, 0x10);
        u32 gval_4 = detail::readGlobal<u32>(0x10488914u);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        if (!(gval_4 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10488914u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10488918u), 0x0, 0x1004deb4u);
        }
        if (val_5 == 0x0u) {
        } else {
            u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_5), 0x0, 0xc, 0x10488918u);
            if (res_6 == 0x0u) {
            } else {
                u32 mval_18 = 0u;
                (void)mval_18;
                if (val_5 == 0x0u) {
                    mval_18 = res_6;
                } else {
                    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x4);
                    u32 mval_17 = 0u;
                    if (static_cast<s32>(0x0u) >= static_cast<s32>(val_7)) {
                        mval_17 = res_6;
                    } else {
                        u32 lval_8 = 0x0u;
                        u32 lval_9 = 0x0u;
                        u32 eval_10 = 0u;
                        while (true) {
                            u32 val_12 = detail::readField<u32>(detail::globalPtr(val_5), 0x4);
                            u32 val_13 = detail::readField<u32>(detail::globalPtr(val_5), 0x8);
                            u32 mval_14 = 0u;
                            if (lval_9 >= val_12) {
                                mval_14 = val_13;
                            } else {
                                mval_14 = (val_13 + lval_8);
                            }
                            botw::abi::call<void>(0x02b31a1cu, mval_14);
                            u32 val_16 = detail::readField<u32>(detail::globalPtr(val_5), 0x4);
                            if (static_cast<s32>((lval_9 + 0x1u)) < static_cast<s32>(val_16)) {
                                lval_8 = (lval_8 + 0x6cu);
                                lval_9 = (lval_9 + 0x1u);
                                continue;
                            } else {
                                break;
                            }
                        }
                        mval_17 = eval_10;
                    }
                    mval_18 = mval_17;
                }
            }
        }
    }
}
BOTW_EXPORT(0x021ee618, &action_ForkASTrgGolemChemicalReset_calc__021ee618);

void action_ForkASTrgRemainsHowl_leave__021f015c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x021eef20u, self, 0x0u);
}
BOTW_EXPORT(0x021f015c, &action_ForkASTrgRemainsHowl_leave__021f015c);

void action_ForkASTrgWeaponDrop_loadParams__021f5678(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xa8u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x20u);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263950u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x18)));
    f32 fres_1 = botw::abi::call<f32>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0xc));
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    detail::writeField<u8>(detail::globalPtr(val_2), 0x0,
                           static_cast<u8>(static_cast<u32>(gflag_3)));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x1004edf4u);
    (void)val_2;
    (void)static_cast<u32>(gflag_3);
    (void)0x1004edf4u;
    u32 lval_7 = 0x4u;
    u32 lval_8 = 0x0u;
    u32 lval_9 = 0x1u;
    u32 lval_10 = 0x0u;
    f32 flval_11 = fres_1;
    (void)flval_11;
    while (true) {
        u32 res_21 = botw::abi::call<u32>(0x030afd4cu, detail::addOffset(stack_buf.ptr(), 0x60),
                                          detail::addOffset(stack_buf.ptr(), 0xc));
        u32 res_22 = botw::abi::call<u32>(0x030afc14u, res_21, 0x1004ee8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, lval_9);
        u32 res_23 =
            botw::abi::call<u32>(0x030af5b4u, res_22, detail::addOffset(stack_buf.ptr(), 0x40));
        if (!(res_23 == 0x0u)) {
            u8 flag_24 = detail::readField<u8>(detail::addOffset(stack_buf.ptr(), 0x40), 0x0);
            u32 val_25 = detail::readField<u32>(detail::globalPtr(res_22), 0x4);
            u32 mval_26 = 0u;
            if (static_cast<u32>(flag_24) == 0x0u) {
                mval_26 = 0x0u;
            } else {
                mval_26 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x40));
            }
            botw::abi::call<void>(0x030b06f8u, detail::addOffset(stack_buf.ptr(), 0x8), mval_26,
                                  val_25);
        }
        botw::abi::call<void>(0x030af868u, res_22);
        botw::abi::call<void>(0x030af204u, detail::addOffset(stack_buf.ptr(), 0x74));
        if (lval_10 >= 0x4u) {
            f32 fres_30 = botw::abi::call<f32>(0x030e9b44u, self, detail::addOffset(self, 0x10),
                                               detail::addOffset(stack_buf.ptr(), 0xc));
            if ((lval_7 - 0x1u) != 0x0u) {
                lval_7 = (lval_7 - 0x1u);
                lval_8 = (lval_8 + 0x4u);
                lval_9 = (lval_9 + 0x1u);
                lval_10 = (lval_10 + 0x1u);
                flval_11 = fres_30;
                continue;
            } else {
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1004ee98u);
                botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x20),
                                      detail::addOffset(stack_buf.ptr(), 0x38));
                return;
            }
        } else {
            f32 fres_31 = botw::abi::call<f32>(
                0x030e9b44u, self, (detail::guestAddrOf(detail::addOffset(self, 0x10)) + lval_8),
                detail::addOffset(stack_buf.ptr(), 0xc));
            if ((lval_7 - 0x1u) != 0x0u) {
                lval_7 = (lval_7 - 0x1u);
                lval_8 = (lval_8 + 0x4u);
                lval_9 = (lval_9 + 0x1u);
                lval_10 = (lval_10 + 0x1u);
                flval_11 = fres_31;
                continue;
            } else {
                flval_11 = fres_31;
                break;
            }
        }
    }
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1004ee98u);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x38));
}
BOTW_EXPORT(0x021f5678, &action_ForkASTrgWeaponDrop_loadParams__021f5678);

void action_ForkDisableContact_loadParams__021fad70(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x100500d8u);
    botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x38),
                          detail::addOffset(stack_buf.ptr(), 0xc));
    detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x40u);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x10263950u);
    detail::writeField<u32>(stack_buf.ptr(), 0x54,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x60)));
    f32 fres_2 = botw::abi::call<f32>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x54));
    u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x54);
    u8 gflag_4 = detail::readGlobal<u8>(0x10263a00u);
    detail::writeField<u8>(detail::globalPtr(val_3), 0x0,
                           static_cast<u8>(static_cast<u32>(gflag_4)));
    detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x10050060u);
    (void)val_3;
    (void)static_cast<u32>(gflag_4);
    (void)0x10050060u;
    u32 lval_8 = 0x5u;
    u32 lval_9 = 0x0u;
    u32 lval_10 = 0x0u;
    f32 flval_11 = fres_2;
    (void)flval_11;
    while (true) {
        u32 res_13 = botw::abi::call<u32>(0x030afd4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                                          detail::addOffset(stack_buf.ptr(), 0x54));
        u32 res_14 = botw::abi::call<u32>(0x030afc14u, res_13, 0x100500c8u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, lval_10);
        u32 res_15 =
            botw::abi::call<u32>(0x030af5b4u, res_14, detail::addOffset(stack_buf.ptr(), 0x14));
        if (!(res_15 == 0x0u)) {
            u8 flag_16 = detail::readField<u8>(detail::addOffset(stack_buf.ptr(), 0x14), 0x0);
            u32 val_17 = detail::readField<u32>(detail::globalPtr(res_14), 0x4);
            u32 mval_18 = 0u;
            if (static_cast<u32>(flag_16) == 0x0u) {
                mval_18 = 0x0u;
            } else {
                mval_18 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14));
            }
            botw::abi::call<void>(0x030b06f8u, detail::addOffset(stack_buf.ptr(), 0x8), mval_18,
                                  val_17);
        }
        botw::abi::call<void>(0x030af868u, res_14);
        botw::abi::call<void>(0x030af204u, detail::addOffset(stack_buf.ptr(), 0x48));
        if (lval_10 >= 0x5u) {
            f32 fres_22 = botw::abi::call<f32>(0x030e9aa8u, self, detail::addOffset(self, 0x10),
                                               detail::addOffset(stack_buf.ptr(), 0x54));
            if ((lval_8 - 0x1u) != 0x0u) {
                lval_8 = (lval_8 - 0x1u);
                lval_9 = (lval_9 + 0x8u);
                lval_10 = (lval_10 + 0x1u);
                flval_11 = fres_22;
                continue;
            } else {
                return;
            }
        } else {
            f32 fres_23 = botw::abi::call<f32>(
                0x030e9aa8u, self, (detail::guestAddrOf(detail::addOffset(self, 0x10)) + lval_9),
                detail::addOffset(stack_buf.ptr(), 0x54));
            if ((lval_8 - 0x1u) != 0x0u) {
                lval_8 = (lval_8 - 0x1u);
                lval_9 = (lval_9 + 0x8u);
                lval_10 = (lval_10 + 0x1u);
                flval_11 = fres_23;
                continue;
            } else {
                flval_11 = fres_23;
                break;
            }
        }
    }
}
BOTW_EXPORT(0x021fad70, &action_ForkDisableContact_loadParams__021fad70);

void action_ForkDisableContactByPreAS_loadParams__021fb788(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    botw::abi::call<void>(0x021fad70u, self);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x100502c8u);
    botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x70),
                          detail::addOffset(stack_buf.ptr(), 0xc));
    detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x40u);
    detail::writeField<u32>(stack_buf.ptr(), 0x54,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x60)));
    detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x10263950u);
    f32 fres_3 = botw::abi::call<f32>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x54));
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x54);
    u8 gflag_5 = detail::readGlobal<u8>(0x10263a00u);
    detail::writeField<u8>(detail::globalPtr(val_4), 0x0,
                           static_cast<u8>(static_cast<u32>(gflag_5)));
    detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x10050280u);
    (void)val_4;
    (void)static_cast<u32>(gflag_5);
    u32 lval_8 = 0x5u;
    u32 lval_9 = 0x0u;
    u32 lval_10 = 0x0u;
    f32 flval_11 = fres_3;
    (void)flval_11;
    while (true) {
        u32 res_13 = botw::abi::call<u32>(0x030afd4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                                          detail::addOffset(stack_buf.ptr(), 0x54));
        u32 res_14 = botw::abi::call<u32>(0x030afc14u, res_13, 0x100502d4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, lval_10);
        u32 res_15 =
            botw::abi::call<u32>(0x030af5b4u, res_14, detail::addOffset(stack_buf.ptr(), 0x14));
        if (!(res_15 == 0x0u)) {
            u8 flag_16 = detail::readField<u8>(detail::addOffset(stack_buf.ptr(), 0x14), 0x0);
            u32 val_17 = detail::readField<u32>(detail::globalPtr(res_14), 0x4);
            u32 mval_18 = 0u;
            if (static_cast<u32>(flag_16) == 0x0u) {
                mval_18 = 0x0u;
            } else {
                mval_18 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14));
            }
            botw::abi::call<void>(0x030b06f8u, detail::addOffset(stack_buf.ptr(), 0x8), mval_18,
                                  val_17);
        }
        botw::abi::call<void>(0x030af868u, res_14);
        botw::abi::call<void>(0x030af204u, detail::addOffset(stack_buf.ptr(), 0x48));
        if (lval_10 >= 0x5u) {
            f32 fres_22 = botw::abi::call<f32>(0x030e9aa8u, self, detail::addOffset(self, 0x74),
                                               detail::addOffset(stack_buf.ptr(), 0x54));
            if ((lval_8 - 0x1u) != 0x0u) {
                lval_8 = (lval_8 - 0x1u);
                lval_9 = (lval_9 + 0x8u);
                lval_10 = (lval_10 + 0x1u);
                flval_11 = fres_22;
                continue;
            } else {
                return;
            }
        } else {
            f32 fres_23 = botw::abi::call<f32>(
                0x030e9aa8u, self, (detail::guestAddrOf(detail::addOffset(self, 0x74)) + lval_9),
                detail::addOffset(stack_buf.ptr(), 0x54));
            if ((lval_8 - 0x1u) != 0x0u) {
                lval_8 = (lval_8 - 0x1u);
                lval_9 = (lval_9 + 0x8u);
                lval_10 = (lval_10 + 0x1u);
                flval_11 = fres_23;
                continue;
            } else {
                flval_11 = fres_23;
                break;
            }
        }
    }
}
BOTW_EXPORT(0x021fb788, &action_ForkDisableContactByPreAS_loadParams__021fb788);

void action_ForkDropGiantNecklace_enter__021fcabc(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 val_2 = detail::readField<u32>(self, 0x10);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    u32 gval_3 = detail::readGlobal<u32>(0x10488a20u);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10488a20u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488a24u), 0x0, 0x10050978u);
    }
    if (val_4 == 0x0u) {
    } else {
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0x0, 0xc, 0x10488a24u);
        if (res_5 == 0x0u) {
        } else {
            if (val_4 == 0x0u) {
            } else {
                u32 lval_6 = 0x3u;
                u32 lval_7 = 0x0u;
                (void)0u;
                while (true) {
                    botw::abi::call<void>(0x02b2fb04u, val_4, lval_7);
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
    }
}
BOTW_EXPORT(0x021fcabc, &action_ForkDropGiantNecklace_enter__021fcabc);

void action_ForkGanonBeastWeakPoint_enter__022092c4(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    botw::abi::call<void>(0x0221d9f4u, self);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263950u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14)));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x40u);
    botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    detail::writeField<u8>(detail::globalPtr(val_2), 0x0,
                           static_cast<u8>(static_cast<u32>(gflag_3)));
    u32 gval_4 = detail::readGlobal<u32>(0x10488b20u);
    u32 val_5 = detail::readField<u32>(self, 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1005369cu);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
    if (!(gval_4 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10488b20u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488b24u), 0x0, 0x100536d4u);
    }
    if (!(val_6 == 0x0u)) {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0x0, 0xc, 0x10488b24u);
        if (res_7 == 0x0u) {
        } else {
            if (val_6 == 0x0u) {
            } else {
                (void)res_7;
                u32 lval_9 = 0x0u;
                u32 lval_10 = 0x12u;
                while (true) {
                    u32 val_12 = detail::readField<u32>(detail::globalPtr((val_6 + 0x4u)), 0x0);
                    if (!((val_12 & (((lval_9) & 0x20u) ? 0u : ((0x1u) << ((lval_9) & 0x1fu)))) ==
                          0x0u)) {
                        u32 val_13 = detail::readField<u32>(self, 0x18);
                        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
                        detail::vcallAt<void>(self, 0xc, 0x104, lval_9, val_14);
                    }
                    if ((lval_10 - 0x1u) != 0x0u) {
                        lval_9 = (lval_9 + 0x1u);
                        lval_10 = (lval_10 - 0x1u);
                        continue;
                    } else {
                        break;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x022092c4, &action_ForkGanonBeastWeakPoint_enter__022092c4);

void action_ForkOnLeaveGolemChemReset_leave__02219f4c(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 gval_2 = detail::readGlobal<u32>(0x10488914u);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10488914u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488918u), 0x0, 0x10057d1cu);
    }
    if (val_3 == 0x0u) {
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc, 0x10488918u);
        if (res_4 == 0x0u) {
        } else {
            if (val_3 == 0x0u) {
            } else {
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
                u32 mval_16 = 0u;
                (void)mval_16;
                if (static_cast<s32>(0x0u) >= static_cast<s32>(val_5)) {
                    mval_16 = res_4;
                } else {
                    (void)val_5;
                    u32 lval_7 = 0x0u;
                    u32 lval_8 = 0x0u;
                    u32 eval_9 = 0u;
                    while (true) {
                        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
                        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
                        u32 mval_13 = 0u;
                        if (lval_8 >= val_11) {
                            mval_13 = val_12;
                        } else {
                            mval_13 = (val_12 + lval_7);
                        }
                        botw::abi::call<void>(0x02b31a1cu, mval_13);
                        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
                        if (static_cast<s32>((lval_8 + 0x1u)) < static_cast<s32>(val_15)) {
                            lval_7 = (lval_7 + 0x6cu);
                            lval_8 = (lval_8 + 0x1u);
                            continue;
                        } else {
                            break;
                        }
                    }
                    mval_16 = eval_9;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02219f4c, &action_ForkOnLeaveGolemChemReset_leave__02219f4c);

void action_ForkSeparateThreeASPart_leave__0221c254(ksys::act::ai::ActionBase* self) {
    u32 lval_1 = 0x1u;
    u32 lval_2 = 0x2u;
    while (true) {
        u32 val_18 = detail::readField<u32>(self, 0x0);
        u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x394);
        botw::abi::call<void>(0x0370d910u, val_19, lval_1, 0x0u, 0x1u);
        if ((lval_2 - 0x1u) != 0x0u) {
            lval_1 = (lval_1 + 0x1u);
            lval_2 = (lval_2 - 0x1u);
            continue;
        } else {
            break;
        }
    }
    u32 val_21 = detail::readField<u32>(self, 0x0);
    u32 val_22 = detail::readField<u32>(detail::globalPtr(val_21), 0x394);
    botw::abi::call<void>(0x0370e02cu, val_22);
}
BOTW_EXPORT(0x0221c254, &action_ForkSeparateThreeASPart_leave__0221c254);

void action_ForkSeqNoWeaponAttack_loadParams__0221c7bc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    botw::abi::call<void>(0x021f5edcu, self);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x100589c4u);
    botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x28),
                          detail::addOffset(stack_buf.ptr(), 0xc));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x100589d0u);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0xc));
    detail::writeField<u32>(stack_buf.ptr(), 0x54,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x60)));
    detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x10263950u);
    detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x40u);
    f32 fres_4 = botw::abi::call<f32>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x54));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x54);
    u8 gflag_6 = detail::readGlobal<u8>(0x10263a00u);
    detail::writeField<u8>(detail::globalPtr(val_5), 0x0,
                           static_cast<u8>(static_cast<u32>(gflag_6)));
    detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x1005898cu);
    (void)0x10260000u;
    u32 lval_8 = 0x2u;
    u32 lval_9 = 0x0u;
    u32 lval_10 = 0x0u;
    f32 flval_11 = fres_4;
    (void)flval_11;
    while (true) {
        u32 res_13 = botw::abi::call<u32>(0x030afd4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                                          detail::addOffset(stack_buf.ptr(), 0x54));
        u32 res_14 = botw::abi::call<u32>(0x030afc14u, res_13, 0x100589e0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, lval_10);
        u32 res_15 =
            botw::abi::call<u32>(0x030af5b4u, res_14, detail::addOffset(stack_buf.ptr(), 0x14));
        if (!(res_15 == 0x0u)) {
            u8 flag_16 = detail::readField<u8>(detail::addOffset(stack_buf.ptr(), 0x14), 0x0);
            u32 val_17 = detail::readField<u32>(detail::globalPtr(res_14), 0x4);
            u32 mval_18 = 0u;
            if (static_cast<u32>(flag_16) == 0x0u) {
                mval_18 = 0x0u;
            } else {
                mval_18 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14));
            }
            botw::abi::call<void>(0x030b06f8u, detail::addOffset(stack_buf.ptr(), 0x8), mval_18,
                                  val_17);
        }
        botw::abi::call<void>(0x030af868u, res_14);
        botw::abi::call<void>(0x030af204u, detail::addOffset(stack_buf.ptr(), 0x48));
        if (lval_10 >= 0x2u) {
            f32 fres_22 = botw::abi::call<f32>(0x030e9aa8u, self, detail::addOffset(self, 0x30),
                                               detail::addOffset(stack_buf.ptr(), 0x54));
            if ((lval_8 - 0x1u) != 0x0u) {
                lval_8 = (lval_8 - 0x1u);
                lval_9 = (lval_9 + 0x8u);
                lval_10 = (lval_10 + 0x1u);
                flval_11 = fres_22;
                continue;
            } else {
                return;
            }
        } else {
            f32 fres_23 = botw::abi::call<f32>(
                0x030e9aa8u, self, (detail::guestAddrOf(detail::addOffset(self, 0x30)) + lval_9),
                detail::addOffset(stack_buf.ptr(), 0x54));
            if ((lval_8 - 0x1u) != 0x0u) {
                lval_8 = (lval_8 - 0x1u);
                lval_9 = (lval_9 + 0x8u);
                lval_10 = (lval_10 + 0x1u);
                flval_11 = fres_23;
                continue;
            } else {
                flval_11 = fres_23;
                break;
            }
        }
    }
}
BOTW_EXPORT(0x0221c7bc, &action_ForkSeqNoWeaponAttack_loadParams__0221c7bc);

void action_ForkSwarmAttack_calc__02224e6c(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x14);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        return;
    } else {
        u8 flag_3 = detail::readField<u8>(self, 0x18);
        if (static_cast<u32>(flag_3) != 0x0u) {
            return;
        } else {
            u32 val_4 = detail::readField<u32>(self, 0x0);
            u32 res_5 = botw::abi::call<u32>(0x02c1998cu, val_4);
            if (static_cast<s32>(res_5) <= static_cast<s32>(0x0u)) {
                return;
            } else {
                u32 mval_6 = 0u;
                if (static_cast<s32>(res_5) > static_cast<s32>(0x0u)) {
                    mval_6 = res_5;
                } else {
                    mval_6 = 0x1u;
                }
                u32 lval_7 = 0x0u;
                u32 lval_8 = mval_6;
                while (true) {
                    u32 val_9 = detail::readField<u32>(self, 0x0);
                    u32 res_10 = botw::abi::call<u32>(0x02c19904u, val_9, lval_7);
                    u32 res_11 = botw::abi::call<u32>(0x03396390u, (res_10 + 0x34u));
                    if (res_11 == 0x0u) {
                        if ((lval_8 - 0x1u) != 0x0u) {
                            lval_7 = (lval_7 + 0x1u);
                            lval_8 = (lval_8 - 0x1u);
                            continue;
                        } else {
                            return;
                        }
                    } else {
                        u32 gval_12 = detail::readGlobal<u32>(0x104879bcu);
                        u32 val_13 = detail::readField<u32>(self, 0x0);
                        if (!(gval_12 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x79bc, 0x1u);
                            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x79c8,
                                                    0x1005a798u);
                        }
                        if (val_13 == 0x0u) {
                            if ((lval_8 - 0x1u) != 0x0u) {
                                lval_7 = (lval_7 + 0x1u);
                                lval_8 = (lval_8 - 0x1u);
                                continue;
                            } else {
                                return;
                            }
                        } else {
                            u32 res_14 = detail::vcallAt<u32>(detail::globalPtr(val_13), 0xe8, 0xc,
                                                              0x104879c8u);
                            if (res_14 == 0x0u) {
                                if ((lval_8 - 0x1u) != 0x0u) {
                                    lval_7 = (lval_7 + 0x1u);
                                    lval_8 = (lval_8 - 0x1u);
                                    continue;
                                } else {
                                    return;
                                }
                            } else {
                                if (val_13 == 0x0u) {
                                    if ((lval_8 - 0x1u) != 0x0u) {
                                        lval_7 = (lval_7 + 0x1u);
                                        lval_8 = (lval_8 - 0x1u);
                                        continue;
                                    } else {
                                        return;
                                    }
                                } else {
                                    botw::abi::call<void>(0x02b60288u, val_13);
                                    detail::writeField<u8>(self, 0x18, static_cast<u8>(0x1u));
                                    return;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02224e6c, &action_ForkSwarmAttack_calc__02224e6c);

bool action_GanonBeastBeamMove_init__0223d880(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    (void)heap;
    u32 res_1 = botw::abi::call<u32>(0x023ba380u, self);
    if (res_1 != 0x0u) {
        if (!(detail::guestAddrOf(detail::addOffset(self, 0x2c)) ==
              detail::guestAddrOf(detail::addOffset(self, 0x1dc)))) {
            u32 lval_2 = detail::guestAddrOf(detail::addOffset(self, 0x2c));
            while (true) {
                u32 val_3 = detail::readField<u32>(self, 0x0);
                detail::writeField<u32>(detail::globalPtr(lval_2), 0x0, (val_3 + 0x3d4u));
                if ((lval_2 + 0x48u) != detail::guestAddrOf(detail::addOffset(self, 0x1dc))) {
                    lval_2 = (lval_2 + 0x48u);
                    continue;
                } else {
                    break;
                }
            }
        }
        return true;
    } else {
        return false;
    }
}
BOTW_EXPORT(0x0223d880, &action_GanonBeastBeamMove_init__0223d880);

void action_GanonThrowMultiIce_calc__02248948(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x022477a8u, self);
    u8 flag_2 = detail::readField<u8>(self, 0xd4);
    if (static_cast<u32>(flag_2) == 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0xcc);
        if ((val_3 - 0x1u) >= 0x7u) {
        } else {
            botw::abi::call<void>(0x022471b0u, self, val_3);
            u32 val_5 = detail::readField<u32>(self, 0xcc);
            detail::writeField<u32>(self, 0xcc, (val_5 + 0x1u));
        }
        u32 val_7 = detail::readField<u32>(self, 0x0);
        u32 res_8 = botw::abi::call<u32>(0x02953498u, val_7);
        if (res_8 == 0x0u) {
        } else {
            u32 val_9 = detail::readField<u32>(self, 0xd0);
            if (static_cast<s32>(val_9) >= static_cast<s32>(0x8u)) {
            } else {
                u32 lval_10 = 0x0u;
                u32 lval_11 = val_9;
                u32 lval_12 = (0x8u - val_9);
                while (true) {
                    botw::abi::call<void>(0x02247570u, self, lval_11);
                    u32 val_16 = detail::readField<u32>(self, 0xd0);
                    u32 val_17 = detail::readField<u32>(self, 0x88);
                    detail::writeField<u32>(self, 0xd0, (val_16 + 0x1u));
                    u32 val_18 = detail::readField<u32>(detail::globalPtr(val_17), 0x0);
                    if (static_cast<s32>((lval_10 + 0x1u)) >= static_cast<s32>(val_18)) {
                        break;
                    } else {
                        if ((lval_12 - 0x1u) != 0x0u) {
                            lval_10 = (lval_10 + 0x1u);
                            lval_11 = (lval_11 + 0x1u);
                            lval_12 = (lval_12 - 0x1u);
                            continue;
                        } else {
                            break;
                        }
                    }
                }
            }
        }
        return;
    } else {
        detail::writeField<u8>(self, 0xd4, static_cast<u8>(0x0u));
        return;
    }
}
BOTW_EXPORT(0x02248948, &action_GanonThrowMultiIce_calc__02248948);

void action_GiantHandClapToTarget_enter__0225d914(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    if (!(detail::guestAddrOf(detail::addOffset(self, 0x3c)) ==
          detail::guestAddrOf(detail::addOffset(self, 0x54)))) {
        u32 lval_1 = detail::guestAddrOf(self);
        (void)detail::guestAddrOf(params);
        u32 lval_3 = detail::guestAddrOf(detail::addOffset(self, 0x3c));
        while (true) {
            u32 val_18 = detail::readField<u32>(self, 0x0);
            u32 res_19 = botw::abi::call<u32>(0x02c1960cu, lval_1);
            detail::vcallAt<void>(detail::globalPtr(res_19), 0x4, 0x1c);
            u32 val_21 = detail::readField<u32>(detail::globalPtr(res_19), 0x0);
            detail::vcallAt<void>(detail::globalPtr(lval_3), 0x4, 0x1c);
            u32 val_23 = detail::readField<u32>(detail::globalPtr(lval_3), 0x0);
            u32 res_24 = botw::abi::call<u32>(0x037a7f44u, val_18, val_21, val_23);
            u32 mval_26 = 0u;
            if (res_24 == 0x0u) {
                mval_26 = res_24;
            } else {
                u32 res_25 = botw::abi::call<u32>(0x03486f4cu, res_24);
                mval_26 = res_25;
            }
            if ((lval_3 + 0x8u) != detail::guestAddrOf(detail::addOffset(self, 0x54))) {
                lval_1 = mval_26;
                lval_3 = (lval_3 + 0x8u);
                continue;
            } else {
                break;
            }
        }
    }
    botw::abi::call<void>(0x02367be8u, self);
}
BOTW_EXPORT(0x0225d914, &action_GiantHandClapToTarget_enter__0225d914);

void action_GiantHandClapToTarget_leave__0225da18(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02950880u, val_1);
    u32 res_3 = botw::abi::call<u32>(0x02367fdcu, self);
    if (detail::guestAddrOf(detail::addOffset(self, 0x3c)) ==
        detail::guestAddrOf(detail::addOffset(self, 0x54))) {
    } else {
        u32 lval_4 = res_3;
        (void)0x10060000u;
        u32 lval_6 = detail::guestAddrOf(detail::addOffset(self, 0x3c));
        while (true) {
            u32 val_8 = detail::readField<u32>(self, 0x0);
            u32 res_9 = botw::abi::call<u32>(0x02c1960cu, lval_4);
            detail::vcallAt<void>(detail::globalPtr(res_9), 0x4, 0x1c);
            u32 val_11 = detail::readField<u32>(detail::globalPtr(res_9), 0x0);
            detail::vcallAt<void>(detail::globalPtr(lval_6), 0x4, 0x1c);
            u32 val_13 = detail::readField<u32>(detail::globalPtr(lval_6), 0x0);
            u32 res_14 = botw::abi::call<u32>(0x037a7f44u, val_8, val_11, val_13);
            u32 mval_16 = 0u;
            if (res_14 == 0x0u) {
                mval_16 = res_14;
            } else {
                u32 res_15 = botw::abi::call<u32>(0x03486f4cu, res_14);
                mval_16 = res_15;
            }
            if ((lval_6 + 0x8u) != detail::guestAddrOf(detail::addOffset(self, 0x54))) {
                lval_4 = mval_16;
                lval_6 = (lval_6 + 0x8u);
                continue;
            } else {
                lval_4 = mval_16;
                break;
            }
        }
    }
}
BOTW_EXPORT(0x0225da18, &action_GiantHandClapToTarget_leave__0225da18);

void action_GolemDieFromRagdoll_loadParams__02262470(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100658acu);
    botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x10),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100658e4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100658c4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x18),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100658fcu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065908u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065918u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065928u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x68),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065940u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x70),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0x18,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x24)));
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10263950u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x40u);
    f32 fres_9 = botw::abi::call<f32>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x18));
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    u8 gflag_11 = detail::readGlobal<u8>(0x10263a00u);
    detail::writeField<u8>(detail::globalPtr(val_10), 0x0,
                           static_cast<u8>(static_cast<u32>(gflag_11)));
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10065818u);
    (void)val_10;
    (void)static_cast<u32>(gflag_11);
    (void)0x10260000u;
    u32 lval_15 = 0x0u;
    u32 lval_16 = 0x4u;
    u32 lval_17 = 0x0u;
    u32 lval_18 = 0x1u;
    f32 flval_19 = fres_9;
    (void)flval_19;
    while (true) {
        u32 res_29 = botw::abi::call<u32>(0x030afd4cu, detail::addOffset(stack_buf.ptr(), 0xa4),
                                          detail::addOffset(stack_buf.ptr(), 0x18));
        u32 res_30 = botw::abi::call<u32>(0x030afc14u, res_29, 0x100658d0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, lval_18);
        u32 res_31 =
            botw::abi::call<u32>(0x030af5b4u, res_30, detail::addOffset(stack_buf.ptr(), 0x64));
        if (!(res_31 == 0x0u)) {
            u8 flag_32 = detail::readField<u8>(detail::addOffset(stack_buf.ptr(), 0x64), 0x0);
            u32 val_33 = detail::readField<u32>(detail::globalPtr(res_30), 0x4);
            u32 mval_34 = 0u;
            if (static_cast<u32>(flag_32) == 0x0u) {
                mval_34 = 0x0u;
            } else {
                mval_34 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x64));
            }
            botw::abi::call<void>(0x030b06f8u, detail::addOffset(stack_buf.ptr(), 0x10), mval_34,
                                  val_33);
        }
        botw::abi::call<void>(0x030af868u, res_30);
        botw::abi::call<void>(0x030af204u, detail::addOffset(stack_buf.ptr(), 0xb8));
        u32 mval_54 = 0u;
        if (lval_15 >= 0x4u) {
            botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x28),
                                  detail::addOffset(stack_buf.ptr(), 0x18));
            u32 res_39 = botw::abi::call<u32>(0x030afd4cu, detail::addOffset(stack_buf.ptr(), 0xc4),
                                              detail::addOffset(stack_buf.ptr(), 0x18));
            u32 res_40 = botw::abi::call<u32>(0x030afc14u, res_39, 0x10065958u);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, lval_18);
            u32 res_41 =
                botw::abi::call<u32>(0x030af5b4u, res_40, detail::addOffset(stack_buf.ptr(), 0x84));
            if (!(res_41 == 0x0u)) {
                u8 flag_42 = detail::readField<u8>(detail::addOffset(stack_buf.ptr(), 0x84), 0x0);
                u32 val_43 = detail::readField<u32>(detail::globalPtr(res_40), 0x4);
                u32 mval_44 = 0u;
                if (static_cast<u32>(flag_42) == 0x0u) {
                    mval_44 = 0x0u;
                } else {
                    mval_44 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x84));
                }
                botw::abi::call<void>(0x030b06f8u, detail::addOffset(stack_buf.ptr(), 0x14),
                                      mval_44, val_43);
            }
            mval_54 = res_40;
        } else {
            botw::abi::call<void>(0x030e9aa8u, self,
                                  (detail::guestAddrOf(detail::addOffset(self, 0x28)) + lval_17),
                                  detail::addOffset(stack_buf.ptr(), 0x18));
            u32 res_47 = botw::abi::call<u32>(0x030afd4cu, detail::addOffset(stack_buf.ptr(), 0xc4),
                                              detail::addOffset(stack_buf.ptr(), 0x18));
            u32 res_48 = botw::abi::call<u32>(0x030afc14u, res_47, 0x10065958u);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, lval_18);
            u32 res_49 =
                botw::abi::call<u32>(0x030af5b4u, res_48, detail::addOffset(stack_buf.ptr(), 0x84));
            if (res_49 != 0x0u) {
                u8 flag_50 = detail::readField<u8>(detail::addOffset(stack_buf.ptr(), 0x84), 0x0);
                u32 val_51 = detail::readField<u32>(detail::globalPtr(res_48), 0x4);
                u32 mval_52 = 0u;
                if (static_cast<u32>(flag_50) == 0x0u) {
                    mval_52 = 0x0u;
                } else {
                    mval_52 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x84));
                }
                botw::abi::call<void>(0x030b06f8u, detail::addOffset(stack_buf.ptr(), 0x14),
                                      mval_52, val_51);
            }
            mval_54 = res_48;
        }
        botw::abi::call<void>(0x030af868u, mval_54);
        botw::abi::call<void>(0x030af204u, detail::addOffset(stack_buf.ptr(), 0xd8));
        if (lval_15 >= 0x4u) {
            f32 fres_57 = botw::abi::call<f32>(0x030e9aa8u, self, detail::addOffset(self, 0x30),
                                               detail::addOffset(stack_buf.ptr(), 0x18));
            if ((lval_16 - 0x1u) != 0x0u) {
                lval_15 = (lval_15 + 0x1u);
                lval_16 = (lval_16 - 0x1u);
                lval_17 = (lval_17 + 0x10u);
                lval_18 = (lval_18 + 0x1u);
                flval_19 = fres_57;
                continue;
            } else {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065968u);
                botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x78),
                                      detail::addOffset(stack_buf.ptr(), 0x8));
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100658b4u);
                botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x80),
                                      detail::addOffset(stack_buf.ptr(), 0x8));
                return;
            }
        } else {
            f32 fres_59 = botw::abi::call<f32>(
                0x030e9aa8u, self,
                ((detail::guestAddrOf(detail::addOffset(self, 0x28)) + lval_17) + 0x8u),
                detail::addOffset(stack_buf.ptr(), 0x18));
            if ((lval_16 - 0x1u) != 0x0u) {
                lval_15 = (lval_15 + 0x1u);
                lval_16 = (lval_16 - 0x1u);
                lval_17 = (lval_17 + 0x10u);
                lval_18 = (lval_18 + 0x1u);
                flval_19 = fres_59;
                continue;
            } else {
                flval_19 = fres_59;
                break;
            }
        }
    }
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065968u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x78),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100658b4u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x80),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02262470, &action_GolemDieFromRagdoll_loadParams__02262470);

void action_GolemRepairParts_loadParams__02263624(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023fea2cu, self);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065b90u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x18),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065bb0u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065bbcu);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x28),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fres_5 = botw::abi::call<f32>(0x02959614u, detail::addOffset(self, 0x30), self, 0x0u);
    u32 mval_26 = 0u;
    u32 mval_27 = 0u;
    if (static_cast<s32>(0x1u) < static_cast<s32>(0x2u)) {
        u32 lval_6 = 0x10263910u;
        u32 lval_7 = detail::guestAddrOf(detail::addOffset(self, 0x30));
        u32 lval_8 = detail::guestAddrOf(self);
        u32 lval_9 = 0x1u;
        u32 lval_10 = detail::guestAddrOf(detail::addOffset(self, 0x50));
        f32 flval_11 = fres_5;
        (void)flval_11;
        while (true) {
            u32 mval_24 = 0u;
            if (lval_9 >= 0x2u) {
                mval_24 = lval_7;
            } else {
                mval_24 = lval_10;
            }
            f32 fres_25 = botw::abi::call<f32>(0x02959614u, mval_24, lval_8, lval_9);
            if (static_cast<s32>((lval_9 + 0x1u)) < static_cast<s32>(0x2u)) {
                lval_9 = (lval_9 + 0x1u);
                lval_10 = (lval_10 + 0x20u);
                flval_11 = fres_25;
                continue;
            } else {
                flval_11 = fres_25;
                break;
            }
        }
        mval_26 = lval_6;
        mval_27 = lval_8;
    } else {
        mval_26 = 0x10263910u;
        mval_27 = detail::guestAddrOf(self);
    }
    detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_26);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10065b98u);
    botw::abi::call<void>(0x030ea284u, mval_27, (mval_27 + 0x70u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02263624, &action_GolemRepairParts_loadParams__02263624);

void action_GuardianAimBeamWithAS_calc__0226d8b8(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xe4);
    if (static_cast<u32>(flag_1) != 0x0u) {
        botw::abi::call<void>(0x0226cff0u, self);
        return;
    } else {
        detail::vcallAt<void>(self, 0xc, 0x104, 0x10067f64u);
        return;
    }
}
BOTW_EXPORT(0x0226d8b8, &action_GuardianAimBeamWithAS_calc__0226d8b8);

void action_PlayerWarpEffectValueSetter_enter__0235ffa0(ksys::act::ai::ActionBase* self,
                                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fmv_3 = 0.0f;
    if (static_cast<f64>(fval_2) > static_cast<f64>(0.0f)) {
        fmv_3 = fval_2;
    } else {
        fmv_3 = 1.0f;
    }
    detail::writeField<f32>(self, 0x18, fmv_3);
    detail::writeField<f32>(self, 0x1c, fmv_3);
    detail::writeField<f32>(self, 0x24, fmv_3);
    detail::writeField<f32>(self, 0x20, -1.0f);
    botw::abi::call<void>(0x0235fec8u, self);
}
BOTW_EXPORT(0x0235ffa0, &action_PlayerWarpEffectValueSetter_enter__0235ffa0);

void action_PriestBossFastWarpMove_enter__0236452c(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    botw::abi::call<void>(0x023630dcu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (res_3 != 0x0u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x4u);
        botw::abi::call<void>(0x0344ba94u, res_3, detail::addOffset(stack_buf.ptr(), 0x38));
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xdu);
        botw::abi::call<void>(0x0344ba94u, res_3, detail::addOffset(stack_buf.ptr(), 0x3c));
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x0u);
        botw::abi::call<void>(0x0344ba94u, res_3, detail::addOffset(stack_buf.ptr(), 0x40));
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x2u);
        botw::abi::call<void>(0x0344ba94u, res_3, detail::addOffset(stack_buf.ptr(), 0x44));
        botw::abi::call<void>(0x03448a68u, res_3, 0x0u);
        botw::abi::call<void>(0x0344e9e0u, res_3, 0x0u);
        u32 val_10 = detail::readField<u32>(self, 0x0);
        u32 lval_11 = (val_10 + 0x1f4u);
        u32 lval_12 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x50));
        while (true) {
            u32 val_13 = detail::readField<u32>(detail::globalPtr(lval_11), 0x4);
            detail::writeField<u32>(detail::globalPtr(lval_12), 0x4, val_13);
            u32 val_14 = detail::readField<u32>(detail::globalPtr(lval_11), 0x8);
            detail::writeField<u32>(detail::globalPtr(lval_12), 0x8, val_14);
            u32 val_15 = detail::readField<u32>(detail::globalPtr(lval_11), 0xc);
            detail::writeField<u32>(detail::globalPtr(lval_12), 0xc, val_15);
            u32 val_16 = detail::readGuest<u32>((lval_11 + 0x10u));
            detail::writeGuest<u32>((lval_12 + 0x10u), val_16);
            if (static_cast<s32>(res_3) >= static_cast<s32>(0x0u)) {
                lval_11 = (lval_11 + 0x10u);
                lval_12 = (lval_12 + 0x10u);
                continue;
            } else {
                break;
            }
        }
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_17);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_18);
        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_19);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_20);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_23);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                             static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x28,
                static_cast<f32>(
                    fval_24 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                         static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x20,
                static_cast<f32>(
                    fval_25 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                         static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x24,
                static_cast<f32>(
                    fval_26 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                         static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21)))))))) *
                            0.5f))));
        }
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x70);
        u32 gval_29 = detail::readGlobal<u32>(0x10549de8u);
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x80);
        u32 gval_31 = detail::readGlobal<u32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, gval_31);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, gval_29);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_30);
        u32 gval_32 = detail::readGlobal<u32>(0x10549decu);
        u32 val_33 = detail::readField<u32>(self, 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, gval_32);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_27);
        u32 val_34 = detail::readField<u32>(detail::globalPtr(val_33), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_34);
        u32 val_35 = detail::readField<u32>(detail::globalPtr(val_33), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_35);
        u32 val_36 = detail::readField<u32>(detail::globalPtr(val_33), 0x8);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_36);
        f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_39 - fval_30));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_40 - fval_37));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_41 - fval_38));
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                 static_cast<f64>(static_cast<f32>(fval_42 * fval_42)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_45 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_42 * fval_42))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_42 * fval_42))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                    static_cast<f64>(static_cast<f32>(fval_42 * fval_42)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_42 * fval_42))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_46 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_42 * fval_42))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_42 * fval_42))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                    static_cast<f64>(static_cast<f32>(fval_42 * fval_42)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_42 * fval_42))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_47 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_42 * fval_42))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_42 * fval_42))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                    static_cast<f64>(static_cast<f32>(fval_42 * fval_42)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_42 * fval_42))))))))))) *
                            0.5f))));
        }
        detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
        u32 val_48 = detail::readField<u32>(self, 0x20);
        botw::abi::call<void>(0x037946f0u, self, val_48, 0x0u, 0x0u, 0x0u, -1.0f);
        u32 val_50 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x180), val_50);
        u32 val_52 = detail::readField<u32>(self, 0x28);
        u32 val_53 = detail::readField<u32>(self, 0x0);
        f32 fval_54 = detail::readField<f32>(detail::globalPtr(val_52), 0x0);
        u32 val_55 = detail::readField<u32>(self, 0x14);
        detail::writeField<f32>(self, 0x14c, fval_54);
        detail::writeField<f32>(self, 0x150, fval_54);
        detail::writeField<f32>(self, 0x154, 1.0f);
        f32 fval_56 = detail::readField<f32>(detail::globalPtr(val_55), 0x0);
        detail::writeField<f32>(self, 0x160, -1.0f);
        u32 val_57 = detail::readField<u32>(self, 0x18);
        detail::writeField<f32>(self, 0x15c, fval_56);
        detail::writeField<f32>(self, 0x158, fval_56);
        f32 fval_58 = detail::readField<f32>(detail::globalPtr(val_57), 0x0);
        detail::writeField<f32>(self, 0x16c, -1.0f);
        detail::writeField<f32>(self, 0x164, fval_58);
        detail::writeField<u8>(self, 0x170, static_cast<u8>(0x0u));
        detail::writeField<f32>(self, 0x168, fval_58);
        botw::abi::call<void>(0x02c1a484u, val_53);
        u32 val_59 = detail::readField<u32>(self, 0x28);
        u32 val_60 = detail::readField<u32>(self, 0x14);
        f32 fval_61 = detail::readField<f32>(detail::globalPtr(val_59), 0x0);
        f32 fval_62 = detail::readField<f32>(detail::globalPtr(val_60), 0x0);
        if (!(!(static_cast<f64>(fval_61) < static_cast<f64>(fval_62)))) {
            u32 val_63 = detail::readField<u32>(self, 0x2c);
            u8 flag_64 = detail::readField<u8>(detail::globalPtr(val_63), 0x0);
            u32 mval_65 = 0u;
            if (static_cast<u32>(flag_64) == 0x0u) {
                mval_65 = 0x5u;
            } else {
                mval_65 = 0x0u;
            }
            botw::abi::call<void>(0x023642f0u, self, mval_65,
                                  detail::addOffset(stack_buf.ptr(), 0x14),
                                  detail::addOffset(stack_buf.ptr(), 0x14), 0.0f);
        }
        f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_67 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(self, 0x17c, fval_67);
        detail::writeField<f32>(self, 0x178, fval_68);
        detail::writeField<u32>(self, 0x148, 0x2u);
        detail::writeField<f32>(self, 0x174, fval_66);
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x0236452c, &action_PriestBossFastWarpMove_enter__0236452c);

void action_PriestBossFastWarpMove_calc__023648e4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xe0u>> stack_buf{};
    f32 fres_1 = botw::abi::call<f32>(0x023630e0u, self);
    if (detail::guestAddrOf(detail::addOffset(self, 0x40)) ==
        detail::guestAddrOf(detail::addOffset(self, 0x148))) {
    } else {
        u32 lval_2 = detail::guestAddrOf(detail::addOffset(self, 0x40));
        f32 flval_3 = fres_1;
        while (true) {
            u8 flag_18 = detail::readField<u8>(detail::globalPtr(lval_2), 0x10);
            f32 fmv_21 = 0.0f;
            if (static_cast<u32>(flag_18) == 0x0u) {
                fmv_21 = flval_3;
            } else {
                u32 val_19 = detail::readField<u32>(self, 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x800004du);
                f32 fres_20 = botw::abi::call<f32>(0x03799f3cu, val_19);
                detail::writeField<u8>(detail::globalPtr(lval_2), 0x10, static_cast<u8>(0x0u));
                fmv_21 = fres_20;
            }
            if ((lval_2 + 0x2cu) != detail::guestAddrOf(detail::addOffset(self, 0x148))) {
                lval_2 = (lval_2 + 0x2cu);
                flval_3 = fmv_21;
                continue;
            } else {
                flval_3 = fmv_21;
                break;
            }
        }
    }
    u32 val_23 = detail::readField<u32>(self, 0x0);
    u32 res_24 = botw::abi::call<u32>(0x037966a8u, val_23);
    if (res_24 != 0x0u) {
        u32 val_25 = detail::readField<u32>(self, 0x148);
        if (static_cast<s32>(val_25) <= static_cast<s32>(0x0u)) {
            u32 val_26 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x180), val_26);
            u32 val_28 = detail::readField<u32>(self, 0x0);
            u32 lval_29 = (val_28 + 0x1f4u);
            u32 lval_30 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x68));
            while (true) {
                u32 val_32 = detail::readField<u32>(detail::globalPtr(lval_29), 0x4);
                detail::writeField<u32>(detail::globalPtr(lval_30), 0x4, val_32);
                u32 val_33 = detail::readField<u32>(detail::globalPtr(lval_29), 0x8);
                detail::writeField<u32>(detail::globalPtr(lval_30), 0x8, val_33);
                u32 val_34 = detail::readField<u32>(detail::globalPtr(lval_29), 0xc);
                detail::writeField<u32>(detail::globalPtr(lval_30), 0xc, val_34);
                u32 val_35 = detail::readGuest<u32>((lval_29 + 0x10u));
                detail::writeGuest<u32>((lval_30 + 0x10u), val_35);
                if (static_cast<s32>(val_25) >= static_cast<s32>(0x0u)) {
                    lval_29 = (lval_29 + 0x10u);
                    lval_30 = (lval_30 + 0x10u);
                    continue;
                } else {
                    break;
                }
            }
            f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x78);
            f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x98);
            u32 gval_38 = detail::readGlobal<u32>(0x10549de8u);
            detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_37);
            u32 gval_39 = detail::readGlobal<u32>(0x10549decu);
            f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x88);
            detail::writeField<u32>(stack_buf.ptr(), 0x64, gval_39);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_40);
            detail::writeField<u32>(stack_buf.ptr(), 0x60, gval_38);
            u32 gval_41 = detail::readGlobal<u32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_36);
            detail::writeField<u32>(stack_buf.ptr(), 0x68, gval_41);
            u32 res_42 = botw::abi::call<u32>(0x0294e940u, val_28);
            u32 val_43 = detail::readField<u32>(detail::globalPtr(res_42), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_43);
            u32 val_44 = detail::readField<u32>(detail::globalPtr(res_42), 0x4);
            u32 val_45 = detail::readField<u32>(self, 0x34);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_44);
            u32 val_46 = detail::readField<u32>(detail::globalPtr(res_42), 0x8);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_46);
            f32 fval_47 = detail::readField<f32>(detail::globalPtr(val_45), 0x0);
            f32 fval_48 = detail::readField<f32>(detail::globalPtr(val_45), 0x4);
            f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_49 - fval_47));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_50 - fval_48));
            f32 fval_51 = detail::readField<f32>(detail::globalPtr(val_45), 0x8);
            f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_52 - fval_51));
            botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0xc));
            f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                   static_cast<f64>(static_cast<f32>(fval_53 * fval_53)))))))) >
                  static_cast<f64>(0.0f))) {
            } else {
                f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x14,
                    static_cast<f32>(
                        fval_56 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_54),
                                                          static_cast<f64>(fval_54),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_53 * fval_53))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_54),
                                                          static_cast<f64>(fval_54),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_53 * fval_53))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                        static_cast<f64>(static_cast<f32>(fval_53 * fval_53)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_53 * fval_53))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(
                        fval_57 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_54),
                                                          static_cast<f64>(fval_54),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_53 * fval_53))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_54),
                                                          static_cast<f64>(fval_54),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_53 * fval_53))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                        static_cast<f64>(static_cast<f32>(fval_53 * fval_53)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_53 * fval_53))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_58 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_54),
                                                          static_cast<f64>(fval_54),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_53 * fval_53))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_54),
                                                          static_cast<f64>(fval_54),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_53 * fval_53))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                        static_cast<f64>(static_cast<f32>(fval_53 * fval_53)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_53 * fval_53))))))))))) *
                                0.5f))));
            }
            botw::abi::call<void>(0x02b7fe28u, detail::addOffset(self, 0x180),
                                  detail::addOffset(stack_buf.ptr(), 0xc),
                                  detail::addOffset(stack_buf.ptr(), 0x60), 0x1u, 0.660000026f,
                                  0.360000014f, 0.00100000005f);
            u32 val_61 = detail::readField<u32>(self, 0x34);
            u32 val_62 = detail::readField<u32>(detail::globalPtr(val_61), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_62);
            u32 val_63 = detail::readField<u32>(detail::globalPtr(val_61), 0x4);
            f32 fval_64 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            f32 fval_65 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_63);
            f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_67 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            u32 val_68 = detail::readField<u32>(detail::globalPtr(val_61), 0x8);
            f32 fval_69 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_66 - fval_64));
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_67 - fval_65));
            f32 fval_70 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, val_68);
            f32 fval_71 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fval_72 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_71 - fval_69));
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(static_cast<f32>(fval_71 - fval_69)),
                               static_cast<f64>(static_cast<f32>(fval_71 - fval_69)),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_72), static_cast<f64>(fval_72),
                                   static_cast<f64>(static_cast<f32>(fval_70 * fval_70)))))))) >
                  static_cast<f64>(0.0f))) {
            } else {
                f32 fval_73 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x20,
                    static_cast<f32>(
                        fval_73 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_71 - fval_69)),
                                             static_cast<f64>(static_cast<f32>(fval_71 - fval_69)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_72),
                                                          static_cast<f64>(fval_72),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_70 * fval_70))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_71 - fval_69)),
                                             static_cast<f64>(static_cast<f32>(fval_71 - fval_69)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_72),
                                                          static_cast<f64>(fval_72),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_70 * fval_70))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(static_cast<f32>(fval_71 - fval_69)),
                                    static_cast<f64>(static_cast<f32>(fval_71 - fval_69)),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_72), static_cast<f64>(fval_72),
                                        static_cast<f64>(static_cast<f32>(fval_70 * fval_70)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_71 - fval_69)),
                                         static_cast<f64>(static_cast<f32>(fval_71 - fval_69)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_72), static_cast<f64>(fval_72),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_70 * fval_70))))))))))) *
                                0.5f))));
            }
            botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x14c));
            u32 val_76 = detail::readField<u32>(self, 0x1c);
            f32 fval_77 = detail::readField<f32>(self, 0x14c);
            f32 fval_78 = detail::readField<f32>(detail::globalPtr(val_76), 0x0);
            f32 fmv_116 = 0.0f;
            if (static_cast<f64>(fval_77) < static_cast<f64>(fval_78)) {
                u32 val_79 = detail::readField<u32>(self, 0x34);
                f32 fval_80 = detail::readField<f32>(self, 0x180);
                f32 fval_81 = detail::readField<f32>(self, 0x184);
                f32 fval_82 = detail::readField<f32>(detail::globalPtr(val_79), 0x0);
                f32 fval_83 = detail::readField<f32>(detail::globalPtr(val_79), 0x8);
                f32 fval_84 = detail::readField<f32>(detail::globalPtr(val_79), 0x4);
                detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_80);
                detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_81);
                f32 fval_85 = detail::readField<f32>(self, 0x188);
                detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_85);
                detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_82);
                f32 fval_86 = detail::readField<f32>(self, 0x18c);
                f32 fval_87 = detail::readField<f32>(self, 0x190);
                detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_86);
                detail::writeField<f32>(stack_buf.ptr(), 0x44, fval_87);
                f32 fval_88 = detail::readField<f32>(self, 0x194);
                detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_84);
                detail::writeField<f32>(stack_buf.ptr(), 0x48, fval_88);
                f32 fval_89 = detail::readField<f32>(self, 0x198);
                f32 fval_90 = detail::readField<f32>(self, 0x19c);
                detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_89);
                detail::writeField<f32>(stack_buf.ptr(), 0x54, fval_90);
                f32 fval_91 = detail::readField<f32>(self, 0x1a0);
                detail::writeField<f32>(stack_buf.ptr(), 0x5c, fval_83);
                detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_91);
                botw::abi::call<void>(0x0344b07cu, res_24,
                                      detail::addOffset(stack_buf.ptr(), 0x30));
                u32 val_92 = detail::readField<u32>(self, 0x28);
                u32 val_93 = detail::readField<u32>(self, 0x14);
                f32 fval_94 = detail::readField<f32>(detail::globalPtr(val_92), 0x0);
                f32 fval_95 = detail::readField<f32>(detail::globalPtr(val_93), 0x0);
                f32 fmv_103 = 0.0f;
                if (!(static_cast<f64>(fval_94) < static_cast<f64>(fval_95))) {
                    fmv_103 = fval_94;
                } else {
                    u8 flag_96 = detail::readField<u8>(self, 0x170);
                    f32 fmv_102 = 0.0f;
                    if ((((static_cast<u32>(flag_96) >> 2u) & 0x1u) ^ 0x1u) == 0x0u) {
                        fmv_102 = fval_94;
                    } else {
                        f32 fval_97 = detail::readField<f32>(self, 0x14c);
                        f32 fmv_101 = 0.0f;
                        if (static_cast<f64>(fval_97) <
                            static_cast<f64>(static_cast<f32>(fval_95 - 5.0f))) {
                            fmv_101 = fval_94;
                        } else {
                            u32 val_98 = detail::readField<u32>(self, 0x38);
                            botw::abi::call<void>(0x023642f0u, self, 0x2u,
                                                  detail::addOffset(self, 0x174), val_98,
                                                  static_cast<f32>(fval_95 - fval_97));
                            u32 val_99 = detail::readField<u32>(self, 0x28);
                            f32 fval_100 = detail::readField<f32>(detail::globalPtr(val_99), 0x0);
                            fmv_101 = fval_100;
                        }
                        fmv_102 = fmv_101;
                    }
                    fmv_103 = fmv_102;
                }
                fmv_116 = fmv_103;
            } else {
                detail::setFinished(self);
                u32 val_104 = detail::readField<u32>(self, 0x28);
                u32 val_105 = detail::readField<u32>(self, 0x14);
                f32 fval_106 = detail::readField<f32>(detail::globalPtr(val_104), 0x0);
                f32 fval_107 = detail::readField<f32>(detail::globalPtr(val_105), 0x0);
                f32 fmv_115 = 0.0f;
                if (!(static_cast<f64>(fval_106) < static_cast<f64>(fval_107))) {
                    fmv_115 = fval_106;
                } else {
                    u8 flag_108 = detail::readField<u8>(self, 0x170);
                    f32 fmv_114 = 0.0f;
                    if ((((static_cast<u32>(flag_108) >> 2u) & 0x1u) ^ 0x1u) == 0x0u) {
                        fmv_114 = fval_106;
                    } else {
                        f32 fval_109 = detail::readField<f32>(self, 0x14c);
                        f32 fmv_113 = 0.0f;
                        if (static_cast<f64>(fval_109) <
                            static_cast<f64>(static_cast<f32>(fval_107 - 5.0f))) {
                            fmv_113 = fval_106;
                        } else {
                            u32 val_110 = detail::readField<u32>(self, 0x38);
                            botw::abi::call<void>(0x023642f0u, self, 0x2u,
                                                  detail::addOffset(self, 0x174), val_110,
                                                  static_cast<f32>(fval_107 - fval_109));
                            u32 val_111 = detail::readField<u32>(self, 0x28);
                            f32 fval_112 = detail::readField<f32>(detail::globalPtr(val_111), 0x0);
                            fmv_113 = fval_112;
                        }
                        fmv_114 = fmv_113;
                    }
                    fmv_115 = fmv_114;
                }
                fmv_116 = fmv_115;
            }
            u32 val_117 = detail::readField<u32>(self, 0x18);
            f32 fval_118 = detail::readField<f32>(detail::globalPtr(val_117), 0x0);
            f32 fmv_127 = 0.0f;
            if (!(static_cast<f64>(fmv_116) < static_cast<f64>(fval_118))) {
                fmv_127 = fmv_116;
            } else {
                u8 flag_119 = detail::readField<u8>(self, 0x170);
                f32 fmv_126 = 0.0f;
                if ((((static_cast<u32>(flag_119) >> 3u) & 0x1u) ^ 0x1u) == 0x0u) {
                    fmv_126 = fmv_116;
                } else {
                    f32 fval_120 = detail::readField<f32>(self, 0x14c);
                    f32 fmv_125 = 0.0f;
                    if (static_cast<f64>(fval_120) <
                        static_cast<f64>(static_cast<f32>(fval_118 - 5.0f))) {
                        fmv_125 = fmv_116;
                    } else {
                        u32 val_121 = detail::readField<u32>(self, 0x38);
                        u32 val_122 = detail::readField<u32>(self, 0x3c);
                        botw::abi::call<void>(0x023642f0u, self, 0x3u, val_121, val_122,
                                              static_cast<f32>(fval_118 - fmv_116));
                        u32 val_123 = detail::readField<u32>(self, 0x28);
                        f32 fval_124 = detail::readField<f32>(detail::globalPtr(val_123), 0x0);
                        fmv_125 = fval_124;
                    }
                    fmv_126 = fmv_125;
                }
                fmv_127 = fmv_126;
            }
            u32 val_128 = detail::readField<u32>(self, 0x1c);
            f32 fval_129 = detail::readField<f32>(detail::globalPtr(val_128), 0x0);
            if (!(!(static_cast<f64>(fmv_127) < static_cast<f64>(fval_129)))) {
                u8 flag_130 = detail::readField<u8>(self, 0x170);
                if (!((((static_cast<u32>(flag_130) >> 4u) & 0x1u) ^ 0x1u) == 0x0u)) {
                    f32 fval_131 = detail::readField<f32>(self, 0x14c);
                    if (!(static_cast<f64>(fval_131) <
                          static_cast<f64>(static_cast<f32>(fval_129 - 5.0f)))) {
                        u32 val_132 = detail::readField<u32>(self, 0x3c);
                        u32 val_133 = detail::readField<u32>(self, 0x34);
                        botw::abi::call<void>(0x023642f0u, self, 0x4u, val_132, val_133,
                                              static_cast<f32>(fval_129 - fmv_127));
                    }
                }
            }
            return;
        } else {
            detail::writeField<u32>(self, 0x148, (val_25 - 0x1u));
            if ((val_25 - 0x1u) != 0x0u) {
                return;
            } else {
                u32 val_134 = detail::readField<u32>(self, 0x0);
                u32 val_135 = detail::readField<u32>(detail::globalPtr(val_134), 0x364);
                detail::writeField<u32>(detail::globalPtr(val_134), 0x364, (val_135 | 0x20u));
                u32 val_136 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x02c1a5fcu, val_136);
                return;
            }
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x023648e4, &action_PriestBossFastWarpMove_calc__023648e4);

void action_RodMagicPhysBallDivision_enter__02390254(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(self, 0x160, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    detail::writeField<f32>(self, 0x164, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(self, 0x168, fval_4);
    botw::abi::call<void>(0x0238dfd4u, self);
}
BOTW_EXPORT(0x02390254, &action_RodMagicPhysBallDivision_enter__02390254);

void action_SimpleLineBeam_calc__023ba4b4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (res_1 != 0x0u) {
        return;
    } else {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (res_2 != 0x0u) {
            return;
        } else {
            f32 fval_3 = detail::readField<f32>(self, 0x20);
            if (!(!(static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f)))) {
                botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x20));
                f32 fval_5 = detail::readField<f32>(self, 0x20);
                if (static_cast<f64>(fval_5) > static_cast<f64>(1.1920929e-07f)) {
                } else {
                    u32 val_6 = detail::readField<u32>(self, 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1009fa84u);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    botw::abi::call<void>(0x02c1a338u, val_6,
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                }
            }
            u32 val_9 = detail::readField<u32>(self, 0x0);
            u32 res_10 = botw::abi::call<u32>(0x02c19940u, val_9);
            if (res_10 == 0x0u) {
                return;
            } else {
                u32 val_11 = detail::readField<u32>(self, 0x0);
                u32 res_12 = botw::abi::call<u32>(0x02c1998cu, val_11);
                if (static_cast<s32>(res_12) <= static_cast<s32>(0x0u)) {
                    return;
                } else {
                    u32 lval_13 = 0x0u;
                    u32 lval_14 = res_12;
                    while (true) {
                        u32 val_15 = detail::readField<u32>(self, 0x0);
                        u32 res_16 = botw::abi::call<u32>(0x02c19904u, val_15, lval_13);
                        if (res_16 == 0x0u) {
                            if ((lval_14 - 0x1u) != 0x0u) {
                                lval_13 = (lval_13 + 0x1u);
                                lval_14 = (lval_14 - 0x1u);
                                continue;
                            } else {
                                return;
                            }
                        } else {
                            u32 res_17 = botw::abi::call<u32>(0x03396390u, (res_16 + 0x34u));
                            if (res_17 == 0x0u) {
                                if ((lval_14 - 0x1u) != 0x0u) {
                                    lval_13 = (lval_13 + 0x1u);
                                    lval_14 = (lval_14 - 0x1u);
                                    continue;
                                } else {
                                    return;
                                }
                            } else {
                                detail::writeField<f32>(self, 0x24, 10.0f);
                                detail::writeField<f32>(self, 0x20, 10.0f);
                                detail::writeField<f32>(self, 0x28, -1.0f);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x023ba4b4, &action_SimpleLineBeam_calc__023ba4b4);

void action_SiteBossLswordThrowFireBall_enter__023cb430(ksys::act::ai::ActionBase* self,
                                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::vcallWithThis<void>(self, 0x20, 0x1c, detail::addOffset(self, 0x1c));
    u32 val_1 = detail::readField<u32>(self, 0x1c);
    f32 fres_2 = botw::abi::call<f32>(0x037946f0u, self, val_1, 0x1u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x24);
    u8 gflag_4 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
    if (!(static_cast<u32>(flag_5) == static_cast<u32>(gflag_4))) {
        (void)val_3;
        (void)static_cast<u32>(flag_5);
        u32 lval_8 = 0x14u;
        u32 lval_9 = 0x0u;
        (void)fres_2;
        while (true) {
            u32 res_23 = botw::abi::call<u32>(0x023cb02cu, self, lval_9);
            if (!(res_23 == 0x0u)) {
                u32 res_24 = botw::abi::call<u32>(0x0378da88u, res_23);
                if (!(res_24 == 0x0u)) {
                    botw::abi::call<void>(0x023cb244u, self, res_23, lval_9);
                }
            }
            if ((lval_8 - 0x1u) != 0x0u) {
                lval_8 = (lval_8 - 0x1u);
                lval_9 = (lval_9 + 0x1u);
                continue;
            } else {
                break;
            }
        }
        u32 res_26 = botw::abi::call<u32>(0x023caf60u, self);
        if (!(res_26 == 0x0u)) {
            u32 res_27 = botw::abi::call<u32>(0x0378da88u, res_26);
            if (!(res_27 == 0x0u)) {
                botw::abi::call<void>(0x023cb244u, self, res_26, 0x0u);
            }
        }
    }
    u8 flag_28 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0x40, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_28) & 0xfffffffbu)));
}
BOTW_EXPORT(0x023cb430, &action_SiteBossLswordThrowFireBall_enter__023cb430);

void action_SiteBossLswordThrowFireBall_leave__023cbe88(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x40);
    if (static_cast<u32>(flag_1) != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10487aa4u);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a2654u);
        }
        if (val_3 == 0x0u) {
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x10487aa0u);
            if (res_4 == 0x0u) {
            } else {
                u32 mval_11 = 0u;
                (void)mval_11;
                if (val_3 == 0x0u) {
                    mval_11 = res_4;
                } else {
                    u32 mval_10 = 0u;
                    if ((val_3 + 0xf04u) == 0x0u) {
                        mval_10 = res_4;
                    } else {
                        u32 lval_5 = 0x14u;
                        u32 lval_6 = 0x0u;
                        u32 eval_7 = 0u;
                        while (true) {
                            botw::abi::call<void>(0x02a1f424u, (val_3 + 0xf04u), lval_6);
                            if ((lval_5 - 0x1u) != 0x0u) {
                                lval_5 = (lval_5 - 0x1u);
                                lval_6 = (lval_6 + 0x1u);
                                continue;
                            } else {
                                break;
                            }
                        }
                        mval_10 = eval_7;
                    }
                    mval_11 = mval_10;
                }
            }
        }
    }
}
BOTW_EXPORT(0x023cbe88, &action_SiteBossLswordThrowFireBall_leave__023cbe88);

void action_SiteBossShootIceSplinter_leave__023d3678(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x32);
    if (static_cast<u32>(flag_1) != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10487aa4u);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a36e0u);
        }
        if (val_3 == 0x0u) {
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x10487aa0u);
            if (res_4 == 0x0u) {
            } else {
                u32 mval_15 = 0u;
                (void)mval_15;
                if (val_3 == 0x0u) {
                    mval_15 = res_4;
                } else {
                    u32 mval_14 = 0u;
                    if ((val_3 + 0xf04u) == 0x0u) {
                        mval_14 = res_4;
                    } else {
                        u32 val_5 = detail::readField<u32>(self, 0x10);
                        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
                        u32 mval_13 = 0u;
                        if (val_6 >= 0x9u) {
                            mval_13 = res_4;
                        } else {
                            (void)val_5;
                            u32 lval_8 = (0x9u - val_6);
                            u32 lval_9 = val_6;
                            u32 eval_10 = 0u;
                            while (true) {
                                botw::abi::call<void>(0x02a1f2c8u, (val_3 + 0xf04u), lval_9);
                                if ((lval_8 - 0x1u) != 0x0u) {
                                    lval_8 = (lval_8 - 0x1u);
                                    lval_9 = (lval_9 + 0x1u);
                                    continue;
                                } else {
                                    break;
                                }
                            }
                            mval_13 = eval_10;
                        }
                        mval_14 = mval_13;
                    }
                    mval_15 = mval_14;
                }
            }
        }
    }
}
BOTW_EXPORT(0x023d3678, &action_SiteBossShootIceSplinter_leave__023d3678);

void action_SiteBossSwordShieldRepair_calc__023e2984(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x24);
    if (static_cast<u32>(flag_1) == 0x0u) {
        botw::abi::call<void>(0x0234498cu, self);
        return;
    } else {
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x023e2984, &action_SiteBossSwordShieldRepair_calc__023e2984);

void action_StalEnemyDie_leave__023f3530(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x100a84e8u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                botw::abi::call<void>(0x02af4174u, val_2);
            }
        }
    }
    botw::abi::call<void>(0x0339bd58u, val_2);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_6 == 0x0u)) {
        botw::abi::call<void>(0x0344bafcu, res_6);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        botw::abi::call<void>(0x0344a898u, res_6, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0344e9e0u, res_6, 0x1u);
        botw::abi::call<void>(0x0344bafcu, res_6);
    }
    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_2), 0x3a0);
    if (!(val_11 == 0x0u)) {
        u8 flag_12 = detail::readField<u8>(detail::globalPtr(val_11), 0x9a);
        botw::abi::call<void>(
            0x034c3c64u, val_11,
            static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_12)))));
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_11), 0x58);
        if (!(val_14 == 0x0u)) {
            u32 res_15 = botw::abi::call<u32>(0x0381264cu, val_14);
            if (!(static_cast<s32>(res_15) <= static_cast<s32>(0x0u))) {
                u32 lval_16 = res_15;
                u32 lval_17 = 0x0u;
                while (true) {
                    botw::abi::call<void>(0x0381261cu, val_14, lval_17, 0x1u);
                    if ((lval_16 - 0x1u) != 0x0u) {
                        lval_16 = (lval_16 - 0x1u);
                        lval_17 = (lval_17 + 0x1u);
                        continue;
                    } else {
                        break;
                    }
                }
            }
        }
    }
    botw::abi::call<void>(0x02c1a75cu, val_2);
}
BOTW_EXPORT(0x023f3530, &action_StalEnemyDie_leave__023f3530);

void action_JumpAttack_calc__026dcd78(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0xd4);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xc, 0x2c);
    u32 mval_24 = 0u;
    u32 mval_25 = 0u;
    if (res_2 != 0x0u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1011582cu);
        u32 res_3 =
            botw::abi::call<u32>(0x037b82e8u, self, detail::addOffset(stack_buf.ptr(), 0x20));
        u32 mval_9 = 0u;
        u32 mval_10 = 0u;
        if (res_3 == 0x0u) {
            botw::abi::call<void>(0x026dccd0u, self);
            u32 res_5 = detail::vcallAt<u32>(self, 0xc, 0xd4);
            u32 val_6 = detail::readField<u32>(self, 0x20);
            mval_9 = res_5;
            mval_10 = val_6;
        } else {
            detail::setFinished(self);
            u32 res_7 = detail::vcallAt<u32>(self, 0xc, 0xd4);
            u32 val_8 = detail::readField<u32>(self, 0x20);
            mval_9 = res_7;
            mval_10 = val_8;
        }
        mval_24 = mval_9;
        mval_25 = mval_10;
    } else {
        u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xc, 0x24);
        u32 mval_22 = 0u;
        u32 mval_23 = 0u;
        if (res_11 == 0x0u) {
            u32 res_12 = detail::vcallAt<u32>(self, 0xc, 0xd4);
            u32 val_13 = detail::readField<u32>(self, 0x20);
            mval_22 = res_12;
            mval_23 = val_13;
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1011582cu);
            u32 res_14 =
                botw::abi::call<u32>(0x037b82e8u, self, detail::addOffset(stack_buf.ptr(), 0x20));
            u32 mval_20 = 0u;
            u32 mval_21 = 0u;
            if (res_14 == 0x0u) {
                botw::abi::call<void>(0x026dccd0u, self);
                u32 res_16 = detail::vcallAt<u32>(self, 0xc, 0xd4);
                u32 val_17 = detail::readField<u32>(self, 0x20);
                mval_20 = res_16;
                mval_21 = val_17;
            } else {
                detail::setFinished(self);
                u32 res_18 = detail::vcallAt<u32>(self, 0xc, 0xd4);
                u32 val_19 = detail::readField<u32>(self, 0x20);
                mval_20 = res_18;
                mval_21 = val_19;
            }
            mval_22 = mval_20;
            mval_23 = mval_21;
        }
        mval_24 = mval_22;
        mval_25 = mval_23;
    }
    detail::writeField<u16>(stack_buf.ptr(), 0x10, static_cast<u16>(0x0u));
    detail::writeField<u16>(stack_buf.ptr(), 0x12, static_cast<u16>(0xffffffffu));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10115834u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x26dd110u);
    u32 lval_26 = mval_24;
    while (true) {
        u8 flag_41 = detail::readField<u8>(detail::globalPtr(lval_26), 0xb);
        if (((static_cast<u32>(flag_41) >> 7u) & 0x1u) == 0x0u) {
            botw::abi::call<void>(0x026dd110u, (lval_26 + 0x4u), mval_25,
                                  detail::addOffset(stack_buf.ptr(), 0x8));
            u8 flag_43 = detail::readField<u8>(detail::globalPtr(lval_26), 0xb);
            if (((static_cast<u32>(flag_43) >> 4u) & 0x1u) == 0x0u) {
                return;
            } else {
                u32 res_44 = detail::vcallAt<u32>(detail::globalPtr(lval_26), 0xc, 0xd4);
                if (res_44 != 0x0u) {
                    lval_26 = res_44;
                    continue;
                } else {
                    return;
                }
            }
        } else {
            break;
        }
    }
    u32 res_45 = detail::vcallAt<u32>(detail::globalPtr(lval_26), 0xc, 0xc4);
    if (static_cast<s32>(res_45) <= static_cast<s32>(0x0u)) {
        return;
    } else {
        u32 lval_46 = 0x0u;
        u32 lval_47 = res_45;
        while (true) {
            u32 res_50 = detail::vcallAt<u32>(detail::globalPtr(lval_26), 0xc, 0xf4, lval_46);
            u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_51);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_52);
            botw::abi::call<void>(0x026dd45cu, res_50, mval_25,
                                  detail::addOffset(stack_buf.ptr(), 0x8),
                                  detail::addOffset(stack_buf.ptr(), 0x18));
            if ((lval_47 - 0x1u) != 0x0u) {
                lval_46 = (lval_46 + 0x1u);
                lval_47 = (lval_47 - 0x1u);
                continue;
            } else {
                break;
            }
        }
        return;
    }
}
BOTW_EXPORT(0x026dcd78, &action_JumpAttack_calc__026dcd78);

void action_PlayerBow_calc__02c656d0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
    u32 mval_225 = 0u;
    if (static_cast<f64>(fval_2) > static_cast<f64>(15.0f)) {
        f32 fval_3 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
        u32 mval_98 = 0u;
        if (static_cast<f64>(fval_3) > static_cast<f64>(9.0f)) {
            f32 fval_4 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
            u32 mval_35 = 0u;
            if (static_cast<f64>(fval_4) > static_cast<f64>(3.0f)) {
                mval_35 = (val_1 + 0x12fcu);
            } else {
                f32 fval_5 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
                u32 mval_34 = 0u;
                if (!(static_cast<f64>(fval_5) > static_cast<f64>(0.0f))) {
                    mval_34 = (val_1 + 0x12fcu);
                } else {
                    u32 gval_6 = detail::readGlobal<u32>(0x1046cf88u);
                    u32 res_7 = botw::abi::call<u32>(0x03191b70u, gval_6);
                    f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_7), 0x40);
                    f32 fval_9 = detail::readField<f32>(detail::globalPtr(res_7), 0x44);
                    f32 fval_10 = detail::readField<f32>(detail::globalPtr(res_7), 0x34);
                    f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_7), 0x38);
                    detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                            static_cast<f32>(fval_8 - fval_10));
                    detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                            static_cast<f32>(fval_9 - fval_11));
                    f32 fval_12 = detail::readField<f32>(detail::globalPtr(res_7), 0x48);
                    f32 fval_13 = detail::readField<f32>(detail::globalPtr(res_7), 0x3c);
                    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_14);
                    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_15);
                    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                            static_cast<f32>(fval_12 - fval_13));
                    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_18);
                    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                    if (!(static_cast<f64>(static_cast<f32>(std::fma(
                              static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                              static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                  static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))) >
                          static_cast<f64>(0.0f))) {
                    } else {
                    }
                    u32 lval_21 = (res_7 - 0x4u);
                    u32 lval_22 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x34));
                    while (true) {
                        u32 val_26 = detail::readField<u32>(detail::globalPtr(lval_21), 0x4);
                        detail::writeField<u32>(detail::globalPtr(lval_22), 0x4, val_26);
                        u32 val_27 = detail::readField<u32>(detail::globalPtr(lval_21), 0x8);
                        detail::writeField<u32>(detail::globalPtr(lval_22), 0x8, val_27);
                        u32 val_28 = detail::readField<u32>(detail::globalPtr(lval_21), 0xc);
                        detail::writeField<u32>(detail::globalPtr(lval_22), 0xc, val_28);
                        u32 val_29 = detail::readGuest<u32>((lval_21 + 0x10u));
                        detail::writeGuest<u32>((lval_22 + 0x10u), val_29);
                        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                      static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))) <
                              static_cast<f64>(0.0f))) {
                            lval_21 = (lval_21 + 0x10u);
                            lval_22 = (lval_22 + 0x10u);
                            continue;
                        } else {
                            lval_21 = (lval_21 + 0x10u);
                            lval_22 = (lval_22 + 0x10u);
                            break;
                        }
                    }
                    botw::abi::call<void>(0x02c65dc0u, detail::addOffset(stack_buf.ptr(), 0x38),
                                          detail::addOffset(stack_buf.ptr(), 0x38));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, 1.0f);
                    botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                          detail::addOffset(stack_buf.ptr(), 0x8),
                                          detail::addOffset(stack_buf.ptr(), 0x8), 0x101d0000u);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                    botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                          detail::addOffset(stack_buf.ptr(), 0x14),
                                          detail::addOffset(stack_buf.ptr(), 0x14));
                    u32 val_33 = detail::readField<u32>(self, 0x0);
                    mval_34 = (val_33 + 0x12fcu);
                }
                mval_35 = mval_34;
            }
            mval_98 = mval_35;
        } else {
            f32 fval_36 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
            u32 mval_97 = 0u;
            if (static_cast<f64>(fval_36) > static_cast<f64>(6.0f)) {
                u32 gval_37 = detail::readGlobal<u32>(0x1046cf88u);
                u32 res_38 = botw::abi::call<u32>(0x03191b70u, gval_37);
                f32 fval_39 = detail::readField<f32>(detail::globalPtr(res_38), 0x40);
                f32 fval_40 = detail::readField<f32>(detail::globalPtr(res_38), 0x44);
                f32 fval_41 = detail::readField<f32>(detail::globalPtr(res_38), 0x34);
                f32 fval_42 = detail::readField<f32>(detail::globalPtr(res_38), 0x38);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_39 - fval_41));
                detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_40 - fval_42));
                f32 fval_43 = detail::readField<f32>(detail::globalPtr(res_38), 0x48);
                f32 fval_44 = detail::readField<f32>(detail::globalPtr(res_38), 0x3c);
                u32 val_45 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                detail::writeField<u32>(stack_buf.ptr(), 0x30, val_45);
                f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_46);
                f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_43 - fval_44));
                u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                detail::writeField<u32>(stack_buf.ptr(), 0x34, val_49);
                f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                   static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                       static_cast<f64>(static_cast<f32>(fval_47 * fval_47)))))))) >
                      static_cast<f64>(0.0f))) {
                } else {
                }
                u32 lval_52 = (res_38 - 0x4u);
                u32 lval_53 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x34));
                while (true) {
                    u32 val_57 = detail::readField<u32>(detail::globalPtr(lval_52), 0x4);
                    detail::writeField<u32>(detail::globalPtr(lval_53), 0x4, val_57);
                    u32 val_58 = detail::readField<u32>(detail::globalPtr(lval_52), 0x8);
                    detail::writeField<u32>(detail::globalPtr(lval_53), 0x8, val_58);
                    u32 val_59 = detail::readField<u32>(detail::globalPtr(lval_52), 0xc);
                    detail::writeField<u32>(detail::globalPtr(lval_53), 0xc, val_59);
                    u32 val_60 = detail::readGuest<u32>((lval_52 + 0x10u));
                    detail::writeGuest<u32>((lval_53 + 0x10u), val_60);
                    if (!(static_cast<f64>(static_cast<f32>(std::fma(
                              static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                              static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                  static_cast<f64>(static_cast<f32>(fval_47 * fval_47)))))))) <
                          static_cast<f64>(0.0f))) {
                        lval_52 = (lval_52 + 0x10u);
                        lval_53 = (lval_53 + 0x10u);
                        continue;
                    } else {
                        lval_52 = (lval_52 + 0x10u);
                        lval_53 = (lval_53 + 0x10u);
                        break;
                    }
                }
                botw::abi::call<void>(0x02c65dc0u, detail::addOffset(stack_buf.ptr(), 0x38),
                                      detail::addOffset(stack_buf.ptr(), 0x38));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, 1.0f);
                botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                      detail::addOffset(stack_buf.ptr(), 0x8),
                                      detail::addOffset(stack_buf.ptr(), 0x8), 0x101d0000u);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                      detail::addOffset(stack_buf.ptr(), 0x14),
                                      detail::addOffset(stack_buf.ptr(), 0x14));
                u32 val_64 = detail::readField<u32>(self, 0x0);
                mval_97 = (val_64 + 0x12fcu);
            } else {
                f32 fval_65 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
                u32 mval_96 = 0u;
                if (static_cast<f64>(fval_65) > static_cast<f64>(3.0f)) {
                    mval_96 = (val_1 + 0x12fcu);
                } else {
                    f32 fval_66 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
                    u32 mval_95 = 0u;
                    if (!(static_cast<f64>(fval_66) > static_cast<f64>(0.0f))) {
                        mval_95 = (val_1 + 0x12fcu);
                    } else {
                        u32 gval_67 = detail::readGlobal<u32>(0x1046cf88u);
                        u32 res_68 = botw::abi::call<u32>(0x03191b70u, gval_67);
                        f32 fval_69 = detail::readField<f32>(detail::globalPtr(res_68), 0x40);
                        f32 fval_70 = detail::readField<f32>(detail::globalPtr(res_68), 0x44);
                        f32 fval_71 = detail::readField<f32>(detail::globalPtr(res_68), 0x34);
                        f32 fval_72 = detail::readField<f32>(detail::globalPtr(res_68), 0x38);
                        detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                                static_cast<f32>(fval_69 - fval_71));
                        detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                                static_cast<f32>(fval_70 - fval_72));
                        f32 fval_73 = detail::readField<f32>(detail::globalPtr(res_68), 0x48);
                        f32 fval_74 = detail::readField<f32>(detail::globalPtr(res_68), 0x3c);
                        u32 val_75 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                        u32 val_76 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_75);
                        f32 fval_77 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_76);
                        f32 fval_78 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                        detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                                static_cast<f32>(fval_73 - fval_74));
                        u32 val_79 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_79);
                        f32 fval_80 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_80), static_cast<f64>(fval_80),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                      static_cast<f64>(static_cast<f32>(fval_77 * fval_77)))))))) >
                              static_cast<f64>(0.0f))) {
                        } else {
                        }
                        u32 lval_82 = (res_68 - 0x4u);
                        u32 lval_83 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x34));
                        while (true) {
                            u32 val_87 = detail::readField<u32>(detail::globalPtr(lval_82), 0x4);
                            detail::writeField<u32>(detail::globalPtr(lval_83), 0x4, val_87);
                            u32 val_88 = detail::readField<u32>(detail::globalPtr(lval_82), 0x8);
                            detail::writeField<u32>(detail::globalPtr(lval_83), 0x8, val_88);
                            u32 val_89 = detail::readField<u32>(detail::globalPtr(lval_82), 0xc);
                            detail::writeField<u32>(detail::globalPtr(lval_83), 0xc, val_89);
                            u32 val_90 = detail::readGuest<u32>((lval_82 + 0x10u));
                            detail::writeGuest<u32>((lval_83 + 0x10u), val_90);
                            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_80), static_cast<f64>(fval_80),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                          static_cast<f64>(static_cast<f32>(
                                              fval_77 * fval_77)))))))) < static_cast<f64>(0.0f))) {
                                lval_82 = (lval_82 + 0x10u);
                                lval_83 = (lval_83 + 0x10u);
                                continue;
                            } else {
                                lval_82 = (lval_82 + 0x10u);
                                lval_83 = (lval_83 + 0x10u);
                                break;
                            }
                        }
                        botw::abi::call<void>(0x02c65dc0u, detail::addOffset(stack_buf.ptr(), 0x38),
                                              detail::addOffset(stack_buf.ptr(), 0x38));
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, 1.0f);
                        botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                              detail::addOffset(stack_buf.ptr(), 0x8),
                                              detail::addOffset(stack_buf.ptr(), 0x8), 0x101d0000u);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                        botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                              detail::addOffset(stack_buf.ptr(), 0x14),
                                              detail::addOffset(stack_buf.ptr(), 0x14));
                        u32 val_94 = detail::readField<u32>(self, 0x0);
                        mval_95 = (val_94 + 0x12fcu);
                    }
                    mval_96 = mval_95;
                }
                mval_97 = mval_96;
            }
            mval_98 = mval_97;
        }
        mval_225 = mval_98;
    } else {
        f32 fval_99 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
        u32 mval_224 = 0u;
        if (static_cast<f64>(fval_99) > static_cast<f64>(12.0f)) {
            u32 gval_100 = detail::readGlobal<u32>(0x1046cf88u);
            u32 res_101 = botw::abi::call<u32>(0x03191b70u, gval_100);
            f32 fval_102 = detail::readField<f32>(detail::globalPtr(res_101), 0x40);
            f32 fval_103 = detail::readField<f32>(detail::globalPtr(res_101), 0x44);
            f32 fval_104 = detail::readField<f32>(detail::globalPtr(res_101), 0x34);
            f32 fval_105 = detail::readField<f32>(detail::globalPtr(res_101), 0x38);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_102 - fval_104));
            detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_103 - fval_105));
            f32 fval_106 = detail::readField<f32>(detail::globalPtr(res_101), 0x48);
            f32 fval_107 = detail::readField<f32>(detail::globalPtr(res_101), 0x3c);
            u32 val_108 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            u32 val_109 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_108);
            f32 fval_110 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_109);
            f32 fval_111 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_106 - fval_107));
            u32 val_112 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_112);
            f32 fval_113 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_113), static_cast<f64>(fval_113),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_111), static_cast<f64>(fval_111),
                                   static_cast<f64>(static_cast<f32>(fval_110 * fval_110)))))))) >
                  static_cast<f64>(0.0f))) {
            } else {
            }
            u32 lval_115 = (res_101 - 0x4u);
            u32 lval_116 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x34));
            while (true) {
                u32 val_120 = detail::readField<u32>(detail::globalPtr(lval_115), 0x4);
                detail::writeField<u32>(detail::globalPtr(lval_116), 0x4, val_120);
                u32 val_121 = detail::readField<u32>(detail::globalPtr(lval_115), 0x8);
                detail::writeField<u32>(detail::globalPtr(lval_116), 0x8, val_121);
                u32 val_122 = detail::readField<u32>(detail::globalPtr(lval_115), 0xc);
                detail::writeField<u32>(detail::globalPtr(lval_116), 0xc, val_122);
                u32 val_123 = detail::readGuest<u32>((lval_115 + 0x10u));
                detail::writeGuest<u32>((lval_116 + 0x10u), val_123);
                if (!(static_cast<f64>(static_cast<f32>(std::fma(
                          static_cast<f64>(fval_113), static_cast<f64>(fval_113),
                          static_cast<f64>(static_cast<f32>(std::fma(
                              static_cast<f64>(fval_111), static_cast<f64>(fval_111),
                              static_cast<f64>(static_cast<f32>(fval_110 * fval_110)))))))) <
                      static_cast<f64>(0.0f))) {
                    lval_115 = (lval_115 + 0x10u);
                    lval_116 = (lval_116 + 0x10u);
                    continue;
                } else {
                    lval_115 = (lval_115 + 0x10u);
                    lval_116 = (lval_116 + 0x10u);
                    break;
                }
            }
            botw::abi::call<void>(0x02c65dc0u, detail::addOffset(stack_buf.ptr(), 0x38),
                                  detail::addOffset(stack_buf.ptr(), 0x38));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 1.0f);
            botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                  detail::addOffset(stack_buf.ptr(), 0x8),
                                  detail::addOffset(stack_buf.ptr(), 0x8), 0x101d0000u);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
            botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                  detail::addOffset(stack_buf.ptr(), 0x14),
                                  detail::addOffset(stack_buf.ptr(), 0x14));
            u32 val_127 = detail::readField<u32>(self, 0x0);
            mval_224 = (val_127 + 0x12fcu);
        } else {
            f32 fval_128 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
            u32 mval_223 = 0u;
            if (static_cast<f64>(fval_128) > static_cast<f64>(9.0f)) {
                f32 fval_129 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
                u32 mval_160 = 0u;
                if (static_cast<f64>(fval_129) > static_cast<f64>(3.0f)) {
                    mval_160 = (val_1 + 0x12fcu);
                } else {
                    f32 fval_130 =
                        detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
                    u32 mval_159 = 0u;
                    if (!(static_cast<f64>(fval_130) > static_cast<f64>(0.0f))) {
                        mval_159 = (val_1 + 0x12fcu);
                    } else {
                        u32 gval_131 = detail::readGlobal<u32>(0x1046cf88u);
                        u32 res_132 = botw::abi::call<u32>(0x03191b70u, gval_131);
                        f32 fval_133 = detail::readField<f32>(detail::globalPtr(res_132), 0x40);
                        f32 fval_134 = detail::readField<f32>(detail::globalPtr(res_132), 0x44);
                        f32 fval_135 = detail::readField<f32>(detail::globalPtr(res_132), 0x34);
                        f32 fval_136 = detail::readField<f32>(detail::globalPtr(res_132), 0x38);
                        detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                                static_cast<f32>(fval_133 - fval_135));
                        detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                                static_cast<f32>(fval_134 - fval_136));
                        f32 fval_137 = detail::readField<f32>(detail::globalPtr(res_132), 0x48);
                        f32 fval_138 = detail::readField<f32>(detail::globalPtr(res_132), 0x3c);
                        u32 val_139 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                        u32 val_140 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_139);
                        f32 fval_141 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_140);
                        f32 fval_142 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                        detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                                static_cast<f32>(fval_137 - fval_138));
                        u32 val_143 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_143);
                        f32 fval_144 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_144), static_cast<f64>(fval_144),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_142), static_cast<f64>(fval_142),
                                      static_cast<f64>(static_cast<f32>(
                                          fval_141 * fval_141)))))))) > static_cast<f64>(0.0f))) {
                        } else {
                        }
                        u32 lval_146 = (res_132 - 0x4u);
                        u32 lval_147 =
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x34));
                        while (true) {
                            u32 val_151 = detail::readField<u32>(detail::globalPtr(lval_146), 0x4);
                            detail::writeField<u32>(detail::globalPtr(lval_147), 0x4, val_151);
                            u32 val_152 = detail::readField<u32>(detail::globalPtr(lval_146), 0x8);
                            detail::writeField<u32>(detail::globalPtr(lval_147), 0x8, val_152);
                            u32 val_153 = detail::readField<u32>(detail::globalPtr(lval_146), 0xc);
                            detail::writeField<u32>(detail::globalPtr(lval_147), 0xc, val_153);
                            u32 val_154 = detail::readGuest<u32>((lval_146 + 0x10u));
                            detail::writeGuest<u32>((lval_147 + 0x10u), val_154);
                            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_144), static_cast<f64>(fval_144),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_142), static_cast<f64>(fval_142),
                                          static_cast<f64>(
                                              static_cast<f32>(fval_141 * fval_141)))))))) <
                                  static_cast<f64>(0.0f))) {
                                lval_146 = (lval_146 + 0x10u);
                                lval_147 = (lval_147 + 0x10u);
                                continue;
                            } else {
                                lval_146 = (lval_146 + 0x10u);
                                lval_147 = (lval_147 + 0x10u);
                                break;
                            }
                        }
                        botw::abi::call<void>(0x02c65dc0u, detail::addOffset(stack_buf.ptr(), 0x38),
                                              detail::addOffset(stack_buf.ptr(), 0x38));
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, 1.0f);
                        botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                              detail::addOffset(stack_buf.ptr(), 0x8),
                                              detail::addOffset(stack_buf.ptr(), 0x8), 0x101d0000u);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                        botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                              detail::addOffset(stack_buf.ptr(), 0x14),
                                              detail::addOffset(stack_buf.ptr(), 0x14));
                        u32 val_158 = detail::readField<u32>(self, 0x0);
                        mval_159 = (val_158 + 0x12fcu);
                    }
                    mval_160 = mval_159;
                }
                mval_223 = mval_160;
            } else {
                f32 fval_161 = detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
                u32 mval_222 = 0u;
                if (static_cast<f64>(fval_161) > static_cast<f64>(6.0f)) {
                    u32 gval_162 = detail::readGlobal<u32>(0x1046cf88u);
                    u32 res_163 = botw::abi::call<u32>(0x03191b70u, gval_162);
                    f32 fval_164 = detail::readField<f32>(detail::globalPtr(res_163), 0x40);
                    f32 fval_165 = detail::readField<f32>(detail::globalPtr(res_163), 0x44);
                    f32 fval_166 = detail::readField<f32>(detail::globalPtr(res_163), 0x34);
                    f32 fval_167 = detail::readField<f32>(detail::globalPtr(res_163), 0x38);
                    detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                            static_cast<f32>(fval_164 - fval_166));
                    detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                            static_cast<f32>(fval_165 - fval_167));
                    f32 fval_168 = detail::readField<f32>(detail::globalPtr(res_163), 0x48);
                    f32 fval_169 = detail::readField<f32>(detail::globalPtr(res_163), 0x3c);
                    u32 val_170 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                    u32 val_171 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_170);
                    f32 fval_172 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_171);
                    f32 fval_173 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                            static_cast<f32>(fval_168 - fval_169));
                    u32 val_174 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_174);
                    f32 fval_175 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                    if (!(static_cast<f64>(static_cast<f32>(std::fma(
                              static_cast<f64>(fval_175), static_cast<f64>(fval_175),
                              static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_173), static_cast<f64>(fval_173),
                                  static_cast<f64>(static_cast<f32>(fval_172 * fval_172)))))))) >
                          static_cast<f64>(0.0f))) {
                    } else {
                    }
                    u32 lval_177 = (res_163 - 0x4u);
                    u32 lval_178 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x34));
                    while (true) {
                        u32 val_182 = detail::readField<u32>(detail::globalPtr(lval_177), 0x4);
                        detail::writeField<u32>(detail::globalPtr(lval_178), 0x4, val_182);
                        u32 val_183 = detail::readField<u32>(detail::globalPtr(lval_177), 0x8);
                        detail::writeField<u32>(detail::globalPtr(lval_178), 0x8, val_183);
                        u32 val_184 = detail::readField<u32>(detail::globalPtr(lval_177), 0xc);
                        detail::writeField<u32>(detail::globalPtr(lval_178), 0xc, val_184);
                        u32 val_185 = detail::readGuest<u32>((lval_177 + 0x10u));
                        detail::writeGuest<u32>((lval_178 + 0x10u), val_185);
                        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_175), static_cast<f64>(fval_175),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_173), static_cast<f64>(fval_173),
                                      static_cast<f64>(static_cast<f32>(
                                          fval_172 * fval_172)))))))) < static_cast<f64>(0.0f))) {
                            lval_177 = (lval_177 + 0x10u);
                            lval_178 = (lval_178 + 0x10u);
                            continue;
                        } else {
                            lval_177 = (lval_177 + 0x10u);
                            lval_178 = (lval_178 + 0x10u);
                            break;
                        }
                    }
                    botw::abi::call<void>(0x02c65dc0u, detail::addOffset(stack_buf.ptr(), 0x38),
                                          detail::addOffset(stack_buf.ptr(), 0x38));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, 1.0f);
                    botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                          detail::addOffset(stack_buf.ptr(), 0x8),
                                          detail::addOffset(stack_buf.ptr(), 0x8), 0x101d0000u);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                    botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                          detail::addOffset(stack_buf.ptr(), 0x14),
                                          detail::addOffset(stack_buf.ptr(), 0x14));
                    u32 val_189 = detail::readField<u32>(self, 0x0);
                    mval_222 = (val_189 + 0x12fcu);
                } else {
                    f32 fval_190 =
                        detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
                    u32 mval_221 = 0u;
                    if (static_cast<f64>(fval_190) > static_cast<f64>(3.0f)) {
                        mval_221 = (val_1 + 0x12fcu);
                    } else {
                        f32 fval_191 =
                            detail::readField<f32>(detail::globalPtr((val_1 + 0x12fcu)), 0x0);
                        u32 mval_220 = 0u;
                        if (!(static_cast<f64>(fval_191) > static_cast<f64>(0.0f))) {
                            mval_220 = (val_1 + 0x12fcu);
                        } else {
                            u32 gval_192 = detail::readGlobal<u32>(0x1046cf88u);
                            u32 res_193 = botw::abi::call<u32>(0x03191b70u, gval_192);
                            f32 fval_194 = detail::readField<f32>(detail::globalPtr(res_193), 0x40);
                            f32 fval_195 = detail::readField<f32>(detail::globalPtr(res_193), 0x44);
                            f32 fval_196 = detail::readField<f32>(detail::globalPtr(res_193), 0x34);
                            f32 fval_197 = detail::readField<f32>(detail::globalPtr(res_193), 0x38);
                            detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                                    static_cast<f32>(fval_194 - fval_196));
                            detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                                    static_cast<f32>(fval_195 - fval_197));
                            f32 fval_198 = detail::readField<f32>(detail::globalPtr(res_193), 0x48);
                            f32 fval_199 = detail::readField<f32>(detail::globalPtr(res_193), 0x3c);
                            u32 val_200 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                            u32 val_201 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_200);
                            f32 fval_202 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_201);
                            f32 fval_203 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                            detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                                    static_cast<f32>(fval_198 - fval_199));
                            u32 val_204 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_204);
                            f32 fval_205 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_205), static_cast<f64>(fval_205),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_203), static_cast<f64>(fval_203),
                                          static_cast<f64>(
                                              static_cast<f32>(fval_202 * fval_202)))))))) >
                                  static_cast<f64>(0.0f))) {
                            } else {
                            }
                            u32 lval_207 = (res_193 - 0x4u);
                            u32 lval_208 =
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x34));
                            while (true) {
                                u32 val_212 =
                                    detail::readField<u32>(detail::globalPtr(lval_207), 0x4);
                                detail::writeField<u32>(detail::globalPtr(lval_208), 0x4, val_212);
                                u32 val_213 =
                                    detail::readField<u32>(detail::globalPtr(lval_207), 0x8);
                                detail::writeField<u32>(detail::globalPtr(lval_208), 0x8, val_213);
                                u32 val_214 =
                                    detail::readField<u32>(detail::globalPtr(lval_207), 0xc);
                                detail::writeField<u32>(detail::globalPtr(lval_208), 0xc, val_214);
                                u32 val_215 = detail::readGuest<u32>((lval_207 + 0x10u));
                                detail::writeGuest<u32>((lval_208 + 0x10u), val_215);
                                if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_205), static_cast<f64>(fval_205),
                                          static_cast<f64>(static_cast<f32>(
                                              std::fma(static_cast<f64>(fval_203),
                                                       static_cast<f64>(fval_203),
                                                       static_cast<f64>(static_cast<f32>(
                                                           fval_202 * fval_202)))))))) <
                                      static_cast<f64>(0.0f))) {
                                    lval_207 = (lval_207 + 0x10u);
                                    lval_208 = (lval_208 + 0x10u);
                                    continue;
                                } else {
                                    lval_207 = (lval_207 + 0x10u);
                                    lval_208 = (lval_208 + 0x10u);
                                    break;
                                }
                            }
                            botw::abi::call<void>(0x02c65dc0u,
                                                  detail::addOffset(stack_buf.ptr(), 0x38),
                                                  detail::addOffset(stack_buf.ptr(), 0x38));
                            detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                            detail::writeField<f32>(stack_buf.ptr(), 0x8, 1.0f);
                            botw::abi::call<void>(
                                0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                detail::addOffset(stack_buf.ptr(), 0x8),
                                detail::addOffset(stack_buf.ptr(), 0x8), 0x101d0000u);
                            detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                            detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
                            detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                            botw::abi::call<void>(0x03c6fe08u,
                                                  detail::addOffset(stack_buf.ptr(), 0x38),
                                                  detail::addOffset(stack_buf.ptr(), 0x14),
                                                  detail::addOffset(stack_buf.ptr(), 0x14));
                            u32 val_219 = detail::readField<u32>(self, 0x0);
                            mval_220 = (val_219 + 0x12fcu);
                        }
                        mval_221 = mval_220;
                    }
                    mval_222 = mval_221;
                }
                mval_223 = mval_222;
            }
            mval_224 = mval_223;
        }
        mval_225 = mval_224;
    }
    botw::abi::call<void>(0x037924b4u, mval_225);
    u32 val_227 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d8ba7cu, val_227, 0x0u);
    u32 val_229 = detail::readField<u32>(self, 0x0);
    u32 val_230 = detail::readField<u32>(detail::globalPtr(val_229), 0x854);
    detail::writeField<u32>(detail::globalPtr(val_229), 0x854, (val_230 | 0x8000u));
    u32 val_231 = detail::readField<u32>(self, 0x0);
    u32 val_232 = detail::readField<u32>(detail::globalPtr(val_231), 0x19b4);
    u32 mval_235 = 0u;
    if (val_232 == 0x5u) {
        mval_235 = val_231;
    } else {
        botw::abi::call<void>(0x02d6add8u, val_231);
        u32 val_234 = detail::readField<u32>(self, 0x0);
        mval_235 = val_234;
    }
    u8 flag_237 = detail::readField<u8>(detail::globalPtr(mval_235), 0x12a8);
    if (static_cast<u32>(flag_237) == 0x0u) {
        detail::writeField<u8>(detail::globalPtr(mval_235), 0x12a8, static_cast<u8>(0x1u));
        u32 val_238 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d6b514u, val_238);
    } else {
        u32 res_239 = botw::abi::call<u32>(0x02d353ecu, mval_235);
        if (res_239 != 0x0u) {
            detail::setFinished(self);
            u32 val_240 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02d6b514u, val_240);
        } else {
            u32 val_241 = detail::readField<u32>(self, 0x0);
            u32 res_242 = detail::vcallAt<u32>(detail::globalPtr(val_241), 0xe8, 0x59c);
            if (res_242 != 0x0u) {
                u32 val_243 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x02d6b514u, val_243);
            } else {
                detail::setFinished(self);
                u32 val_244 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x02d6b514u, val_244);
            }
        }
    }
}
BOTW_EXPORT(0x02c656d0, &action_PlayerBow_calc__02c656d0);

void action_HorseManeGrabbedAction_leave__032c9be4(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fres_2 = botw::abi::call<f32>(0x0379884cu, val_1);
    u32 lval_3 = 0x0u;
    u32 lval_4 = 0xcu;
    u32 lval_5 = 0x0u;
    f32 flval_6 = fres_2;
    (void)flval_6;
    while (true) {
        u32 val_8 = detail::readField<u32>(self, 0x28);
        u32 val_9 = detail::readField<u32>(self, 0x2c);
        u32 mval_10 = 0u;
        if (lval_3 >= val_8) {
            mval_10 = val_9;
        } else {
            mval_10 = (val_9 + lval_5);
        }
        f32 fres_11 = botw::abi::call<f32>(0x03859e7cu, mval_10);
        if ((lval_4 - 0x1u) != 0x0u) {
            lval_3 = (lval_3 + 0x1u);
            lval_4 = (lval_4 - 0x1u);
            lval_5 = (lval_5 + 0x80u);
            flval_6 = fres_11;
            continue;
        } else {
            flval_6 = fres_11;
            break;
        }
    }
}
BOTW_EXPORT(0x032c9be4, &action_HorseManeGrabbedAction_leave__032c9be4);

void action_HorseReinsDefaultAction_leave__032ce008(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fres_2 = botw::abi::call<f32>(0x0379884cu, val_1);
    u32 lval_3 = 0x0u;
    u32 lval_4 = 0x14u;
    u32 lval_5 = 0x0u;
    f32 flval_6 = fres_2;
    (void)flval_6;
    while (true) {
        u32 val_8 = detail::readField<u32>(self, 0x28);
        u32 val_9 = detail::readField<u32>(self, 0x2c);
        u32 mval_10 = 0u;
        if (lval_3 >= val_8) {
            mval_10 = val_9;
        } else {
            mval_10 = (val_9 + lval_5);
        }
        f32 fres_11 = botw::abi::call<f32>(0x03859e7cu, mval_10);
        if ((lval_4 - 0x1u) != 0x0u) {
            lval_3 = (lval_3 + 0x1u);
            lval_4 = (lval_4 - 0x1u);
            lval_5 = (lval_5 + 0x80u);
            flval_6 = fres_11;
            continue;
        } else {
            flval_6 = fres_11;
            break;
        }
    }
}
BOTW_EXPORT(0x032ce008, &action_HorseReinsDefaultAction_leave__032ce008);

void action_HorseSaddleDefaultAction_leave__032d0210(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fres_2 = botw::abi::call<f32>(0x0379884cu, val_1);
    u32 lval_3 = 0x0u;
    u32 lval_4 = 0x24u;
    u32 lval_5 = 0x0u;
    f32 flval_6 = fres_2;
    (void)flval_6;
    while (true) {
        u32 val_8 = detail::readField<u32>(self, 0x28);
        u32 val_9 = detail::readField<u32>(self, 0x2c);
        u32 mval_10 = 0u;
        if (lval_3 >= val_8) {
            mval_10 = val_9;
        } else {
            mval_10 = (val_9 + lval_5);
        }
        f32 fres_11 = botw::abi::call<f32>(0x03859e7cu, mval_10);
        if ((lval_4 - 0x1u) != 0x0u) {
            lval_3 = (lval_3 + 0x1u);
            lval_4 = (lval_4 - 0x1u);
            lval_5 = (lval_5 + 0x80u);
            flval_6 = fres_11;
            continue;
        } else {
            flval_6 = fres_11;
            break;
        }
    }
}
BOTW_EXPORT(0x032d0210, &action_HorseSaddleDefaultAction_leave__032d0210);
} // namespace uking::action
