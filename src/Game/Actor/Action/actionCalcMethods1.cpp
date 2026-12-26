// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void action_BikeWarpEffectValueSetter_calc__0206bf14(ksys::act::ai::ActionBase* self) {
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x18));
            botw::abi::call<void>(0x0206bd80u, self);
            f32 fval_5 = detail::readField<f32>(self, 0x18);
            if (!(static_cast<f64>(fval_5) > static_cast<f64>(1.1920929e-07f))) {
                detail::setFinished(self);
            }
        }
    }
}
BOTW_EXPORT(0x0206bf14, &action_BikeWarpEffectValueSetter_calc__0206bf14);

void action_ChargeChemicalWeaponPower_calc__0206febc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02091a68u, self);
    u32 gval_2 = detail::readGlobal<u32>(0x10486440u);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1000bb48u);
    }
    if (val_3 == 0x0u) {
        return;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x104864a4u);
        if (res_4 == 0x0u) {
            return;
        } else {
            if (val_3 == 0x0u) {
                return;
            } else {
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
                if (val_5 == 0x0u) {
                    detail::setFailed(self);
                    return;
                } else {
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3715ea8u);
                    botw::abi::call<void>(0x0370e720u, val_5, 0x0u, 0x1u,
                                          detail::addOffset(stack_buf.ptr(), 0x10), 1.0f);
                    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_3), 0x970);
                    if (val_7 == 0x0u) {
                        detail::setFailed(self);
                        return;
                    } else {
                        f32 fres_8 = botw::abi::call<f32>(0x024a29ecu, val_7);
                        detail::writeGuest<u32>(
                            0u + detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x8)),
                            static_cast<u32>(static_cast<s32>(static_cast<f64>(fres_8))));
                        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                        if (static_cast<s32>(val_9) > static_cast<s32>(0x0u)) {
                            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_3), 0x970);
                            u32 mval_18 = 0u;
                            f32 fmv_19 = 0.0f;
                            if (val_10 == 0x0u) {
                                detail::writeField<u32>(stack_buf.ptr(), 0xc,
                                                        (val_9 ^ 0x80000000u));
                                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                                f64 dval_11 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                                u32 res_12 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0x6b4);
                                u32 mval_13 = 0u;
                                if (res_12 == 0x0u) {
                                    mval_13 = 0x0u;
                                } else {
                                    mval_13 = 0x1u;
                                }
                                mval_18 = mval_13;
                                fmv_19 = static_cast<f32>(
                                    0.0f / static_cast<f32>((dval_11 - 4503601774854144.0)));
                            } else {
                                f32 fval_14 =
                                    detail::readField<f32>(detail::globalPtr(val_10), 0xc);
                                detail::writeField<u32>(stack_buf.ptr(), 0xc,
                                                        (val_9 ^ 0x80000000u));
                                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                                f64 dval_15 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                                u32 res_16 =
                                    detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0x6b4);
                                u32 mval_17 = 0u;
                                if (res_16 == 0x0u) {
                                    mval_17 = 0x0u;
                                } else {
                                    mval_17 = 0x1u;
                                }
                                mval_18 = mval_17;
                                fmv_19 = static_cast<f32>(
                                    fval_14 / static_cast<f32>((dval_15 - 4503601774854144.0)));
                            }
                            botw::abi::call<void>(0x02091a74u, self, fmv_19);
                            botw::abi::call<void>(0x02091c78u, self, mval_18, fmv_19);
                            u32 val_21 = detail::readField<u32>(detail::globalPtr(val_3), 0x970);
                            u32 mval_24 = 0u;
                            if (val_21 == 0x0u) {
                                mval_24 = 0x0u;
                            } else {
                                u8 flag_22 = detail::readField<u8>(detail::globalPtr(val_21), 0x10);
                                u32 mval_23 = 0u;
                                if (((static_cast<u32>(flag_22) >> 3u) & 0x1u) == 0x0u) {
                                    mval_23 = 0x0u;
                                } else {
                                    mval_23 = 0x1u;
                                }
                                mval_24 = mval_23;
                            }
                            botw::abi::call<void>(0x02091cd0u, self, (mval_24 & 0xffu));
                            return;
                        } else {
                            detail::setFailed(self);
                            return;
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0206febc, &action_ChargeChemicalWeaponPower_calc__0206febc);

void action_MoveToTargetDir_calc__02086ff0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    botw::abi::call<void>(0x022ffa94u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
    if (!(val_3 == 0x0u)) {
        botw::abi::call<void>(0x03488a30u, val_3, detail::addOffset(stack_buf.ptr(), 0x84));
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
        u32 val_6 = detail::readField<u32>(self, 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_5);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x9c);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xac);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_7);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_8);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
        f32 fval_10 = detail::readField<f32>(self, 0x34);
        f32 fval_11 = detail::readField<f32>(self, 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, val_9);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_6), 0x4);
        f32 fval_13 = detail::readField<f32>(self, 0x3c);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, val_12);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_6), 0x8);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x64);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, val_14);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x68);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_10 - fval_15));
        detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_11 - fval_16));
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_18);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fval_13 - fval_17));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_20);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_19);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_22);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x50);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_23);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_21);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                               static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_24 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_20 * fval_20))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_20 * fval_20))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                    static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_20 * fval_20))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_25 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_20 * fval_20))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_20 * fval_20))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                    static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_20 * fval_20))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_26 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_20 * fval_20))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_20 * fval_20))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                    static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_20 * fval_20))))))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x54),
                              detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x54);
        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, static_cast<f32>(fval_29 * fval_28));
        u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_30 * fval_28));
        detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_31 * fval_28));
        u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_33);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, val_34);
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, val_32);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x74);
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, static_cast<f32>(fval_35 * 30.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0x40, static_cast<f32>(fval_36 * 30.0f));
        u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
        u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x78, val_38);
        detail::writeField<f32>(stack_buf.ptr(), 0x44, static_cast<f32>(fval_37 * 30.0f));
        u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, val_39);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, val_40);
        botw::abi::call<void>(0x03489868u, val_3, detail::addOffset(stack_buf.ptr(), 0x78),
                              1.1920929e-07f);
        u32 val_41 = detail::readField<u32>(self, 0x28);
        f32 fval_42 = detail::readField<f32>(detail::globalPtr(val_41), 0x0);
        detail::writeField<f32>(self, 0x34, fval_42);
        f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_41), 0x4);
        detail::writeField<f32>(self, 0x38, fval_43);
        f32 fval_44 = detail::readField<f32>(detail::globalPtr(val_41), 0x8);
        detail::writeField<f32>(self, 0x3c, fval_44);
    }
}
BOTW_EXPORT(0x02086ff0, &action_MoveToTargetDir_calc__02086ff0);

void action_PriestBossAimBeam_calc__02088ddc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(self, 0xc4);
    f32 fval_2 = detail::readField<f32>(self, 0xe0);
    if (static_cast<f64>(fval_2) > static_cast<f64>(fval_1)) {
        detail::vcallAt<void>(self, 0xc, 0x11c);
        return;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1001091cu);
        botw::abi::call<void>(0x02b12fe8u, detail::addOffset(self, 0x40),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x02088ddc, &action_PriestBossAimBeam_calc__02088ddc);

void action_WarpEffectValueSetter_calc__0209321c(ksys::act::ai::ActionBase* self) {
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x18));
            botw::abi::call<void>(0x02093174u, self);
            f32 fval_5 = detail::readField<f32>(self, 0x18);
            if (!(static_cast<f64>(fval_5) > static_cast<f64>(1.1920929e-07f))) {
                detail::setFinished(self);
            }
        }
    }
}
BOTW_EXPORT(0x0209321c, &action_WarpEffectValueSetter_calc__0209321c);

void action_AdvanceTime_calc__020b54c8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (res_1 != 0x0u) {
        return;
    } else {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (res_2 != 0x0u) {
            return;
        } else {
            u32 val_3 = detail::readField<u32>(self, 0x1c);
            u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
            if (static_cast<u32>(flag_4) == 0x0u) {
                detail::setFinished(self);
                return;
            } else {
                u8 flag_5 = detail::readField<u8>(self, 0x20);
                u32 gval_6 = detail::readGlobal<u32>(0x10463ee8u);
                if (static_cast<u32>(flag_5) == 0x0u) {
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                    u32 res_7 = botw::abi::call<u32>(
                        0x02c581ecu, gval_6, detail::addOffset(stack_buf.ptr(), 0x8),
                        detail::addOffset(stack_buf.ptr(), 0xc), 0x10549fecu, 0x0u, 0x0u);
                    if (res_7 == 0x0u) {
                        return;
                    } else {
                        detail::writeField<u8>(self, 0x20, static_cast<u8>(0x1u));
                        return;
                    }
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x02c581dcu, gval_6);
                    if (!(res_8 == 0x0u)) {
                        detail::setFinished(self);
                    }
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x020b54c8, &action_AdvanceTime_calc__020b54c8);

void action_AlarmLynelTag_calc__020beb08(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0339a0d0u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x020be9e4u, self);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        detail::vcallAt<void>(detail::globalPtr(val_3), 0xe8, 0x35c);
    }
}
BOTW_EXPORT(0x020beb08, &action_AlarmLynelTag_calc__020beb08);

void action_AnimalLegTurnAutoSpeed_calc__020c4d04(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x150u>> stack_buf{};
    botw::abi::call<void>(0x021e7facu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10263a00u);
    u32 res_3 = botw::abi::call<u32>(0x02953354u, val_2, 0x29u,
                                     detail::addOffset(stack_buf.ptr(), 0x7c), 0x0u, 0x0u);
    if (!(res_3 == 0x0u)) {
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x84);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        f32 fmv_6 = 0.0f;
        f32 fmv_7 = 0.0f;
        if (!(static_cast<f64>(fval_4) < static_cast<f64>(4.0f))) {
            fmv_6 = 1.0f;
            fmv_7 = 1.0f;
        } else {
            detail::writeField<f32>(self, 0x38, 1.0f);
            detail::writeField<f32>(self, 0x3c, 1.0f);
            fmv_6 = 0.0f;
            fmv_7 = 0.0f;
        }
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_5), 0x214);
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_9);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_5), 0x224);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_10);
        botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0xc8), val_5,
                              0x10010000u, 0x10010000u, 0x10010000u);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc8);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0xcc);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_12);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0xd0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_13);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x44, (-(fval_14)));
        u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x44);
        detail::writeField<f32>(stack_buf.ptr(), 0x48, (-(fval_16)));
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x48);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_15);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, val_18);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0xa8);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, val_17);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0xa4);
        detail::writeField<f32>(stack_buf.ptr(), 0x4c, (-(fval_19)));
        u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, val_22);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0xac);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_20);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_21);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_23);
        f32 fmv_28 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                               static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_28 = static_cast<f32>(
                std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                      static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))));
        } else {
            f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_24 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_20 * fval_20))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_20 * fval_20))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                    static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_20 * fval_20))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_25 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_20 * fval_20))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_20 * fval_20))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                    static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_20 * fval_20))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_26 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_20 * fval_20))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_20 * fval_20))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                    static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_20 * fval_20))))))))))) *
                            0.5f))));
            fmv_28 = static_cast<f32>(
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                 static_cast<f64>(static_cast<f32>(fval_20 * fval_20))))))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_20 * fval_20))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_20 * fval_20))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                    static_cast<f64>(static_cast<f32>(fval_20 * fval_20))))))))))) *
                        0.5f)));
        }
        if (!(static_cast<f64>(fmv_28) < static_cast<f64>(1.1920929e-07f))) {
        } else {
            f32 gfval_29 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_30 = detail::readGlobal<f32>(0x10549decu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_29);
            f32 gfval_31 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_30);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_31);
        }
        u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, val_33);
        u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, val_34);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, val_35);
        u32 val_36 = detail::readField<u32>(self, 0x34);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_36), 0x0);
        f32 fval_40 = detail::readField<f32>(detail::globalPtr(val_36), 0x4);
        f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        detail::writeField<f32>(stack_buf.ptr(), 0x8c, static_cast<f32>(fval_39 - fval_37));
        detail::writeField<f32>(stack_buf.ptr(), 0x90, static_cast<f32>(fval_40 - fval_38));
        f32 fval_42 = detail::readField<f32>(detail::globalPtr(val_36), 0x8);
        u32 val_43 = detail::readField<u32>(stack_buf.ptr(), 0x8c);
        u32 val_44 = detail::readField<u32>(stack_buf.ptr(), 0x90);
        detail::writeField<f32>(stack_buf.ptr(), 0x94, static_cast<f32>(fval_42 - fval_41));
        u32 val_45 = detail::readField<u32>(stack_buf.ptr(), 0x94);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_44);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_43);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_45);
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x2c),
                              detail::addOffset(stack_buf.ptr(), 0x2c),
                              detail::addOffset(stack_buf.ptr(), 0xb0));
        f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                 static_cast<f64>(static_cast<f32>(fval_47 * fval_47)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x34,
                static_cast<f32>(
                    fval_50 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_47 * fval_47))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_47 * fval_47))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                    static_cast<f64>(static_cast<f32>(fval_47 * fval_47)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_47 * fval_47))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x2c,
                static_cast<f32>(
                    fval_51 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_47 * fval_47))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_47 * fval_47))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                    static_cast<f64>(static_cast<f32>(fval_47 * fval_47)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_47 * fval_47))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x30,
                static_cast<f32>(
                    fval_52 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_47 * fval_47))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_47 * fval_47))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                    static_cast<f64>(static_cast<f32>(fval_47 * fval_47)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_48), static_cast<f64>(fval_48),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_47 * fval_47))))))))))) *
                            0.5f))));
        }
        u32 val_53 = detail::readField<u32>(self, 0x0);
        f32 fval_54 = detail::readField<f32>(detail::globalPtr(val_53), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_54);
        f32 fval_55 = detail::readField<f32>(detail::globalPtr(val_53), 0x210);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_55);
        f32 fval_56 = detail::readField<f32>(detail::globalPtr(val_53), 0x220);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_56);
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0xb0));
        f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                               static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fval_62 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fval_63 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x28,
                static_cast<f32>(
                    fval_61 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_58 * fval_58))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_58 * fval_58))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                    static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_58 * fval_58))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x20,
                static_cast<f32>(
                    fval_62 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_58 * fval_58))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_58 * fval_58))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                    static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_58 * fval_58))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x24,
                static_cast<f32>(
                    fval_63 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_58 * fval_58))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_58 * fval_58))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                    static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_58 * fval_58))))))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0xd4),
                              detail::addOffset(stack_buf.ptr(), 0x74),
                              detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x2c), 0x10549de8u);
        f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x84);
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
        f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x74);
        f32 fmv_69 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(-std::fma(
                  static_cast<f64>(static_cast<f32>(fmv_7 + fmv_6)), static_cast<f64>(0.5f),
                  -static_cast<f64>(fval_66)))) < static_cast<f64>(1.0f))) {
            fmv_69 =
                static_cast<f32>(-std::fma(static_cast<f64>(static_cast<f32>(fmv_7 + fmv_6)),
                                           static_cast<f64>(0.5f), -static_cast<f64>(fval_66)));
        } else {
            fmv_69 = 1.0f;
        }
        detail::writeField<f32>(self, 0x40, static_cast<f32>(fval_68 / fmv_69));
        u8 flag_70 = detail::readField<u8>(detail::globalPtr(val_67), 0x0);
        u8 gflag_71 = detail::readGlobal<u8>(0x10263a00u);
        if (static_cast<u32>(flag_70) != static_cast<u32>(gflag_71)) {
            detail::writeField<u8>(self, 0x148, static_cast<u8>(0x1u));
            botw::abi::call<void>(0x02b3986cu, detail::addOffset(self, 0x44),
                                  detail::addOffset(stack_buf.ptr(), 0x7c));
            u32 val_73 = detail::readField<u32>(self, 0x34);
            f32 fval_74 = detail::readField<f32>(detail::globalPtr(val_73), 0x0);
            detail::writeField<f32>(self, 0x14c, fval_74);
            f32 fval_75 = detail::readField<f32>(detail::globalPtr(val_73), 0x4);
            detail::writeField<f32>(self, 0x150, fval_75);
            f32 fval_76 = detail::readField<f32>(detail::globalPtr(val_73), 0x8);
            detail::writeField<f32>(self, 0x154, fval_76);
        } else {
            u32 val_77 = detail::readField<u32>(self, 0x0);
            detail::writeField<u8>(self, 0x148, static_cast<u8>(0x0u));
            botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x124), val_77);
            u32 val_79 = detail::readField<u32>(self, 0x0);
            u32 val_80 = detail::readField<u32>(self, 0x34);
            f32 fval_81 = detail::readField<f32>(detail::globalPtr(val_79), 0x26c);
            detail::writeField<f32>(self, 0x158, fval_81);
            f32 fval_82 = detail::readField<f32>(detail::globalPtr(val_80), 0x0);
            detail::writeField<f32>(self, 0x14c, fval_82);
            f32 fval_83 = detail::readField<f32>(detail::globalPtr(val_80), 0x4);
            detail::writeField<f32>(self, 0x150, fval_83);
            f32 fval_84 = detail::readField<f32>(detail::globalPtr(val_80), 0x8);
            detail::writeField<f32>(self, 0x154, fval_84);
        }
    }
    u32 val_87 = detail::readField<u32>(self, 0x0);
    u32 res_88 = botw::abi::call<u32>(0x029534d8u, val_87, 0x29u, 0x0u, 0x0u, 0x0u);
    if (res_88 == 0x0u) {
        f32 gfval_89 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_90 = detail::readGlobal<f32>(0x10549df0u);
        f32 gfval_91 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x68, (-(gfval_89)));
        u32 val_92 = detail::readField<u32>(stack_buf.ptr(), 0x68);
        detail::writeField<f32>(stack_buf.ptr(), 0x70, (-(gfval_90)));
        u32 val_93 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<f32>(stack_buf.ptr(), 0x6c, (-(gfval_91)));
        u32 val_94 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, val_92);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, val_93);
        u32 val_95 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, val_94);
        botw::abi::call<void>(0x02b74230u, val_95, 0.140000001f);
        u32 val_96 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b746c0u, val_96, 0.449999988f);
        return;
    } else {
        u8 flag_97 = detail::readField<u8>(self, 0x148);
        if (static_cast<u32>(flag_97) == 0x0u) {
            u32 val_98 = detail::readField<u32>(self, 0x0);
            f32 fval_99 = detail::readField<f32>(detail::globalPtr(val_98), 0x204);
            detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_99);
            f32 fval_100 = detail::readField<f32>(detail::globalPtr(val_98), 0x214);
            detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_100);
            f32 fval_101 = detail::readField<f32>(detail::globalPtr(val_98), 0x224);
            detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_101);
            botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0xc8), val_98);
            u32 val_103 = detail::readField<u32>(stack_buf.ptr(), 0xc8);
            u32 val_104 = detail::readField<u32>(stack_buf.ptr(), 0xcc);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_103);
            f32 fval_105 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            u32 val_106 = detail::readField<u32>(stack_buf.ptr(), 0xd0);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_104);
            f32 fval_107 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_106);
            f32 fval_108 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(stack_buf.ptr(), 0x50, (-(fval_105)));
            u32 val_109 = detail::readField<u32>(stack_buf.ptr(), 0x50);
            detail::writeField<f32>(stack_buf.ptr(), 0x54, (-(fval_107)));
            u32 val_110 = detail::readField<u32>(stack_buf.ptr(), 0x54);
            detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_110);
            f32 fval_111 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            detail::writeField<u32>(stack_buf.ptr(), 0x38, val_109);
            f32 fval_112 = detail::readField<f32>(stack_buf.ptr(), 0x38);
            detail::writeField<f32>(stack_buf.ptr(), 0x58, (-(fval_108)));
            u32 val_113 = detail::readField<u32>(stack_buf.ptr(), 0x58);
            detail::writeField<u32>(stack_buf.ptr(), 0x40, val_113);
            f32 fval_114 = detail::readField<f32>(stack_buf.ptr(), 0x40);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_114);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_112);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_111);
            f32 fmv_118 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                   static_cast<f64>(static_cast<f32>(fval_111 * fval_111)))))))) >
                  static_cast<f64>(0.0f))) {
                fmv_118 = static_cast<f32>(
                    std::fma(static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                 static_cast<f64>(static_cast<f32>(fval_111 * fval_111)))))));
            } else {
                f32 fval_115 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 fval_116 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_117 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x14,
                    static_cast<f32>(
                        fval_115 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_112),
                                                          static_cast<f64>(fval_112),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_111 * fval_111))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_112),
                                                          static_cast<f64>(fval_112),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_111 * fval_111))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                        static_cast<f64>(
                                            static_cast<f32>(fval_111 * fval_111)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_114),
                                         static_cast<f64>(fval_114),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_111 * fval_111))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x18,
                    static_cast<f32>(
                        fval_116 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_112),
                                                          static_cast<f64>(fval_112),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_111 * fval_111))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_112),
                                                          static_cast<f64>(fval_112),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_111 * fval_111))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                        static_cast<f64>(
                                            static_cast<f32>(fval_111 * fval_111)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_114),
                                         static_cast<f64>(fval_114),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_111 * fval_111))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x1c,
                    static_cast<f32>(
                        fval_117 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_112),
                                                          static_cast<f64>(fval_112),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_111 * fval_111))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_112),
                                                          static_cast<f64>(fval_112),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_111 * fval_111))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                        static_cast<f64>(
                                            static_cast<f32>(fval_111 * fval_111)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_114),
                                         static_cast<f64>(fval_114),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_111 * fval_111))))))))))) *
                                0.5f))));
                fmv_118 = static_cast<f32>(
                    static_cast<f32>(
                        std::fma(static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                     static_cast<f64>(static_cast<f32>(fval_111 * fval_111))))))) *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_114),
                                         static_cast<f64>(fval_114),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_111 * fval_111))))))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_111 * fval_111))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_112), static_cast<f64>(fval_112),
                                    static_cast<f64>(static_cast<f32>(fval_111 * fval_111)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_114), static_cast<f64>(fval_114),
                                           static_cast<f64>(static_cast<f32>(
                                               std::fma(static_cast<f64>(fval_112),
                                                        static_cast<f64>(fval_112),
                                                        static_cast<f64>(static_cast<f32>(
                                                            fval_111 * fval_111))))))))))) *
                            0.5f)));
            }
            if (!(!(static_cast<f64>(fmv_118) < static_cast<f64>(1.1920929e-07f)))) {
                f32 gfval_119 = detail::readGlobal<f32>(0x10549de8u);
                f32 gfval_120 = detail::readGlobal<f32>(0x10549decu);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, gfval_119);
                f32 gfval_121 = detail::readGlobal<f32>(0x10549df0u);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, gfval_120);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, gfval_121);
            }
            u32 val_122 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            f32 fval_123 = detail::readField<f32>(self, 0x14c);
            f32 fval_124 = detail::readField<f32>(self, 0x150);
            f32 fval_125 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            f32 fval_126 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            f32 fval_127 = detail::readField<f32>(self, 0x154);
            detail::writeField<u32>(stack_buf.ptr(), 0xa8, val_122);
            u32 val_128 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            f32 fval_129 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            detail::writeField<u32>(stack_buf.ptr(), 0xa4, val_128);
            detail::writeField<f32>(stack_buf.ptr(), 0x98, static_cast<f32>(fval_123 - fval_125));
            detail::writeField<f32>(stack_buf.ptr(), 0x9c, static_cast<f32>(fval_124 - fval_126));
            u32 val_130 = detail::readField<u32>(stack_buf.ptr(), 0x98);
            u32 val_131 = detail::readField<u32>(stack_buf.ptr(), 0x9c);
            detail::writeField<f32>(stack_buf.ptr(), 0xa0, static_cast<f32>(fval_127 - fval_129));
            u32 val_132 = detail::readField<u32>(stack_buf.ptr(), 0xa0);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, val_130);
            u32 val_133 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, val_132);
            detail::writeField<u32>(stack_buf.ptr(), 0xac, val_133);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, val_131);
            botw::abi::call<u32>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x20),
                                 detail::addOffset(stack_buf.ptr(), 0x20),
                                 detail::addOffset(stack_buf.ptr(), 0xa4));
            f32 fval_135 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            f32 fval_136 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fval_137 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_137), static_cast<f64>(fval_137),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_136), static_cast<f64>(fval_136),
                                   static_cast<f64>(static_cast<f32>(fval_135 * fval_135)))))))) >
                  static_cast<f64>(0.0f))) {
            } else {
                f32 fval_138 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                f32 fval_139 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                f32 fval_140 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x28,
                    static_cast<f32>(
                        fval_138 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_137), static_cast<f64>(fval_137),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_136),
                                                          static_cast<f64>(fval_136),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_135 * fval_135))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_137), static_cast<f64>(fval_137),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_136),
                                                          static_cast<f64>(fval_136),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_135 * fval_135))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_137), static_cast<f64>(fval_137),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_136), static_cast<f64>(fval_136),
                                        static_cast<f64>(
                                            static_cast<f32>(fval_135 * fval_135)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_137),
                                         static_cast<f64>(fval_137),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_136), static_cast<f64>(fval_136),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_135 * fval_135))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x20,
                    static_cast<f32>(
                        fval_139 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_137), static_cast<f64>(fval_137),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_136),
                                                          static_cast<f64>(fval_136),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_135 * fval_135))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_137), static_cast<f64>(fval_137),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_136),
                                                          static_cast<f64>(fval_136),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_135 * fval_135))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_137), static_cast<f64>(fval_137),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_136), static_cast<f64>(fval_136),
                                        static_cast<f64>(
                                            static_cast<f32>(fval_135 * fval_135)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_137),
                                         static_cast<f64>(fval_137),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_136), static_cast<f64>(fval_136),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_135 * fval_135))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x24,
                    static_cast<f32>(
                        fval_140 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_137), static_cast<f64>(fval_137),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_136),
                                                          static_cast<f64>(fval_136),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_135 * fval_135))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_137), static_cast<f64>(fval_137),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_136),
                                                          static_cast<f64>(fval_136),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_135 * fval_135))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_137), static_cast<f64>(fval_137),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_136), static_cast<f64>(fval_136),
                                        static_cast<f64>(
                                            static_cast<f32>(fval_135 * fval_135)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_137),
                                         static_cast<f64>(fval_137),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_136), static_cast<f64>(fval_136),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_135 * fval_135))))))))))) *
                                0.5f))));
            }
            const f32 remain = 1.0f - detail::readField<f32>(self, 0x38);
            const f32 fres_152 = botw::abi::call<f32>(
                0x0202356cu, remain, detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u)));
            f32 fval_153 = detail::readField<f32>(self, 0x40);
            f32 fval_154 = detail::readField<f32>(self, 0x158);
            f32 fval_155 = detail::readField<f32>(self, 0x3c);
            detail::writeField<f32>(
                self, 0x158,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_153 - fval_154)),
                                          static_cast<f64>(static_cast<f32>(1.0f - fres_152)),
                                          static_cast<f64>(fval_154))));
            botw::abi::call<void>(
                0x02b7fe28u, detail::addOffset(self, 0x124),
                detail::addOffset(stack_buf.ptr(), 0x20), detail::addOffset(stack_buf.ptr(), 0xa4),
                0x1u, fval_155,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_153 - fval_154)),
                                          static_cast<f64>(static_cast<f32>(1.0f - fres_152)),
                                          static_cast<f64>(fval_154))),
                0.0f);
            u32 val_157 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02b81574u, detail::addOffset(self, 0x124), val_157);
            f32 gfval_158 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_159 = detail::readGlobal<f32>(0x10549decu);
            u32 val_160 = detail::readField<u32>(self, 0x0);
            f32 gfval_161 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0x5c, (-(gfval_158)));
            u32 val_162 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
            detail::writeField<f32>(stack_buf.ptr(), 0x60, (-(gfval_159)));
            u32 val_163 = detail::readField<u32>(stack_buf.ptr(), 0x60);
            detail::writeField<u32>(stack_buf.ptr(), 0xb0, val_162);
            detail::writeField<f32>(stack_buf.ptr(), 0x64, (-(gfval_161)));
            u32 val_164 = detail::readField<u32>(stack_buf.ptr(), 0x64);
            detail::writeField<u32>(stack_buf.ptr(), 0xb8, val_164);
            detail::writeField<u32>(stack_buf.ptr(), 0xb4, val_163);
            botw::abi::call<void>(0x02b74230u, val_160, 0.140000001f);
            return;
        } else {
            botw::abi::call<void>(0x02b39a88u, detail::addOffset(self, 0x44));
            f32 fval_165 = detail::readField<f32>(self, 0x3c);
            f32 fval_166 = detail::readField<f32>(self, 0x40);
            f32 fval_167 = detail::readField<f32>(self, 0x38);
            botw::abi::call<void>(0x02b39a9cu, detail::addOffset(self, 0x44),
                                  detail::addOffset(self, 0x14c), fval_165, fval_166, fval_167);
            return;
        }
    }
}
BOTW_EXPORT(0x020c4d04, &action_AnimalLegTurnAutoSpeed_calc__020c4d04);

void action_AnimalStop_calc__020c8cd8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xc8u>> stack_buf{};
    botw::abi::call<void>(0x032d39d8u, self);
    u32 val_2 = detail::readField<u32>(self, 0x34);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<u32>(flag_3) == 0x0u)) {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x394);
        if (!(val_5 == 0x0u)) {
            u32 res_6 = botw::abi::call<u32>(0x0370edecu, val_5);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_6), 0x4);
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_6), 0x0);
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(res_6), 0x8);
            if (!(!(static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))) <
                    static_cast<f64>(1.1920929e-07f)))) {
                u32 val_10 = detail::readField<u32>(self, 0x0);
                u32 res_11 = botw::abi::call<u32>(0x037966a8u, val_10);
                if (!(res_11 == 0x0u)) {
                    botw::abi::call<void>(0x0344e698u, res_11,
                                          detail::addOffset(stack_buf.ptr(), 0x74));
                    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x78);
                    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x74);
                    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_13);
                    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
                    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_14);
                    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x38);
                    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_16);
                    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x40);
                    if (!(!(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))) <
                            static_cast<f64>(1.1920929e-07f)))) {
                        botw::abi::call<void>(0x0344e6bcu, res_11,
                                              detail::addOffset(stack_buf.ptr(), 0x80));
                        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x84);
                        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x94);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_20);
                        u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0xa4);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_21);
                        u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_23);
                        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_24);
                        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_25);
                        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_22);
                        f32 fval_26 = detail::readField<f32>(detail::globalPtr(res_11), 0x4c);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_26)));
                        f32 fval_27 = detail::readField<f32>(detail::globalPtr(res_11), 0x50);
                        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x44);
                        u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_27)));
                        f32 fval_30 = detail::readField<f32>(detail::globalPtr(res_11), 0x54);
                        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_29);
                        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x50);
                        u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_30)));
                        u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_32);
                        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_33);
                        if (static_cast<f64>(-0.00100000005f) >
                            static_cast<f64>(static_cast<f32>(fval_28 - fval_31))) {
                            f32 fval_34 = detail::readField<f32>(detail::globalPtr(res_11), 0x4c);
                            detail::writeField<f32>(stack_buf.ptr(), 0x20, (-(fval_34)));
                            f32 fval_35 = detail::readField<f32>(detail::globalPtr(res_11), 0x50);
                            u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                            detail::writeField<f32>(stack_buf.ptr(), 0x24, (-(fval_35)));
                            f32 fval_37 = detail::readField<f32>(detail::globalPtr(res_11), 0x54);
                            u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                            detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_36);
                            detail::writeField<u32>(stack_buf.ptr(), 0x60, val_38);
                            detail::writeField<f32>(stack_buf.ptr(), 0x28, (-(fval_37)));
                            u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                            detail::writeField<u32>(stack_buf.ptr(), 0x64, val_39);
                            botw::abi::call<void>(0x0344b4d4u, res_11,
                                                  detail::addOffset(stack_buf.ptr(), 0x68),
                                                  detail::addOffset(stack_buf.ptr(), 0x5c), 0x1u);
                            f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                            f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                            f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                            detail::writeField<f32>(stack_buf.ptr(), 0x2c,
                                                    static_cast<f32>(fval_41 * 0.0500000007f));
                            detail::writeField<f32>(stack_buf.ptr(), 0x30,
                                                    static_cast<f32>(fval_42 * 0.0500000007f));
                            u32 val_44 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                            u32 val_45 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                            detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_44);
                            detail::writeField<f32>(stack_buf.ptr(), 0x34,
                                                    static_cast<f32>(fval_43 * 0.0500000007f));
                            u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                            detail::writeField<u32>(stack_buf.ptr(), 0x60, val_45);
                            detail::writeField<u32>(stack_buf.ptr(), 0x64, val_46);
                            botw::abi::call<void>(0x0344afc8u, res_11,
                                                  detail::addOffset(stack_buf.ptr(), 0x5c));
                        } else {
                            if (static_cast<f64>(static_cast<f32>(fval_28 - fval_31)) >
                                static_cast<f64>(0.00100000005f)) {
                                f32 fval_47 =
                                    detail::readField<f32>(detail::globalPtr(res_11), 0x4c);
                                detail::writeField<f32>(stack_buf.ptr(), 0x20, (-(fval_47)));
                                f32 fval_48 =
                                    detail::readField<f32>(detail::globalPtr(res_11), 0x50);
                                u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                                detail::writeField<f32>(stack_buf.ptr(), 0x24, (-(fval_48)));
                                f32 fval_50 =
                                    detail::readField<f32>(detail::globalPtr(res_11), 0x54);
                                u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                                detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_49);
                                detail::writeField<u32>(stack_buf.ptr(), 0x60, val_51);
                                detail::writeField<f32>(stack_buf.ptr(), 0x28, (-(fval_50)));
                                u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                                detail::writeField<u32>(stack_buf.ptr(), 0x64, val_52);
                                botw::abi::call<void>(
                                    0x0344b4d4u, res_11, detail::addOffset(stack_buf.ptr(), 0x68),
                                    detail::addOffset(stack_buf.ptr(), 0x5c), 0x1u);
                                f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                                f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                                f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                                detail::writeField<f32>(stack_buf.ptr(), 0x2c,
                                                        static_cast<f32>(fval_54 * 0.0500000007f));
                                detail::writeField<f32>(stack_buf.ptr(), 0x30,
                                                        static_cast<f32>(fval_55 * 0.0500000007f));
                                u32 val_57 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                                u32 val_58 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                                detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_57);
                                detail::writeField<f32>(stack_buf.ptr(), 0x34,
                                                        static_cast<f32>(fval_56 * 0.0500000007f));
                                u32 val_59 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                                detail::writeField<u32>(stack_buf.ptr(), 0x60, val_58);
                                detail::writeField<u32>(stack_buf.ptr(), 0x64, val_59);
                                botw::abi::call<void>(0x0344afc8u, res_11,
                                                      detail::addOffset(stack_buf.ptr(), 0x5c));
                            } else {
                                f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x48);
                                f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x54);
                                if (static_cast<f64>(-0.00100000005f) >
                                    static_cast<f64>(static_cast<f32>(fval_60 - fval_61))) {
                                    f32 fval_62 =
                                        detail::readField<f32>(detail::globalPtr(res_11), 0x4c);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x20, (-(fval_62)));
                                    f32 fval_63 =
                                        detail::readField<f32>(detail::globalPtr(res_11), 0x50);
                                    u32 val_64 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x24, (-(fval_63)));
                                    f32 fval_65 =
                                        detail::readField<f32>(detail::globalPtr(res_11), 0x54);
                                    u32 val_66 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                                    detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_64);
                                    detail::writeField<u32>(stack_buf.ptr(), 0x60, val_66);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x28, (-(fval_65)));
                                    u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                                    detail::writeField<u32>(stack_buf.ptr(), 0x64, val_67);
                                    botw::abi::call<void>(0x0344b4d4u, res_11,
                                                          detail::addOffset(stack_buf.ptr(), 0x68),
                                                          detail::addOffset(stack_buf.ptr(), 0x5c),
                                                          0x1u);
                                    f32 fval_69 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                                    f32 fval_70 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                                    f32 fval_71 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                                    detail::writeField<f32>(
                                        stack_buf.ptr(), 0x2c,
                                        static_cast<f32>(fval_69 * 0.0500000007f));
                                    detail::writeField<f32>(
                                        stack_buf.ptr(), 0x30,
                                        static_cast<f32>(fval_70 * 0.0500000007f));
                                    u32 val_72 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                                    u32 val_73 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                                    detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_72);
                                    detail::writeField<f32>(
                                        stack_buf.ptr(), 0x34,
                                        static_cast<f32>(fval_71 * 0.0500000007f));
                                    u32 val_74 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                                    detail::writeField<u32>(stack_buf.ptr(), 0x60, val_73);
                                    detail::writeField<u32>(stack_buf.ptr(), 0x64, val_74);
                                    botw::abi::call<void>(0x0344afc8u, res_11,
                                                          detail::addOffset(stack_buf.ptr(), 0x5c));
                                } else {
                                    if (static_cast<f64>(static_cast<f32>(fval_60 - fval_61)) >
                                        static_cast<f64>(0.00100000005f)) {
                                        f32 fval_75 =
                                            detail::readField<f32>(detail::globalPtr(res_11), 0x4c);
                                        detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                                                (-(fval_75)));
                                        f32 fval_76 =
                                            detail::readField<f32>(detail::globalPtr(res_11), 0x50);
                                        u32 val_77 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                                        detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                                                (-(fval_76)));
                                        f32 fval_78 =
                                            detail::readField<f32>(detail::globalPtr(res_11), 0x54);
                                        u32 val_79 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                                        detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_77);
                                        detail::writeField<u32>(stack_buf.ptr(), 0x60, val_79);
                                        detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                                                (-(fval_78)));
                                        u32 val_80 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                                        detail::writeField<u32>(stack_buf.ptr(), 0x64, val_80);
                                        botw::abi::call<void>(
                                            0x0344b4d4u, res_11,
                                            detail::addOffset(stack_buf.ptr(), 0x68),
                                            detail::addOffset(stack_buf.ptr(), 0x5c), 0x1u);
                                        f32 fval_82 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                                        f32 fval_83 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                                        f32 fval_84 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                                        detail::writeField<f32>(
                                            stack_buf.ptr(), 0x2c,
                                            static_cast<f32>(fval_82 * 0.0500000007f));
                                        detail::writeField<f32>(
                                            stack_buf.ptr(), 0x30,
                                            static_cast<f32>(fval_83 * 0.0500000007f));
                                        u32 val_85 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                                        u32 val_86 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                                        detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_85);
                                        detail::writeField<f32>(
                                            stack_buf.ptr(), 0x34,
                                            static_cast<f32>(fval_84 * 0.0500000007f));
                                        u32 val_87 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                                        detail::writeField<u32>(stack_buf.ptr(), 0x60, val_86);
                                        detail::writeField<u32>(stack_buf.ptr(), 0x64, val_87);
                                        botw::abi::call<void>(
                                            0x0344afc8u, res_11,
                                            detail::addOffset(stack_buf.ptr(), 0x5c));
                                    } else {
                                        f32 fval_88 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                                        f32 fval_89 = detail::readField<f32>(stack_buf.ptr(), 0x58);
                                        if (static_cast<f64>(-0.00100000005f) >
                                            static_cast<f64>(static_cast<f32>(fval_88 - fval_89))) {
                                            f32 fval_90 = detail::readField<f32>(
                                                detail::globalPtr(res_11), 0x4c);
                                            detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                                                    (-(fval_90)));
                                            f32 fval_91 = detail::readField<f32>(
                                                detail::globalPtr(res_11), 0x50);
                                            u32 val_92 =
                                                detail::readField<u32>(stack_buf.ptr(), 0x20);
                                            detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                                                    (-(fval_91)));
                                            f32 fval_93 = detail::readField<f32>(
                                                detail::globalPtr(res_11), 0x54);
                                            u32 val_94 =
                                                detail::readField<u32>(stack_buf.ptr(), 0x24);
                                            detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_92);
                                            detail::writeField<u32>(stack_buf.ptr(), 0x60, val_94);
                                            detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                                                    (-(fval_93)));
                                            u32 val_95 =
                                                detail::readField<u32>(stack_buf.ptr(), 0x28);
                                            detail::writeField<u32>(stack_buf.ptr(), 0x64, val_95);
                                            botw::abi::call<void>(
                                                0x0344b4d4u, res_11,
                                                detail::addOffset(stack_buf.ptr(), 0x68),
                                                detail::addOffset(stack_buf.ptr(), 0x5c), 0x1u);
                                            f32 fval_97 =
                                                detail::readField<f32>(stack_buf.ptr(), 0x68);
                                            f32 fval_98 =
                                                detail::readField<f32>(stack_buf.ptr(), 0x6c);
                                            f32 fval_99 =
                                                detail::readField<f32>(stack_buf.ptr(), 0x70);
                                            detail::writeField<f32>(
                                                stack_buf.ptr(), 0x2c,
                                                static_cast<f32>(fval_97 * 0.0500000007f));
                                            detail::writeField<f32>(
                                                stack_buf.ptr(), 0x30,
                                                static_cast<f32>(fval_98 * 0.0500000007f));
                                            u32 val_100 =
                                                detail::readField<u32>(stack_buf.ptr(), 0x2c);
                                            u32 val_101 =
                                                detail::readField<u32>(stack_buf.ptr(), 0x30);
                                            detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_100);
                                            detail::writeField<f32>(
                                                stack_buf.ptr(), 0x34,
                                                static_cast<f32>(fval_99 * 0.0500000007f));
                                            u32 val_102 =
                                                detail::readField<u32>(stack_buf.ptr(), 0x34);
                                            detail::writeField<u32>(stack_buf.ptr(), 0x60, val_101);
                                            detail::writeField<u32>(stack_buf.ptr(), 0x64, val_102);
                                            botw::abi::call<void>(
                                                0x0344afc8u, res_11,
                                                detail::addOffset(stack_buf.ptr(), 0x5c));
                                        } else {
                                            if (!(!(static_cast<f64>(
                                                        static_cast<f32>(fval_88 - fval_89)) >
                                                    static_cast<f64>(0.00100000005f)))) {
                                                f32 fval_103 = detail::readField<f32>(
                                                    detail::globalPtr(res_11), 0x4c);
                                                detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                                                        (-(fval_103)));
                                                f32 fval_104 = detail::readField<f32>(
                                                    detail::globalPtr(res_11), 0x50);
                                                u32 val_105 =
                                                    detail::readField<u32>(stack_buf.ptr(), 0x20);
                                                detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                                                        (-(fval_104)));
                                                f32 fval_106 = detail::readField<f32>(
                                                    detail::globalPtr(res_11), 0x54);
                                                u32 val_107 =
                                                    detail::readField<u32>(stack_buf.ptr(), 0x24);
                                                detail::writeField<u32>(stack_buf.ptr(), 0x5c,
                                                                        val_105);
                                                detail::writeField<u32>(stack_buf.ptr(), 0x60,
                                                                        val_107);
                                                detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                                                        (-(fval_106)));
                                                u32 val_108 =
                                                    detail::readField<u32>(stack_buf.ptr(), 0x28);
                                                detail::writeField<u32>(stack_buf.ptr(), 0x64,
                                                                        val_108);
                                                botw::abi::call<void>(
                                                    0x0344b4d4u, res_11,
                                                    detail::addOffset(stack_buf.ptr(), 0x68),
                                                    detail::addOffset(stack_buf.ptr(), 0x5c), 0x1u);
                                                f32 fval_110 =
                                                    detail::readField<f32>(stack_buf.ptr(), 0x68);
                                                f32 fval_111 =
                                                    detail::readField<f32>(stack_buf.ptr(), 0x6c);
                                                f32 fval_112 =
                                                    detail::readField<f32>(stack_buf.ptr(), 0x70);
                                                detail::writeField<f32>(
                                                    stack_buf.ptr(), 0x2c,
                                                    static_cast<f32>(fval_110 * 0.0500000007f));
                                                detail::writeField<f32>(
                                                    stack_buf.ptr(), 0x30,
                                                    static_cast<f32>(fval_111 * 0.0500000007f));
                                                u32 val_113 =
                                                    detail::readField<u32>(stack_buf.ptr(), 0x2c);
                                                u32 val_114 =
                                                    detail::readField<u32>(stack_buf.ptr(), 0x30);
                                                detail::writeField<u32>(stack_buf.ptr(), 0x5c,
                                                                        val_113);
                                                detail::writeField<f32>(
                                                    stack_buf.ptr(), 0x34,
                                                    static_cast<f32>(fval_112 * 0.0500000007f));
                                                u32 val_115 =
                                                    detail::readField<u32>(stack_buf.ptr(), 0x34);
                                                detail::writeField<u32>(stack_buf.ptr(), 0x60,
                                                                        val_114);
                                                detail::writeField<u32>(stack_buf.ptr(), 0x64,
                                                                        val_115);
                                                botw::abi::call<void>(
                                                    0x0344afc8u, res_11,
                                                    detail::addOffset(stack_buf.ptr(), 0x5c));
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
    }
}
BOTW_EXPORT(0x020c8cd8, &action_AnimalStop_calc__020c8cd8);

void action_AnmDrivenMoveAttack_calc__020d0b30(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x029504f4u, val_1);
    if (res_2 == 0x0u) {
        botw::abi::call<void>(0x022fa8e0u, self);
        u32 val_3 = detail::readField<u32>(self, 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10263a00u);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0294ffa8u, val_5, 0x0u, fval_4, fval_4, 3.14159274f);
        u32 val_7 = detail::readField<u32>(self, 0x0);
        u32 res_8 = botw::abi::call<u32>(0x02953430u, val_7,
                                         detail::addOffset(stack_buf.ptr(), 0x38), 0x0u, 0x0u);
        if (res_8 == 0x0u) {
            u32 val_9 = detail::readField<u32>(self, 0x0);
            u32 res_10 = botw::abi::call<u32>(0x02953484u, val_9, 0x0u, 0x0u, 0x0u);
            if (!(res_10 == 0x0u)) {
                u32 val_11 = detail::readField<u32>(self, 0x2c);
                u32 val_12 = detail::readField<u32>(self, 0x0);
                u32 val_13 = detail::readField<u32>(detail::globalPtr(val_11), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x0u);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x0u);
                detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x1u);
                detail::writeField<u8>(stack_buf.ptr(), 0x20, static_cast<u8>(0x0u));
                detail::writeField<u8>(stack_buf.ptr(), 0x34, static_cast<u8>(0x0u));
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0xffffffffu);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1u);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x1u);
                botw::abi::call<void>(0x0294cbccu, val_12, val_13,
                                      detail::addOffset(stack_buf.ptr(), 0xc));
            }
            return;
        } else {
            u32 val_14 = detail::readField<u32>(self, 0x34);
            u8 flag_15 = detail::readField<u8>(detail::globalPtr(val_14), 0x0);
            u32 val_16 = detail::readField<u32>(self, 0x2c);
            u32 mval_17 = 0u;
            if (static_cast<u32>(flag_15) == 0x0u) {
                mval_17 = 0x1u;
            } else {
                mval_17 = 0x101u;
            }
            u32 val_18 = detail::readField<u32>(self, 0x0);
            u32 val_19 = detail::readField<u32>(detail::globalPtr(val_16), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
            botw::abi::call<void>(0x0294d048u, val_18, val_19, mval_17,
                                  detail::addOffset(stack_buf.ptr(), 0x38), 0x0u, 0x1u, 0x1u, 0x0u,
                                  1.0f, 1.0f);
            return;
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x020d0b30, &action_AnmDrivenMoveAttack_calc__020d0b30);

void action_AnmTimingBackWalk_calc__020d2570(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x029534d8u, val_1, 0x2fu, 0x0u, 0x0u, 0x0u);
    if (res_2 == 0x0u) {
        botw::abi::call<void>(0x02100ad0u, self);
        u32 val_4 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x20), val_4);
        u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_7 * 0.00111111114f));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_8);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_10);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_9 * 0.00111111114f));
        u32 val_12 = detail::readField<u32>(self, 0x94);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_11 * 0.00111111114f));
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_14);
        f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
        botw::abi::call<void>(0x02b74230u, val_4, fval_15);
        u32 val_16 = detail::readField<u32>(self, 0x90);
        f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x0);
        botw::abi::call<void>(0x02b746c0u, val_4, fval_17);
        return;
    } else {
        botw::abi::call<void>(0x02100b2cu, self);
        return;
    }
}
BOTW_EXPORT(0x020d2570, &action_AnmTimingBackWalk_calc__020d2570);

void action_ArrowShootMoveForLargeObject_calc__020e84a0(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x100);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_2) == 0x0u)) {
        botw::abi::call<void>(0x020e3d54u, self);
    }
    botw::abi::call<void>(0x020e45dcu, self);
}
BOTW_EXPORT(0x020e84a0, &action_ArrowShootMoveForLargeObject_calc__020e84a0);

void action_AttackJumpToTarget_calc__020f31d4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    botw::abi::call<void>(0x022c00b4u, self);
    u32 val_2 = detail::readField<u32>(self, 0xa0);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (static_cast<u32>(flag_3) == 0x0u) {
        u32 val_4 = detail::readField<u32>(self, 0x88);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        f32 fres_7 = botw::abi::call<f32>(0x02b6c000u, val_5, val_6);
        u32 val_8 = detail::readField<u32>(self, 0x90);
        u32 val_9 = detail::readField<u32>(self, 0x8c);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
        u32 val_12 = detail::readField<u32>(self, 0x94);
        u32 val_13 = detail::readField<u32>(self, 0x0);
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
        botw::abi::call<void>(0x0294ffa8u, val_13, 0x0u, static_cast<f32>(fval_11 + fres_7),
                              static_cast<f32>(fval_10 + fres_7), fval_14);
    } else {
        u32 val_16 = detail::readField<u32>(self, 0x0);
        u32 res_17 = botw::abi::call<u32>(0x029534d8u, val_16, 0x16u, 0x0u, 0x0u, 0x0u);
        u8 flag_18 = detail::readField<u8>(self, 0xb);
        if (res_17 == 0x0u) {
            detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_18) | 0x4u)));
            u32 val_19 = detail::readField<u32>(self, 0x88);
            u32 val_20 = detail::readField<u32>(self, 0x0);
            u32 val_21 = detail::readField<u32>(detail::globalPtr(val_19), 0x0);
            f32 fres_22 = botw::abi::call<f32>(0x02b6c000u, val_20, val_21);
            u32 val_23 = detail::readField<u32>(self, 0x90);
            u32 val_24 = detail::readField<u32>(self, 0x8c);
            f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
            f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_24), 0x0);
            u32 val_27 = detail::readField<u32>(self, 0x94);
            u32 val_28 = detail::readField<u32>(self, 0x0);
            f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_27), 0x0);
            botw::abi::call<void>(0x0294ffa8u, val_28, 0x0u, static_cast<f32>(fval_26 + fres_22),
                                  static_cast<f32>(fval_25 + fres_22), fval_29);
        } else {
            u32 val_31 = detail::readField<u32>(self, 0x88);
            u32 val_32 = detail::readField<u32>(self, 0x0);
            detail::writeField<u8>(self, 0xb,
                                   static_cast<u8>((static_cast<u32>(flag_18) & 0xfffffffbu)));
            u32 val_33 = detail::readField<u32>(detail::globalPtr(val_31), 0x0);
            f32 fres_34 = botw::abi::call<f32>(0x02b6c000u, val_32, val_33);
            u32 val_35 = detail::readField<u32>(self, 0x90);
            u32 val_36 = detail::readField<u32>(self, 0x8c);
            f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_35), 0x0);
            f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_36), 0x0);
            u32 val_39 = detail::readField<u32>(self, 0x94);
            u32 val_40 = detail::readField<u32>(self, 0x0);
            f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_39), 0x0);
            botw::abi::call<void>(0x0294ffa8u, val_40, 0x0u, static_cast<f32>(fval_38 + fres_34),
                                  static_cast<f32>(fval_37 + fres_34), fval_41);
        }
    }
    u32 val_45 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10263a00u);
    u32 res_46 = botw::abi::call<u32>(0x02953430u, val_45, detail::addOffset(stack_buf.ptr(), 0x38),
                                      0x0u, 0x0u);
    u32 val_47 = detail::readField<u32>(self, 0x0);
    if (res_46 == 0x0u) {
        u32 res_48 = botw::abi::call<u32>(0x02953484u, val_47, 0x0u, 0x0u, 0x0u);
        if (!(res_48 == 0x0u)) {
            u32 val_49 = detail::readField<u32>(self, 0x88);
            u32 val_50 = detail::readField<u32>(self, 0x0);
            u32 val_51 = detail::readField<u32>(detail::globalPtr(val_49), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x1u);
            detail::writeField<u8>(stack_buf.ptr(), 0x34, static_cast<u8>(0x0u));
            detail::writeField<u8>(stack_buf.ptr(), 0x20, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x0u);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x1u);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0xffffffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1u);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x0u);
            botw::abi::call<void>(0x0294cbccu, val_50, val_51,
                                  detail::addOffset(stack_buf.ptr(), 0xc));
        }
        return;
    } else {
        u32 val_52 = detail::readField<u32>(self, 0x88);
        u32 val_53 = detail::readField<u32>(detail::globalPtr(val_52), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0294d048u, val_47, val_53, 0x2u,
                              detail::addOffset(stack_buf.ptr(), 0x38), 0x0u, 0x1u, 0x1u, 0x0u,
                              1.0f, 1.0f);
        return;
    }
}
BOTW_EXPORT(0x020f31d4, &action_AttackJumpToTarget_calc__020f31d4);

void action_BackFlip_calc__020f7c50(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x89);
    if (!(static_cast<u32>(flag_1) == 0x0u)) {
        u8 flag_2 = detail::readField<u8>(self, 0x88);
        if (!(static_cast<u32>(flag_2) != 0x0u)) {
            u32 res_3 = botw::abi::call<u32>(0x020f7874u, self);
            u32 mval_7 = 0u;
            if (res_3 == 0x0u) {
                mval_7 = 0x1u;
            } else {
                u32 val_4 = detail::readField<u32>(self, 0x0);
                f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x260);
                u32 mval_6 = 0u;
                if (static_cast<f64>(fval_5) < static_cast<f64>(0.0f)) {
                    mval_6 = 0x1u;
                } else {
                    mval_6 = 0x0u;
                }
                mval_7 = mval_6;
            }
            detail::writeField<u8>(self, 0x88, static_cast<u8>(mval_7));
        }
    }
    u32 val_8 = detail::readField<u32>(self, 0x60);
    u32 gval_9 = detail::readGlobal<u32>(0x104877e8u);
    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
    if (!(gval_9 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104877e8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104877e4u), 0x0, 0x1001f87cu);
    }
    u32 mval_13 = 0u;
    if (val_10 == 0x0u) {
        mval_13 = 0x0u;
    } else {
        u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(val_10), 0x0, 0xc, 0x104877e4u);
        u32 mval_12 = 0u;
        if (res_11 != 0x0u) {
            mval_12 = val_10;
        } else {
            mval_12 = 0x0u;
        }
        mval_13 = mval_12;
    }
    if (!(mval_13 == 0x0u)) {
        if (!((mval_13 + 0x4u) == 0x0u)) {
            u32 val_14 = detail::readField<u32>(self, 0x0);
            f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x204);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_15);
            f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_14), 0x214);
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_16);
            f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_14), 0x224);
            u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_18);
            u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_19);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_17);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_20);
            botw::abi::call<void>(0x02b460c8u, (mval_13 + 0x4u),
                                  detail::addOffset(stack_buf.ptr(), 0x14));
            f32 fval_22 = detail::readField<f32>(detail::globalPtr((mval_13 + 0x4u)), 0x78);
            if (!(static_cast<f64>(fval_22) > static_cast<f64>(0.0f))) {
                detail::setFinished(self);
            }
        }
    }
    botw::abi::call<void>(0x020ebf44u, self);
}
BOTW_EXPORT(0x020f7c50, &action_BackFlip_calc__020f7c50);

void action_Bolt_calc__0211cee4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x3c);
    if (!(static_cast<u32>(flag_1) == 0x0u)) {
        u32 val_2 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10026afcu);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x330);
        u32 res_4 =
            botw::abi::call<u32>(0x039860ecu, val_3, detail::addOffset(stack_buf.ptr(), 0x14));
        if (!(static_cast<u32>(static_cast<s32>(res_4) >> 16) == 0xffffffffu)) {
            if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_4))) == 0xffffffffu)) {
                u32 val_5 = detail::readField<u32>(self, 0x0);
                u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x330);
                u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x1c);
                u32 mval_10 = 0u;
                if (static_cast<u32>(static_cast<s32>(res_4) >> 16) >= val_7) {
                    mval_10 = 0x0u;
                } else {
                    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0x24);
                    u32 val_9 = detail::readGuest<u32>(
                        ((static_cast<u32>(static_cast<s32>(res_4) >> 16) << 2u) & 0xfffffffcu) +
                        val_8);
                    mval_10 = val_9;
                }
                u32 val_11 = detail::readField<u32>(detail::globalPtr(mval_10), 0x0);
                detail::vcallAt<void>(detail::globalPtr(val_11), 0x74, 0x1b4,
                                      static_cast<u32>(static_cast<s32>(static_cast<s16>(res_4))),
                                      0x0u);
            }
        }
        detail::writeField<u8>(self, 0x3c, static_cast<u8>(0x0u));
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x20));
        detail::vcallWithThis<void>(self, 0x40, 0x1c, detail::addOffset(self, 0x20));
    }
    u32 val_15 = detail::readField<u32>(self, 0x10);
    u8 flag_16 = detail::readField<u8>(detail::globalPtr(val_15), 0x0);
    if (!(static_cast<u32>(flag_16) != 0x0u)) {
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        u32 val_17 = detail::readField<u32>(self, 0x18);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        if (val_17 == 0xffffffffu) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            u32 val_19 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x0378a374u, val_19, 0x0u);
        } else {
            u32 val_21 = detail::readField<u32>(self, 0x14);
            u32 res_22 = botw::abi::call<u32>(0x0378d87cu, val_21);
            u32 val_24 = detail::readField<u32>(self, 0x14);
            u32 val_25 = detail::readField<u32>(self, 0x18);
            u32 res_26 = botw::abi::call<u32>(0x0378d8dcu, val_24, val_25,
                                              static_cast<u32>(detail::readField<u8>(self, 0x1c)));
            u32 mval_31 = 0u;
            if (res_26 == 0x0u) {
                mval_31 = 0x0u;
            } else {
                u32 gval_27 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_27 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10026a9cu);
                }
                u32 res_28 =
                    detail::vcallAt<u32>(detail::globalPtr(res_26), 0xe8, 0xc, 0x10485cdcu);
                u32 mval_29 = 0u;
                if (res_28 != 0x0u) {
                    mval_29 = res_26;
                } else {
                    mval_29 = 0x0u;
                }
                u32 res_30 = botw::abi::call<u32>(0x031f9dc0u,
                                                  detail::addOffset(stack_buf.ptr(), 0x8), mval_29);
                mval_31 = res_30;
            }
            if (res_22 == 0x0u) {
                if (mval_31 == 0x0u) {
                    u32 val_32 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x0378a374u, val_32, 0x0u);
                } else {
                    u32 res_34 =
                        botw::abi::call<u32>(0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!(res_34 == 0x0u)) {
                        u32 val_35 = detail::readField<u32>(self, 0x0);
                        botw::abi::call<void>(0x0378a374u, val_35, 0x0u);
                    }
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_22);
                if (mval_31 == 0x0u) {
                    u32 val_38 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x0378a374u, val_38, 0x0u);
                } else {
                    u32 res_40 =
                        botw::abi::call<u32>(0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!(res_40 == 0x0u)) {
                        u32 val_41 = detail::readField<u32>(self, 0x0);
                        botw::abi::call<void>(0x0378a374u, val_41, 0x0u);
                    }
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    }
}
BOTW_EXPORT(0x0211cee4, &action_Bolt_calc__0211cee4);

void action_BowChildDeviceAppear_calc__02127530(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x18);
    if (static_cast<u32>(flag_1) != 0x0u) {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x1c));
        f32 fval_3 = detail::readField<f32>(self, 0x1c);
        if (!(static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f))) {
            detail::setFinished(self);
        }
        return;
    } else {
        u32 val_4 = detail::readField<u32>(self, 0x14);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        detail::writeField<f32>(self, 0x1c, fval_6);
        detail::writeField<f32>(self, 0x24, -1.0f);
        detail::writeField<f32>(self, 0x20, fval_6);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0xf4);
        if (!(val_7 == 0x0u)) {
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x1f8);
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_5), 0x1fc);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_8);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_9);
            f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_5), 0x208);
            f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_5), 0x20c);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_10);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_11);
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_5), 0x218);
            f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_5), 0x21c);
            detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_13);
            detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_14);
            f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_5), 0x200);
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_15);
            f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_5), 0x210);
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_17);
            f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_5), 0x220);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_18);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_12);
            detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_19);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_16);
            if (static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                 static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))) >
                static_cast<f64>(0.0f)) {
                f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                u32 val_23 = detail::readField<u32>(self, 0x10);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x8,
                    static_cast<f32>(
                        fval_20 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                        static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(
                        fval_21 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                        static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_22 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                        static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12))))))))))) *
                                0.5f))));
                f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x8,
                    static_cast<f32>(
                        static_cast<f32>(
                            fval_20 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_18),
                                                              static_cast<f64>(fval_18),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_12 * fval_12))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_18),
                                                              static_cast<f64>(fval_18),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_12 * fval_12))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))) *
                                    0.5f))) *
                        fval_24));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(
                        static_cast<f32>(
                            fval_21 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_18),
                                                              static_cast<f64>(fval_18),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_12 * fval_12))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_18),
                                                              static_cast<f64>(fval_18),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_12 * fval_12))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))) *
                                    0.5f))) *
                        fval_24));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        static_cast<f32>(
                            fval_22 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_18),
                                                              static_cast<f64>(fval_18),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_12 * fval_12))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(fval_16),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_18),
                                                              static_cast<f64>(fval_18),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_12 * fval_12))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))) *
                                    0.5f))) *
                        fval_24));
            } else {
                u32 val_25 = detail::readField<u32>(self, 0x10);
                f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_25), 0x0);
                f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_16 * fval_26));
                detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_27 * fval_26));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_28 * fval_26));
            }
            botw::abi::call<void>(0x03489708u, val_7, detail::addOffset(stack_buf.ptr(), 0x8),
                                  1.1920929e-07f);
            botw::abi::call<void>(0x0348cfa4u, val_7, 0.0f);
        }
        u32 val_36 = detail::readField<u32>(self, 0x0);
        detail::writeField<u8>(self, 0x18, static_cast<u8>(0x1u));
        botw::abi::call<void>(0x0383ec68u, val_36, 0x19u, 0x1u, 0x0u);
        return;
    }
}
BOTW_EXPORT(0x02127530, &action_BowChildDeviceAppear_calc__02127530);

void action_BowChildReflectBullet_calc__0212cc20(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x5c);
    if (!(static_cast<u32>(flag_1) == 0x0u)) {
        u32 val_2 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0359baa8u, val_2, 0x100282bcu, 0x0u);
        detail::writeField<u8>(self, 0x5c, static_cast<u8>(0x0u));
    }
    u32 val_4 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x6c), val_4);
    u32 val_6 = detail::readField<u32>(self, 0x3c);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_7);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_8);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_6), 0x8);
    u32 val_10 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_9);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_11);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x214);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_12);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_10), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_13 - fval_15));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_14 - fval_16));
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_17);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_19 - fval_17));
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                       static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))) >
          static_cast<f64>(0.0f))) {
    } else {
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_21 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                            static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_18 * fval_18))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_22 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                            static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_18 * fval_18))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_23 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                            static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_18 * fval_18))))))))))) *
                        0.5f))));
    }
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, -1.57079637f);
    botw::abi::call<void>(0x020344ecu, detail::addOffset(stack_buf.ptr(), 0x38),
                          detail::addOffset(stack_buf.ptr(), 0x20));
    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x48);
    f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x44);
    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x54);
    f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
    f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x50);
    f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x58);
    detail::writeField<f32>(
        stack_buf.ptr(), 0xc,
        static_cast<f32>(std::fma(static_cast<f64>(fval_36), static_cast<f64>(fval_35),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_32), static_cast<f64>(fval_31),
                                      static_cast<f64>(static_cast<f32>(fval_29 * fval_28))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x8,
        static_cast<f32>(std::fma(static_cast<f64>(fval_38), static_cast<f64>(fval_35),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_33), static_cast<f64>(fval_31),
                                      static_cast<f64>(static_cast<f32>(fval_30 * fval_28))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x10,
        static_cast<f32>(std::fma(static_cast<f64>(fval_39), static_cast<f64>(fval_35),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_37), static_cast<f64>(fval_31),
                                      static_cast<f64>(static_cast<f32>(fval_34 * fval_28))))))));
    botw::abi::call<void>(0x02b808c8u, detail::addOffset(self, 0x6c),
                          detail::addOffset(stack_buf.ptr(), 0x8), 0.159999996f, 0.0599999987f,
                          0.00100000005f);
    u32 val_41 = detail::readField<u32>(self, 0x58);
    if (val_41 < 0x1u) {
        botw::abi::call<void>(0x0212be78u, self, detail::addOffset(stack_buf.ptr(), 0x5c));
        botw::abi::call<void>(0x0212c1b0u, self, detail::addOffset(stack_buf.ptr(), 0x5c), 0x1u);
        botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x60));
        u32 val_44 = detail::readField<u32>(self, 0x10);
        f32 fval_45 = detail::readField<f32>(self, 0x54);
        f32 fval_46 = detail::readField<f32>(detail::globalPtr(val_44), 0x0);
        f32 fval_47 = detail::readField<f32>(self, 0x60);
        detail::writeField<f32>(
            self, 0x54,
            static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_46 - fval_45)),
                                      static_cast<f64>(0.100000001f), static_cast<f64>(fval_45))));
        if (static_cast<f64>(fval_47) > static_cast<f64>(1.1920929e-07f)) {
            return;
        } else {
            detail::writeField<u32>(self, 0x58, 0x1u);
            detail::writeField<f32>(self, 0x68, -1.0f);
            detail::writeField<f32>(self, 0x60, 40.0f);
            detail::writeField<f32>(self, 0x64, 40.0f);
            return;
        }
    } else {
        if (val_41 == 0x1u) {
            f32 fval_48 = detail::readField<f32>(self, 0x54);
            detail::writeField<f32>(
                self, 0x54,
                static_cast<f32>(
                    std::fma(static_cast<f64>(static_cast<f32>(0.0500000007f - fval_48)),
                             static_cast<f64>(0.100000001f), static_cast<f64>(fval_48))));
            botw::abi::call<void>(0x0212be78u, self, detail::addOffset(stack_buf.ptr(), 0x2c));
            botw::abi::call<void>(0x0212c1b0u, self, detail::addOffset(stack_buf.ptr(), 0x2c),
                                  0x1u);
            botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x60));
            f32 fval_51 = detail::readField<f32>(self, 0x60);
            if (static_cast<f64>(fval_51) > static_cast<f64>(1.1920929e-07f)) {
                return;
            } else {
                f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                detail::writeField<f32>(self, 0xc0, fval_52);
                f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                detail::writeField<f32>(self, 0xb8, fval_53);
                detail::writeField<f32>(self, 0xbc, fval_54);
                detail::writeField<u32>(self, 0x58, 0x2u);
                return;
            }
        } else {
            if (val_41 == 0x2u) {
                botw::abi::call<void>(0x0212c1b0u, self, 0x10549dd0u, 0x0u);
                botw::abi::call<void>(0x0212c370u, self);
                botw::abi::call<void>(0x0212c9bcu, self);
                return;
            } else {
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0212cc20, &action_BowChildReflectBullet_calc__0212cc20);

void action_ChangePostureWithAS_calc__02137fdc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    u32 res_10 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    if (!(res_10 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x02137fdc, &action_ChangePostureWithAS_calc__02137fdc);

void action_CheckExistenceOfParticipant_calc__0213d900(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x1c0u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            u32 gval_3 = detail::readGlobal<u32>(0x1046d3acu);
            u32 res_4 = botw::abi::call<u32>(0x031cb9ecu, gval_3);
            if (!(res_4 == 0x0u)) {
                u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0xe8);
                if (!(val_5 == 0x0u)) {
                    u32 res_6 =
                        botw::abi::call<u32>(0x031b14dcu, val_5, detail::addOffset(self, 0x10),
                                             detail::addOffset(self, 0x18));
                    if (res_6 != 0x0u) {
                        u32 res_7 = botw::abi::call<u32>(0x0378da88u, res_6);
                        if (!(res_7 == 0x0u)) {
                            detail::setFinished(self);
                            u8 flag_8 = detail::readField<u8>(self, 0xb);
                            detail::writeField<u8>(
                                self, 0xb, static_cast<u8>((static_cast<u32>(flag_8) | 0x4u)));
                        }
                    } else {
                        detail::writeField<u32>(
                            stack_buf.ptr(), 0x8,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14)));
                        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x80u);
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x8));
                        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                        u8 gflag_11 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_10), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_11)));
                        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x80u);
                        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10263950u);
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1002af10u);
                        detail::writeField<u32>(
                            stack_buf.ptr(), 0x94,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xa0)));
                        botw::abi::call<void>(0x030b0fbcu,
                                              detail::addOffset(stack_buf.ptr(), 0x94));
                        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x94);
                        detail::writeField<u8>(detail::globalPtr(val_13), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_11)));
                        u32 val_14 = detail::readField<u32>(self, 0x0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x1002af10u);
                        botw::abi::call<void>(0x031f6aa0u, val_14,
                                              detail::addOffset(stack_buf.ptr(), 0x8),
                                              detail::addOffset(stack_buf.ptr(), 0x94));
                        detail::writeField<u32>(stack_buf.ptr(), 0x124, 0x10263950u);
                        detail::writeField<u32>(
                            stack_buf.ptr(), 0x120,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x12c)));
                        detail::writeField<u32>(stack_buf.ptr(), 0x128, 0x80u);
                        botw::abi::call<void>(0x030b0fbcu,
                                              detail::addOffset(stack_buf.ptr(), 0x120));
                        u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x120);
                        detail::writeField<u8>(detail::globalPtr(val_17), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_11)));
                        u32 val_18 = detail::readField<u32>(self, 0x0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x124, 0x1002af10u);
                        botw::abi::call<void>(0x031f6c6cu, val_18,
                                              detail::addOffset(stack_buf.ptr(), 0x120));
                        detail::setFailed(self);
                        u8 flag_20 = detail::readField<u8>(self, 0xb);
                        detail::writeField<u8>(self, 0xb,
                                               static_cast<u8>((static_cast<u32>(flag_20) | 0x4u)));
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0213d900, &action_CheckExistenceOfParticipant_calc__0213d900);

void action_ChuchuCommonDownTimer_calc__02144068(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0221da14u, self);
    f32 fval_1 = detail::readField<f32>(self, 0x20);
    if (!(!(static_cast<f64>(fval_1) > static_cast<f64>(0.0f)))) {
        botw::abi::call<void>(0x0379241cu, detail::addOffset(self, 0x20), -1.0f);
        f32 fval_3 = detail::readField<f32>(self, 0x20);
        if (!(static_cast<f64>(fval_3) > static_cast<f64>(0.0f))) {
            botw::abi::call<void>(0x0221da90u, self);
        }
    }
}
BOTW_EXPORT(0x02144068, &action_ChuchuCommonDownTimer_calc__02144068);

void action_ClosePouchAddStockNum_calc__021469c8(ksys::act::ai::ActionBase* self) {
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (res_1 != 0x0u) {
        return;
    } else {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (res_2 != 0x0u) {
            return;
        } else {
            u8 flag_3 = detail::readField<u8>(self, 0x10);
            if (static_cast<u32>(flag_3) == 0x0u) {
                u32 res_4 = botw::abi::call<u32>(0x0307d0b8u, res_2);
                if (res_4 != 0x0u) {
                    u32 res_5 = botw::abi::call<u32>(0x0307d290u, res_4);
                    detail::writeField<u8>(self, 0x10, static_cast<u8>(res_5));
                    u32 gval_6 = detail::readGlobal<u32>(0x1047b054u);
                    if (!(gval_6 == 0x0u)) {
                        u32 res_7 = botw::abi::call<u32>(0x035fd78cu, gval_6);
                        if (!(res_7 == 0x0u)) {
                            botw::abi::call<void>(0x035feca4u, gval_6, 0x0u);
                        }
                    }
                    return;
                } else {
                    detail::setFailed(self);
                    u8 flag_8 = detail::readField<u8>(self, 0xb);
                    detail::writeField<u8>(self, 0xb,
                                           static_cast<u8>((static_cast<u32>(flag_8) | 0x4u)));
                    return;
                }
            } else {
                u32 gval_9 = detail::readGlobal<u32>(0x1047b054u);
                u32 mval_13 = 0u;
                if (gval_9 == 0x0u) {
                    mval_13 = res_2;
                } else {
                    u32 res_10 = botw::abi::call<u32>(0x035fd78cu, gval_9);
                    u32 mval_12 = 0u;
                    if (res_10 == 0x0u) {
                        mval_12 = res_10;
                    } else {
                        u32 res_11 = botw::abi::call<u32>(0x035feca4u, gval_9, 0x0u);
                        mval_12 = res_11;
                    }
                    mval_13 = mval_12;
                }
                u32 res_14 = botw::abi::call<u32>(0x0307cf5cu, mval_13);
                if (res_14 != 0x0u) {
                    return;
                } else {
                    if (gval_9 == 0x0u) {
                        detail::setFinished(self);
                        u8 flag_15 = detail::readField<u8>(self, 0xb);
                        detail::writeField<u8>(self, 0xb,
                                               static_cast<u8>((static_cast<u32>(flag_15) | 0x4u)));
                        return;
                    } else {
                        u32 res_16 = botw::abi::call<u32>(0x035fd78cu, gval_9);
                        if (res_16 != 0x0u) {
                            return;
                        } else {
                            detail::setFinished(self);
                            u8 flag_17 = detail::readField<u8>(self, 0xb);
                            detail::writeField<u8>(
                                self, 0xb, static_cast<u8>((static_cast<u32>(flag_17) | 0x4u)));
                            return;
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x021469c8, &action_ClosePouchAddStockNum_calc__021469c8);

void action_CreateGanonChemicalPillar_calc__0214d2c8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(self, 0x2c));
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(self, 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        u32 mval_19 = 0u;
        if (val_2 == 0xffffffffu) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            u32 val_4 = detail::readField<u32>(self, 0x0);
            mval_19 = (val_4 + 0x1f8u);
        } else {
            u32 val_5 = detail::readField<u32>(self, 0x2c);
            u32 res_6 = botw::abi::call<u32>(0x0378d87cu, val_5);
            u32 val_8 = detail::readField<u32>(self, 0x2c);
            u32 val_9 = detail::readField<u32>(self, 0x30);
            u32 res_10 = botw::abi::call<u32>(0x0378d8dcu, val_8, val_9,
                                              static_cast<u32>(detail::readField<u8>(self, 0x34)));
            if (!(res_10 == 0x0u)) {
                u32 gval_11 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_11 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x1002e02cu);
                }
                u32 res_12 =
                    detail::vcallAt<u32>(detail::globalPtr(res_10), 0xe8, 0xc, 0x10485cdcu);
                u32 mval_13 = 0u;
                if (res_12 != 0x0u) {
                    mval_13 = res_10;
                } else {
                    mval_13 = 0x0u;
                }
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                      mval_13);
            }
            u32 mval_18 = 0u;
            if (res_6 == 0x0u) {
                u32 val_15 = detail::readField<u32>(self, 0x0);
                mval_18 = (val_15 + 0x1f8u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_6);
                u32 val_17 = detail::readField<u32>(self, 0x0);
                mval_18 = (val_17 + 0x1f8u);
            }
            mval_19 = mval_18;
        }
        f32 fval_20 = detail::readField<f32>(detail::globalPtr(mval_19), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_20);
        f32 fval_21 = detail::readField<f32>(detail::globalPtr(mval_19), 0x1c);
        f32 fval_22 = detail::readField<f32>(detail::globalPtr(mval_19), 0x2c);
        u32 val_23 = detail::readField<u32>(self, 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_22);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_21 + 1.0f));
        f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
        f32 gfval_25 = detail::readGlobal<f32>(0x10549810u);
        f32 gfval_26 = detail::readGlobal<f32>(0x10549814u);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_24);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, gfval_25);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, gfval_26);
        f32 gfval_27 = detail::readGlobal<f32>(0x10549818u);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, gfval_27);
        f32 gfval_29 = detail::readGlobal<f32>(0x1054981cu);
        f32 gfval_30 = detail::readGlobal<f32>(0x10549820u);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_28);
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, gfval_29);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, gfval_30);
        f32 gfval_31 = detail::readGlobal<f32>(0x10549824u);
        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_24);
        detail::writeField<f32>(stack_buf.ptr(), 0x48, fval_32);
        f32 gfval_33 = detail::readGlobal<f32>(0x10549828u);
        f32 gfval_34 = detail::readGlobal<f32>(0x1054982cu);
        detail::writeField<f32>(stack_buf.ptr(), 0x44, gfval_31);
        detail::writeField<f32>(stack_buf.ptr(), 0x4c, gfval_33);
        detail::writeField<f32>(stack_buf.ptr(), 0x50, gfval_34);
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 gfval_36 = detail::readGlobal<f32>(0x10549830u);
        detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_35);
        detail::writeField<f32>(stack_buf.ptr(), 0x54, gfval_36);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_24);
        botw::abi::call<void>(0x030e0e24u, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x2c), 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x20), 0x0u, 0x0u, 0xffffffffu);
        u32 val_38 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0378a24cu, val_38, 0x0u);
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    }
}
BOTW_EXPORT(0x0214d2c8, &action_CreateGanonChemicalPillar_calc__0214d2c8);

void action_DamagedTurn_calc__0214eec8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x50), val_1);
    u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x54);
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x50);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x58);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_5)));
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_7)));
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_9);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_10);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_8)));
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_13);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_14);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_12);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_11);
    f32 fmv_20 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_20 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                  static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))));
    } else {
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_15 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_16 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_17 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                        0.5f))));
        fmv_20 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                      static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_11 * fval_11))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                     static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                    0.5f)));
    }
    u32 val_21 = detail::readField<u32>(self, 0x0);
    if (!(static_cast<f64>(fmv_20) < static_cast<f64>(1.1920929e-07f))) {
    } else {
        f32 gfval_22 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_23 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_22);
        f32 gfval_24 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_23);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_24);
    }
    u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_27);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_28);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_26);
    botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x30), val_21);
    u32 val_29 = detail::readField<u32>(self, 0x10);
    f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_29), 0x0);
    u32 val_31 = detail::readField<u32>(self, 0x14);
    f32 fval_32 = detail::readField<f32>(detail::globalPtr(val_31), 0x0);
    botw::abi::call<void>(0x02b7fe28u, detail::addOffset(self, 0x30), detail::addOffset(self, 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x2c), 0x1u, fval_32, fval_30,
                          static_cast<f32>(fval_30 * 0.100000001f));
    u32 val_34 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b81574u, detail::addOffset(self, 0x30), val_34);
    f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    u32 val_36 = detail::readField<u32>(self, 0x18);
    f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, (-(fval_35)));
    u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    u32 val_40 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, (-(fval_37)));
    u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, (-(fval_38)));
    u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_41);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_42);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_39);
    f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_36), 0x0);
    botw::abi::call<void>(0x02b74230u, val_40, fval_43);
    u32 res_45 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    if (!(res_45 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x0214eec8, &action_DamagedTurn_calc__0214eec8);

void action_DeleteInGround_calc__02152120(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            u32 val_3 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x20), val_3);
            u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_4);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
            f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
            detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                    static_cast<f32>(fval_6 * 0.00111111114f));
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                    static_cast<f32>(fval_8 * 0.00111111114f));
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_9);
            detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                    static_cast<f32>(fval_10 * 0.00111111114f));
            u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_11);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_12);
            botw::abi::call<void>(0x02b74230u, val_3, 0.0f);
            botw::abi::call<void>(0x02b746c0u, val_3, 0.0f);
            u32 res_14 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
            if (!(res_14 == 0x0u)) {
                u32 val_15 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x0378a374u, val_15, 0x0u);
                detail::setFinished(self);
            }
        }
    }
}
BOTW_EXPORT(0x02152120, &action_DeleteInGround_calc__02152120);

void action_DeletePorchItemIncludeEquip_calc__02152690(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x1c);
    if (static_cast<u32>(flag_1) != 0x0u) {
        u8 flag_2 = detail::readField<u8>(self, 0x1d);
        if (static_cast<u32>(flag_2) == 0x0u) {
            detail::setFinished(self);
        } else {
            u32 gval_3 = detail::readGlobal<u32>(0x10463708u);
            u32 res_4 = botw::abi::call<u32>(0x02a155e0u, gval_3);
            if (!(res_4 == 0x0u)) {
                u32 gval_5 = detail::readGlobal<u32>(0x10463f38u);
                u32 res_6 = botw::abi::call<u32>(0x02d497c4u, gval_5);
                if (!(res_6 == 0x0u)) {
                    botw::abi::call<void>(0x030bb668u, (res_6 + 0x858u));
                    u32 val_8 = detail::readField<u32>(detail::globalPtr((res_6 + 0x858u)), 0x3c);
                    detail::writeField<u32>(detail::globalPtr((res_6 + 0x858u)), 0x3c,
                                            (val_8 | 0x20u));
                    botw::abi::call<void>(0x030bb69cu, (res_6 + 0x858u));
                }
                detail::setFinished(self);
            }
        }
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x02152690, &action_DeletePorchItemIncludeEquip_calc__02152690);

void action_DemoSweep_calc__0215a378(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 gval_2 = detail::readGlobal<u32>(0x10486e3cu);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x274);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 1.0f);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486e3cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487328u), 0x0, 0x10030afcu);
    }
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0xc, 0x10487328u);
    if (!(res_4 == 0x0u)) {
        if (!(val_1 == 0x0u)) {
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x53c);
            if (!(val_5 == 0x0u)) {
                u32 gval_6 = detail::readGlobal<u32>(0x10486ce0u);
                if (!(gval_6 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10486ce0u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10486cdcu), 0x0, 0x10030b1cu);
                }
                u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_5), 0xc, 0x14, 0x10486cdcu);
                if (!(res_7 == 0x0u)) {
                    if (!(val_5 == 0x0u)) {
                        f32 fres_8 = botw::abi::call<f32>(0x03491480u, val_5);
                        u32 val_9 = detail::readField<u32>(self, 0x10);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, fres_8);
                        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
                        const f32 step = fval_10 > 0.0f ? fval_3 / fval_10 : 1.0f;
                        u32 res_12 = botw::abi::call<u32>(
                            0x02034490u, detail::addOffset(stack_buf.ptr(), 0x8), fval_3, step);

                        botw::abi::call<void>(0x03491400u, val_5,
                                              detail::readField<f32>(stack_buf.ptr(), 0x8));
                        if (!(res_12 == 0x0u)) {
                            detail::setFinished(self);
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0215a378, &action_DemoSweep_calc__0215a378);

void action_DoorOpenAndClose_calc__02163bdc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    if (res_1 == 0x0u) {
        u32 val_2 = detail::readField<u32>(self, 0x18);
        if (!(val_2 == 0x0u)) {
            u32 res_3 = botw::abi::call<u32>(0x0378de50u, val_2, 0x0u, 0x0u);
            u32 gval_4 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_4 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10032d90u);
            }
            if (!(res_3 == 0x0u)) {
                u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xe8, 0xc, 0x10485cdcu);
                if (!(res_5 == 0x0u)) {
                    if (!(res_3 == 0x0u)) {
                        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                        botw::abi::call<void>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x8));
                        u32 res_7 = botw::abi::call<u32>(0x02d3f64cu,
                                                         detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        if (!(res_7 == 0x0u)) {
                            u32 val_9 = detail::readField<u32>(self, 0x0);
                            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x394);
                            u32 val_11 = detail::readField<u32>(detail::globalPtr(res_3), 0x394);
                            if (!(val_10 == 0x0u)) {
                                if (!(val_11 == 0x0u)) {
                                    botw::abi::call<void>(0x0370e494u, val_10, val_11, 0x0u, 0x0u,
                                                          0x0u, 0x0u);
                                }
                            }
                        }
                    }
                }
            }
        }
        return;
    } else {
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x02163bdc, &action_DoorOpenAndClose_calc__02163bdc);

void action_DragonItemShootUp_calc__0216b698(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xe0u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            u32 val_3 = detail::readField<u32>(self, 0x0);
            u8 flag_4 = detail::readField<u8>(self, 0x30);
            if (static_cast<u32>(flag_4) != 0x0u) {
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                u32 res_6 = botw::abi::call<u32>(0x03488b40u,
                                                 detail::addOffset(stack_buf.ptr(), 0x98), val_5);
                u8 flag_7 = detail::readField<u8>(self, 0x31);
                if (static_cast<u32>(flag_7) == 0x0u) {
                    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x9c);
                    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xa0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_8);
                    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x98);
                    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_10);
                    u32 res_11 = botw::abi::call<u32>(0x020175c4u, res_6);
                    u32 val_12 = detail::readField<u32>(self, 0x14);
                    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
                    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                            static_cast<f32>(fval_13 * fval_14));
                    f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
                    u32 val_17 = detail::readField<u32>(self, 0x18);
                    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                            static_cast<f32>(fval_15 * fval_16));
                    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                            static_cast<f32>(fval_18 * fval_19));
                    botw::abi::call<void>(0x020175c4u, res_11);
                    u32 val_20 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                    botw::abi::call<void>(0x03489708u, val_20,
                                          detail::addOffset(stack_buf.ptr(), 0x14), 1.1920929e-07f);
                    u8 flag_22 = detail::readField<u8>(self, 0x31);
                    if (static_cast<u32>(flag_22) == 0x0u) {
                        detail::setFailed(self);
                        u32 val_23 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                        botw::abi::call<void>(0x03488b40u, detail::addOffset(stack_buf.ptr(), 0x74),
                                              val_23);
                        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                        detail::writeField<f32>(self, 0x34, fval_24);
                        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                        detail::writeField<f32>(self, 0x38, fval_25);
                        detail::writeField<f32>(self, 0x3c, fval_26);
                    } else {
                        detail::setFinished(self);
                        u32 val_27 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                        botw::abi::call<void>(0x03488b40u, detail::addOffset(stack_buf.ptr(), 0x74),
                                              val_27);
                        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                        detail::writeField<f32>(self, 0x3c, fval_28);
                        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                        detail::writeField<f32>(self, 0x38, fval_29);
                        detail::writeField<f32>(self, 0x34, fval_30);
                    }
                } else {
                    f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x9c);
                    f32 fval_32 = detail::readField<f32>(self, 0x38);
                    if (static_cast<f64>(static_cast<f32>(fval_31 * fval_32)) >
                        static_cast<f64>(0.0f)) {
                        u32 val_33 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                        botw::abi::call<void>(0x03488b40u, detail::addOffset(stack_buf.ptr(), 0x74),
                                              val_33);
                        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                        detail::writeField<f32>(self, 0x34, fval_34);
                        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                        detail::writeField<f32>(self, 0x38, fval_35);
                        detail::writeField<f32>(self, 0x3c, fval_36);
                    } else {
                        u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x9c);
                        u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0xa0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_37);
                        u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x98);
                        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_38);
                        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_39);
                        u32 res_40 = botw::abi::call<u32>(0x020175c4u, res_6);
                        u32 val_41 = detail::readField<u32>(self, 0x14);
                        f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                        f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_41), 0x0);
                        f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                                static_cast<f32>(fval_42 * fval_43));
                        f32 fval_45 = detail::readField<f32>(detail::globalPtr(val_41), 0x0);
                        u32 val_46 = detail::readField<u32>(self, 0x18);
                        f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                                static_cast<f32>(fval_44 * fval_45));
                        f32 fval_48 = detail::readField<f32>(detail::globalPtr(val_46), 0x0);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                                static_cast<f32>(fval_47 * fval_48));
                        botw::abi::call<void>(0x020175c4u, res_40);
                        u32 val_49 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                        botw::abi::call<void>(0x03489708u, val_49,
                                              detail::addOffset(stack_buf.ptr(), 0x14),
                                              1.1920929e-07f);
                        u8 flag_51 = detail::readField<u8>(self, 0x31);
                        if (static_cast<u32>(flag_51) == 0x0u) {
                            detail::setFailed(self);
                            u32 val_52 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                            botw::abi::call<void>(0x03488b40u,
                                                  detail::addOffset(stack_buf.ptr(), 0x74), val_52);
                            f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                            f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                            detail::writeField<f32>(self, 0x34, fval_53);
                            f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                            detail::writeField<f32>(self, 0x38, fval_54);
                            detail::writeField<f32>(self, 0x3c, fval_55);
                        } else {
                            detail::setFinished(self);
                            u32 val_56 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                            botw::abi::call<void>(0x03488b40u,
                                                  detail::addOffset(stack_buf.ptr(), 0x74), val_56);
                            f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                            f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                            detail::writeField<f32>(self, 0x3c, fval_57);
                            f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                            detail::writeField<f32>(self, 0x38, fval_58);
                            detail::writeField<f32>(self, 0x34, fval_59);
                        }
                    }
                }
            } else {
                u32 val_60 = detail::readField<u32>(self, 0x10);
                f32 fval_61 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
                u32 val_62 = detail::readField<u32>(self, 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_61);
                f32 fval_63 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
                u32 val_64 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_63);
                f32 fval_65 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
                u32 val_66 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_65);
                u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                detail::writeField<u32>(stack_buf.ptr(), 0x30, val_66);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_64);
                f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                f32 fval_69 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                detail::writeField<u32>(stack_buf.ptr(), 0x34, val_67);
                f32 fval_70 = detail::readField<f32>(detail::globalPtr(val_62), 0x0);
                f32 fval_71 = detail::readField<f32>(detail::globalPtr(val_62), 0x4);
                f32 fval_72 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                detail::writeField<f32>(stack_buf.ptr(), 0x44, static_cast<f32>(fval_70 - fval_68));
                detail::writeField<f32>(stack_buf.ptr(), 0x48, static_cast<f32>(fval_71 - fval_69));
                u32 val_73 = detail::readField<u32>(stack_buf.ptr(), 0x48);
                f32 fval_74 = detail::readField<f32>(detail::globalPtr(val_62), 0x8);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_73);
                f32 fval_75 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                u32 val_76 = detail::readField<u32>(stack_buf.ptr(), 0x44);
                detail::writeField<f32>(stack_buf.ptr(), 0x4c, static_cast<f32>(fval_74 - fval_72));
                u32 val_77 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_76);
                f32 fval_78 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_77);
                f32 fval_79 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x94, val_77);
                detail::writeField<u32>(stack_buf.ptr(), 0x8c, val_76);
                detail::writeField<u32>(stack_buf.ptr(), 0x90, val_73);
                if (!(!(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_79), static_cast<f64>(fval_79),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                static_cast<f64>(static_cast<f32>(fval_75 * fval_75)))))))) >
                        static_cast<f64>(0.0f)))) {
                    f32 fval_80 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 fval_81 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_82 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x10,
                        static_cast<f32>(
                            fval_80 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_78),
                                                              static_cast<f64>(fval_78),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_75 * fval_75))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_78),
                                                              static_cast<f64>(fval_78),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_75 * fval_75))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_79), static_cast<f64>(fval_79),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_75 * fval_75)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_79), static_cast<f64>(fval_79),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_78),
                                                          static_cast<f64>(fval_78),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_75 * fval_75))))))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x8,
                        static_cast<f32>(
                            fval_81 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_78),
                                                              static_cast<f64>(fval_78),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_75 * fval_75))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_78),
                                                              static_cast<f64>(fval_78),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_75 * fval_75))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_79), static_cast<f64>(fval_79),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_75 * fval_75)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_79), static_cast<f64>(fval_79),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_78),
                                                          static_cast<f64>(fval_78),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_75 * fval_75))))))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0xc,
                        static_cast<f32>(
                            fval_82 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_78),
                                                              static_cast<f64>(fval_78),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_75 * fval_75))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(fval_79),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_78),
                                                              static_cast<f64>(fval_78),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_75 * fval_75))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_79), static_cast<f64>(fval_79),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_75 * fval_75)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_79), static_cast<f64>(fval_79),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_78),
                                                          static_cast<f64>(fval_78),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_75 * fval_75))))))))))) *
                                    0.5f))));
                }
                f32 fval_83 = detail::readField<f32>(detail::globalPtr(val_62), 0x0);
                f32 fval_84 = detail::readField<f32>(detail::globalPtr(val_62), 0x4);
                f32 fval_85 = detail::readField<f32>(self, 0x20);
                f32 fval_86 = detail::readField<f32>(self, 0x24);
                f32 fval_87 = detail::readField<f32>(self, 0x28);
                detail::writeField<f32>(stack_buf.ptr(), 0x50, static_cast<f32>(fval_83 - fval_85));
                detail::writeField<f32>(stack_buf.ptr(), 0x54, static_cast<f32>(fval_84 - fval_86));
                f32 fval_88 = detail::readField<f32>(detail::globalPtr(val_62), 0x8);
                u32 val_89 = detail::readField<u32>(stack_buf.ptr(), 0x50);
                detail::writeField<f32>(stack_buf.ptr(), 0x58, static_cast<f32>(fval_88 - fval_87));
                u32 val_90 = detail::readField<u32>(stack_buf.ptr(), 0x58);
                detail::writeField<u32>(stack_buf.ptr(), 0x40, val_90);
                f32 fval_91 = detail::readField<f32>(stack_buf.ptr(), 0x40);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, val_89);
                f32 fval_92 = detail::readField<f32>(stack_buf.ptr(), 0x38);
                u32 val_93 = detail::readField<u32>(stack_buf.ptr(), 0x54);
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_93);
                f32 fmv_100 = 0.0f;
                f32 fmv_101 = 0.0f;
                f32 fmv_102 = 0.0f;
                if (static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_92), static_cast<f64>(fval_92),
                                 static_cast<f64>(static_cast<f32>(fval_91 * fval_91))))) >
                    static_cast<f64>(0.0f)) {
                    f32 fval_94 = detail::readField<f32>(stack_buf.ptr(), 0x94);
                    f32 fval_95 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
                    f32 fmv_96 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(fval_95), static_cast<f64>(fval_95),
                                       static_cast<f64>(static_cast<f32>(fval_94 * fval_94))))) >
                          static_cast<f64>(0.0f))) {
                        fmv_96 = 0.0f;
                    } else {
                        fmv_96 = static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_95), static_cast<f64>(fval_95),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_94 * fval_94)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_95), static_cast<f64>(fval_95),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_94 * fval_94)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_95), static_cast<f64>(fval_95),
                                    static_cast<f64>(static_cast<f32>(fval_94 * fval_94))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_95), static_cast<f64>(fval_95),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_94 * fval_94)))))))) *
                                0.5f));
                    }
                    fmv_100 = static_cast<f32>(
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_92), static_cast<f64>(fval_92),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_91 * fval_91)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_92), static_cast<f64>(fval_92),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_91 * fval_91)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_92), static_cast<f64>(fval_92),
                                    static_cast<f64>(static_cast<f32>(fval_91 * fval_91))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_92), static_cast<f64>(fval_92),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_91 * fval_91)))))))) *
                                0.5f)) *
                        static_cast<f32>(
                            std::fma(static_cast<f64>(fval_92), static_cast<f64>(fval_92),
                                     static_cast<f64>(static_cast<f32>(fval_91 * fval_91)))));
                    fmv_101 = static_cast<f32>(
                        std::fma(static_cast<f64>(fval_95), static_cast<f64>(fval_95),
                                 static_cast<f64>(static_cast<f32>(fval_94 * fval_94))));
                    fmv_102 = fmv_96;
                } else {
                    f32 fval_97 = detail::readField<f32>(stack_buf.ptr(), 0x94);
                    f32 fval_98 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
                    f32 fmv_99 = 0.0f;
                    if (static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_98), static_cast<f64>(fval_98),
                                     static_cast<f64>(static_cast<f32>(fval_97 * fval_97))))) >
                        static_cast<f64>(0.0f)) {
                        fmv_99 = static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_98), static_cast<f64>(fval_98),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_97 * fval_97)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_98), static_cast<f64>(fval_98),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_97 * fval_97)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_98), static_cast<f64>(fval_98),
                                    static_cast<f64>(static_cast<f32>(fval_97 * fval_97))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_98), static_cast<f64>(fval_98),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_97 * fval_97)))))))) *
                                0.5f));
                    } else {
                        fmv_99 = 0.0f;
                    }
                    fmv_100 = static_cast<f32>(
                        0.0f * static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_92), static_cast<f64>(fval_92),
                                   static_cast<f64>(static_cast<f32>(fval_91 * fval_91)))));
                    fmv_101 = static_cast<f32>(
                        std::fma(static_cast<f64>(fval_98), static_cast<f64>(fval_98),
                                 static_cast<f64>(static_cast<f32>(fval_97 * fval_97))));
                    fmv_102 = fmv_99;
                }
                f32 fval_103 = detail::readField<f32>(detail::globalPtr(val_60), 0x0);
                f32 fval_104 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_105 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                f32 fval_106 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_107 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_108 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                f32 fval_109 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                detail::writeField<f32>(stack_buf.ptr(), 0x64,
                                        static_cast<f32>(fval_104 * fval_103));
                u32 val_110 = detail::readField<u32>(stack_buf.ptr(), 0x64);
                detail::writeField<f32>(stack_buf.ptr(), 0x5c,
                                        static_cast<f32>(fval_106 * fval_103));
                detail::writeField<f32>(stack_buf.ptr(), 0x60,
                                        static_cast<f32>(fval_107 * fval_103));
                u32 val_111 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
                u32 val_112 = detail::readField<u32>(stack_buf.ptr(), 0x60);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, val_111);
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_112);
                f32 fval_113 = detail::readField<f32>(stack_buf.ptr(), 0x38);
                f32 fval_114 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                detail::writeField<u32>(stack_buf.ptr(), 0x40, val_110);
                f32 fval_115 = detail::readField<f32>(stack_buf.ptr(), 0x40);
                detail::writeField<f32>(stack_buf.ptr(), 0x68,
                                        static_cast<f32>(fval_108 + fval_113));
                detail::writeField<f32>(stack_buf.ptr(), 0x6c,
                                        static_cast<f32>(fval_109 + fval_114));
                detail::writeField<f32>(stack_buf.ptr(), 0x70,
                                        static_cast<f32>(fval_105 + fval_115));
                u32 val_116 = detail::readField<u32>(stack_buf.ptr(), 0x70);
                f32 fval_117 = detail::readField<f32>(self, 0x24);
                detail::writeField<u32>(stack_buf.ptr(), 0x88, val_116);
                u32 val_118 = detail::readField<u32>(stack_buf.ptr(), 0x68);
                detail::writeField<u32>(stack_buf.ptr(), 0x80, val_118);
                u32 val_119 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
                detail::writeField<u32>(stack_buf.ptr(), 0x84, val_119);
                f32 fval_120 = detail::readField<f32>(detail::globalPtr(val_62), 0x4);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x84,
                    static_cast<f32>(std::fma(
                        static_cast<f64>(static_cast<f32>(fval_120 - fval_117)),
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                static_cast<f32>(fmv_100 - static_cast<f32>(fmv_102 * fmv_101)) /
                                fmv_100) *
                            static_cast<f32>(
                                static_cast<f32>(fmv_100 - static_cast<f32>(fmv_102 * fmv_101)) /
                                fmv_100))),
                        static_cast<f64>(fval_117))));
                f32 fval_121 = detail::readField<f32>(detail::globalPtr(val_60), 0x0);
                if (!(static_cast<f64>(static_cast<f32>(fmv_102 * fmv_101)) <
                      static_cast<f64>(static_cast<f32>(fval_121 + 1.0f)))) {
                    u32 res_122 =
                        botw::abi::call<u32>(0x02b67150u, detail::addOffset(stack_buf.ptr(), 0xa4),
                                             detail::addOffset(stack_buf.ptr(), 0x2c),
                                             detail::addOffset(stack_buf.ptr(), 0x8),
                                             static_cast<f32>(fval_121 + fval_121));
                    if (res_122 != 0x0u) {
                        detail::writeField<u8>(self, 0x30, static_cast<u8>(0x1u));
                        detail::writeField<u8>(self, 0x31, static_cast<u8>(0x0u));
                    } else {
                        u8 flag_123 = detail::readField<u8>(detail::globalPtr(val_3), 0x437);
                        if (!(static_cast<u32>(flag_123) == 0x0u)) {
                            detail::writeField<u8>(self, 0x30, static_cast<u8>(0x1u));
                            detail::writeField<u8>(self, 0x31, static_cast<u8>(0x0u));
                        }
                    }
                } else {
                    detail::writeField<u8>(self, 0x31, static_cast<u8>(0x1u));
                    detail::writeField<u8>(self, 0x30, static_cast<u8>(0x1u));
                }
                u32 val_124 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                botw::abi::call<void>(0x0348a4bcu, val_124,
                                      detail::addOffset(stack_buf.ptr(), 0x80), 0x0u,
                                      1.1920929e-07f);
                u32 val_126 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                botw::abi::call<void>(0x03488b40u, detail::addOffset(stack_buf.ptr(), 0x74),
                                      val_126);
                f32 fval_127 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                f32 fval_128 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                detail::writeField<f32>(self, 0x34, fval_127);
                f32 fval_129 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
                detail::writeField<f32>(self, 0x38, fval_128);
                detail::writeField<f32>(self, 0x3c, fval_129);
            }
        }
    }
}
BOTW_EXPORT(0x0216b698, &action_DragonItemShootUp_calc__0216b698);

void action_EndChangeableASPlay_calc__02182fac(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 mval_8 = 0u;
    if (val_2 == 0x0u) {
        mval_8 = 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(self, 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        u32 val_4 = detail::readField<u32>(self, 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3716064u);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        u32 res_7 = botw::abi::call<u32>(0x03712d8cu, val_2, val_5, val_6,
                                         detail::addOffset(stack_buf.ptr(), 0x8));
        mval_8 = res_7;
    }
    u32 val_9 = detail::readField<u32>(self, 0x10);
    u32 val_10 = detail::readField<u32>(self, 0x14);
    const u32 slot = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
    const u32 seq_bank = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
    u32 res_13 = botw::abi::call<u32>(0x03794838u, self, slot, seq_bank);
    if (res_13 != 0x0u) {
        u8 flag_14 = detail::readField<u8>(self, 0xb);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_14) | 0x4u)));
        return;
    } else {
        if (mval_8 == 0x0u) {
            u8 flag_15 = detail::readField<u8>(self, 0xb);
            detail::writeField<u8>(self, 0xb,
                                   static_cast<u8>((static_cast<u32>(flag_15) & 0xfffffffbu)));
            return;
        } else {
            u8 flag_16 = detail::readField<u8>(self, 0xb);
            detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_16) | 0x4u)));
            return;
        }
    }
}
BOTW_EXPORT(0x02182fac, &action_EndChangeableASPlay_calc__02182fac);

void action_EquipHornUseBase_calc__02195724(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    botw::abi::call<void>(0x0242a690u, self);
    u32 val_2 = detail::readField<u32>(self, 0x34);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
    f32 fval_7 = detail::readField<f32>(self, 0x3c);
    detail::writeField<u8>(self, 0x40, static_cast<u8>(0x0u));
    if (!(static_cast<f64>(fval_7) < static_cast<f64>(0.0f))) {
        botw::abi::call<void>(0x0379241cu, detail::addOffset(self, 0x3c), -1.0f);
        f32 fval_9 = detail::readField<f32>(self, 0x3c);
        if (!(static_cast<f64>(fval_9) > static_cast<f64>(0.0f))) {
            u32 val_10 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x0339a080u, val_10);
            detail::writeField<u8>(self, 0x40, static_cast<u8>(0x1u));
        }
    }
}
BOTW_EXPORT(0x02195724, &action_EquipHornUseBase_calc__02195724);

void action_EscapeBackTurn_calc__02196724(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x78u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x64);
        if (val_3 < 0x1u) {
            u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
            f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_5);
            u32 val_7 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
            f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_7);
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_6)));
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_8)));
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_10);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_11);
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_9)));
            u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_14);
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_13);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_15);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_12);
            f32 fmv_21 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                   static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))) >
                  static_cast<f64>(0.0f))) {
                fmv_21 = static_cast<f32>(
                    std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                 static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))));
            } else {
                f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x8,
                    static_cast<f32>(
                        fval_16 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_13),
                                                          static_cast<f64>(fval_13),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_13),
                                                          static_cast<f64>(fval_13),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                        static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(
                        fval_17 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_13),
                                                          static_cast<f64>(fval_13),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_13),
                                                          static_cast<f64>(fval_13),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                        static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_18 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_13),
                                                          static_cast<f64>(fval_13),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_13),
                                                          static_cast<f64>(fval_13),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_12 * fval_12))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                        static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12))))))))))) *
                                0.5f))));
                fmv_21 = static_cast<f32>(
                    static_cast<f32>(
                        std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                     static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))) *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_12 * fval_12))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            0.5f)));
            }
            if (!(!(static_cast<f64>(fmv_21) < static_cast<f64>(1.1920929e-07f)))) {
                f32 gfval_24 = detail::readGlobal<f32>(0x10549de8u);
                f32 gfval_25 = detail::readGlobal<f32>(0x10549decu);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_24);
                f32 gfval_26 = detail::readGlobal<f32>(0x10549df0u);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_25);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_26);
            }
            u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x50, val_27);
            u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x54, val_28);
            detail::writeField<u32>(stack_buf.ptr(), 0x58, val_29);
            botw::abi::call<void>(0x021962d0u, self, detail::addOffset(stack_buf.ptr(), 0x50));
            botw::abi::call<void>(0x02b81480u, detail::addOffset(self, 0x1c), res_2);
            botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x10), 0.649999976f);
            botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x10));
            f32 fval_32 = detail::readField<f32>(self, 0x10);
            botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_32 * 30.0f));
            u32 val_34 = detail::readField<u32>(self, 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10263a00u);
            u32 res_35 = botw::abi::call<u32>(0x02953354u, val_34, 0x29u,
                                              detail::addOffset(stack_buf.ptr(), 0x38), 0x0u, 0x0u);
            if (res_35 == 0x0u) {
                return;
            } else {
                f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x40);
                detail::writeField<u32>(self, 0x64, 0x1u);
                detail::writeGuest<u32>(
                    0u + detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x48)),
                    static_cast<u32>(static_cast<s32>(static_cast<f64>(fval_36))));
                u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x48);
                botw::abi::call<void>(0x021964e0u, self, val_37);
                return;
            }
        } else {
            if (val_3 == 0x1u) {
                u32 val_38 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_38);
                f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                u32 val_40 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_40);
                f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                u32 val_42 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, (-(fval_39)));
                u32 val_43 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, (-(fval_41)));
                u32 val_44 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_43);
                detail::writeField<u32>(stack_buf.ptr(), 0x30, val_44);
                f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_42);
                f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_47);
                detail::writeField<f32>(stack_buf.ptr(), 0x28, (-(fval_46)));
                u32 val_48 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                detail::writeField<u32>(stack_buf.ptr(), 0x34, val_48);
                f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_49);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_45);
                f32 fmv_57 = 0.0f;
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                   static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                       static_cast<f64>(static_cast<f32>(fval_45 * fval_45)))))))) >
                      static_cast<f64>(0.0f))) {
                    fmv_57 = static_cast<f32>(
                        std::fma(static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                     static_cast<f64>(static_cast<f32>(fval_45 * fval_45)))))));
                } else {
                    f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x8,
                        static_cast<f32>(
                            fval_50 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_47),
                                                              static_cast<f64>(fval_47),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_45 * fval_45))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_47),
                                                              static_cast<f64>(fval_47),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_45 * fval_45))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_45 * fval_45)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_47),
                                                          static_cast<f64>(fval_47),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_45 * fval_45))))))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0xc,
                        static_cast<f32>(
                            fval_51 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_47),
                                                              static_cast<f64>(fval_47),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_45 * fval_45))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_47),
                                                              static_cast<f64>(fval_47),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_45 * fval_45))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_45 * fval_45)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_47),
                                                          static_cast<f64>(fval_47),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_45 * fval_45))))))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x10,
                        static_cast<f32>(
                            fval_52 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_47),
                                                              static_cast<f64>(fval_47),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_45 * fval_45))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(fval_49),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_47),
                                                              static_cast<f64>(fval_47),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_45 * fval_45))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_45 * fval_45)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_47),
                                                          static_cast<f64>(fval_47),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_45 * fval_45))))))))))) *
                                    0.5f))));
                    fmv_57 = static_cast<f32>(
                        static_cast<f32>(std::fma(
                            static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                static_cast<f64>(static_cast<f32>(fval_45 * fval_45))))))) *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_47),
                                                          static_cast<f64>(fval_47),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_45 * fval_45))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_47),
                                                          static_cast<f64>(fval_47),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_45 * fval_45))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                        static_cast<f64>(static_cast<f32>(fval_45 * fval_45)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_49), static_cast<f64>(fval_49),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_45 * fval_45))))))))))) *
                                0.5f)));
                }
                if (!(static_cast<f64>(fmv_57) < static_cast<f64>(1.1920929e-07f))) {
                } else {
                    f32 gfval_58 = detail::readGlobal<f32>(0x10549de8u);
                    f32 gfval_59 = detail::readGlobal<f32>(0x10549decu);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_58);
                    f32 gfval_60 = detail::readGlobal<f32>(0x10549df0u);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_59);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_60);
                }
                u32 val_62 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                u32 val_63 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, val_62);
                u32 val_64 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_63);
                detail::writeField<u32>(stack_buf.ptr(), 0x40, val_64);
                botw::abi::call<void>(0x021966bcu, self, detail::addOffset(stack_buf.ptr(), 0x38));
                botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x10), 0.99000001f);
                botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x10));
                botw::abi::call<void>(0x02b81480u, detail::addOffset(self, 0x1c), res_2);
                f32 fval_67 = detail::readField<f32>(self, 0x10);
                botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_67 * 30.0f));
                u32 res_69 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
                if (!(res_69 == 0x0u)) {
                    detail::setFinished(self);
                }
                return;
            } else {
                return;
            }
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x02196724, &action_EscapeBackTurn_calc__02196724);

void action_EventFadeOut_calc__021a6764(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x1c0u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            botw::abi::call<void>(0x021a4838u, self);
            u32 res_4 = botw::abi::call<u32>(0x021a467cu, self);
            u32 res_5 = botw::abi::call<u32>(0x03a3e880u, res_4);
            if (res_5 == 0x0u) {
                u32 res_6 = botw::abi::call<u32>(0x03a3e8acu, res_4);
                if (!(res_6 != 0x0u)) {
                    u32 res_7 = botw::abi::call<u32>(0x0341aac0u, res_6);
                    if (!(res_7 == 0x4u)) {
                        detail::writeField<u32>(
                            stack_buf.ptr(), 0x8,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14)));
                        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x80u);
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x8));
                        u8 gflag_9 = detail::readGlobal<u8>(0x10263a00u);
                        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                        detail::writeField<u8>(detail::globalPtr(val_10), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_9)));
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1003e4f0u);
                        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10263950u);
                        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x80u);
                        detail::writeField<u32>(
                            stack_buf.ptr(), 0x94,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xa0)));
                        botw::abi::call<void>(0x030b0fbcu,
                                              detail::addOffset(stack_buf.ptr(), 0x94));
                        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x94);
                        detail::writeField<u8>(detail::globalPtr(val_12), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_9)));
                        u32 val_13 = detail::readField<u32>(self, 0x0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x1003e4f0u);
                        botw::abi::call<void>(0x031f6aa0u, val_13,
                                              detail::addOffset(stack_buf.ptr(), 0x8),
                                              detail::addOffset(stack_buf.ptr(), 0x94));
                        detail::writeField<u32>(stack_buf.ptr(), 0x124, 0x10263950u);
                        detail::writeField<u32>(
                            stack_buf.ptr(), 0x120,
                            detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x12c)));
                        detail::writeField<u32>(stack_buf.ptr(), 0x128, 0x80u);
                        botw::abi::call<void>(0x030b0fbcu,
                                              detail::addOffset(stack_buf.ptr(), 0x120));
                        u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x120);
                        detail::writeField<u8>(detail::globalPtr(val_16), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_9)));
                        u32 val_17 = detail::readField<u32>(self, 0x0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x124, 0x1003e4f0u);
                        botw::abi::call<void>(0x031f6c6cu, val_17,
                                              detail::addOffset(stack_buf.ptr(), 0x120));
                    }
                    detail::setFailed(self);
                    u8 flag_19 = detail::readField<u8>(self, 0xb);
                    detail::writeField<u8>(self, 0xb,
                                           static_cast<u8>((static_cast<u32>(flag_19) | 0x4u)));
                }
            } else {
                detail::setFinished(self);
                u8 flag_20 = detail::readField<u8>(self, 0xb);
                detail::writeField<u8>(self, 0xb,
                                       static_cast<u8>((static_cast<u32>(flag_20) | 0x4u)));
            }
        }
    }
}
BOTW_EXPORT(0x021a6764, &action_EventFadeOut_calc__021a6764);

void action_EventMiniGameTime_calc__021a8f10(ksys::act::ai::ActionBase* self) {
    (void)self;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x1046d6c8u);
    u32 res_2 = botw::abi::call<u32>(0x032bd7f4u, gval_1);
    botw::abi::call<void>(0x0307731cu, static_cast<u32>(static_cast<s32>(res_2) >> 31), res_2);
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x021a8f10, &action_EventMiniGameTime_calc__021a8f10);

void action_EventVariableFadeOut_calc__021c90e4(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<s32>(val_2) < static_cast<s32>(0x0u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x1046d3acu);
        f32 fres_4 = botw::abi::call<f32>(0x031ca378u, gval_3, val_2);
        u32 res_5 = botw::abi::call<u32>(0x021c6c48u, self);
        if (!(static_cast<f64>(fres_4) < static_cast<f64>(0.0f))) {
            detail::vcallAt<void>(detail::globalPtr(res_5), 0xc, 0x254, fres_4);
        }
    }
}
BOTW_EXPORT(0x021c90e4, &action_EventVariableFadeOut_calc__021c90e4);

void action_ExpandSensor_calc__021cc254(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x128u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (val_2 == 0x0u) {
        botw::abi::call<void>(0x037985e0u, val_1, detail::addOffset(stack_buf.ptr(), 0x80));
        botw::abi::call<void>(0x03c6ff74u, detail::addOffset(stack_buf.ptr(), 0x80),
                              detail::addOffset(stack_buf.ptr(), 0xc8));
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xac);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x9c);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, -0.5f);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_7);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_5);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_6);
    } else {
        u32 res_8 = botw::abi::call<u32>(0x0348609cu, val_2);
        if (res_8 != 0x0u) {
            botw::abi::call<void>(0x037985e0u, val_1, detail::addOffset(stack_buf.ptr(), 0x80));
            botw::abi::call<void>(0x03c6ff74u, detail::addOffset(stack_buf.ptr(), 0x80),
                                  detail::addOffset(stack_buf.ptr(), 0xc8));
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0xac);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x9c);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, -0.5f);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_13);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_11);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_12);
        } else {
            botw::abi::call<void>(0x03488a30u, val_2, detail::addOffset(stack_buf.ptr(), 0x80));
            botw::abi::call<void>(0x03c6ff74u, detail::addOffset(stack_buf.ptr(), 0x80),
                                  detail::addOffset(stack_buf.ptr(), 0xc8));
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0xac);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_16);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, -0.5f);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x9c);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_17);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_18);
        }
    }
    botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x80),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x14));
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_26 + fval_24));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_27 + fval_25));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_23 + fval_22));
    u32 res_28 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_28), 0x4, 0x1c);
    u32 val_30 = detail::readField<u32>(detail::globalPtr(res_28), 0x0);
    u32 res_31 = botw::abi::call<u32>(0x037a7f44u, val_1, val_30, 0x100452f8u);
    u32 gval_32 = detail::readGlobal<u32>(0x10486ce0u);
    if (!(gval_32 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486cdcu), 0x0, 0x100452acu);
    }
    if (res_31 == 0x0u) {
        return;
    } else {
        u32 res_33 = detail::vcallAt<u32>(detail::globalPtr(res_31), 0xc, 0x14, 0x10486cdcu);
        if (res_33 == 0x0u) {
            return;
        } else {
            if (res_31 == 0x0u) {
                return;
            } else {
                f32 fres_34 = botw::abi::call<f32>(0x03491480u, res_31);
                u32 val_35 = detail::readField<u32>(self, 0x78);
                u32 val_36 = detail::readField<u32>(self, 0x84);
                detail::writeField<u32>(stack_buf.ptr(), 0x48, val_35);
                u32 val_37 = detail::readField<u32>(self, 0x74);
                u32 val_38 = detail::readField<u32>(self, 0x88);
                detail::writeField<u32>(stack_buf.ptr(), 0x30, val_36);
                f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                detail::writeField<u32>(stack_buf.ptr(), 0x34, val_38);
                u32 val_40 = detail::readField<u32>(self, 0x7c);
                u32 val_41 = detail::readField<u32>(self, 0x80);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_41);
                detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_40);
                detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_39 + fres_34));
                detail::writeField<u32>(stack_buf.ptr(), 0x44, val_37);
                botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x80),
                                      detail::addOffset(stack_buf.ptr(), 0x44),
                                      detail::addOffset(stack_buf.ptr(), 0x44), val_40);
                botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x80),
                                      detail::addOffset(stack_buf.ptr(), 0x2c),
                                      detail::addOffset(stack_buf.ptr(), 0x2c));
                f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(stack_buf.ptr(), 0x50, static_cast<f32>(fval_43 + fval_45));
                detail::writeField<f32>(stack_buf.ptr(), 0x54, static_cast<f32>(fval_44 + fval_46));
                u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x50);
                f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, val_49);
                detail::writeField<f32>(stack_buf.ptr(), 0x58, static_cast<f32>(fval_48 + fval_47));
                u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x58);
                f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x44);
                f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x48);
                u32 val_54 = detail::readField<u32>(stack_buf.ptr(), 0x54);
                detail::writeField<u32>(stack_buf.ptr(), 0x40, val_51);
                detail::writeField<f32>(stack_buf.ptr(), 0x5c, static_cast<f32>(fval_43 + fval_52));
                detail::writeField<f32>(stack_buf.ptr(), 0x60, static_cast<f32>(fval_44 + fval_53));
                u32 val_55 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_54);
                detail::writeField<f32>(stack_buf.ptr(), 0x64, static_cast<f32>(fval_48 + fval_50));
                u32 val_56 = detail::readField<u32>(stack_buf.ptr(), 0x64);
                u32 val_57 = detail::readField<u32>(stack_buf.ptr(), 0x60);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_55);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_57);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_56);
                u32 res_58 = botw::abi::call<u32>(
                    0x02b677bcu, detail::addOffset(stack_buf.ptr(), 0x8),
                    detail::addOffset(stack_buf.ptr(), 0x38), 0x0u,
                    detail::addOffset(stack_buf.ptr(), 0x74), 0x0u, 0x0u, 0.0f);
                if (res_58 == 0x0u) {
                    botw::abi::call<void>(0x03491440u, res_31, detail::addOffset(self, 0x74),
                                          detail::addOffset(self, 0x80));
                    botw::abi::call<void>(0x0362ab0cu, detail::addOffset(self, 0x20),
                                          detail::addOffset(stack_buf.ptr(), 0x80));
                    botw::abi::call<void>(0x0362abc0u, detail::addOffset(self, 0x20), fres_34);
                    f32 fval_60 = detail::readField<f32>(self, 0x98);
                    botw::abi::call<void>(0x0362ac60u, detail::addOffset(self, 0x20), fval_60);
                    botw::abi::call<void>(0x021cbe70u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0xc8),
                                          detail::addOffset(stack_buf.ptr(), 0x8),
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0xc8),
                                          detail::addOffset(stack_buf.ptr(), 0x74),
                                          detail::addOffset(stack_buf.ptr(), 0x74));
                    botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0xc8),
                                          detail::addOffset(stack_buf.ptr(), 0x38),
                                          detail::addOffset(stack_buf.ptr(), 0x38));
                    f32 fval_65 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x78);
                    f32 fval_67 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                    u32 val_68 = detail::readField<u32>(self, 0x7c);
                    detail::writeField<u32>(stack_buf.ptr(), 0xb8, val_68);
                    u32 val_69 = detail::readField<u32>(self, 0x78);
                    detail::writeField<u32>(stack_buf.ptr(), 0xb4, val_69);
                    f32 fval_70 = detail::readField<f32>(self, 0x88);
                    f32 fval_71 = detail::readField<f32>(self, 0x80);
                    f32 fval_72 = detail::readField<f32>(self, 0x84);
                    u32 val_73 = detail::readField<u32>(self, 0x74);
                    detail::writeField<u32>(stack_buf.ptr(), 0xb0, val_73);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x68,
                        static_cast<f32>(fval_71 *
                                         static_cast<f32>(static_cast<f32>(fval_66 - fval_65) /
                                                          static_cast<f32>(fval_67 - fval_65))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x6c,
                        static_cast<f32>(fval_72 *
                                         static_cast<f32>(static_cast<f32>(fval_66 - fval_65) /
                                                          static_cast<f32>(fval_67 - fval_65))));
                    u32 val_74 = detail::readField<u32>(stack_buf.ptr(), 0x68);
                    u32 val_75 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x70,
                        static_cast<f32>(fval_70 *
                                         static_cast<f32>(static_cast<f32>(fval_66 - fval_65) /
                                                          static_cast<f32>(fval_67 - fval_65))));
                    u32 val_76 = detail::readField<u32>(stack_buf.ptr(), 0x70);
                    detail::writeField<u32>(stack_buf.ptr(), 0xbc, val_74);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc0, val_75);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc4, val_76);
                    botw::abi::call<void>(0x03491440u, res_31,
                                          detail::addOffset(stack_buf.ptr(), 0xb0),
                                          detail::addOffset(stack_buf.ptr(), 0xbc));
                    f32 fval_78 = detail::readField<f32>(self, 0x98);
                    botw::abi::call<void>(0x0362ab0cu, detail::addOffset(self, 0x20),
                                          detail::addOffset(stack_buf.ptr(), 0x80));
                    botw::abi::call<void>(0x0362abc0u, detail::addOffset(self, 0x20), fres_34);
                    botw::abi::call<void>(
                        0x0362ac60u, detail::addOffset(self, 0x20),
                        static_cast<f32>(fval_78 *
                                         static_cast<f32>(static_cast<f32>(fval_66 - fval_65) /
                                                          static_cast<f32>(fval_67 - fval_65))));
                    u32 val_80 = detail::readField<u32>(self, 0x18);
                    f32 fval_81 = detail::readField<f32>(detail::globalPtr(val_80), 0x0);
                    if (static_cast<f64>(static_cast<f32>(
                            fval_78 * static_cast<f32>(static_cast<f32>(fval_66 - fval_65) /
                                                       static_cast<f32>(fval_67 - fval_65)))) >
                        static_cast<f64>(fval_81)) {
                        u32 val_82 = detail::readField<u32>(self, 0x1c);
                        f32 fval_83 = detail::readField<f32>(detail::globalPtr(val_82), 0x0);
                        if (static_cast<f64>(static_cast<f32>(
                                fval_78 * static_cast<f32>(static_cast<f32>(fval_66 - fval_65) /
                                                           static_cast<f32>(fval_67 - fval_65)))) <
                            static_cast<f64>(fval_83)) {
                            return;
                        } else {
                            botw::abi::call<void>(0x021cbe70u, self);
                            return;
                        }
                    } else {
                        botw::abi::call<void>(0x021cc1a8u, self);
                        return;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x021cc254, &action_ExpandSensor_calc__021cc254);

void action_Explode_calc__021cccd8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x2c);
    if (val_1 != 0x0u) {
        f32 fval_2 = detail::readField<f32>(self, 0x34);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        if (!(static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f))) {
            botw::abi::call<void>(0x02c19bfcu, val_1);
            u32 res_5 = botw::abi::call<u32>(0x0378af6cu, val_3);
            if (!(res_5 == 0x0u)) {
                botw::abi::call<void>(0x0378b1f0u, val_3, 0x0u);
            }
            u32 val_7 = detail::readField<u32>(self, 0x20);
            u8 flag_8 = detail::readField<u8>(detail::globalPtr(val_7), 0x0);
            if (!(static_cast<u32>(flag_8) == 0x0u)) {
                botw::abi::call<void>(0x0294ba9cu, val_3, 0x0u);
            }
            detail::setFinished(self);
            return;
        } else {
            u32 res_10 = botw::abi::call<u32>(0x037924b4u, detail::addOffset(self, 0x34));
            const f32 rate = detail::readField<f32>(self, 0x48);
            u32 gval_12 = detail::readGlobal<u32>(0x1047c258u);
            u32 res_13 = botw::abi::call<u32>(0x020077c4u, res_10);
            u32 val_14 = detail::readGuest<u32>(((res_13 << 2u) & 0xfffffffcu) + 0x1054aba0u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_14);
            u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 mval_16 = 0u;
            if (val_15 >= 0x3u) {
                mval_16 = (gval_12 + 0xc0u);
            } else {
                mval_16 = ((gval_12 + 0xc0u) + ((val_15 << 2u) & 0xfffffffcu));
            }
            u32 val_17 = detail::readField<u32>(detail::globalPtr(mval_16), 0x0);
            const f32 frame_rate = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
            f32 fval_19 = detail::readField<f32>(self, 0x40);
            botw::abi::call<void>(0x02034490u, detail::addOffset(self, 0x44), fval_19,
                                  rate * frame_rate);

            u32 val_21 = detail::readField<u32>(self, 0x2c);
            botw::abi::call<void>(0x034aa718u, val_21, detail::readField<f32>(self, 0x44));
            return;
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x021cccd8, &action_Explode_calc__021cccd8);

void action_Fall_calc__021cf100(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x1c), 0.991999984f);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x03793d74u, detail::addOffset(self, 0x28), 0x10549dd0u, 0.119999997f);
    botw::abi::call<void>(0x03793ad8u, detail::addOffset(self, 0x28));
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 res_5 = botw::abi::call<u32>(0x037966a8u, val_4);
    if (!(res_5 == 0x0u)) {
        f32 fval_6 = detail::readField<f32>(self, 0x1c);
        botw::abi::call<void>(0x03448b44u, res_5, static_cast<f32>(fval_6 * 30.0f));
        f32 fval_8 = detail::readField<f32>(self, 0x28);
        f32 fval_9 = detail::readField<f32>(self, 0x2c);
        f32 fval_10 = detail::readField<f32>(self, 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_8 * 30.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_9 * 30.0f));
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_11);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_10 * 30.0f));
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
        botw::abi::call<void>(0x0344afc8u, res_5, detail::addOffset(stack_buf.ptr(), 0x14));
    }
}
BOTW_EXPORT(0x021cf100, &action_Fall_calc__021cf100);

void action_FlowingDust_calc__021d512c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_3 = botw::abi::call<u32>(0x0370f324u, val_2, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    if (res_3 == 0x0u) {
        botw::abi::call<void>(0x0339a0c4u, val_4);
        return;
    } else {
        botw::abi::call<void>(0x0339a080u, val_4);
        return;
    }
}
BOTW_EXPORT(0x021d512c, &action_FlowingDust_calc__021d512c);

void action_FollowDungeonRotateASPlay_calc__021dc448(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x021dbf9cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x24);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<u32>(flag_3) == 0x0u)) {
        u32 val_4 = detail::readField<u32>(self, 0x18);
        u32 val_5 = detail::readField<u32>(self, 0x1c);
        const u32 slot = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        const u32 seq_bank = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        u32 res_8 = botw::abi::call<u32>(0x03794838u, self, slot, seq_bank);
        if (!(res_8 == 0x0u)) {
            detail::setFinished(self);
        }
    }
}
BOTW_EXPORT(0x021dc448, &action_FollowDungeonRotateASPlay_calc__021dc448);

void action_ForkAerialAcrobatics_calc__021e2cf4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02953354u, val_1, 0x2fu, 0x0u, 0x0u, 0x0u);
    if (res_2 == 0x0u) {
        u8 flag_3 = detail::readField<u8>(self, 0x38);
        if (static_cast<u32>(flag_3) == 0x0u) {
            u32 val_4 = detail::readField<u32>(self, 0x24);
            u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
            u32 mval_24 = 0u;
            f32 fmv_26 = 0.0f;
            if (static_cast<u32>(flag_5) == 0x0u) {
                f32 gfval_6 = detail::readGlobal<f32>(0x10549de8u);
                u32 val_7 = detail::readField<u32>(self, 0x0);
                f32 gfval_8 = detail::readGlobal<f32>(0x10549decu);
                f32 gfval_9 = detail::readGlobal<f32>(0x10549df0u);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(gfval_6)));
                u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                u32 val_11 = detail::readField<u32>(self, 0x10);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(gfval_8)));
                u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(gfval_9)));
                u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, val_12);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, val_13);
                detail::writeField<u32>(stack_buf.ptr(), 0x20, val_10);
                f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
                botw::abi::call<void>(0x02b74230u, val_7, fval_14);
                u32 val_15 = detail::readField<u32>(self, 0x1c);
                u32 val_16 = detail::readField<u32>(self, 0x18);
                f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_15), 0x0);
                mval_24 = val_16;
                fmv_26 = fval_17;
            } else {
                u32 val_18 = detail::readField<u32>(self, 0x10);
                u32 val_19 = detail::readField<u32>(self, 0x0);
                f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_18), 0x0);
                botw::abi::call<void>(0x02b741a4u, val_19, fval_20);
                u32 val_21 = detail::readField<u32>(self, 0x1c);
                u32 val_22 = detail::readField<u32>(self, 0x18);
                f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_21), 0x0);
                mval_24 = val_22;
                fmv_26 = fval_23;
            }
            botw::abi::call<void>(0x037941f0u, detail::addOffset(self, 0x28), mval_24, fmv_26);
            u32 val_27 = detail::readField<u32>(self, 0x14);
            u32 val_28 = detail::readField<u32>(self, 0x0);
            f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_27), 0x0);
            botw::abi::call<void>(0x02b746c0u, val_28, fval_29);
            botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x28));
            u32 val_32 = detail::readField<u32>(self, 0x0);
            u32 res_33 = botw::abi::call<u32>(0x037966a8u, val_32);
            if (!(res_33 == 0x0u)) {
                f32 fval_34 = detail::readField<f32>(self, 0x28);
                botw::abi::call<void>(0x0344a37cu, res_33, fval_34);
            }
        } else {
            f32 gfval_35 = detail::readGlobal<f32>(0x10549de8u);
            u32 val_36 = detail::readField<u32>(self, 0x10);
            f32 gfval_37 = detail::readGlobal<f32>(0x10549decu);
            f32 gfval_38 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_35)));
            u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_40 = detail::readField<u32>(self, 0x0);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_37)));
            u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_38)));
            u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_41);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_42);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_39);
            f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_36), 0x0);
            botw::abi::call<void>(0x02b74230u, val_40, fval_43);
            u32 val_44 = detail::readField<u32>(self, 0x20);
            f32 fval_45 = detail::readField<f32>(detail::globalPtr(val_44), 0x0);
            botw::abi::call<void>(0x037941f0u, detail::addOffset(self, 0x28),
                                  detail::addOffset(self, 0x34), fval_45);
            u32 val_46 = detail::readField<u32>(self, 0x14);
            u32 val_47 = detail::readField<u32>(self, 0x0);
            f32 fval_48 = detail::readField<f32>(detail::globalPtr(val_46), 0x0);
            botw::abi::call<void>(0x02b746c0u, val_47, fval_48);
            botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x28));
            u32 val_51 = detail::readField<u32>(self, 0x0);
            u32 res_52 = botw::abi::call<u32>(0x037966a8u, val_51);
            if (!(res_52 == 0x0u)) {
                f32 fval_53 = detail::readField<f32>(self, 0x28);
                botw::abi::call<void>(0x0344a37cu, res_52, fval_53);
            }
        }
    } else {
        u32 val_54 = detail::readField<u32>(self, 0x0);
        detail::writeField<u8>(self, 0x38, static_cast<u8>(0x1u));
        f32 gfval_55 = detail::readGlobal<f32>(0x10549de8u);
        u32 val_56 = detail::readField<u32>(self, 0x10);
        f32 gfval_57 = detail::readGlobal<f32>(0x10549decu);
        f32 gfval_58 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_55)));
        u32 val_59 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_57)));
        u32 val_60 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_58)));
        u32 val_61 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_59);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_60);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_61);
        f32 fval_62 = detail::readField<f32>(detail::globalPtr(val_56), 0x0);
        botw::abi::call<void>(0x02b74230u, val_54, fval_62);
        u32 val_63 = detail::readField<u32>(self, 0x20);
        f32 fval_64 = detail::readField<f32>(detail::globalPtr(val_63), 0x0);
        botw::abi::call<void>(0x037941f0u, detail::addOffset(self, 0x28),
                              detail::addOffset(self, 0x34), fval_64);
        u32 val_65 = detail::readField<u32>(self, 0x14);
        u32 val_66 = detail::readField<u32>(self, 0x0);
        f32 fval_67 = detail::readField<f32>(detail::globalPtr(val_65), 0x0);
        botw::abi::call<void>(0x02b746c0u, val_66, fval_67);
        botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x28));
        u32 val_70 = detail::readField<u32>(self, 0x0);
        u32 res_71 = botw::abi::call<u32>(0x037966a8u, val_70);
        if (!(res_71 == 0x0u)) {
            f32 fval_72 = detail::readField<f32>(self, 0x28);
            botw::abi::call<void>(0x0344a37cu, res_71, fval_72);
        }
    }
}
BOTW_EXPORT(0x021e2cf4, &action_ForkAerialAcrobatics_calc__021e2cf4);

void action_ForkAlwaysRotate_calc__021e5ac0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    f32 fval_2 = detail::readField<f32>(self, 0x1c);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(
        0x0379440cu, detail::addOffset(self, 0x1c), val_1, 0.119999997f,
        static_cast<f32>(
            static_cast<f32>(((static_cast<f64>(static_cast<f32>(fval_2 - fval_3))) >= 0.0
                                  ? (static_cast<f64>(fval_2))
                                  : (static_cast<f64>(fval_3)))) *
            0.200000003f),
        static_cast<f32>(
            static_cast<f32>(((static_cast<f64>(static_cast<f32>(fval_2 - fval_3))) >= 0.0
                                  ? (static_cast<f64>(fval_2))
                                  : (static_cast<f64>(fval_3)))) *
            0.0500000007f));
    botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x1c));
    u32 val_6 = detail::readField<u32>(self, 0x18);
    f32 fval_7 = detail::readField<f32>(self, 0x1c);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_6), 0x4);
    u32 val_10 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_8 * fval_7));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_9 * fval_7));
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_6), 0x8);
    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_12);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_11 * fval_7));
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_13);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_14);
    botw::abi::call<void>(0x0339e1a4u, val_10, detail::addOffset(stack_buf.ptr(), 0x14));
}
BOTW_EXPORT(0x021e5ac0, &action_ForkAlwaysRotate_calc__021e5ac0);

void action_ForkAlwaysRotDownGr_calc__021e5f50(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        return;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0344f3c0u, res_2);
        if (res_3 == 0x0u) {
            u8 flag_4 = detail::readField<u8>(self, 0x2c);
            if (static_cast<u32>(flag_4) == 0x0u) {
                u32 val_5 = detail::readField<u32>(self, 0x10);
                botw::abi::call<void>(0x037941f0u, detail::addOffset(self, 0x14), val_5,
                                      0.0599999987f);
                u32 val_7 = detail::readField<u32>(self, 0x10);
                botw::abi::call<void>(0x037941a4u, detail::addOffset(self, 0x14), val_7);
                u32 val_9 = detail::readField<u32>(self, 0x20);
                u32 val_10 = detail::readField<u32>(self, 0x24);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_9);
                u32 val_11 = detail::readField<u32>(self, 0x0);
                u32 val_12 = detail::readField<u32>(self, 0x28);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_10);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_12);
                botw::abi::call<void>(0x03c6fe08u, (val_11 + 0x1f8u),
                                      detail::addOffset(stack_buf.ptr(), 0x8),
                                      detail::addOffset(stack_buf.ptr(), 0x8));
                botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x14));
                f32 fval_15 = detail::readField<f32>(self, 0x14);
                f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                u32 val_18 = detail::readField<u32>(self, 0x0);
                f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_16 * fval_15));
                detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_17 * fval_15));
                u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                detail::writeField<u32>(stack_buf.ptr(), 0x20, val_20);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_19 * fval_15));
                u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, val_21);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, val_22);
                botw::abi::call<void>(0x0339e1a4u, val_18,
                                      detail::addOffset(stack_buf.ptr(), 0x20));
                return;
            } else {
                detail::writeField<u8>(self, 0x2c, static_cast<u8>(0x0u));
                return;
            }
        } else {
            u32 val_23 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02b746c0u, val_23, 0.00999999978f);
            return;
        }
    }
}
BOTW_EXPORT(0x021e5f50, &action_ForkAlwaysRotDownGr_calc__021e5f50);

void action_ForkAlwaysSetModelEffect_calc__021e63f8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0379241cu, detail::addOffset(self, 0x14), 1.0f);
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    f32 fval_4 = detail::readField<f32>(self, 0x14);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    if (!(static_cast<f64>(static_cast<f32>(
              static_cast<f32>(1.0f / static_cast<f32>((dval_3 - 4503601774854144.0))) * fval_4)) <
          static_cast<f64>(0.0f))) {
        f32 fmv_6 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  static_cast<f32>(1.0f / static_cast<f32>((dval_3 - 4503601774854144.0))) *
                  fval_4)) > static_cast<f64>(1.0f))) {
            fmv_6 = static_cast<f32>(
                static_cast<f32>(1.0f / static_cast<f32>((dval_3 - 4503601774854144.0))) * fval_4);
        } else {
            fmv_6 = 1.0f;
        }
        botw::abi::call<void>(0x037b13c8u, val_5, fmv_6);
        u32 val_8 = detail::readField<u32>(self, 0x10);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_9 ^ 0x80000000u));
        f64 dval_10 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        f32 fval_11 = detail::readField<f32>(self, 0x14);
        if (!(static_cast<f64>(fval_11) <
              static_cast<f64>(static_cast<f32>((dval_10 - 4503601774854144.0))))) {
            detail::setFinished(self);
        }
    } else {
        botw::abi::call<void>(0x037b13c8u, val_5, 0.0f);
        u32 val_13 = detail::readField<u32>(self, 0x10);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_14 ^ 0x80000000u));
        f64 dval_15 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        f32 fval_16 = detail::readField<f32>(self, 0x14);
        if (!(static_cast<f64>(fval_16) <
              static_cast<f64>(static_cast<f32>((dval_15 - 4503601774854144.0))))) {
            detail::setFinished(self);
        }
    }
}
BOTW_EXPORT(0x021e63f8, &action_ForkAlwaysSetModelEffect_calc__021e63f8);

void action_ForkAlwaysTargetVerticalRotate_calc__021e687c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(self, 0x14);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    botw::abi::call<void>(0x0379440cu, detail::addOffset(self, 0x28), val_1, fval_4,
                          static_cast<f32>(fval_2 * 0.100000001f),
                          static_cast<f32>(fval_2 * 0.0299999993f));
    botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x28));
    u32 val_7 = detail::readField<u32>(self, 0x18);
    u8 flag_8 = detail::readField<u8>(detail::globalPtr(val_7), 0x0);
    u32 mval_18 = 0u;
    if (static_cast<u32>(flag_8) == 0x0u) {
        u32 val_9 = detail::readField<u32>(self, 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_9);
        u32 val_10 = detail::readField<u32>(self, 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_10);
        u32 val_11 = detail::readField<u32>(self, 0x3c);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_11);
        mval_18 = val_12;
    } else {
        u32 val_13 = detail::readField<u32>(self, 0x24);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_14);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_13), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_15);
        u32 val_16 = detail::readField<u32>(detail::globalPtr(val_13), 0x8);
        u32 val_17 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_16);
        mval_18 = val_17;
    }
    f32 fval_19 = detail::readField<f32>(detail::globalPtr(mval_18), 0x204);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_19);
    f32 fval_21 = detail::readField<f32>(detail::globalPtr(mval_18), 0x214);
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_21);
    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    f32 fval_24 = detail::readField<f32>(detail::globalPtr(mval_18), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_22);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_23);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_24);
    u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_25);
    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    u32 val_31 = detail::readField<u32>(self, 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_26 - fval_29));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_27 - fval_30));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_20 - fval_28));
    u8 flag_32 = detail::readField<u8>(detail::globalPtr(val_31), 0x0);
    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    if (static_cast<u32>(flag_32) != 0x0u) {
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                           static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                           static_cast<f64>(static_cast<f32>(
                               std::fma(static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                        static_cast<f64>(static_cast<f32>(0.0f * 0.0f)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_34 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(0.0f * 0.0f))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(0.0f * 0.0f))))))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(static_cast<f32>(0.0f * 0.0f)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                     static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                         static_cast<f64>(static_cast<f32>(0.0f * 0.0f))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_35 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(0.0f * 0.0f))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(0.0f * 0.0f))))))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(static_cast<f32>(0.0f * 0.0f)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                     static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                         static_cast<f64>(static_cast<f32>(0.0f * 0.0f))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_36 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(0.0f * 0.0f))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(0.0f * 0.0f))))))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(static_cast<f32>(0.0f * 0.0f)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                     static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                         static_cast<f64>(static_cast<f32>(0.0f * 0.0f))))))))))) *
                            0.5f))));
        }
    } else {
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                           static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                               static_cast<f64>(static_cast<f32>(fval_38 * fval_38)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_39 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_38 * fval_38))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_38 * fval_38))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                    static_cast<f64>(static_cast<f32>(fval_38 * fval_38)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                           static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_38 * fval_38))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_40 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_38 * fval_38))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_38 * fval_38))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                    static_cast<f64>(static_cast<f32>(fval_38 * fval_38)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                           static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_38 * fval_38))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_41 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_38 * fval_38))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_38 * fval_38))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                    static_cast<f64>(static_cast<f32>(fval_38 * fval_38)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                           static_cast<f64>(static_cast<f32>(fval_20 - fval_28)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_38 * fval_38))))))))))) *
                            0.5f))));
        }
    }
    u32 val_44 = detail::readField<u32>(self, 0x20);
    botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x8), val_44,
                          detail::addOffset(stack_buf.ptr(), 0x38));
    f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    f32 fval_48 = detail::readField<f32>(self, 0x28);
    u32 val_49 = detail::readField<u32>(self, 0x0);
    f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_46 * fval_48));
    detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_47 * fval_48));
    u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_51);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_50 * fval_48));
    u32 val_53 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_52);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_53);
    botw::abi::call<void>(0x0339e1a4u, val_49, detail::addOffset(stack_buf.ptr(), 0x44));
}
BOTW_EXPORT(0x021e687c, &action_ForkAlwaysTargetVerticalRotate_calc__021e687c);

void action_ForkASHoldLinearMove_calc__021ea5b0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x029534d8u, val_1, 0x2fu, 0x0u, 0x0u, 0x0u);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x1c);
        u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
        if (static_cast<u32>(flag_4) == 0x0u) {
            u32 val_5 = detail::readField<u32>(self, 0x18);
            f32 gfval_6 = detail::readGlobal<f32>(0x10549decu);
            f32 gfval_7 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_8 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(gfval_6)));
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(gfval_7)));
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, val_9);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(gfval_8)));
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, val_10);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, val_11);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
            botw::abi::call<void>(0x02b74230u, val_1, fval_12);
            u32 val_13 = detail::readField<u32>(self, 0x14);
            f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_13), 0x0);
            botw::abi::call<void>(0x02b746c0u, val_1, fval_14);
        } else {
            u32 val_15 = detail::readField<u32>(self, 0x18);
            f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_15), 0x0);
            botw::abi::call<void>(0x02b741a4u, val_1, fval_16);
            u32 val_17 = detail::readField<u32>(self, 0x14);
            f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
            botw::abi::call<void>(0x02b746c0u, val_1, fval_18);
        }
    } else {
        u32 val_19 = detail::readField<u32>(self, 0x20);
        u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_20);
        u32 val_21 = detail::readField<u32>(detail::globalPtr(val_19), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_21);
        u32 val_22 = detail::readField<u32>(detail::globalPtr(val_19), 0x8);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_22);
        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                 static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_26 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_23 * fval_23))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_23 * fval_23))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_27 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_23 * fval_23))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_23 * fval_23))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_28 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_23 * fval_23))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_23 * fval_23))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x03c6fe08u, (val_1 + 0x1f8u),
                              detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_30 = detail::readField<u32>(self, 0x10);
        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_32 = detail::readField<f32>(detail::globalPtr(val_30), 0x0);
        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_31 * fval_32));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_33 * fval_32));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_34 * fval_32));
        botw::abi::call<void>(0x0339e0c0u, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_35 = detail::readField<u32>(self, 0x14);
        f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_35), 0x0);
        botw::abi::call<void>(0x02b746c0u, val_1, fval_36);
    }
}
BOTW_EXPORT(0x021ea5b0, &action_ForkASHoldLinearMove_calc__021ea5b0);

void action_ForkASTrgChargeArrow_calc__021ec324(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x1c);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x02953498u, val_4, 0x37u, 0x0u,
                                     detail::readField<u32>(detail::globalPtr(val_1), 0x0),
                                     detail::readField<u32>(detail::globalPtr(val_2), 0x0));
    if (res_6 == 0x0u) {
        u32 val_7 = detail::readField<u32>(self, 0x20);
        if (!(val_7 != 0x1u)) {
            u32 val_8 = detail::readField<u32>(self, 0x10);
            u32 val_9 = detail::readField<u32>(self, 0x0);
            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
            botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
            detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
            detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
            detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
            botw::abi::call<void>(0x0294caa0u, val_9, val_10,
                                  detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
        }
    } else {
        u32 val_13 = detail::readField<u32>(self, 0x14);
        detail::writeField<u32>(self, 0x20, 0x1u);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
        if (val_14 == 0x1u) {
            u8 flag_15 = detail::readField<u8>(self, 0xb);
            u32 val_16 = detail::readField<u32>(self, 0x20);
            detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_15) | 0x4u)));
            if (!(val_16 != 0x1u)) {
                u32 val_17 = detail::readField<u32>(self, 0x10);
                u32 val_18 = detail::readField<u32>(self, 0x0);
                u32 val_19 = detail::readField<u32>(detail::globalPtr(val_17), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
                detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
                detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
                detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
                botw::abi::call<void>(0x0294caa0u, val_18, val_19,
                                      detail::addOffset(stack_buf.ptr(), 0x8));
                botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
            }
        } else {
            if (val_14 == 0x2u) {
                detail::setFinished(self);
                u32 val_22 = detail::readField<u32>(self, 0x20);
                if (!(val_22 != 0x1u)) {
                    u32 val_23 = detail::readField<u32>(self, 0x10);
                    u32 val_24 = detail::readField<u32>(self, 0x0);
                    u32 val_25 = detail::readField<u32>(detail::globalPtr(val_23), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
                    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
                    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
                    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
                    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
                    botw::abi::call<void>(0x0294caa0u, val_24, val_25,
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
                }
            } else {
                u32 val_28 = detail::readField<u32>(self, 0x10);
                u32 val_29 = detail::readField<u32>(self, 0x0);
                u32 val_30 = detail::readField<u32>(detail::globalPtr(val_28), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
                detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
                detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
                detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
                botw::abi::call<void>(0x0294caa0u, val_29, val_30,
                                      detail::addOffset(stack_buf.ptr(), 0x8));
                botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
            }
        }
    }
}
BOTW_EXPORT(0x021ec324, &action_ForkASTrgChargeArrow_calc__021ec324);

void action_ForkASTrgStepMove_calc__021f3408(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xf8u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x10);
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        botw::abi::call<void>(0x02b6bce4u, val_4, val_5);
        u32 val_7 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x38), val_7);
        u32 val_9 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x10263a00u);
        u32 res_10 = botw::abi::call<u32>(0x02953354u, val_9, 0x2fu,
                                          detail::addOffset(stack_buf.ptr(), 0x68), 0x0u, 0x0u);
        u32 mval_162 = 0u;
        if (res_10 == 0x0u) {
            f32 fval_11 = detail::readField<f32>(self, 0x34);
            u32 mval_103 = 0u;
            if (!(static_cast<f64>(fval_11) > static_cast<f64>(0.0f))) {
                botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x28), 0.5f);
                u32 val_13 = detail::readField<u32>(self, 0x24);
                u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_14);
                u32 val_15 = detail::readField<u32>(detail::globalPtr(val_13), 0x4);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_15);
                u32 val_16 = detail::readField<u32>(detail::globalPtr(val_13), 0x8);
                u32 val_17 = detail::readField<u32>(self, 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_16);
                f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_17), 0x204);
                f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_18);
                f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_17), 0x214);
                detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_20);
                f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_17), 0x224);
                u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
                detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_21);
                u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x40);
                detail::writeField<u32>(stack_buf.ptr(), 0x88, val_22);
                u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x38);
                detail::writeField<u32>(stack_buf.ptr(), 0x8c, val_23);
                f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
                detail::writeField<u32>(stack_buf.ptr(), 0x84, val_24);
                f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x84);
                f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x88);
                f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_19 - fval_25));
                detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_28 - fval_26));
                detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_29 - fval_27));
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
                u32 val_30 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_30);
                f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                u32 val_32 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_32);
                f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                u32 val_34 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
                detail::writeField<f32>(stack_buf.ptr(), 0x44, (-(fval_31)));
                u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x44);
                detail::writeField<f32>(stack_buf.ptr(), 0x48, (-(fval_33)));
                u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x48);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_34);
                f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_35);
                detail::writeField<u32>(stack_buf.ptr(), 0x60, val_36);
                f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x60);
                f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
                detail::writeField<f32>(stack_buf.ptr(), 0x4c, (-(fval_37)));
                u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
                detail::writeField<u32>(stack_buf.ptr(), 0x64, val_40);
                f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x64);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_39);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_41);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_38);
                f32 fmv_48 = 0.0f;
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                   static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                       static_cast<f64>(static_cast<f32>(fval_38 * fval_38)))))))) >
                      static_cast<f64>(0.0f))) {
                    fmv_48 = static_cast<f32>(
                        std::fma(static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                     static_cast<f64>(static_cast<f32>(fval_38 * fval_38)))))));
                } else {
                    f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x8,
                        static_cast<f32>(
                            fval_42 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_39),
                                                              static_cast<f64>(fval_39),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_38 * fval_38))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_39),
                                                              static_cast<f64>(fval_39),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_38 * fval_38))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_38 * fval_38)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_39),
                                                          static_cast<f64>(fval_39),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_38 * fval_38))))))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0xc,
                        static_cast<f32>(
                            fval_43 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_39),
                                                              static_cast<f64>(fval_39),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_38 * fval_38))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_39),
                                                              static_cast<f64>(fval_39),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_38 * fval_38))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_38 * fval_38)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_39),
                                                          static_cast<f64>(fval_39),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_38 * fval_38))))))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x10,
                        static_cast<f32>(
                            fval_44 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_39),
                                                              static_cast<f64>(fval_39),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_38 * fval_38))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(fval_41),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_39),
                                                              static_cast<f64>(fval_39),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_38 * fval_38))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_38 * fval_38)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_39),
                                                          static_cast<f64>(fval_39),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_38 * fval_38))))))))))) *
                                    0.5f))));
                    fmv_48 = static_cast<f32>(
                        static_cast<f32>(std::fma(
                            static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                static_cast<f64>(static_cast<f32>(fval_38 * fval_38))))))) *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_39),
                                                          static_cast<f64>(fval_39),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_38 * fval_38))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_39),
                                                          static_cast<f64>(fval_39),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_38 * fval_38))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                        static_cast<f64>(static_cast<f32>(fval_38 * fval_38)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_38 * fval_38))))))))))) *
                                0.5f)));
                }
                if (!(static_cast<f64>(fmv_48) < static_cast<f64>(1.1920929e-07f))) {
                } else {
                    f32 gfval_49 = detail::readGlobal<f32>(0x10549de8u);
                    f32 gfval_50 = detail::readGlobal<f32>(0x10549decu);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_49);
                    f32 gfval_51 = detail::readGlobal<f32>(0x10549df0u);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_50);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_51);
                }
                u32 val_55 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                u32 val_56 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                u32 val_57 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                detail::writeField<u32>(stack_buf.ptr(), 0x94, val_55);
                detail::writeField<u32>(stack_buf.ptr(), 0x98, val_56);
                detail::writeField<u32>(stack_buf.ptr(), 0x90, val_57);
                botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14),
                                      detail::addOffset(stack_buf.ptr(), 0x14),
                                      detail::addOffset(stack_buf.ptr(), 0x90));
                f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                   static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                       static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) >
                      static_cast<f64>(0.0f))) {
                } else {
                    f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    f32 fval_62 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_63 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x1c,
                        static_cast<f32>(
                            fval_61 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_59),
                                                              static_cast<f64>(fval_59),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_58 * fval_58))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_59),
                                                              static_cast<f64>(fval_59),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_58 * fval_58))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_58 * fval_58)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_59),
                                                          static_cast<f64>(fval_59),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_58 * fval_58))))))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x14,
                        static_cast<f32>(
                            fval_62 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_59),
                                                              static_cast<f64>(fval_59),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_58 * fval_58))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_59),
                                                              static_cast<f64>(fval_59),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_58 * fval_58))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_58 * fval_58)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_59),
                                                          static_cast<f64>(fval_59),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_58 * fval_58))))))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x18,
                        static_cast<f32>(
                            fval_63 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_59),
                                                              static_cast<f64>(fval_59),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_58 * fval_58))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(fval_60),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_59),
                                                              static_cast<f64>(fval_59),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_58 * fval_58))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_58 * fval_58)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_59),
                                                          static_cast<f64>(fval_59),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_58 * fval_58))))))))))) *
                                    0.5f))));
                }
                u32 val_66 = detail::readField<u32>(self, 0x1c);
                f32 fval_67 = detail::readField<f32>(detail::globalPtr(val_66), 0x0);
                botw::abi::call<void>(0x02b7fe28u, detail::addOffset(self, 0x38),
                                      detail::addOffset(stack_buf.ptr(), 0x14),
                                      detail::addOffset(stack_buf.ptr(), 0x90), 0x1u, 0.119999997f,
                                      fval_67, static_cast<f32>(fval_67 * 0.100000001f));
                botw::abi::call<void>(0x02b81480u, detail::addOffset(self, 0x38), res_2);
                u8 flag_70 = detail::readField<u8>(self, 0xb);
                detail::writeField<u8>(self, 0xb,
                                       static_cast<u8>((static_cast<u32>(flag_70) | 0x4u)));
                botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x28));
                f32 fval_71 = detail::readField<f32>(self, 0x28);
                botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_71 * 30.0f));
                u32 val_73 = detail::readField<u32>(self, 0x0);
                f32 fval_74 = detail::readField<f32>(detail::globalPtr(val_73), 0x200);
                detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_74);
                f32 fval_75 = detail::readField<f32>(detail::globalPtr(val_73), 0x210);
                u32 val_76 = detail::readField<u32>(stack_buf.ptr(), 0x50);
                detail::writeField<f32>(stack_buf.ptr(), 0x54, fval_75);
                u32 val_77 = detail::readField<u32>(stack_buf.ptr(), 0x54);
                f32 fval_78 = detail::readField<f32>(detail::globalPtr(val_73), 0x220);
                detail::writeField<u32>(stack_buf.ptr(), 0xa0, val_77);
                detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_78);
                u32 val_79 = detail::readField<u32>(stack_buf.ptr(), 0x58);
                detail::writeField<u32>(stack_buf.ptr(), 0x9c, val_76);
                detail::writeField<u32>(stack_buf.ptr(), 0xa4, val_79);
                botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x9c));
                u32 val_81 = detail::readField<u32>(self, 0x24);
                u32 val_82 = detail::readField<u32>(detail::globalPtr(val_81), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x20, val_82);
                u32 val_83 = detail::readField<u32>(detail::globalPtr(val_81), 0x4);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, val_83);
                u32 val_84 = detail::readField<u32>(detail::globalPtr(val_81), 0x8);
                u32 val_85 = detail::readField<u32>(self, 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, val_84);
                mval_103 = val_85;
            } else {
                botw::abi::call<void>(0x0379241cu, detail::addOffset(self, 0x34), -1.0f);
                botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x28), 0.939999998f);
                botw::abi::call<void>(0x02b744a0u, res_2, 0.699999988f);
                u8 flag_87 = detail::readField<u8>(self, 0xb);
                detail::writeField<u8>(self, 0xb,
                                       static_cast<u8>((static_cast<u32>(flag_87) & 0xfffffffbu)));
                botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x28));
                f32 fval_88 = detail::readField<f32>(self, 0x28);
                botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_88 * 30.0f));
                u32 val_90 = detail::readField<u32>(self, 0x0);
                f32 fval_91 = detail::readField<f32>(detail::globalPtr(val_90), 0x200);
                detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_91);
                f32 fval_92 = detail::readField<f32>(detail::globalPtr(val_90), 0x210);
                u32 val_93 = detail::readField<u32>(stack_buf.ptr(), 0x50);
                detail::writeField<f32>(stack_buf.ptr(), 0x54, fval_92);
                f32 fval_94 = detail::readField<f32>(detail::globalPtr(val_90), 0x220);
                u32 val_95 = detail::readField<u32>(stack_buf.ptr(), 0x54);
                detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_94);
                u32 val_96 = detail::readField<u32>(stack_buf.ptr(), 0x58);
                detail::writeField<u32>(stack_buf.ptr(), 0xa0, val_95);
                detail::writeField<u32>(stack_buf.ptr(), 0x9c, val_93);
                detail::writeField<u32>(stack_buf.ptr(), 0xa4, val_96);
                botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x9c));
                u32 val_98 = detail::readField<u32>(self, 0x24);
                u32 val_99 = detail::readField<u32>(detail::globalPtr(val_98), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x20, val_99);
                u32 val_100 = detail::readField<u32>(detail::globalPtr(val_98), 0x4);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, val_100);
                u32 val_101 = detail::readField<u32>(detail::globalPtr(val_98), 0x8);
                u32 val_102 = detail::readField<u32>(self, 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, val_101);
                mval_103 = val_102;
            }
            mval_162 = mval_103;
        } else {
            f32 fval_107 = detail::readField<f32>(stack_buf.ptr(), 0x70);
            u32 val_108 = detail::readField<u32>(self, 0x0);
            detail::writeField<f32>(self, 0x34, fval_107);
            f32 fval_109 = detail::readField<f32>(detail::globalPtr(val_108), 0x200);
            detail::writeField<f32>(self, 0x5c, fval_109);
            f32 fval_110 = detail::readField<f32>(detail::globalPtr(val_108), 0x210);
            u32 val_111 = detail::readField<u32>(self, 0x24);
            detail::writeField<f32>(self, 0x60, fval_110);
            f32 fval_112 = detail::readField<f32>(detail::globalPtr(val_108), 0x220);
            detail::writeField<f32>(self, 0x64, fval_112);
            u32 val_113 = detail::readField<u32>(detail::globalPtr(val_111), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_113);
            u32 val_114 = detail::readField<u32>(detail::globalPtr(val_111), 0x4);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_114);
            u32 val_115 = detail::readField<u32>(detail::globalPtr(val_111), 0x8);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_115);
            f32 fval_116 = detail::readField<f32>(detail::globalPtr(val_108), 0x204);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_116);
            f32 fval_117 = detail::readField<f32>(detail::globalPtr(val_108), 0x214);
            u32 val_118 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_117);
            f32 fval_119 = detail::readField<f32>(detail::globalPtr(val_108), 0x224);
            u32 val_120 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_119);
            u32 val_121 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_120);
            detail::writeField<u32>(stack_buf.ptr(), 0x38, val_118);
            f32 fval_122 = detail::readField<f32>(stack_buf.ptr(), 0x38);
            f32 fval_123 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            f32 fval_124 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_125 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x40, val_121);
            f32 fval_126 = detail::readField<f32>(stack_buf.ptr(), 0x40);
            f32 fval_127 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_124 - fval_122));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_125 - fval_123));
            f32 fval_128 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_127 - fval_126));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            u32 mval_133 = 0u;
            f32 fmv_137 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                      static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                      static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_127 - fval_126) *
                                                        static_cast<f32>(fval_127 - fval_126)))))) >
                  static_cast<f64>(0.0f))) {
                mval_133 = val_108;
                fmv_137 = static_cast<f32>(std::fma(
                    static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                    static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_127 - fval_126) *
                                                      static_cast<f32>(fval_127 - fval_126)))));
            } else {
                f32 fval_129 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_130 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_131 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                u32 val_132 = detail::readField<u32>(self, 0x0);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_129 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f32>(fval_127 - fval_126) *
                                                 static_cast<f32>(fval_127 - fval_126))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f32>(fval_127 - fval_126) *
                                                 static_cast<f32>(fval_127 - fval_126))))))))))),
                                static_cast<f64>(static_cast<f32>(
                                    std::fma(static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f32>(fval_127 - fval_126) *
                                                 static_cast<f32>(fval_127 - fval_126)))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_128),
                                               static_cast<f64>(fval_128),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_127 - fval_126) *
                                                   static_cast<f32>(fval_127 - fval_126))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x8,
                    static_cast<f32>(
                        fval_130 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f32>(fval_127 - fval_126) *
                                                 static_cast<f32>(fval_127 - fval_126))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f32>(fval_127 - fval_126) *
                                                 static_cast<f32>(fval_127 - fval_126))))))))))),
                                static_cast<f64>(static_cast<f32>(
                                    std::fma(static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f32>(fval_127 - fval_126) *
                                                 static_cast<f32>(fval_127 - fval_126)))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_128),
                                               static_cast<f64>(fval_128),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_127 - fval_126) *
                                                   static_cast<f32>(fval_127 - fval_126))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(
                        fval_131 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f32>(fval_127 - fval_126) *
                                                 static_cast<f32>(fval_127 - fval_126))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f32>(fval_127 - fval_126) *
                                                 static_cast<f32>(fval_127 - fval_126))))))))))),
                                static_cast<f64>(static_cast<f32>(
                                    std::fma(static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f32>(fval_127 - fval_126) *
                                                 static_cast<f32>(fval_127 - fval_126)))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_128),
                                               static_cast<f64>(fval_128),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_127 - fval_126) *
                                                   static_cast<f32>(fval_127 - fval_126))))))))) *
                                0.5f))));
                mval_133 = val_132;
                fmv_137 = static_cast<f32>(
                    static_cast<f32>(
                        std::fma(static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                 static_cast<f64>(
                                     static_cast<f32>(static_cast<f32>(fval_127 - fval_126) *
                                                      static_cast<f32>(fval_127 - fval_126))))) *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_128),
                                               static_cast<f64>(fval_128),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_127 - fval_126) *
                                                   static_cast<f32>(fval_127 - fval_126))))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(fval_127 - fval_126) *
                                            static_cast<f32>(fval_127 - fval_126))))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f32>(fval_127 - fval_126) *
                                             static_cast<f32>(fval_127 - fval_126)))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_128), static_cast<f64>(fval_128),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_127 - fval_126) *
                                               static_cast<f32>(fval_127 - fval_126))))))))) *
                            0.5f)));
            }
            u32 val_138 = detail::readField<u32>(self, 0x10);
            u32 val_139 = detail::readField<u32>(self, 0x14);
            u32 val_140 = detail::readField<u32>(detail::globalPtr(val_138), 0x0);
            f32 fres_141 = botw::abi::call<f32>(0x02b6bce4u, mval_133, val_140);
            f32 fval_142 = detail::readField<f32>(detail::globalPtr(val_139), 0x0);
            f32 fval_143 = detail::readField<f32>(stack_buf.ptr(), 0x70);
            u32 val_144 = detail::readField<u32>(self, 0x18);
            detail::writeField<f32>(
                self, 0x28,
                static_cast<f32>(
                    static_cast<f32>(
                        static_cast<f32>(
                            ((static_cast<f64>(static_cast<f32>(
                                 fmv_137 - static_cast<f32>(fval_142 + fres_141)))) >= 0.0
                                 ? (static_cast<f64>(static_cast<f32>(
                                       fmv_137 - static_cast<f32>(fval_142 + fres_141))))
                                 : (static_cast<f64>(0.0f)))) /
                        fval_143) *
                    1.29999995f));
            detail::writeField<f32>(
                self, 0x2c,
                static_cast<f32>(
                    static_cast<f32>(
                        static_cast<f32>(
                            ((static_cast<f64>(static_cast<f32>(
                                 fmv_137 - static_cast<f32>(fval_142 + fres_141)))) >= 0.0
                                 ? (static_cast<f64>(static_cast<f32>(
                                       fmv_137 - static_cast<f32>(fval_142 + fres_141))))
                                 : (static_cast<f64>(0.0f)))) /
                        fval_143) *
                    1.29999995f));
            botw::abi::call<void>(0x037941a4u, detail::addOffset(self, 0x28), val_144);
            u8 flag_146 = detail::readField<u8>(self, 0xb);
            detail::writeField<u8>(self, 0xb,
                                   static_cast<u8>((static_cast<u32>(flag_146) & 0xfffffffbu)));
            botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x28));
            f32 fval_147 = detail::readField<f32>(self, 0x28);
            botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_147 * 30.0f));
            u32 val_149 = detail::readField<u32>(self, 0x0);
            f32 fval_150 = detail::readField<f32>(detail::globalPtr(val_149), 0x200);
            detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_150);
            f32 fval_151 = detail::readField<f32>(detail::globalPtr(val_149), 0x210);
            u32 val_152 = detail::readField<u32>(stack_buf.ptr(), 0x50);
            detail::writeField<f32>(stack_buf.ptr(), 0x54, fval_151);
            u32 val_153 = detail::readField<u32>(stack_buf.ptr(), 0x54);
            f32 fval_154 = detail::readField<f32>(detail::globalPtr(val_149), 0x220);
            detail::writeField<u32>(stack_buf.ptr(), 0xa0, val_153);
            detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_154);
            u32 val_155 = detail::readField<u32>(stack_buf.ptr(), 0x58);
            detail::writeField<u32>(stack_buf.ptr(), 0x9c, val_152);
            detail::writeField<u32>(stack_buf.ptr(), 0xa4, val_155);
            botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x9c));
            u32 val_157 = detail::readField<u32>(self, 0x24);
            u32 val_158 = detail::readField<u32>(detail::globalPtr(val_157), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, val_158);
            u32 val_159 = detail::readField<u32>(detail::globalPtr(val_157), 0x4);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, val_159);
            u32 val_160 = detail::readField<u32>(detail::globalPtr(val_157), 0x8);
            u32 val_161 = detail::readField<u32>(self, 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, val_160);
            mval_162 = val_161;
        }
        f32 fval_166 = detail::readField<f32>(detail::globalPtr(mval_162), 0x204);
        f32 fval_167 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_168 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_166);
        f32 fval_169 = detail::readField<f32>(detail::globalPtr(mval_162), 0x214);
        u32 val_170 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_169);
        f32 fval_171 = detail::readField<f32>(detail::globalPtr(mval_162), 0x224);
        u32 val_172 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_171);
        u32 val_173 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, val_172);
        detail::writeField<u32>(stack_buf.ptr(), 0x78, val_170);
        f32 fval_174 = detail::readField<f32>(stack_buf.ptr(), 0x78);
        f32 fval_175 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, val_173);
        f32 fval_176 = detail::readField<f32>(stack_buf.ptr(), 0x80);
        f32 fval_177 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_167 - fval_174));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_168 - fval_175));
        f32 fval_178 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_177 - fval_176));
        f32 fmv_179 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                  static_cast<f64>(fval_178), static_cast<f64>(fval_178),
                  static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_177 - fval_176) *
                                                    static_cast<f32>(fval_177 - fval_176)))))) >
              static_cast<f64>(0.0f))) {
            fmv_179 = 0.0f;
        } else {
            fmv_179 = static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_178), static_cast<f64>(fval_178),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_177 - fval_176) *
                                           static_cast<f32>(fval_177 - fval_176))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_178), static_cast<f64>(fval_178),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_177 - fval_176) *
                                           static_cast<f32>(fval_177 - fval_176))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_178), static_cast<f64>(fval_178),
                                 static_cast<f64>(
                                     static_cast<f32>(static_cast<f32>(fval_177 - fval_176) *
                                                      static_cast<f32>(fval_177 - fval_176)))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   std::fma(static_cast<f64>(fval_178), static_cast<f64>(fval_178),
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(fval_177 - fval_176) *
                                                static_cast<f32>(fval_177 - fval_176))))))))) *
                    0.5f));
        }
        u32 val_180 = detail::readField<u32>(self, 0x20);
        f32 fval_181 = detail::readField<f32>(detail::globalPtr(val_180), 0x0);
        if (!(static_cast<f64>(static_cast<f32>(
                  fmv_179 *
                  static_cast<f32>(std::fma(static_cast<f64>(fval_178), static_cast<f64>(fval_178),
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(fval_177 - fval_176) *
                                                static_cast<f32>(fval_177 - fval_176))))))) >
              static_cast<f64>(fval_181))) {
            detail::setFinished(self);
        }
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x021f3408, &action_ForkASTrgStepMove_calc__021f3408);

void action_ForkASTrgTurnGround_calc__021f4bd4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (val_2 == 0x0u) {
        return;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10263a00u);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x10263910u);
        u32 res_3 = botw::abi::call<u32>(0x02953354u, val_1, 0x29u,
                                         detail::addOffset(stack_buf.ptr(), 0x20), 0x0u, 0x0u);
        if (res_3 == 0x0u) {
            detail::writeField<u32>(stack_buf.ptr(), 0x30, 0xffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x3716640u);
            u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_2, 0x29u, 0x0u, 0x0u, 0x0u,
                                             detail::addOffset(stack_buf.ptr(), 0x30), 0x1u);
            if (res_4 == 0x0u) {
                u32 val_5 = detail::readField<u32>(self, 0x0);
                u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
                if (!(res_6 == 0x0u)) {
                    f32 fval_7 = detail::readField<f32>(self, 0x68);
                    botw::abi::call<void>(0x0344a37cu, res_6, fval_7);
                }
                u8 flag_9 = detail::readField<u8>(self, 0xb);
                u8 flag_10 = detail::readField<u8>(self, 0x64);
                detail::writeField<u8>(self, 0xb,
                                       static_cast<u8>((static_cast<u32>(flag_9) | 0x4u)));
                if (static_cast<u32>(flag_10) == 0x0u) {
                    botw::abi::call<void>(0x02b746c0u, val_1, 0.00999999978f);
                    return;
                } else {
                    u32 val_11 = detail::readField<u32>(self, 0x0);
                    u32 res_12 = botw::abi::call<u32>(0x037966a8u, val_11);
                    if (res_12 == 0x0u) {
                        return;
                    } else {
                        u32 res_13 = botw::abi::call<u32>(0x0344f3c0u, res_12);
                        if (res_13 != 0x0u) {
                            botw::abi::call<void>(0x02b746c0u, val_1, 0.00999999978f);
                            return;
                        } else {
                            u32 val_14 = detail::readField<u32>(self, 0x18);
                            u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x0);
                            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_15);
                            u32 val_16 = detail::readField<u32>(detail::globalPtr(val_14), 0x4);
                            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_16);
                            u32 val_17 = detail::readField<u32>(self, 0x0);
                            u32 val_18 = detail::readField<u32>(detail::globalPtr(val_14), 0x8);
                            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_18);
                            botw::abi::call<void>(0x03c6fe08u, (val_17 + 0x1f8u),
                                                  detail::addOffset(stack_buf.ptr(), 0x8),
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                            u32 val_20 = detail::readField<u32>(self, 0x14);
                            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                            f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_20), 0x0);
                            f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                            u32 val_25 = detail::readField<u32>(self, 0x0);
                            detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                                    static_cast<f32>(fval_21 * fval_23));
                            detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                                    static_cast<f32>(fval_22 * fval_23));
                            u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                            u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                            detail::writeField<u32>(stack_buf.ptr(), 0x38, val_26);
                            detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                                    static_cast<f32>(fval_24 * fval_23));
                            u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                            detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_27);
                            detail::writeField<u32>(stack_buf.ptr(), 0x40, val_28);
                            botw::abi::call<void>(0x0339e1a4u, val_25,
                                                  detail::addOffset(stack_buf.ptr(), 0x38));
                            return;
                        }
                    }
                }
            } else {
                u8 flag_29 = detail::readField<u8>(self, 0xb);
                detail::writeField<u8>(self, 0xb,
                                       static_cast<u8>((static_cast<u32>(flag_29) & 0xfffffffbu)));
                botw::abi::call<void>(0x021f4944u, self);
                return;
            }
        } else {
            u32 val_30 = detail::readField<u32>(self, 0x0);
            u32 res_31 = botw::abi::call<u32>(0x037966a8u, val_30);
            if (!(res_31 == 0x0u)) {
                botw::abi::call<void>(0x0344a37cu, res_31, 0.0f);
            }
            u8 flag_32 = detail::readField<u8>(self, 0xb);
            f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            detail::writeField<u8>(self, 0xb,
                                   static_cast<u8>((static_cast<u32>(flag_32) & 0xfffffffbu)));
            botw::abi::call<void>(0x021f45c8u, self, fval_33);
            detail::writeField<u8>(self, 0x64, static_cast<u8>(0x1u));
            return;
        }
    }
}
BOTW_EXPORT(0x021f4bd4, &action_ForkASTrgTurnGround_calc__021f4bd4);

void action_ForkASTrgWeaponDrop_calc__021f5624(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02953498u, val_1, 0x46u, 0x0u, 0x0u, 0x0u);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x021f548cu, self);
    }
}
BOTW_EXPORT(0x021f5624, &action_ForkASTrgWeaponDrop_calc__021f5624);

void action_ForkBattleNodeForAttackGround_calc__021f6998(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xe8u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037a4ed8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02953444u, val_3, 0x2cu, 0x0u, 0x0u, 0x0u);
        if (!(res_4 == 0x0u)) {
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0xa8);
            detail::writeField<u32>(detail::globalPtr(res_2), 0xa8, (val_5 & 0xffffffbfu));
        }
        u32 val_6 = detail::readField<u32>(self, 0x0);
        u32 res_7 = botw::abi::call<u32>(0x02953354u, val_6, 0x2cu, 0x0u, 0x0u, 0x0u);
        if (!(res_7 == 0x0u)) {
            u32 val_8 = detail::readField<u32>(detail::globalPtr(res_2), 0xa8);
            detail::writeField<u32>(detail::globalPtr(res_2), 0xa8,
                                    ((val_8 | 0x40u) & 0xfffff3ffu));
        }
        u32 val_9 = detail::readField<u32>(self, 0x0);
        u32 res_10 = botw::abi::call<u32>(0x029534d8u, val_9, 0x2cu, 0x0u, 0x0u, 0x0u);
        if (!(res_10 == 0x0u)) {
            botw::abi::call<void>(0x0318d970u, res_2, detail::addOffset(stack_buf.ptr(), 0x8c));
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x98);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xb8);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_12);
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0xa8);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_13);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_14);
            botw::abi::call<void>(0x0318d9ecu, res_2, detail::addOffset(stack_buf.ptr(), 0x80));
            u32 val_16 = detail::readField<u32>(self, 0x10);
            u8 flag_17 = detail::readField<u8>(detail::globalPtr(val_16), 0x0);
            u32 val_18 = detail::readField<u32>(self, 0x14);
            if (static_cast<u32>(flag_17) == 0x0u) {
                u32 val_19 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x03c6fdb4u, (val_19 + 0x1f8u), val_18,
                                      detail::addOffset(stack_buf.ptr(), 0x74));
                u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x74);
                u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x78);
                detail::writeField<u32>(stack_buf.ptr(), 0x48, val_21);
                f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x48);
                u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
                detail::writeField<u32>(stack_buf.ptr(), 0x30, val_21);
                f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_23);
                detail::writeField<u32>(stack_buf.ptr(), 0x34, val_23);
                detail::writeField<u32>(stack_buf.ptr(), 0x44, val_20);
                detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_24 - 5.0f));
                detail::writeField<f32>(stack_buf.ptr(), 0x48, static_cast<f32>(fval_22 + 5.0f));
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_20);
            } else {
                botw::abi::call<void>(0x03c6fdb4u, detail::addOffset(stack_buf.ptr(), 0x8c), val_18,
                                      detail::addOffset(stack_buf.ptr(), 0x74));
                u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x74);
                u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x78);
                detail::writeField<u32>(stack_buf.ptr(), 0x48, val_26);
                f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x48);
                detail::writeField<u32>(stack_buf.ptr(), 0x30, val_26);
                f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_25);
                detail::writeField<u32>(stack_buf.ptr(), 0x34, val_29);
                detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_29);
                detail::writeField<f32>(stack_buf.ptr(), 0x48, static_cast<f32>(fval_27 + 5.0f));
                detail::writeField<u32>(stack_buf.ptr(), 0x44, val_25);
                detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_28 - 5.0f));
            }
            u32 res_32 =
                botw::abi::call<u32>(0x02b678a8u, detail::addOffset(stack_buf.ptr(), 0x44),
                                     detail::addOffset(stack_buf.ptr(), 0x2c),
                                     detail::addOffset(stack_buf.ptr(), 0x20), 0x0u, 0x0u, 0.0f);
            f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            u32 mval_83 = 0u;
            f32 fmv_84 = 0.0f;
            if (res_32 == 0x0u) {
                f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_35);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_36);
                f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x50, static_cast<f32>(fval_37 - fval_33));
                detail::writeField<f32>(stack_buf.ptr(), 0x54, static_cast<f32>(fval_38 - fval_34));
                u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x54);
                detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_39);
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_41);
                f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x84);
                detail::writeField<f32>(stack_buf.ptr(), 0x58, static_cast<f32>(fval_39 - fval_40));
                u32 val_44 = detail::readField<u32>(stack_buf.ptr(), 0x58);
                u32 val_45 = detail::readField<u32>(self, 0x0);
                u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0x50);
                detail::writeField<f32>(stack_buf.ptr(), 0x3c, static_cast<f32>(fval_42 + fval_43));
                detail::writeField<u32>(stack_buf.ptr(), 0x40, val_44);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, val_46);
                u32 res_47 = botw::abi::call<u32>(0x0294e940u, val_45);
                f32 fval_48 = detail::readField<f32>(detail::globalPtr(res_47), 0x0);
                f32 fval_49 = detail::readField<f32>(detail::globalPtr(res_47), 0x4);
                f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x5c, static_cast<f32>(fval_48 - fval_33));
                detail::writeField<f32>(stack_buf.ptr(), 0x60, static_cast<f32>(fval_49 - fval_34));
                f32 fval_51 = detail::readField<f32>(detail::globalPtr(res_47), 0x8);
                u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_52);
                detail::writeField<f32>(stack_buf.ptr(), 0x64, static_cast<f32>(fval_51 - fval_50));
                u32 val_53 = detail::readField<u32>(stack_buf.ptr(), 0x64);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_53);
                f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                f32 fmv_59 = 0.0f;
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                   static_cast<f64>(static_cast<f32>(fval_54 * fval_54))))) >
                      static_cast<f64>(0.0f))) {
                    fmv_59 = static_cast<f32>(
                        std::fma(static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                 static_cast<f64>(static_cast<f32>(fval_54 * fval_54))));
                } else {
                    f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x8,
                        static_cast<f32>(
                            fval_56 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_55),
                                                                static_cast<f64>(fval_55),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_54 * fval_54)))))))) *
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_55),
                                                                static_cast<f64>(fval_55),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_54 * fval_54)))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                        static_cast<f64>(static_cast<f32>(fval_54 * fval_54))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_54 * fval_54)))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0xc,
                        static_cast<f32>(
                            fval_57 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_55),
                                                                static_cast<f64>(fval_55),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_54 * fval_54)))))))) *
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_55),
                                                                static_cast<f64>(fval_55),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_54 * fval_54)))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                        static_cast<f64>(static_cast<f32>(fval_54 * fval_54))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_54 * fval_54)))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x10,
                        static_cast<f32>(
                            fval_58 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_55),
                                                                static_cast<f64>(fval_55),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_54 * fval_54)))))))) *
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_55),
                                                                static_cast<f64>(fval_55),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_54 * fval_54)))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                        static_cast<f64>(static_cast<f32>(fval_54 * fval_54))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_54 * fval_54)))))))) *
                                    0.5f))));
                    fmv_59 = static_cast<f32>(
                        static_cast<f32>(
                            std::fma(static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                     static_cast<f64>(static_cast<f32>(fval_54 * fval_54)))) *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_54 * fval_54)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_54 * fval_54)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                    static_cast<f64>(static_cast<f32>(fval_54 * fval_54))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_55), static_cast<f64>(fval_55),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_54 * fval_54)))))))) *
                                0.5f)));
                }
                mval_83 = res_47;
                fmv_84 = fmv_59;
            } else {
                f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                f32 fval_62 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                f32 fval_63 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x50, static_cast<f32>(fval_60 - fval_33));
                detail::writeField<f32>(stack_buf.ptr(), 0x54, static_cast<f32>(fval_61 - fval_34));
                u32 val_64 = detail::readField<u32>(stack_buf.ptr(), 0x54);
                u32 val_65 = detail::readField<u32>(stack_buf.ptr(), 0x50);
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_64);
                f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                f32 fval_67 = detail::readField<f32>(stack_buf.ptr(), 0x84);
                detail::writeField<f32>(stack_buf.ptr(), 0x58, static_cast<f32>(fval_62 - fval_63));
                u32 val_68 = detail::readField<u32>(stack_buf.ptr(), 0x58);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, val_65);
                u32 val_69 = detail::readField<u32>(self, 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x40, val_68);
                detail::writeField<f32>(stack_buf.ptr(), 0x3c, static_cast<f32>(fval_66 + fval_67));
                u32 res_70 = botw::abi::call<u32>(0x0294e940u, val_69);
                f32 fval_71 = detail::readField<f32>(detail::globalPtr(res_70), 0x0);
                f32 fval_72 = detail::readField<f32>(detail::globalPtr(res_70), 0x4);
                f32 fval_73 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x5c, static_cast<f32>(fval_71 - fval_33));
                detail::writeField<f32>(stack_buf.ptr(), 0x60, static_cast<f32>(fval_72 - fval_34));
                f32 fval_74 = detail::readField<f32>(detail::globalPtr(res_70), 0x8);
                u32 val_75 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_75);
                detail::writeField<f32>(stack_buf.ptr(), 0x64, static_cast<f32>(fval_74 - fval_73));
                u32 val_76 = detail::readField<u32>(stack_buf.ptr(), 0x64);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_76);
                f32 fval_77 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_78 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                f32 fmv_82 = 0.0f;
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                   static_cast<f64>(static_cast<f32>(fval_77 * fval_77))))) >
                      static_cast<f64>(0.0f))) {
                    fmv_82 = static_cast<f32>(
                        std::fma(static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                 static_cast<f64>(static_cast<f32>(fval_77 * fval_77))));
                } else {
                    f32 fval_79 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_80 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_81 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x8,
                        static_cast<f32>(
                            fval_79 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_78),
                                                                static_cast<f64>(fval_78),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_77 * fval_77)))))))) *
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_78),
                                                                static_cast<f64>(fval_78),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_77 * fval_77)))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                        static_cast<f64>(static_cast<f32>(fval_77 * fval_77))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_77 * fval_77)))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0xc,
                        static_cast<f32>(
                            fval_80 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_78),
                                                                static_cast<f64>(fval_78),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_77 * fval_77)))))))) *
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_78),
                                                                static_cast<f64>(fval_78),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_77 * fval_77)))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                        static_cast<f64>(static_cast<f32>(fval_77 * fval_77))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_77 * fval_77)))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x10,
                        static_cast<f32>(
                            fval_81 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_78),
                                                                static_cast<f64>(fval_78),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_77 * fval_77)))))))) *
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_78),
                                                                static_cast<f64>(fval_78),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_77 * fval_77)))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                        static_cast<f64>(static_cast<f32>(fval_77 * fval_77))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_77 * fval_77)))))))) *
                                    0.5f))));
                    fmv_82 = static_cast<f32>(
                        static_cast<f32>(
                            std::fma(static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                     static_cast<f64>(static_cast<f32>(fval_77 * fval_77)))) *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_77 * fval_77)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_77 * fval_77)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                    static_cast<f64>(static_cast<f32>(fval_77 * fval_77))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_78), static_cast<f64>(fval_78),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_77 * fval_77)))))))) *
                                0.5f)));
                }
                mval_83 = res_70;
                fmv_84 = fmv_82;
            }
            f32 fval_85 = detail::readField<f32>(stack_buf.ptr(), 0x40);
            u32 val_86 = detail::readField<u32>(detail::globalPtr(mval_83), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x68, val_86);
            f32 fval_87 = detail::readField<f32>(stack_buf.ptr(), 0x38);
            u32 val_88 = detail::readField<u32>(detail::globalPtr(mval_83), 0x4);
            detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_88);
            u32 val_89 = detail::readField<u32>(detail::globalPtr(mval_83), 0x8);
            detail::writeField<u32>(stack_buf.ptr(), 0x70, val_89);
            f32 fmv_90 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_87), static_cast<f64>(fval_87),
                               static_cast<f64>(static_cast<f32>(fval_85 * fval_85))))) >
                  static_cast<f64>(0.0f))) {
                fmv_90 = 0.0f;
            } else {
                fmv_90 = static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_87), static_cast<f64>(fval_87),
                                     static_cast<f64>(static_cast<f32>(fval_85 * fval_85)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_87), static_cast<f64>(fval_87),
                                     static_cast<f64>(static_cast<f32>(fval_85 * fval_85)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_87), static_cast<f64>(fval_87),
                                     static_cast<f64>(static_cast<f32>(fval_85 * fval_85))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_87), static_cast<f64>(fval_87),
                                       static_cast<f64>(static_cast<f32>(fval_85 * fval_85)))))))) *
                        0.5f));
            }
            f32 fval_91 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            f32 fval_92 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            u32 val_93 = detail::readField<u32>(self, 0x0);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x6c,
                static_cast<f32>(
                    fval_92 +
                    static_cast<f32>(
                        static_cast<f32>(fval_91 * fmv_84) /
                        static_cast<f32>(
                            fmv_90 *
                            static_cast<f32>(std::fma(
                                static_cast<f64>(fval_87), static_cast<f64>(fval_87),
                                static_cast<f64>(static_cast<f32>(fval_85 * fval_85))))))));
            botw::abi::call<void>(0x029505e4u, val_93, detail::addOffset(stack_buf.ptr(), 0x68));
        }
    }
}
BOTW_EXPORT(0x021f6998, &action_ForkBattleNodeForAttackGround_calc__021f6998);

void action_ForkBoneControlFrontGround_calc__021f81e8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x029534d8u, val_1, 0x2cu, 0x0u, 0x0u, 0x0u);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x021f80d0u, self, detail::addOffset(stack_buf.ptr(), 0x8), 1.0f);
        u32 val_4 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x029505e4u, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x021f81e8, &action_ForkBoneControlFrontGround_calc__021f81e8);

void action_ForkCapsuleWindFollow_calc__021f8778(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(self, 0x98);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x1fc);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x1f8);
    f32 fval_5 = detail::readField<f32>(self, 0x8c);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x1f8);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_1), 0x1fc);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
    f32 fval_9 = detail::readField<f32>(self, 0xa4);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
    f32 fval_12 = detail::readField<f32>(self, 0x84);
    f32 fval_13 = detail::readField<f32>(self, 0x88);
    f32 fval_14 = detail::readField<f32>(self, 0x90);
    f32 fval_15 = detail::readField<f32>(self, 0x94);
    f32 fval_16 = detail::readField<f32>(self, 0x9c);
    f32 fval_17 = detail::readField<f32>(self, 0xa0);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x10,
        static_cast<f32>(std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_9),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_4), static_cast<f64>(fval_5),
                                      static_cast<f64>(static_cast<f32>(fval_3 * fval_2))))))));
    f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x8,
        static_cast<f32>(std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_10),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_14), static_cast<f64>(fval_7),
                                      static_cast<f64>(static_cast<f32>(fval_12 * fval_6))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0xc,
        static_cast<f32>(std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_10),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_15), static_cast<f64>(fval_7),
                                      static_cast<f64>(static_cast<f32>(fval_13 * fval_6))))))));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_18);
    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_1), 0x20c);
    f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_1), 0x208);
    f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_1), 0x208);
    f32 fval_22 = detail::readField<f32>(detail::globalPtr(val_1), 0x20c);
    f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
    f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x20,
        static_cast<f32>(std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_9),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_20), static_cast<f64>(fval_5),
                                      static_cast<f64>(static_cast<f32>(fval_19 * fval_2))))))));
    f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x18,
        static_cast<f32>(std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_24),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_14), static_cast<f64>(fval_22),
                                      static_cast<f64>(static_cast<f32>(fval_12 * fval_21))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x1c,
        static_cast<f32>(std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_24),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_15), static_cast<f64>(fval_22),
                                      static_cast<f64>(static_cast<f32>(fval_13 * fval_21))))))));
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_26);
    f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_1), 0x21c);
    f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_1), 0x218);
    f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_1), 0x21c);
    f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_1), 0x218);
    f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
    u32 val_32 = detail::readField<u32>(self, 0x10);
    u32 val_33 = detail::readField<u32>(self, 0x18);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x30,
        static_cast<f32>(std::fma(static_cast<f64>(fval_31), static_cast<f64>(fval_9),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_30), static_cast<f64>(fval_5),
                                      static_cast<f64>(static_cast<f32>(fval_27 * fval_2))))))));
    f32 fval_34 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x28,
        static_cast<f32>(std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_31),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_14), static_cast<f64>(fval_29),
                                      static_cast<f64>(static_cast<f32>(fval_12 * fval_28))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x2c,
        static_cast<f32>(std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_31),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_15), static_cast<f64>(fval_29),
                                      static_cast<f64>(static_cast<f32>(fval_13 * fval_28))))))));
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_34);
    f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_1), 0x278);
    f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_32), 0x0);
    u32 val_37 = detail::readField<u32>(self, 0x14);
    f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_33), 0x0);
    f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_37), 0x0);
    botw::abi::call<void>(0x0362bd1cu, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8), fval_38,
                          static_cast<f32>(fval_36 * fval_35), fval_39);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x44);
}
BOTW_EXPORT(0x021f8778, &action_ForkCapsuleWindFollow_calc__021f8778);

void action_ForkChemicalChuchuAttack_calc__021f9984(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02216fb8u, self);
    u32 val_2 = detail::readField<u32>(self, 0x74);
    if (val_2 != 0x0u) {
        if (val_2 != 0x1u) {
            u32 val_3 = detail::readField<u32>(self, 0x68);
            botw::abi::call<void>(0x03488a84u, detail::addOffset(stack_buf.ptr(), 0x10), val_3);
            u32 val_5 = detail::readField<u32>(self, 0x78);
            u32 val_6 = detail::readField<u32>(self, 0x64);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
            if (!(val_5 == 0x0u)) {
                u32 val_8 = detail::readField<u32>(detail::globalPtr(val_5), 0xc);
                u32 val_9 = detail::readField<u32>(self, 0x7c);
                if (!(val_8 != val_9)) {
                    botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(stack_buf.ptr(), 0x10),
                                          (val_5 + 0x7cu));
                    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_5), 0x138);
                    detail::writeField<f32>(detail::globalPtr(val_5), 0x74, fval_7);
                    detail::writeField<f32>(detail::globalPtr(val_5), 0x78, fval_7);
                    detail::writeField<f32>(detail::globalPtr(val_5), 0x70, fval_7);
                    detail::writeField<u32>(detail::globalPtr(val_5), 0x138, (val_10 | 0x8u));
                }
            }
            botw::abi::call<void>(0x0379241cu, detail::addOffset(self, 0x6c), -1.0f);
            f32 fval_12 = detail::readField<f32>(self, 0x6c);
            if (!(static_cast<f64>(fval_12) > static_cast<f64>(0.0f))) {
                detail::writeField<u32>(self, 0x74, 0x3u);
                botw::abi::call<void>(0x02217c54u, self);
                detail::setFinished(self);
            }
            return;
        } else {
            u32 val_14 = detail::readField<u32>(self, 0x0);
            u32 res_15 = botw::abi::call<u32>(0x02c1b6c0u, val_14, 0x0u);
            if (res_15 == 0x0u) {
                return;
            } else {
                u32 val_16 = detail::readField<u32>(self, 0x60);
                detail::writeField<u32>(self, 0x74, 0x2u);
                u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_17 ^ 0x80000000u));
                f64 dval_18 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(self, 0x6c,
                                        static_cast<f32>((dval_18 - 4503601774854144.0)));
                botw::abi::call<void>(0x021f9868u, self);
                return;
            }
        }
    } else {
        detail::writeField<u32>(self, 0x74, 0x1u);
        return;
    }
}
BOTW_EXPORT(0x021f9984, &action_ForkChemicalChuchuAttack_calc__021f9984);

void action_ForkDropWeaponWithSpeed_calc__021fce18(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021fd348u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f4fcu, val_3, 0x46u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_4 == 0x0u)) {
        botw::abi::call<void>(0x021fd424u, self);
    }
}
BOTW_EXPORT(0x021fce18, &action_ForkDropWeaponWithSpeed_calc__021fce18);

void action_ForkEndByDistance_calc__02202e30(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fres_1 = botw::abi::call<f32>(0x0221da14u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
    u32 val_5 = detail::readField<u32>(self, 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_6);
    u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
    u32 val_8 = detail::readField<u32>(self, 0x28);
    if (static_cast<u32>(flag_7) == 0x0u) {
        f32 fres_9 = botw::abi::call<f32>(0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          val_8, fres_1);
        u32 val_10 = detail::readField<u32>(self, 0x18);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
        f32 fres_12 = botw::abi::call<f32>(0x02b6bce4u, val_2, val_11);
        u32 val_13 = detail::readField<u32>(self, 0x1c);
        u32 val_14 = detail::readField<u32>(self, 0x20);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
        f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
        if (val_15 != 0x0u) {
            if (!(static_cast<f64>(fres_9) <
                  static_cast<f64>(static_cast<f32>(fval_16 + fres_12)))) {
                botw::abi::call<void>(0x0221da90u, self);
            }
        } else {
            if (!(static_cast<f64>(fres_9) >
                  static_cast<f64>(static_cast<f32>(fval_16 + fres_12)))) {
                botw::abi::call<void>(0x0221da90u, self);
            }
        }
    } else {
        f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_8), 0x8);
        f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
        f32 fmv_19 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                  static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                  static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                  static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_6 - fval_17) *
                                                    static_cast<f32>(fval_6 - fval_17)))))) >
              static_cast<f64>(0.0f))) {
            fmv_19 = 0.0f;
        } else {
            fmv_19 = static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                                       static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_6 - fval_17) *
                                           static_cast<f32>(fval_6 - fval_17))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                                       static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_6 - fval_17) *
                                           static_cast<f32>(fval_6 - fval_17))))))))))),
                    static_cast<f64>(static_cast<f32>(std::fma(
                        static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                        static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                        static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_6 - fval_17) *
                                                          static_cast<f32>(fval_6 - fval_17)))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(static_cast<f32>((
                                     1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_6 - fval_17) *
                                                   static_cast<f32>(fval_6 - fval_17))))))))) *
                                 0.5f));
        }
        u32 val_21 = detail::readField<u32>(self, 0x18);
        u32 val_22 = detail::readField<u32>(detail::globalPtr(val_21), 0x0);
        f32 fres_23 = botw::abi::call<f32>(0x02b6bce4u, val_2, val_22);
        u32 val_24 = detail::readField<u32>(self, 0x1c);
        u32 val_25 = detail::readField<u32>(self, 0x20);
        u32 val_26 = detail::readField<u32>(detail::globalPtr(val_24), 0x0);
        f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_25), 0x0);
        if (val_26 != 0x0u) {
            if (!(static_cast<f64>(static_cast<f32>(
                      fmv_19 * static_cast<f32>(
                                   std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                                            static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(fval_6 - fval_17) *
                                                static_cast<f32>(fval_6 - fval_17))))))) <
                  static_cast<f64>(static_cast<f32>(fval_27 + fres_23)))) {
                botw::abi::call<void>(0x0221da90u, self);
            }
        } else {
            if (!(static_cast<f64>(static_cast<f32>(
                      fmv_19 * static_cast<f32>(
                                   std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                                            static_cast<f64>(static_cast<f32>(fval_3 - fval_18)),
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(fval_6 - fval_17) *
                                                static_cast<f32>(fval_6 - fval_17))))))) >
                  static_cast<f64>(static_cast<f32>(fval_27 + fres_23)))) {
                botw::abi::call<void>(0x0221da90u, self);
            }
        }
    }
}
BOTW_EXPORT(0x02202e30, &action_ForkEndByDistance_calc__02202e30);

void action_ForkEndByPartsActorEnd_calc__022036b0(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0221da14u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x32c);
    if (res_3 != 0x0u) {
        u32 res_4 = botw::abi::call<u32>(0x031271f0u, res_3, detail::addOffset(self, 0x18));
        u32 res_5 = botw::abi::call<u32>(0x0378db34u, res_4);
        if (!(res_5 != 0x0u)) {
            botw::abi::call<void>(0x0221da90u, self);
        }
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x022036b0, &action_ForkEndByPartsActorEnd_calc__022036b0);

void action_ForkFlyToTargetDirect_calc__0220489c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    botw::abi::call<void>(0x02231758u, self);
    u32 val_1 = detail::readField<u32>(self, 0x24);
    f32 fval_2 = detail::readField<f32>(self, 0x34);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(
        0x0379440cu, detail::addOffset(self, 0x34), val_1, 0.119999997f,
        static_cast<f32>(
            static_cast<f32>(((static_cast<f64>(static_cast<f32>(fval_2 - fval_3))) >= 0.0
                                  ? (static_cast<f64>(fval_2))
                                  : (static_cast<f64>(fval_3)))) *
            0.200000003f),
        static_cast<f32>(
            static_cast<f32>(((static_cast<f64>(static_cast<f32>(fval_2 - fval_3))) >= 0.0
                                  ? (static_cast<f64>(fval_2))
                                  : (static_cast<f64>(fval_3)))) *
            0.0500000007f));
    botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x34));
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_7);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_4), 0x214);
    u32 val_9 = detail::readField<u32>(self, 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_8);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_4), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_10);
    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_11);
    u32 val_12 = detail::readField<u32>(detail::globalPtr(val_9), 0x4);
    u32 val_13 = detail::readField<u32>(self, 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_12);
    u32 val_14 = detail::readField<u32>(detail::globalPtr(val_9), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_14);
    u8 flag_15 = detail::readField<u8>(detail::globalPtr(val_13), 0x0);
    if (!(static_cast<u32>(flag_15) == 0x0u)) {
        u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        f32 gfval_17 = detail::readGlobal<f32>(0x10549de8u);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_16);
        f32 gfval_19 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, (-(gfval_17)));
        u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<f32>(stack_buf.ptr(), 0x54, static_cast<f32>(fval_18 + 1.0f));
        u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        f32 gfval_22 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_21);
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, (-(gfval_19)));
        u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, (-(gfval_22)));
        u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, val_20);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_23);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, val_24);
        u32 res_25 = botw::abi::call<u32>(0x02b67150u, detail::addOffset(stack_buf.ptr(), 0x20),
                                          detail::addOffset(stack_buf.ptr(), 0x50),
                                          detail::addOffset(stack_buf.ptr(), 0x68), 10.0f);
        if (!(res_25 != 0x0u)) {
            u32 val_26 = detail::readField<u32>(self, 0x30);
            f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_26), 0x0);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_27);
            f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_26), 0x4);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_28);
            f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_26), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_29);
        }
    }
    u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_30);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_31);
    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_34);
    f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_32 - fval_35));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_33 - fval_36));
    f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_37 - fval_38));
    f32 fmv_44 = 0.0f;
    f32 fmv_45 = 0.0f;
    f32 fmv_46 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                       static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_44 = static_cast<f32>(fval_32 - fval_35);
        fmv_45 = static_cast<f32>(fval_33 - fval_36);
        fmv_46 = static_cast<f32>(
            std::fma(static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                     static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                  static_cast<f64>(static_cast<f32>(fval_39 * fval_39)))))));
    } else {
        f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_41 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                            static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                static_cast<f64>(static_cast<f32>(fval_39 * fval_39)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))))))) *
                        0.5f))));
        fmv_44 = static_cast<f32>(
            fval_42 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                       static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_39 * fval_39))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                 static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                     static_cast<f64>(static_cast<f32>(fval_39 * fval_39)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                             static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                 static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))))))) *
                    0.5f)));
        fmv_45 = static_cast<f32>(
            fval_43 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                       static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_39 * fval_39))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                 static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                     static_cast<f64>(static_cast<f32>(fval_39 * fval_39)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                             static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                 static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))))))) *
                    0.5f)));
        fmv_46 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                         static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                      static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                       static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_39 * fval_39))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                 static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                     static_cast<f64>(static_cast<f32>(fval_39 * fval_39)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                             static_cast<f64>(static_cast<f32>(fval_37 - fval_38)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                 static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))))))) *
                    0.5f)));
    }
    f32 fval_47 = detail::readField<f32>(self, 0x34);
    if (!(static_cast<f64>(fmv_46) < static_cast<f64>(fval_47))) {
        f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x44, static_cast<f32>(fmv_44 * fval_47));
        detail::writeField<f32>(stack_buf.ptr(), 0x48, static_cast<f32>(fmv_45 * fval_47));
        u32 val_50 = detail::readField<u32>(stack_buf.ptr(), 0x44);
        u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x48);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_50);
        detail::writeField<f32>(stack_buf.ptr(), 0x4c, static_cast<f32>(fval_49 * fval_47));
        u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, val_51);
        f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, val_52);
        f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x64);
        f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_48);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_57);
        f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_56 + fval_55));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_58 + fval_53));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_59 + fval_54));
        botw::abi::call<void>(0x0339ded4u, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_61 = detail::readField<f32>(self, 0x34);
        u32 val_62 = detail::readField<u32>(self, 0x20);
        f32 fval_63 = detail::readField<f32>(detail::globalPtr(val_62), 0x0);
        if (!(!(static_cast<f64>(static_cast<f32>(fmv_46 - fval_61)) <
                static_cast<f64>(fval_63)))) {
            detail::setFinished(self);
        }
    } else {
        f32 fval_64 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_65 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_64);
        f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_65);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_66);
        botw::abi::call<void>(0x0339ded4u, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_68 = detail::readField<f32>(self, 0x34);
        u32 val_69 = detail::readField<u32>(self, 0x20);
        f32 fval_70 = detail::readField<f32>(detail::globalPtr(val_69), 0x0);
        if (!(!(static_cast<f64>(static_cast<f32>(fmv_46 - fval_68)) <
                static_cast<f64>(fval_70)))) {
            detail::setFinished(self);
        }
    }
}
BOTW_EXPORT(0x0220489c, &action_ForkFlyToTargetDirect_calc__0220489c);

void action_ForkGanonBeastBeamShoot_calc__02208328(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02953518u, val_1, 0x0u, 0x0u, 0x0u);
    u8 flag_3 = detail::readField<u8>(self, 0xcc);
    if (res_2 == 0x0u) {
        if (!(static_cast<u32>(flag_3) == 0x0u)) {
            detail::writeField<u8>(self, 0xcc, static_cast<u8>(0x0u));
            botw::abi::call<void>(0x02b14274u, detail::addOffset(self, 0x34), 0x0u);
        }
        botw::abi::call<void>(0x02b14b4cu, detail::addOffset(self, 0x34));
    } else {
        if (static_cast<u32>(flag_3) != 0x0u) {
            botw::abi::call<void>(0x02b14b4cu, detail::addOffset(self, 0x34));
        } else {
            detail::writeField<u8>(self, 0xcc, static_cast<u8>(0x1u));
            botw::abi::call<void>(0x02b140d4u, detail::addOffset(self, 0x34), 0x0u);
            botw::abi::call<void>(0x02b14b4cu, detail::addOffset(self, 0x34));
        }
    }
}
BOTW_EXPORT(0x02208328, &action_ForkGanonBeastBeamShoot_calc__02208328);

void action_ForkGanonBeastWeakPointCheck_calc__0220adac(ksys::act::ai::ActionBase* self) {
    f32 fval_1 = detail::readField<f32>(self, 0x9c);
    u32 mval_14 = 0u;
    if (!(static_cast<f64>(fval_1) > static_cast<f64>(0.0f))) {
        u32 val_2 = detail::readField<u32>(self, 0x0);
        mval_14 = val_2;
    } else {
        u32 val_3 = detail::readField<u32>(self, 0x20);
        u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
        u32 mval_13 = 0u;
        if (static_cast<u32>(flag_4) != 0x0u) {
            botw::abi::call<void>(0x0379241cu, detail::addOffset(self, 0x9c), -1.0f);
            u32 val_6 = detail::readField<u32>(self, 0x0);
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x364);
            u32 mval_11 = 0u;
            if ((val_7 >> 31u) == 0x0u) {
                mval_11 = val_6;
            } else {
                f32 fval_8 = detail::readField<f32>(detail::addOffset(self, 0x9c), 0x0);
                u32 mval_10 = 0u;
                if (static_cast<f64>(fval_8) > static_cast<f64>(0.0f)) {
                    mval_10 = val_6;
                } else {
                    detail::writeField<f32>(detail::addOffset(self, 0x9c), 0x0, 1.0f);
                    u32 val_9 = detail::readField<u32>(self, 0x0);
                    mval_10 = val_9;
                }
                mval_11 = mval_10;
            }
            mval_13 = mval_11;
        } else {
            detail::writeField<f32>(detail::addOffset(self, 0x9c), 0x0, 0.0f);
            u32 val_12 = detail::readField<u32>(self, 0x0);
            mval_13 = val_12;
        }
        mval_14 = mval_13;
    }
    u32 gval_15 = detail::readGlobal<u32>(0x10485ce0u);
    if (!(gval_15 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x10053a00u);
    }
    if (mval_14 == 0x0u) {
        u32 val_16 = detail::readField<u32>(self, 0x20);
        u8 flag_17 = detail::readField<u8>(detail::globalPtr(val_16), 0x0);
        if (static_cast<u32>(flag_17) == 0x0u) {
            u32 res_18 = botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xec));
            if (!(res_18 != 0x0u)) {
                u32 val_19 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x0383e968u, val_19, 0x10053accu, 0x2u,
                                      detail::addOffset(self, 0xec));
            }
            botw::abi::call<void>(0x0220a69cu, self);
        } else {
            u32 res_21 = botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xec));
            if (res_21 == 0x0u) {
                botw::abi::call<void>(0x0220a69cu, self);
            } else {
                botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0xec));
                botw::abi::call<void>(0x0220a69cu, self);
            }
        }
    } else {
        u32 res_23 = detail::vcallAt<u32>(detail::globalPtr(mval_14), 0xe8, 0xc, 0x10485ce4u);
        if (res_23 == 0x0u) {
            u32 val_24 = detail::readField<u32>(self, 0x20);
            u8 flag_25 = detail::readField<u8>(detail::globalPtr(val_24), 0x0);
            if (static_cast<u32>(flag_25) == 0x0u) {
                u32 res_26 = botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xec));
                if (!(res_26 != 0x0u)) {
                    u32 val_27 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x0383e968u, val_27, 0x10053accu, 0x2u,
                                          detail::addOffset(self, 0xec));
                }
                botw::abi::call<void>(0x0220a69cu, self);
            } else {
                u32 res_29 = botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xec));
                if (res_29 == 0x0u) {
                    botw::abi::call<void>(0x0220a69cu, self);
                } else {
                    botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0xec));
                    botw::abi::call<void>(0x0220a69cu, self);
                }
            }
        } else {
            if (mval_14 == 0x0u) {
                u32 val_31 = detail::readField<u32>(self, 0x20);
                u8 flag_32 = detail::readField<u8>(detail::globalPtr(val_31), 0x0);
                if (static_cast<u32>(flag_32) == 0x0u) {
                    u32 res_33 = botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xec));
                    if (!(res_33 != 0x0u)) {
                        u32 val_34 = detail::readField<u32>(self, 0x0);
                        botw::abi::call<void>(0x0383e968u, val_34, 0x10053accu, 0x2u,
                                              detail::addOffset(self, 0xec));
                    }
                    botw::abi::call<void>(0x0220a69cu, self);
                } else {
                    u32 res_36 = botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xec));
                    if (res_36 == 0x0u) {
                        botw::abi::call<void>(0x0220a69cu, self);
                    } else {
                        botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0xec));
                        botw::abi::call<void>(0x0220a69cu, self);
                    }
                }
            } else {
                u32 res_38 = detail::vcallAt<u32>(detail::globalPtr(mval_14), 0xe8, 0x4fc);
                u32 gval_39 = detail::readGlobal<u32>(0x1048651cu);
                if (!(gval_39 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x1048651cu), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10486520u), 0x0, 0x10053a10u);
                }
                if (res_38 == 0x0u) {
                    u32 val_40 = detail::readField<u32>(self, 0x20);
                    u8 flag_41 = detail::readField<u8>(detail::globalPtr(val_40), 0x0);
                    if (static_cast<u32>(flag_41) == 0x0u) {
                        u32 res_42 =
                            botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xec));
                        if (!(res_42 != 0x0u)) {
                            u32 val_43 = detail::readField<u32>(self, 0x0);
                            botw::abi::call<void>(0x0383e968u, val_43, 0x10053accu, 0x2u,
                                                  detail::addOffset(self, 0xec));
                        }
                        botw::abi::call<void>(0x0220a69cu, self);
                    } else {
                        u32 res_45 =
                            botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xec));
                        if (res_45 == 0x0u) {
                            botw::abi::call<void>(0x0220a69cu, self);
                        } else {
                            botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0xec));
                            botw::abi::call<void>(0x0220a69cu, self);
                        }
                    }
                } else {
                    u32 res_47 =
                        detail::vcallAt<u32>(detail::globalPtr(res_38), 0xc, 0xc, 0x10486520u);
                    if (res_47 == 0x0u) {
                        u32 val_48 = detail::readField<u32>(self, 0x20);
                        u8 flag_49 = detail::readField<u8>(detail::globalPtr(val_48), 0x0);
                        if (static_cast<u32>(flag_49) == 0x0u) {
                            u32 res_50 =
                                botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xec));
                            if (!(res_50 != 0x0u)) {
                                u32 val_51 = detail::readField<u32>(self, 0x0);
                                botw::abi::call<void>(0x0383e968u, val_51, 0x10053accu, 0x2u,
                                                      detail::addOffset(self, 0xec));
                            }
                            botw::abi::call<void>(0x0220a69cu, self);
                        } else {
                            u32 res_53 =
                                botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xec));
                            if (res_53 == 0x0u) {
                                botw::abi::call<void>(0x0220a69cu, self);
                            } else {
                                botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0xec));
                                botw::abi::call<void>(0x0220a69cu, self);
                            }
                        }
                    } else {
                        if (res_38 == 0x0u) {
                            u32 val_55 = detail::readField<u32>(self, 0x20);
                            u8 flag_56 = detail::readField<u8>(detail::globalPtr(val_55), 0x0);
                            if (static_cast<u32>(flag_56) == 0x0u) {
                                u32 res_57 = botw::abi::call<u32>(0x0383f634u,
                                                                  detail::addOffset(self, 0xec));
                                if (!(res_57 != 0x0u)) {
                                    u32 val_58 = detail::readField<u32>(self, 0x0);
                                    botw::abi::call<void>(0x0383e968u, val_58, 0x10053accu, 0x2u,
                                                          detail::addOffset(self, 0xec));
                                }
                                botw::abi::call<void>(0x0220a69cu, self);
                            } else {
                                u32 res_60 = botw::abi::call<u32>(0x0383f634u,
                                                                  detail::addOffset(self, 0xec));
                                if (res_60 == 0x0u) {
                                    botw::abi::call<void>(0x0220a69cu, self);
                                } else {
                                    botw::abi::call<void>(0x0383f67cu,
                                                          detail::addOffset(self, 0xec));
                                    botw::abi::call<void>(0x0220a69cu, self);
                                }
                            }
                        } else {
                            u32 val_62 = detail::readField<u32>(self, 0x20);
                            u8 flag_63 = detail::readField<u8>(detail::globalPtr(val_62), 0x0);
                            u8 flag_64 = detail::readField<u8>(detail::globalPtr(res_38), 0xd8);
                            if (static_cast<u32>(flag_63) == 0x0u) {
                                detail::writeField<u8>(
                                    detail::globalPtr(res_38), 0xd8,
                                    static_cast<u8>((static_cast<u32>(flag_64) | 0x8u)));
                                u32 val_65 = detail::readField<u32>(self, 0x20);
                                u8 flag_66 = detail::readField<u8>(detail::globalPtr(val_65), 0x0);
                                if (static_cast<u32>(flag_66) == 0x0u) {
                                    u32 res_67 = botw::abi::call<u32>(
                                        0x0383f634u, detail::addOffset(self, 0xec));
                                    if (!(res_67 != 0x0u)) {
                                        u32 val_68 = detail::readField<u32>(self, 0x0);
                                        botw::abi::call<void>(0x0383e968u, val_68, 0x10053accu,
                                                              0x2u, detail::addOffset(self, 0xec));
                                    }
                                    botw::abi::call<void>(0x0220a69cu, self);
                                } else {
                                    u32 res_70 = botw::abi::call<u32>(
                                        0x0383f634u, detail::addOffset(self, 0xec));
                                    if (res_70 == 0x0u) {
                                        botw::abi::call<void>(0x0220a69cu, self);
                                    } else {
                                        botw::abi::call<void>(0x0383f67cu,
                                                              detail::addOffset(self, 0xec));
                                        botw::abi::call<void>(0x0220a69cu, self);
                                    }
                                }
                            } else {
                                detail::writeField<u8>(
                                    detail::globalPtr(res_38), 0xd8,
                                    static_cast<u8>((static_cast<u32>(flag_64) & 0xfffffff7u)));
                                u32 val_72 = detail::readField<u32>(self, 0x20);
                                u8 flag_73 = detail::readField<u8>(detail::globalPtr(val_72), 0x0);
                                if (static_cast<u32>(flag_73) == 0x0u) {
                                    u32 res_74 = botw::abi::call<u32>(
                                        0x0383f634u, detail::addOffset(self, 0xec));
                                    if (!(res_74 != 0x0u)) {
                                        u32 val_75 = detail::readField<u32>(self, 0x0);
                                        botw::abi::call<void>(0x0383e968u, val_75, 0x10053accu,
                                                              0x2u, detail::addOffset(self, 0xec));
                                    }
                                    botw::abi::call<void>(0x0220a69cu, self);
                                } else {
                                    u32 res_77 = botw::abi::call<u32>(
                                        0x0383f634u, detail::addOffset(self, 0xec));
                                    if (res_77 == 0x0u) {
                                        botw::abi::call<void>(0x0220a69cu, self);
                                    } else {
                                        botw::abi::call<void>(0x0383f67cu,
                                                              detail::addOffset(self, 0xec));
                                        botw::abi::call<void>(0x0220a69cu, self);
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
BOTW_EXPORT(0x0220adac, &action_ForkGanonBeastWeakPointCheck_calc__0220adac);

void action_ForkKeepRotateTurn_calc__022101e8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x98u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 gval_2 = detail::readGlobal<u32>(0x10549df0u);
    u32 gval_3 = detail::readGlobal<u32>(0x10549de8u);
    u32 gval_4 = detail::readGlobal<u32>(0x10549decu);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, gval_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, gval_2);
    botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x1c), val_1);
    u32 val_6 = detail::readField<u32>(self, 0x18);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_7);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_8);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_6), 0x8);
    u32 val_10 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_9);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x204);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_11);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_10), 0x214);
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_13);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_10), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_14);
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_15);
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_16);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_17);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x48);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x44);
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_12 - fval_18));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_21 - fval_19));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_22 - fval_20));
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x34));
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                    static_cast<f64>(static_cast<f32>(fval_24 * fval_24)))))))) >
          static_cast<f64>(0.0f))) {
    } else {
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_27 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_24 * fval_24))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_24 * fval_24))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                static_cast<f64>(static_cast<f32>(fval_24 * fval_24)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                    static_cast<f64>(static_cast<f32>(fval_24 * fval_24))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_28 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_24 * fval_24))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_24 * fval_24))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                static_cast<f64>(static_cast<f32>(fval_24 * fval_24)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                    static_cast<f64>(static_cast<f32>(fval_24 * fval_24))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_29 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_24 * fval_24))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_24 * fval_24))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                static_cast<f64>(static_cast<f32>(fval_24 * fval_24)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                    static_cast<f64>(static_cast<f32>(fval_24 * fval_24))))))))))) *
                        0.5f))));
    }
    f32 fval_33 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_33);
    f32 fval_34 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_34);
    f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_35);
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x34));
    f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                      static_cast<f64>(static_cast<f32>(fval_37 * fval_37)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_40 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_37 * fval_37))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_37 * fval_37))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                static_cast<f64>(static_cast<f32>(fval_37 * fval_37)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                    static_cast<f64>(static_cast<f32>(fval_37 * fval_37))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_41 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_37 * fval_37))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_37 * fval_37))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                static_cast<f64>(static_cast<f32>(fval_37 * fval_37)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                    static_cast<f64>(static_cast<f32>(fval_37 * fval_37))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_42 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_37 * fval_37))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_37 * fval_37))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                static_cast<f64>(static_cast<f32>(fval_37 * fval_37)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                    static_cast<f64>(static_cast<f32>(fval_37 * fval_37))))))))))) *
                        0.5f))));
    }
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x4c),
                          detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u);
    f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x50);
    f32 fval_44 = detail::readField<f32>(detail::globalPtr(val_1), 0x26c);
    if (!(!(static_cast<f64>(static_cast<f32>(fval_44 * fval_43)) < static_cast<f64>(0.0f)))) {
        f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(6.28318548f - fval_45));
    }
    f32 fval_46 = detail::readField<f32>(self, 0x40);
    botw::abi::call<void>(0x037942c0u, detail::addOffset(self, 0x40),
                          detail::addOffset(stack_buf.ptr(), 0x20), 0.159999996f,
                          static_cast<f32>(fval_46 * 0.100000001f));
    u32 val_48 = detail::readField<u32>(self, 0x10);
    f32 fval_49 = detail::readField<f32>(detail::globalPtr(val_48), 0x0);
    f32 fval_50 = detail::readField<f32>(self, 0x40);
    f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x30,
        static_cast<f32>((
            (static_cast<f64>(static_cast<f32>(
                fval_51 - static_cast<f32>((
                              (static_cast<f64>(static_cast<f32>(
                                  fval_50 - static_cast<f32>(fval_49 * 1.5f)))) >= 0.0
                                  ? (static_cast<f64>(fval_50))
                                  : (static_cast<f64>(static_cast<f32>(fval_49 * 1.5f)))))))) >= 0.0
                ? (static_cast<f64>(fval_51))
                : (((static_cast<f64>(
                        static_cast<f32>(fval_50 - static_cast<f32>(fval_49 * 1.5f)))) >= 0.0
                        ? (static_cast<f64>(fval_50))
                        : (static_cast<f64>(static_cast<f32>(fval_49 * 1.5f))))))));
    botw::abi::call<void>(0x037941c0u, detail::addOffset(self, 0x40), val_48,
                          detail::addOffset(stack_buf.ptr(), 0x30));
    botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x40));
    f32 fval_53 = detail::readField<f32>(detail::globalPtr((val_1 + 0x268u)), 0x4);
    u32 mval_54 = 0u;
    if (!(static_cast<f64>(fval_53) > static_cast<f64>(0.0f))) {
        mval_54 = 0x1u;
    } else {
        mval_54 = 0xffffffffu;
    }
    f32 fval_55 = detail::readField<f32>(self, 0x40);
    botw::abi::call<void>(
        0x02b80c04u, detail::addOffset(self, 0x1c), detail::addOffset(stack_buf.ptr(), 0x8),
        detail::addOffset(stack_buf.ptr(), 0x34), 0x10549de8u, mval_54, 0x1u, 1.0f, fval_55, 0.0f);
    u32 res_57 = botw::abi::call<u32>(0x02b81574u, detail::addOffset(self, 0x1c), val_1);
    f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    f32 fmv_63 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(std::fma(
              static_cast<f64>(fval_59), static_cast<f64>(fval_59),
              static_cast<f64>(static_cast<f32>(fval_58 * fval_58))))) > static_cast<f64>(0.0f))) {
        fmv_63 = fval_58;
    } else {
        f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_62 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_60 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                    static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                     static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                     static_cast<f64>(static_cast<f32>(fval_58 * fval_58))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                       static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_61 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                    static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                     static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                     static_cast<f64>(static_cast<f32>(fval_58 * fval_58))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                       static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_62 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                    static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                     static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                     static_cast<f64>(static_cast<f32>(fval_58 * fval_58))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                       static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) *
                        0.5f))));
        fmv_63 = static_cast<f32>(
            fval_60 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                       static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) *
                        static_cast<f32>((
                            1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                      static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                 static_cast<f64>(static_cast<f32>(fval_58 * fval_58))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                   static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) *
                    0.5f)));
    }
    f32 fval_64 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_65 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    if (static_cast<f64>(static_cast<f32>(std::fma(
            static_cast<f64>(fval_65), static_cast<f64>(fval_65),
            static_cast<f64>(static_cast<f32>(fval_64 * fval_64))))) > static_cast<f64>(0.0f)) {
        f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_67 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_69 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_70 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_71 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_69 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                    static_cast<f64>(static_cast<f32>(fval_64 * fval_64)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                     static_cast<f64>(static_cast<f32>(fval_64 * fval_64)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                     static_cast<f64>(static_cast<f32>(fval_64 * fval_64))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                       static_cast<f64>(static_cast<f32>(fval_64 * fval_64)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_70 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                    static_cast<f64>(static_cast<f32>(fval_64 * fval_64)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                     static_cast<f64>(static_cast<f32>(fval_64 * fval_64)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                     static_cast<f64>(static_cast<f32>(fval_64 * fval_64))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                       static_cast<f64>(static_cast<f32>(fval_64 * fval_64)))))))) *
                        0.5f))));
        u32 val_72 = detail::readField<u32>(self, 0x14);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_66 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                    static_cast<f64>(static_cast<f32>(fval_64 * fval_64)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                     static_cast<f64>(static_cast<f32>(fval_64 * fval_64)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                     static_cast<f64>(static_cast<f32>(fval_64 * fval_64))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                       static_cast<f64>(static_cast<f32>(fval_64 * fval_64)))))))) *
                        0.5f))));
        (void)detail::readField<f32>(detail::globalPtr(val_72), 0x0);
        f32 fres_74 = botw::abi::call<f32>(0x0205495cu, res_57,
                                           detail::readField<f32>(detail::globalPtr(val_72), 0x0));
        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                  static_cast<f64>(fval_71),
                  static_cast<f64>(static_cast<f32>(
                      fval_66 *
                      static_cast<f32>(
                          static_cast<f32>(-std::fma(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f32>(
                                      (1.0 /
                                       std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_64 * fval_64)))))))) *
                                  static_cast<f32>(
                                      (1.0 /
                                       std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_64 * fval_64)))))))))),
                              static_cast<f64>(static_cast<f32>(
                                  std::fma(static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                           static_cast<f64>(static_cast<f32>(fval_64 * fval_64))))),
                              -static_cast<f64>(3.0f))) *
                          static_cast<f32>(
                              static_cast<f32>((
                                  1.0 /
                                  std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                      static_cast<f64>(static_cast<f32>(fval_64 * fval_64)))))))) *
                              0.5f)))),
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f32>(
                          fval_67 *
                          static_cast<f32>(
                              fval_69 *
                              static_cast<f32>(
                                  static_cast<f32>(-std::fma(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f32>(
                                              (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                         std::fma(static_cast<f64>(fval_65),
                                                                  static_cast<f64>(fval_65),
                                                                  static_cast<f64>(static_cast<f32>(
                                                                      fval_64 * fval_64)))))))) *
                                          static_cast<f32>(
                                              (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                         std::fma(static_cast<f64>(fval_65),
                                                                  static_cast<f64>(fval_65),
                                                                  static_cast<f64>(static_cast<f32>(
                                                                      fval_64 * fval_64)))))))))),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                          static_cast<f64>(static_cast<f32>(fval_64 * fval_64))))),
                                      -static_cast<f64>(3.0f))) *
                                  static_cast<f32>(
                                      static_cast<f32>(
                                          (1.0 /
                                           std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_64 * fval_64)))))))) *
                                      0.5f)))) +
                      static_cast<f32>(
                          fval_68 *
                          static_cast<f32>(
                              fval_70 *
                              static_cast<f32>(
                                  static_cast<f32>(-std::fma(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f32>(
                                              (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                         std::fma(static_cast<f64>(fval_65),
                                                                  static_cast<f64>(fval_65),
                                                                  static_cast<f64>(static_cast<f32>(
                                                                      fval_64 * fval_64)))))))) *
                                          static_cast<f32>(
                                              (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                         std::fma(static_cast<f64>(fval_65),
                                                                  static_cast<f64>(fval_65),
                                                                  static_cast<f64>(static_cast<f32>(
                                                                      fval_64 * fval_64)))))))))),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                          static_cast<f64>(static_cast<f32>(fval_64 * fval_64))))),
                                      -static_cast<f64>(3.0f))) *
                                  static_cast<f32>(
                                      static_cast<f32>(
                                          (1.0 /
                                           std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_65), static_cast<f64>(fval_65),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_64 * fval_64)))))))) *
                                      0.5f))))))))) < static_cast<f64>(fres_74))) {
            detail::setFinished(self);
        }
    } else {
        f32 fval_75 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_76 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_77 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_78 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        u32 val_79 = detail::readField<u32>(self, 0x14);
        (void)detail::readField<f32>(detail::globalPtr(val_79), 0x0);
        f32 fres_81 = botw::abi::call<f32>(0x0205495cu, res_57,
                                           detail::readField<f32>(detail::globalPtr(val_79), 0x0));
        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                  static_cast<f64>(fmv_63), static_cast<f64>(fval_64),
                  static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_77 * fval_75) +
                                                    static_cast<f32>(fval_78 * fval_76)))))) <
              static_cast<f64>(fres_81))) {
            detail::setFinished(self);
        }
    }
}
BOTW_EXPORT(0x022101e8, &action_ForkKeepRotateTurn_calc__022101e8);
} // namespace uking::action
