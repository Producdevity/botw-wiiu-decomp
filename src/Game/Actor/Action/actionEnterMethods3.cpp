// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_NPCKnockBackMove_enter__02318784(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_2), 0x34);
        detail::writeField<f32>(self, 0x1c, fval_3);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_2), 0x38);
        u32 val_5 = detail::readField<u32>(self, 0x18);
        detail::writeField<f32>(self, 0x20, fval_4);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_2), 0x3c);
        detail::writeField<f32>(self, 0x24, fval_6);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_7);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_5), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_8);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_5), 0x8);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_9);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                               static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_13 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_10 * fval_10))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_10 * fval_10))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_14 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_10 * fval_10))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_10 * fval_10))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_15 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_10 * fval_10))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_10 * fval_10))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0344afc8u, res_2, 0x10549dd0u);
        botw::abi::call<void>(0x0344a2b8u, res_2, 1.0f);
        detail::vcallWithThis<void>(self, 0x14, 0x1c, detail::addOffset(self, 0x10));
        u32 val_18 = detail::readField<u32>(self, 0x10);
        botw::abi::call<void>(0x037946f0u, self, val_18, 0x0u, 0x0u, 0x0u, -1.0f);
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x02318784, &action_NPCKnockBackMove_enter__02318784);

void action_NPCMakeArtifact_enter__02319864(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0xb0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10084390u);
    u32 res_4 = botw::abi::call<u32>(0x02e4c734u, detail::addOffset(self, 0x10), val_3,
                                     detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u8>(self, 0x20, static_cast<u8>(res_4));
    detail::writeField<u8>(self, 0x21, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x02e1aa0cu, 0x0u, 0x0u);
}
BOTW_EXPORT(0x02319864, &action_NPCMakeArtifact_enter__02319864);

void action_NPCMakeItem_enter__02319f24(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x1047b054u);
    if (!(gval_1 == 0x0u)) {
        u32 res_2 = botw::abi::call<u32>(0x035fd78cu, gval_1);
        if (!(res_2 == 0x0u)) {
            u32 gval_3 = detail::readGlobal<u32>(0x1047b054u);
            botw::abi::call<void>(0x035feca4u, gval_3, 0x0u);
        }
    }
    u32 gval_5 = detail::readGlobal<u32>(0x104868f4u);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    if (!(gval_5 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x10084514u);
    }
    if (val_6 == 0x0u) {
        detail::writeField<u8>(self, 0x19, static_cast<u8>(0x0u));
    } else {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0xe8, 0xc, 0x104868f8u);
        if (res_7 == 0x0u) {
            detail::writeField<u8>(self, 0x19, static_cast<u8>(0x0u));
        } else {
            if (val_6 == 0x0u) {
                detail::writeField<u8>(self, 0x19, static_cast<u8>(0x0u));
            } else {
                if ((val_6 + 0xafcu) == 0x0u) {
                    detail::writeField<u8>(self, 0x19, static_cast<u8>(0x0u));
                } else {
                    u32 val_8 = detail::readField<u32>(self, 0x14);
                    u32 val_9 = detail::readField<u32>(self, 0x0);
                    u8 flag_10 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_9), 0x39c);
                    u32 mval_22 = 0u;
                    (void)mval_22;
                    if (static_cast<u32>(flag_10) == 0x0u) {
                        u32 val_12 = detail::readField<u32>(self, 0x10);
                        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
                        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_11), 0xb0);
                        u32 val_15 =
                            detail::readGuest<u32>(((val_13 << 2u) & 0xfffffffcu) + 0x104630b0u);
                        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
                        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_15);
                        u32 res_16 = botw::abi::call<u32>(0x02e4c734u, (val_6 + 0xafcu), val_14,
                                                          detail::addOffset(stack_buf.ptr(), 0x10));
                        detail::writeField<u8>(self, 0x18, static_cast<u8>(res_16));
                        detail::writeField<u8>(self, 0x19, static_cast<u8>(0x0u));
                        mval_22 = res_16;
                    } else {
                        u32 val_17 = detail::readField<u32>(self, 0x10);
                        u32 val_18 = detail::readField<u32>(detail::globalPtr(val_17), 0x0);
                        u32 val_19 = detail::readField<u32>(detail::globalPtr(val_11), 0xb0);
                        u32 val_20 =
                            detail::readGuest<u32>(((val_18 << 2u) & 0xfffffffcu) + 0x104630b0u);
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_20);
                        u32 res_21 = botw::abi::call<u32>(0x02e4cf0cu, (val_6 + 0xafcu), val_19,
                                                          detail::addOffset(stack_buf.ptr(), 0x8),
                                                          0x0u, 0x0u);
                        detail::writeField<u8>(self, 0x18, static_cast<u8>(res_21));
                        detail::writeField<u8>(self, 0x19, static_cast<u8>(0x0u));
                        mval_22 = res_21;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02319f24, &action_NPCMakeItem_enter__02319f24);

void action_NPCTebaApproachPlayer_enter__0233090c(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u8>(self, 0x90, static_cast<u8>(0x0u));
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x74));
        detail::vcallWithThis<void>(self, 0x94, 0x1c, detail::addOffset(self, 0x74));
        u32 val_6 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(self, 0x38, 0.0f);
        detail::writeField<f32>(self, 0x3c, 0.0f);
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x50), val_6);
        detail::writeField<u32>(self, 0x34, 0x0u);
        detail::writeField<f32>(self, 0x4c, -1.0f);
        detail::writeField<f32>(self, 0x44, -1.0f);
        detail::writeField<f32>(self, 0x48, -1.0f);
        botw::abi::call<void>(0x037946f0u, self, 0x10087258u, 0x1u, 0x0u, 0x0u, -1.0f);
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x0233090c, &action_NPCTebaApproachPlayer_enter__0233090c);

void action_NPCWaitDynFrame_enter__0233b7e4(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0233c184u, self);
    u32 val_1 = detail::readField<u32>(self, 0x30);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x20, static_cast<f32>((dval_3 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x24, static_cast<f32>((dval_3 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x28, -1.0f);
}
BOTW_EXPORT(0x0233b7e4, &action_NPCWaitDynFrame_enter__0233b7e4);

void action_NPCWaitFrame_enter__0233c184(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0233ac44u, self);
    u32 val_1 = detail::readField<u32>(self, 0x2c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x20, static_cast<f32>((dval_3 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x24, static_cast<f32>((dval_3 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x28, -1.0f);
}
BOTW_EXPORT(0x0233c184, &action_NPCWaitFrame_enter__0233c184);

void action_OctarockBalloon_enter__0233edf0(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    botw::abi::call<void>(0x0233ec08u, self);
    botw::abi::call<void>(0x02103bccu, self);
    detail::writeField<u32>(self, 0xf4, 0x0u);
    u32 res_3 = botw::abi::call<u32>(0x0233ea14u, self);
    f32 fmv_63 = 0.0f;
    if (res_3 == 0x0u) {
        detail::writeField<f32>(self, 0xec, 0.0f);
        detail::writeField<f32>(self, 0xf0, 0.0f);
        detail::writeField<f32>(self, 0xe8, 0.0f);
        detail::writeField<f32>(self, 0xe4, -1.0f);
        u32 val_4 = detail::readField<u32>(self, 0xc4);
        u8 gflag_5 = detail::readGlobal<u8>(0x10263a00u);
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        f32 fmv_14 = 0.0f;
        if (static_cast<u32>(flag_6) == static_cast<u32>(gflag_5)) {
            u32 val_7 = detail::readField<u32>(self, 0xc0);
            detail::writeField<u32>(self, 0xf4, 0x2u);
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
            f32 fmv_9 = 0.0f;
            if (static_cast<f64>(fval_8) > static_cast<f64>(0.0f)) {
                fmv_9 = fval_8;
            } else {
                fmv_9 = 0.0f;
            }
            fmv_14 = fmv_9;
        } else {
            detail::writeField<u32>(self, 0xf4, 0x1u);
            detail::vcallWithThis<void>(self, 0xc8, 0x1c, detail::addOffset(self, 0xc4));
            u32 val_10 = detail::readField<u32>(self, 0xc4);
            botw::abi::call<void>(0x037946f0u, self, val_10, 0x0u, 0x0u, 0x0u, -1.0f);
            u32 val_11 = detail::readField<u32>(self, 0xc0);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
            f32 fmv_13 = 0.0f;
            if (static_cast<f64>(fval_12) > static_cast<f64>(0.0f)) {
                fmv_13 = fval_12;
            } else {
                fmv_13 = 0.0f;
            }
            fmv_14 = fmv_13;
        }
        fmv_63 = fmv_14;
    } else {
        f32 fres_15 = botw::abi::call<f32>(0x034aa798u, res_3);
        detail::writeField<f32>(self, 0xe4, fres_15);
        u32 res_16 = botw::abi::call<u32>(0x034aa7a4u, res_3);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(res_16), 0x0);
        detail::writeField<u32>(self, 0xe8, val_17);
        u32 val_18 = detail::readField<u32>(detail::globalPtr(res_16), 0x4);
        u32 val_19 = detail::readField<u32>(self, 0xbc);
        detail::writeField<u32>(self, 0xec, val_18);
        u32 val_20 = detail::readField<u32>(detail::globalPtr(res_16), 0x8);
        detail::writeField<u32>(self, 0xf0, val_20);
        f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
        u32 res_22 = botw::abi::call<u32>(0x0233eaacu, self);
        if (!(res_22 == 0x0u)) {
            f32 fval_23 = detail::readField<f32>(self, 0xe8);
            f32 fval_24 = detail::readField<f32>(self, 0xec);
            f32 fval_25 = detail::readField<f32>(self, 0xf0);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_23 * fval_21));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_24 * fval_21));
            u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, val_26);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_25 * fval_21));
            u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, val_27);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, val_28);
            botw::abi::call<void>(0x034aa758u, res_22);
            (void)detail::readField<f32>(self, 0xe4);
            botw::abi::call<void>(0x034aa718u, res_22);
            detail::vcallAt<void>(detail::globalPtr(res_22), 0xc, 0x34);
        }
        u32 res_32 = botw::abi::call<u32>(0x0233eb34u, self);
        f32 fmv_62 = 0.0f;
        if (res_32 == 0x0u) {
            u32 val_33 = detail::readField<u32>(self, 0xc4);
            u8 gflag_34 = detail::readGlobal<u8>(0x10263a00u);
            u8 flag_35 = detail::readField<u8>(detail::globalPtr(val_33), 0x0);
            f32 fmv_43 = 0.0f;
            if (static_cast<u32>(flag_35) == static_cast<u32>(gflag_34)) {
                u32 val_36 = detail::readField<u32>(self, 0xc0);
                detail::writeField<u32>(self, 0xf4, 0x2u);
                f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_36), 0x0);
                f32 fmv_38 = 0.0f;
                if (static_cast<f64>(fval_37) > static_cast<f64>(0.0f)) {
                    fmv_38 = fval_37;
                } else {
                    fmv_38 = 0.0f;
                }
                fmv_43 = fmv_38;
            } else {
                detail::writeField<u32>(self, 0xf4, 0x1u);
                detail::vcallWithThis<void>(self, 0xc8, 0x1c, detail::addOffset(self, 0xc4));
                u32 val_39 = detail::readField<u32>(self, 0xc4);
                botw::abi::call<void>(0x037946f0u, self, val_39, 0x0u, 0x0u, 0x0u, -1.0f);
                u32 val_40 = detail::readField<u32>(self, 0xc0);
                f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_40), 0x0);
                f32 fmv_42 = 0.0f;
                if (static_cast<f64>(fval_41) > static_cast<f64>(0.0f)) {
                    fmv_42 = fval_41;
                } else {
                    fmv_42 = 0.0f;
                }
                fmv_43 = fmv_42;
            }
            fmv_62 = fmv_43;
        } else {
            f32 fval_44 = detail::readField<f32>(self, 0xe8);
            f32 fval_45 = detail::readField<f32>(self, 0xec);
            f32 fval_46 = detail::readField<f32>(self, 0xf0);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_44 * fval_21));
            detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_45 * fval_21));
            u32 val_47 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            u32 val_48 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_47);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_46 * fval_21));
            u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_48);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_49);
            botw::abi::call<void>(0x034aa758u, res_32);
            (void)detail::readField<f32>(self, 0xe4);
            botw::abi::call<void>(0x034aa718u, res_32);
            detail::vcallAt<void>(detail::globalPtr(res_32), 0xc, 0x34);
            u32 val_51 = detail::readField<u32>(self, 0xc4);
            u8 gflag_52 = detail::readGlobal<u8>(0x10263a00u);
            u8 flag_53 = detail::readField<u8>(detail::globalPtr(val_51), 0x0);
            f32 fmv_61 = 0.0f;
            if (static_cast<u32>(flag_53) != static_cast<u32>(gflag_52)) {
                detail::writeField<u32>(self, 0xf4, 0x1u);
                detail::vcallWithThis<void>(self, 0xc8, 0x1c, detail::addOffset(self, 0xc4));
                u32 val_54 = detail::readField<u32>(self, 0xc4);
                botw::abi::call<void>(0x037946f0u, self, val_54, 0x0u, 0x0u, 0x0u, -1.0f);
                u32 val_55 = detail::readField<u32>(self, 0xc0);
                f32 fval_56 = detail::readField<f32>(detail::globalPtr(val_55), 0x0);
                f32 fmv_57 = 0.0f;
                if (static_cast<f64>(fval_56) > static_cast<f64>(0.0f)) {
                    fmv_57 = fval_56;
                } else {
                    fmv_57 = 0.0f;
                }
                fmv_61 = fmv_57;
            } else {
                u32 val_58 = detail::readField<u32>(self, 0xc0);
                detail::writeField<u32>(self, 0xf4, 0x2u);
                f32 fval_59 = detail::readField<f32>(detail::globalPtr(val_58), 0x0);
                f32 fmv_60 = 0.0f;
                if (static_cast<f64>(fval_59) > static_cast<f64>(0.0f)) {
                    fmv_60 = fval_59;
                } else {
                    fmv_60 = 0.0f;
                }
                fmv_61 = fmv_60;
            }
            fmv_62 = fmv_61;
        }
        fmv_63 = fmv_62;
    }
    detail::writeField<f32>(self, 0xd8, fmv_63);
    detail::writeField<f32>(self, 0xe0, -1.0f);
    detail::writeField<f32>(self, 0xdc, fmv_63);
}
BOTW_EXPORT(0x0233edf0, &action_OctarockBalloon_enter__0233edf0);

void action_OffMiss_enter__0234078c(ksys::act::ai::ActionBase* self,
                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02340264u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339bd00u, val_2, 0x8000080u, 0x0u);
}
BOTW_EXPORT(0x0234078c, &action_OffMiss_enter__0234078c);

void action_On_enter__02340b18(ksys::act::ai::ActionBase* self,
                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x24);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(self, 0x28, 0x1c, detail::addOffset(self, 0x24));
        u32 val_5 = detail::readField<u32>(self, 0x20);
        u32 val_6 = detail::readField<u32>(self, 0x14);
        u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
        u32 val_9 = detail::readField<u32>(self, 0x18);
        u32 val_10 = detail::readField<u32>(self, 0x24);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
        botw::abi::call<void>(0x037946f0u, self, val_10, static_cast<u32>(flag_7), val_8, val_11,
                              -1.0f);
    }
    u32 val_13 = detail::readField<u32>(self, 0x10);
    u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
    if (val_14 < 0x1u) {
        botw::abi::call<void>(0x0339a080u, val_4);
        u32 val_16 = detail::readField<u32>(self, 0x1c);
        u8 flag_17 = detail::readField<u8>(detail::globalPtr(val_16), 0x0);
        if (!(static_cast<u32>(flag_17) == 0x0u)) {
            botw::abi::call<void>(0x0379a9fcu, val_4, 0x1u);
        }
    } else {
        if (val_14 == 0x1u) {
            botw::abi::call<void>(0x0339a1a0u, val_4);
            u32 val_19 = detail::readField<u32>(self, 0x1c);
            u8 flag_20 = detail::readField<u8>(detail::globalPtr(val_19), 0x0);
            if (!(static_cast<u32>(flag_20) == 0x0u)) {
                botw::abi::call<void>(0x0379a9fcu, val_4, 0x1u);
            }
        } else {
            if (val_14 == 0x2u) {
                botw::abi::call<void>(0x0339a1fcu, val_4);
                u32 val_22 = detail::readField<u32>(self, 0x1c);
                u8 flag_23 = detail::readField<u8>(detail::globalPtr(val_22), 0x0);
                if (!(static_cast<u32>(flag_23) == 0x0u)) {
                    botw::abi::call<void>(0x0379a9fcu, val_4, 0x1u);
                }
            } else {
                u32 val_24 = detail::readField<u32>(self, 0x1c);
                u8 flag_25 = detail::readField<u8>(detail::globalPtr(val_24), 0x0);
                if (!(static_cast<u32>(flag_25) == 0x0u)) {
                    botw::abi::call<void>(0x0379a9fcu, val_4, 0x1u);
                }
            }
        }
    }
    u8 flag_26 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_26) | 0x4u)));
}
BOTW_EXPORT(0x02340b18, &action_On_enter__02340b18);

void action_OnCliffTurn_enter__0234105c(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02438238u, self);
    detail::vcallWithThis<void>(self, 0x64, 0x1c, detail::addOffset(self, 0x60));
    u32 val_1 = detail::readField<u32>(self, 0x60);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
    if (!(res_4 == 0x0u)) {
        u32 res_5 = botw::abi::call<u32>(0x0344a464u, res_4);
        detail::writeField<u32>(self, 0x68, res_5);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0344a898u, res_4, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u8 flag_6 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_6) | 0x4u)));
}
BOTW_EXPORT(0x0234105c, &action_OnCliffTurn_enter__0234105c);

void action_OnCliffWait_enter__023415f4(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallWithThis<void>(self, 0x1c, 0x1c, detail::addOffset(self, 0x18));
    u32 val_1 = detail::readField<u32>(self, 0x18);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
    if (!(res_4 == 0x0u)) {
        u32 res_5 = botw::abi::call<u32>(0x0344a464u, res_4);
        detail::writeField<u32>(self, 0x20, res_5);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0344a898u, res_4, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u8 flag_6 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_6) | 0x4u)));
}
BOTW_EXPORT(0x023415f4, &action_OnCliffWait_enter__023415f4);

void action_OnCorrect_enter__02341a94(ksys::act::ai::ActionBase* self,
                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02340b18u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339bd00u, val_2, 0x800007fu, 0x0u);
}
BOTW_EXPORT(0x02341a94, &action_OnCorrect_enter__02341a94);

void action_OnEnterSwapActorBase_enter__0234278c(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0221d9f4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x03c6fe5cu, (val_2 + 0x1f8u), detail::addOffset(self, 0x28));
    u32 val_4 = detail::readField<u32>(self, 0x18);
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
    if (static_cast<u32>(flag_5) == 0x0u) {
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_6);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_8);
        botw::abi::call<void>(0x037988c4u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(self, 0x34, fval_10);
        detail::writeField<f32>(self, 0x44, fval_11);
        detail::writeField<f32>(self, 0x54, fval_9);
    } else {
        u32 val_12 = detail::readField<u32>(self, 0x0);
        u32 res_13 = botw::abi::call<u32>(0x02c1b6c0u, val_12, 0x0u);
        if (res_13 == 0x0u) {
        } else {
            u32 val_14 = detail::readField<u32>(self, 0x0);
            u32 res_15 = botw::abi::call<u32>(0x02c1b74cu, val_14, 0x0u);
            if (!(res_15 == 0x0u)) {
                f32 fval_16 = detail::readField<f32>(detail::globalPtr(res_15), 0x0);
                detail::writeField<f32>(self, 0x34, fval_16);
                f32 fval_17 = detail::readField<f32>(detail::globalPtr(res_15), 0x4);
                detail::writeField<f32>(self, 0x44, fval_17);
                f32 fval_18 = detail::readField<f32>(detail::globalPtr(res_15), 0x8);
                detail::writeField<f32>(self, 0x54, fval_18);
            }
        }
    }
}
BOTW_EXPORT(0x0234278c, &action_OnEnterSwapActorBase_enter__0234278c);

void action_OnetimeStopASSyncPlay_enter__0234519c(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02344914u, self, params);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (!(val_2 == 0x0u)) {
        detail::vcallWithThis<void>(self, 0x30, 0x1c, detail::addOffset(self, 0x2c));
        u32 val_3 = detail::readField<u32>(self, 0x24);
        u32 val_4 = detail::readField<u32>(self, 0x2c);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
        u32 val_5 = detail::readField<u32>(self, 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x0370dcf8u, val_2, detail::addOffset(stack_buf.ptr(), 0x8), val_6,
                              val_7, 0x1u);
    }
}
BOTW_EXPORT(0x0234519c, &action_OnetimeStopASSyncPlay_enter__0234519c);

void action_OpenPouchAddStockNum_enter__02355388(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(self, 0x14, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x15, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x02355388, &action_OpenPouchAddStockNum_enter__02355388);

void action_PauseMenuPlayerWait_enter__023560f4(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    botw::abi::call<void>(0x037946f0u, self, 0x1008d500u, 0x1u, 0x0u, 0x0u, -1.0f);
    botw::abi::call<void>(0x037946f0u, self, 0x1008d4f4u, 0x1u, 0x1u, 0x0u, -1.0f);
    botw::abi::call<void>(0x037946f0u, self, 0x1008d510u, 0x1u, 0x2u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    u32 mval_8 = 0u;
    if (val_4 == 0x0u) {
        mval_8 = val_3;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3715f50u);
        botw::abi::call<void>(0x03712cfcu, val_4, 0x2u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3716258u);
        botw::abi::call<void>(0x0370e720u, val_4, 0x2u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x10));
        u32 val_7 = detail::readField<u32>(self, 0x0);
        mval_8 = val_7;
    }
    botw::abi::call<void>(0x03799990u, mval_8, 0x10549dd0u, 0x10549dd0u);
}
BOTW_EXPORT(0x023560f4, &action_PauseMenuPlayerWait_enter__023560f4);

void action_PlayASForDemoPreMove_enter__02359fe8(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0xd0u>> stack_buf{};
    botw::abi::call<void>(0x02357db4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
    u32 gval_5 = detail::readGlobal<u32>(0x10549dd0u);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_2), 0x330);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_5);
    u32 gval_7 = detail::readGlobal<u32>(0x10549dd4u);
    u32 gval_8 = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_8);
    botw::abi::call<void>(0x037985e0u, val_2, detail::addOffset(stack_buf.ptr(), 0x38));
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x64);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x44);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x54);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_11);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_12);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_10);
    if (val_6 == 0x0u) {
    } else {
        if (val_3 == 0x0u) {
        } else {
            botw::abi::call<void>(0x03712e18u, val_3, detail::addOffset(stack_buf.ptr(), 0x7c),
                                  0x1u, 0.0f);
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x88);
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x98);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_14);
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xa8);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_15);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_16);
            u32 res_17 = botw::abi::call<u32>(0x023594dcu, self);
            u32 res_18 = botw::abi::call<u32>(0x023587b8u, self);
            detail::writeField<u32>(stack_buf.ptr(), 0x74, 0xffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x3715f50u);
            f32 fres_19 = botw::abi::call<f32>(0x03712cfcu, val_3, res_17, res_18,
                                               detail::addOffset(stack_buf.ptr(), 0x74));
            botw::abi::call<void>(0x03712e18u, val_3, detail::addOffset(stack_buf.ptr(), 0x7c),
                                  0x1u, fres_19);
            botw::abi::call<void>(0x0370e50cu, val_3, 0x0u, 0x0u);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x88);
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_21);
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0xa8);
            f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x98);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_23);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_24);
            f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_23 - fval_22));
            u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x34);
            f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fval_25 - fval_27));
            detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_26 - fval_28));
            u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
            u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x68, val_32);
            detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_33);
            f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x68);
            f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
            detail::writeField<u32>(stack_buf.ptr(), 0x70, val_29);
            f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x70);
            f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_30 - fval_34));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_31 - fval_35));
            f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x44, fval_38);
            detail::writeField<f32>(stack_buf.ptr(), 0x54, fval_39);
            detail::writeField<f32>(stack_buf.ptr(), 0x64, static_cast<f32>(fval_37 - fval_36));
        }
    }
    if (val_4 == 0x0u) {
        detail::setFinished(self);
    } else {
        u32 res_42 = botw::abi::call<u32>(0x03485c18u, val_4);
        if (res_42 != 0x0u) {
            detail::vcallAt<void>(detail::globalPtr(val_2), 0xe8, 0x2ac,
                                  detail::addOffset(stack_buf.ptr(), 0x38), 0x0u, 0x1u);
            detail::setFinished(self);
        } else {
            detail::vcallAt<void>(detail::globalPtr(val_2), 0xe8, 0x2ac,
                                  detail::addOffset(stack_buf.ptr(), 0x38), 0x1u, 0x1u);
            botw::abi::call<void>(0x037b4ddcu, val_2);
            botw::abi::call<void>(0x03486cd4u, val_4, detail::addOffset(stack_buf.ptr(), 0x38),
                                  0x1u);
            detail::setFinished(self);
        }
    }
}
BOTW_EXPORT(0x02359fe8, &action_PlayASForDemoPreMove_enter__02359fe8);

void action_PreAttack_enter__023611dc(ksys::act::ai::ActionBase* self,
                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::vcallWithThis<void>(self, 0x1c, 0x1c, detail::addOffset(self, 0x18));
        u32 val_3 = detail::readField<u32>(self, 0x18);
        botw::abi::call<void>(0x037946f0u, self, val_3, 0x0u, 0x0u, 0x0u, -1.0f);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x3c), val_5);
        u32 val_7 = detail::readField<u32>(self, 0x0);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x210);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_7), 0x220);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_10);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_11);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_12);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x14), val_13,
                              val_7);
        u32 val_15 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0294f720u, val_15, 0x4u, detail::addOffset(self, 0x24));
    }
}
BOTW_EXPORT(0x023611dc, &action_PreAttack_enter__023611dc);

void action_PredictVacuumShoot_enter__02361c78(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02b7e1d4u, detail::addOffset(self, 0x4c));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x28), val_2);
    detail::writeField<u8>(self, 0xa0, static_cast<u8>(0x0u));
    detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
    u32 val_3 = detail::readField<u32>(self, 0x20);
    botw::abi::call<void>(0x037946f0u, self, val_3, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_4 = detail::readField<u32>(self, 0x1c);
    detail::writeField<u8>(self, 0xa1, static_cast<u8>(0x0u));
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
    detail::writeField<u8>(self, 0x9c, static_cast<u8>(static_cast<u32>(flag_5)));
}
BOTW_EXPORT(0x02361c78, &action_PredictVacuumShoot_enter__02361c78);

void action_PreductVacuumBurstShoot_enter__02362468(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0xcc, 0x0u);
    u32 res_2 = botw::abi::call<u32>(0x02b7da58u, val_1, detail::addOffset(self, 0xc4));
    u32 res_3 = botw::abi::call<u32>(0x0378da88u, res_2);
    if (res_3 == 0x0u) {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 res_5 = botw::abi::call<u32>(0x02b7da58u, val_4, detail::addOffset(self, 0xbc));
        u32 res_6 = botw::abi::call<u32>(0x0378da88u, res_5);
        u32 mval_7 = 0u;
        if (res_6 == 0x0u) {
            mval_7 = 0x1u;
        } else {
            mval_7 = 0x2u;
        }
        detail::writeField<u32>(self, 0xd0, mval_7);
        botw::abi::call<void>(0x022a0a20u, self);
    } else {
        detail::writeField<u32>(self, 0xd0, 0x3u);
        botw::abi::call<void>(0x022a0a20u, self);
    }
}
BOTW_EXPORT(0x02362468, &action_PreductVacuumBurstShoot_enter__02362468);

void action_Ragdoll_enter__0236b44c(ksys::act::ai::ActionBase* self,
                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x02b6157cu, detail::addOffset(self, 0x9c), res_2);
        detail::writeField<u8>(self, 0xa0, static_cast<u8>(0xcu));
        botw::abi::call<void>(0x02b61700u, detail::addOffset(self, 0x9c), res_2);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0xe8);
        detail::writeField<u32>(detail::globalPtr(res_2), 0xe8, (val_5 & 0xfffffff7u));
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0344ba94u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x4u);
        botw::abi::call<void>(0x0344ba94u, res_2, detail::addOffset(stack_buf.ptr(), 0xc));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x5u);
        botw::abi::call<void>(0x0344ba94u, res_2, detail::addOffset(stack_buf.ptr(), 0x10));
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xdu);
        botw::abi::call<void>(0x0344ba94u, res_2, detail::addOffset(stack_buf.ptr(), 0x14));
    }
    u32 val_10 = detail::readField<u32>(self, 0x20);
    detail::writeField<f32>(self, 0x94, 1.0f);
    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, (val_11 ^ 0x80000000u));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x43300000u);
    f64 dval_12 = detail::readField<f64>(stack_buf.ptr(), 0x18);
    if (!(static_cast<f64>(static_cast<f32>((dval_12 - 4503601774854144.0))) <
          static_cast<f64>(0.0f))) {
        detail::writeField<f32>(self, 0x64, static_cast<f32>((dval_12 - 4503601774854144.0)));
    }
    botw::abi::call<void>(0x0236b018u, self);
    botw::abi::call<void>(0x0236b0dcu, self);
}
BOTW_EXPORT(0x0236b44c, &action_Ragdoll_enter__0236b44c);

void action_ReboundHit_enter__0236f274(ksys::act::ai::ActionBase* self,
                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x03488a84u, detail::addOffset(stack_buf.ptr(), 0x38), val_2);
        f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_3);
        u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_4);
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_6);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_7);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
        u32 val_9 = detail::readField<u32>(self, 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_8);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_11 * fval_10));
        detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                static_cast<f32>(static_cast<f32>(fval_12 * fval_10) * 30.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                static_cast<f32>(static_cast<f32>(fval_13 * fval_10) * 30.0f));
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_14);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_15);
        detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                static_cast<f32>(static_cast<f32>(fval_11 * fval_10) * 30.0f));
        u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_16);
        botw::abi::call<void>(0x03489708u, val_2, detail::addOffset(stack_buf.ptr(), 0x2c),
                              1.1920929e-07f);
        u32 val_17 = detail::readField<u32>(self, 0x14);
        f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
        botw::abi::call<void>(0x0348cfa4u, val_2, fval_18);
    }
}
BOTW_EXPORT(0x0236f274, &action_ReboundHit_enter__0236f274);

void action_RegistedActorSetActionBase_enter__02371a4c(ksys::act::ai::ActionBase* self,
                                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x2a0);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b0f790u, detail::addOffset(self, 0x10), static_cast<u32>(flag_2));
}
BOTW_EXPORT(0x02371a4c, &action_RegistedActorSetActionBase_enter__02371a4c);

void action_ReloadArrow_enter__02371f28(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    botw::abi::call<void>(0x02371f08u, self);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x40));
    detail::writeField<u8>(stack_buf.ptr(), 0x58, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x54, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x50, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x4c, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x3u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x20));
    f32 fres_7 = botw::abi::call<f32>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x40));
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x25c);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_9);
    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x260);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_10);
    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_8), 0x264);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_11);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fmv_18 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_18 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                  static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))));
    } else {
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_15 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                        0.5f))));
        fmv_18 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                      static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_12 * fval_12))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                     static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                    0.5f)));
    }
    u32 val_19 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x20, fmv_18);
    detail::writeField<f32>(self, 0x24, fmv_18);
    u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x268);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_20);
    u32 val_21 = detail::readField<u32>(detail::globalPtr(val_19), 0x26c);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_21);
    u32 val_22 = detail::readField<u32>(detail::globalPtr(val_19), 0x270);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_22);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    f32 fres_23 =
        botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x8), fres_7);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x3c, fval_25);
    detail::writeField<f32>(self, 0x38, fval_26);
    detail::writeField<f32>(self, 0x40, fval_24);
    detail::writeField<f32>(self, 0x2c, fval_26);
    detail::writeField<f32>(self, 0x30, fval_25);
    detail::writeField<f32>(self, 0x50, fres_23);
    detail::writeField<f32>(self, 0x34, fval_24);
}
BOTW_EXPORT(0x02371f28, &action_ReloadArrow_enter__02371f28);

void action_RemainElectricCannonBeamFire_enter__0237355c(ksys::act::ai::ActionBase* self,
                                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x1c);
    detail::writeField<f32>(self, 0x24, 5.0f);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_4);
    botw::abi::call<void>(0x02372e74u, self, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    botw::abi::call<void>(0x02c1b4fcu, val_6, 0x1u);
}
BOTW_EXPORT(0x0237355c, &action_RemainElectricCannonBeamFire_enter__0237355c);

void action_RemoveSensor_enter__02383cdc(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339de98u, val_1);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x3fc);
    u32 gval_3 = detail::readGlobal<u32>(0x10486254u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486254u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486510u), 0x0, 0x10094860u);
    }
    if (res_2 == 0x0u) {
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0xc, 0x10486510u);
        if (!(res_4 == 0x0u)) {
            if (!(res_2 == 0x0u)) {
                u16 hval_5 = detail::readField<u16>(detail::globalPtr(res_2), 0x18e);
                detail::writeField<u16>(detail::globalPtr(res_2), 0x18e,
                                        static_cast<u16>((static_cast<u32>(hval_5) & 0xfffffffeu)));
            }
        }
    }
}
BOTW_EXPORT(0x02383cdc, &action_RemoveSensor_enter__02383cdc);

void action_ResetGimmick_enter__02387254(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_4 = 0u;
    if (((((val_2 ^ 0x3u)) == 0u ? 32u : static_cast<u32>(__builtin_clz((val_2 ^ 0x3u)))) >> 5u) ==
        0x0u) {
        mval_4 = val_2;
    } else {
        u32 mval_3 = 0u;
        if (val_2 != 0x3u) {
            mval_3 = val_2;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_4);
    u32 val_5 = detail::readField<u32>(self, 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
    u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
    u32 gval_7 = detail::readGlobal<u32>(0x10463ee8u);
    botw::abi::call<void>(
        0x02c581ecu, gval_7, detail::addOffset(stack_buf.ptr(), 0x8),
        detail::addOffset(stack_buf.ptr(), 0xc), detail::addOffset(self, 0x18),
        static_cast<u32>(flag_6),
        ((((val_2 ^ 0x3u)) == 0u ? 32u : static_cast<u32>(__builtin_clz((val_2 ^ 0x3u)))) >> 5u));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
}
BOTW_EXPORT(0x02387254, &action_ResetGimmick_enter__02387254);

void action_RisingAirOneTime_enter__0238d604(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020eaee4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x58, -1.0f);
    detail::writeField<f32>(self, 0x54, -1.0f);
    botw::abi::call<void>(0x0379c1b4u, val_2, 0x2cu, 0x1u);
}
BOTW_EXPORT(0x0238d604, &action_RisingAirOneTime_enter__0238d604);

void action_RodMagicPhysBall_enter__0238dfd4(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02140484u, self);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x8c));
    detail::writeField<u8>(self, 0xf5, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x124, static_cast<u8>(0x1u));
    detail::writeField<u8>(self, 0xf4, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x0238de14u, self, detail::addOffset(self, 0x118));
}
BOTW_EXPORT(0x0238dfd4, &action_RodMagicPhysBall_enter__0238dfd4);

void action_SandwormBlownOff_enter__02392eb4(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x2bc);
    u32 mval_4 = 0u;
    if (res_2 == 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
        mval_4 = val_3;
    }
    u32 val_5 = detail::readField<u32>(self, 0x1c);
    detail::writeField<u32>(self, 0x90, mval_4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    detail::writeField<f32>(self, 0x8c, -1.0f);
    detail::writeField<f32>(self, 0x88, fval_6);
    detail::writeField<f32>(self, 0x84, fval_6);
    u32 gval_7 = detail::readGlobal<u32>(0x10488d50u);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    if (!(gval_7 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10488d50u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x1048a3b0u), 0x0, 0x100976a4u);
    }
    if (!(val_8 == 0x0u)) {
        u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(val_8), 0xe8, 0xc, 0x1048a3b0u);
        if (!(res_9 == 0x0u)) {
            if (!(val_8 == 0x0u)) {
                u32 val_10 = detail::readField<u32>(self, 0x18);
                f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
                detail::writeField<u8>(detail::globalPtr(val_8), 0xf90, static_cast<u8>(0x1u));
                detail::writeField<f32>(detail::globalPtr(val_8), 0xf3c, fval_11);
                u32 val_12 = detail::readField<u32>(self, 0x14);
                f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
                detail::writeField<f32>(detail::globalPtr(val_8), 0xf38, fval_13);
            }
        }
    }
    detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
    u32 val_14 = detail::readField<u32>(self, 0x20);
    botw::abi::call<void>(0x037946f0u, self, val_14, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_16 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(self, 0x94, static_cast<u8>(0x1u));
    u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x330);
    if (!(val_17 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100976bcu);
        botw::abi::call<void>(0x0398863cu, detail::addOffset(self, 0x44), val_17,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100976c4u);
        botw::abi::call<void>(0x0398863cu, detail::addOffset(self, 0x64), val_17,
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
    detail::writeField<f32>(self, 0x80, 0.0f);
}
BOTW_EXPORT(0x02392eb4, &action_SandwormBlownOff_enter__02392eb4);

void action_SandwormJumpTackle_enter__02394a88(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(self, 0x94, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x9c, static_cast<u8>(0x0u));
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<f32>(self, 0x88, fval_3);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_2), 0x44);
        u32 val_5 = detail::readField<u32>(self, 0x60);
        detail::writeField<f32>(self, 0x8c, fval_4);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_2), 0x48);
        detail::writeField<f32>(self, 0x90, fval_6);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        f32 fval_8 = detail::readField<f32>(self, 0x88);
        f32 fval_9 = detail::readField<f32>(self, 0x8c);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_8 * fval_7));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_9 * fval_7));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_10);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_6 * fval_7));
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_11);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_12);
        botw::abi::call<void>(0x0344a2fcu, res_2);
    }
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_14);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_15);
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_17);
    u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_18);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_16);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_19);
    botw::abi::call<void>(0x02b53da0u, detail::addOffset(self, 0x70));
    u32 res_20 = botw::abi::call<u32>(0x02b53744u, detail::addOffset(self, 0x70),
                                      detail::addOffset(stack_buf.ptr(), 0x34), 2.5f);
    detail::writeField<u8>(self, 0x94, static_cast<u8>(res_20));
    u32 val_21 = detail::readField<u32>(detail::globalPtr(val_1), 0x3b0);
    if (!(val_21 == 0x0u)) {
        u16 hval_22 = detail::readField<u16>(detail::globalPtr(val_21), 0x26);
        detail::writeField<u16>(detail::globalPtr(val_21), 0x26,
                                static_cast<u16>((static_cast<u32>(hval_22) | 0x1u)));
    }
    botw::abi::call<void>(0x022bf120u, self);
    botw::abi::call<void>(0x02c1a75cu, val_1);
    botw::abi::call<void>(0x02c1b4fcu, val_1, 0x1u);
    botw::abi::call<void>(0x02b54a58u, val_1, 0x0u);
    u8 flag_27 = detail::readField<u8>(self, 0x94);
    if (static_cast<u32>(flag_27) != 0x0u) {
    } else {
        botw::abi::call<void>(0x02b54c90u, val_1, detail::addOffset(self, 0xc0));
    }
    u8 flag_30 = detail::readField<u8>(self, 0xb);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_30) & 0xfffffffbu)));
    u32 val_31 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    if (val_31 == 0x0u) {
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x10097b60u);
        botw::abi::call<void>(0x0398863cu, detail::addOffset(self, 0xa4), val_31,
                              detail::addOffset(stack_buf.ptr(), 0x2c));
    }
    u32 gval_34 = detail::readGlobal<u32>(0x1047bf14u);
    if (!(gval_34 == 0x0u)) {
        u32 val_35 = detail::readField<u32>(self, 0x0);
        f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_35), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_36);
        f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_35), 0x214);
        u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_37);
        f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_35), 0x224);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_38);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_39);
        u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_40);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_41);
        u32 res_42 = botw::abi::call<u32>(0x036f3c04u, gval_34);
        botw::abi::call<void>(0x037004f0u, res_42, detail::addOffset(stack_buf.ptr(), 0x4c), 0x1u,
                              0x0u, 5.0f, 10.0f);
    }
}
BOTW_EXPORT(0x02394a88, &action_SandwormJumpTackle_enter__02394a88);

void action_SandwormTackleMove_enter__02397bb4(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    detail::writeField<u8>(self, 0x99, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x98, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x94, 1.0f);
    botw::abi::call<void>(0x0241b694u, self);
    detail::vcallAt<void>(self, 0xc, 0x104, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_6);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_8);
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_9);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_7);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_10);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_14 - fval_11));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_15 - fval_12));
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_5 - fval_13));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    u32 mval_21 = 0u;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                       static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_5 - fval_13) *
                                                         static_cast<f32>(fval_5 - fval_13)))))) >
          static_cast<f64>(0.0f))) {
        mval_21 = val_3;
    } else {
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_20 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_17 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_5 - fval_13) *
                                               static_cast<f32>(fval_5 - fval_13))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_5 - fval_13) *
                                               static_cast<f32>(fval_5 - fval_13))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                     static_cast<f64>(
                                         static_cast<f32>(static_cast<f32>(fval_5 - fval_13) *
                                                          static_cast<f32>(fval_5 - fval_13)))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_5 - fval_13) *
                                           static_cast<f32>(fval_5 - fval_13))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_18 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_5 - fval_13) *
                                               static_cast<f32>(fval_5 - fval_13))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_5 - fval_13) *
                                               static_cast<f32>(fval_5 - fval_13))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                     static_cast<f64>(
                                         static_cast<f32>(static_cast<f32>(fval_5 - fval_13) *
                                                          static_cast<f32>(fval_5 - fval_13)))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_5 - fval_13) *
                                           static_cast<f32>(fval_5 - fval_13))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_19 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_5 - fval_13) *
                                               static_cast<f32>(fval_5 - fval_13))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_5 - fval_13) *
                                               static_cast<f32>(fval_5 - fval_13))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                     static_cast<f64>(
                                         static_cast<f32>(static_cast<f32>(fval_5 - fval_13) *
                                                          static_cast<f32>(fval_5 - fval_13)))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_5 - fval_13) *
                                           static_cast<f32>(fval_5 - fval_13))))))))) *
                        0.5f))));
        mval_21 = val_20;
    }
    f32 fval_22 = detail::readField<f32>(detail::globalPtr(mval_21), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_22);
    f32 fval_23 = detail::readField<f32>(detail::globalPtr(mval_21), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_23);
    f32 fval_24 = detail::readField<f32>(detail::globalPtr(mval_21), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_24);
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))) >
          static_cast<f64>(0.0f))) {
    } else {
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_25 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_26 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_27 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23))))))))))) *
                        0.5f))));
    }
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x2c);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x40);
    u32 val_31 = detail::readField<u32>(self, 0x0);
    u32 val_32 = detail::readField<u32>(detail::globalPtr(val_31), 0x394);
    botw::abi::call<void>(0x03713060u, val_32, 0x9u);
    botw::abi::call<void>(0x037946f0u, self, 0x1009835cu, 0x1u, 0x0u, 0x0u, -1.0f);
    u32 val_34 = detail::readField<u32>(self, 0x0);
    detail::writeField<u16>(self, 0x9e, static_cast<u16>(0xffffffffu));
    detail::writeField<u16>(self, 0x9c, static_cast<u16>(0xffffffffu));
    u32 val_35 = detail::readField<u32>(detail::globalPtr(val_34), 0x330);
    u32 mval_43 = 0u;
    if (val_35 == 0x0u) {
        mval_43 = val_34;
    } else {
        u32 val_36 = detail::readField<u32>(self, 0x88);
        u8 gflag_37 = detail::readGlobal<u8>(0x10263a00u);
        u8 flag_38 = detail::readField<u8>(detail::globalPtr(val_36), 0x0);
        u32 mval_41 = 0u;
        if (static_cast<u32>(flag_38) == static_cast<u32>(gflag_37)) {
            mval_41 = val_34;
        } else {
            botw::abi::call<void>(0x0398863cu, detail::addOffset(self, 0xa0), val_35,
                                  detail::addOffset(self, 0x88));
            u32 val_40 = detail::readField<u32>(self, 0x0);
            mval_41 = val_40;
        }
        mval_43 = mval_41;
    }
    u32 gval_45 = detail::readGlobal<u32>(0x10488d50u);
    if (!(gval_45 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10488d50u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x1048a3b0u), 0x0, 0x10098324u);
    }
    if (!(mval_43 == 0x0u)) {
        u32 res_46 = detail::vcallAt<u32>(detail::globalPtr(mval_43), 0xe8, 0xc, 0x1048a3b0u);
        if (!(res_46 == 0x0u)) {
            if (!(mval_43 == 0x0u)) {
                u32 val_47 = detail::readField<u32>(self, 0x7c);
                f32 fval_48 = detail::readField<f32>(detail::globalPtr(val_47), 0x0);
                detail::writeField<u8>(detail::globalPtr(mval_43), 0xf90, static_cast<u8>(0x1u));
                detail::writeField<f32>(detail::globalPtr(mval_43), 0xf3c, fval_48);
                u32 val_49 = detail::readField<u32>(self, 0x80);
                f32 fval_50 = detail::readField<f32>(detail::globalPtr(val_49), 0x0);
                detail::writeField<f32>(detail::globalPtr(mval_43), 0xf38, fval_50);
            }
        }
    }
    botw::abi::call<void>(0x02b53da0u, detail::addOffset(self, 0xbc));
}
BOTW_EXPORT(0x02397bb4, &action_SandwormTackleMove_enter__02397bb4);

void action_SeqPunchByASEvent_enter__0239d4b4(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02345624u, self);
    detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
    u32 val_1 = detail::readField<u32>(self, 0x20);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x104);
    detail::writeField<u32>(self, 0x2c, res_2);
    u32 res_3 = detail::vcallAt<u32>(self, 0xc, 0x10c);
    detail::writeField<u32>(self, 0x34, res_3);
}
BOTW_EXPORT(0x0239d4b4, &action_SeqPunchByASEvent_enter__0239d4b4);

void action_SetFrameASPlay_enter__023a43ec(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    detail::vcallWithThis<void>(self, 0x20, 0x1c, detail::addOffset(self, 0x1c));
    u32 val_3 = detail::readField<u32>(self, 0x18);
    u32 val_4 = detail::readField<u32>(self, 0x10);
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    u32 val_7 = detail::readField<u32>(self, 0x14);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
    u32 val_9 = detail::readField<u32>(self, 0x1c);
    botw::abi::call<void>(0x037946f0u, self, val_9, static_cast<u32>(flag_5), val_6, val_8, -1.0f);
    if (!(val_2 == 0x0u)) {
        u32 val_10 = detail::readField<u32>(self, 0x24);
        u32 val_11 = detail::readField<u32>(self, 0x14);
        (void)detail::readField<f32>(detail::globalPtr(val_10), 0x0);
        u32 val_13 = detail::readField<u32>(self, 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3716258u);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_11), 0x0);
        botw::abi::call<void>(0x0370e720u, val_2, val_14, val_15,
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u8 flag_16 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_16) | 0x4u)));
}
BOTW_EXPORT(0x023a43ec, &action_SetFrameASPlay_enter__023a43ec);

void action_SetResetPos_enter__023a937c(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_4);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x4fc);
    f32 fmv_7 = 0.0f;
    if (val_5 == 0x0u) {
        fmv_7 = 0.0f;
    } else {
        botw::abi::call<void>(0x031380f0u, detail::addOffset(stack_buf.ptr(), 0x14), val_5);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        fmv_7 = static_cast<f32>(fval_6 * 57.2957764f);
    }
    u32 gval_8 = detail::readGlobal<u32>(0x10463dc0u);
    botw::abi::call<void>(0x02c1f020u, gval_8, detail::addOffset(stack_buf.ptr(), 0x8), val_1,
                          fmv_7);
}
BOTW_EXPORT(0x023a937c, &action_SetResetPos_enter__023a937c);

void action_SetTargetFrameMtx_enter__023a9c3c(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0xc8u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    u32 val_5 = detail::readField<u32>(self, 0x24);
    u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
    if (static_cast<u32>(flag_6) == 0x0u) {
        botw::abi::call<void>(0x03c6fe5cu, (val_1 + 0x1f8u),
                              detail::addOffset(stack_buf.ptr(), 0x40));
        detail::vcallWithThis<void>(self, 0x2c, 0x1c, detail::addOffset(self, 0x28));
        u32 val_7 = detail::readField<u32>(self, 0x10);
        u32 val_8 = detail::readField<u32>(self, 0x1c);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
        u32 val_10 = detail::readField<u32>(self, 0x14);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
        u8 flag_12 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
        u32 val_13 = detail::readField<u32>(self, 0x28);
        botw::abi::call<void>(0x037946f0u, self, val_13, static_cast<u32>(flag_12), val_9, val_11,
                              -1.0f);
        if (val_4 == 0x0u) {
        } else {
            if (val_2 == 0x0u) {
            } else {
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1009c670u);
                botw::abi::call<void>(0x0370e85cu, val_2, detail::addOffset(stack_buf.ptr(), 0x38));
                botw::abi::call<void>(0x03712e18u, val_2, detail::addOffset(stack_buf.ptr(), 0x78),
                                      0x1u, 0.0f);
                f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xa4);
                f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x84);
                detail::writeField<u32>(stack_buf.ptr(), 0x70, 0xffffu);
                f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x94);
                detail::writeField<u32>(stack_buf.ptr(), 0x74, 0x3715f50u);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_18);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_17);
                u32 val_19 = detail::readField<u32>(self, 0x10);
                u32 val_20 = detail::readField<u32>(self, 0x14);
                detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_16);
                u32 val_21 = detail::readField<u32>(detail::globalPtr(val_19), 0x0);
                u32 val_22 = detail::readField<u32>(detail::globalPtr(val_20), 0x0);
                f32 fres_23 = botw::abi::call<f32>(0x03712cfcu, val_2, val_21, val_22,
                                                   detail::addOffset(stack_buf.ptr(), 0x70));
                botw::abi::call<void>(0x03712e18u, val_2, detail::addOffset(stack_buf.ptr(), 0x78),
                                      0x1u, fres_23);
                botw::abi::call<void>(0x0370e50cu, val_2, 0x0u, 0x0u);
                f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x94);
                f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_25);
                f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x84);
                f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0xa4);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_29);
                f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_30 - fval_28));
                u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fval_31 - fval_26));
                detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_32 - fval_27));
                u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_35);
                f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_36);
                f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_37);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_33);
                f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_34);
                f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_42);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_40 + fval_38));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_41 + fval_39));
                f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_44);
                detail::writeField<f32>(stack_buf.ptr(), 0x5c, fval_45);
                detail::writeField<f32>(stack_buf.ptr(), 0x6c, static_cast<f32>(fval_42 + fval_43));
            }
        }
    } else {
        botw::abi::call<void>(0x037985e0u, val_1, detail::addOffset(stack_buf.ptr(), 0x40));
        detail::vcallWithThis<void>(self, 0x2c, 0x1c, detail::addOffset(self, 0x28));
        u32 val_48 = detail::readField<u32>(self, 0x10);
        u32 val_49 = detail::readField<u32>(self, 0x1c);
        u32 val_50 = detail::readField<u32>(detail::globalPtr(val_48), 0x0);
        u32 val_51 = detail::readField<u32>(self, 0x14);
        u32 val_52 = detail::readField<u32>(detail::globalPtr(val_51), 0x0);
        u8 flag_53 = detail::readField<u8>(detail::globalPtr(val_49), 0x0);
        u32 val_54 = detail::readField<u32>(self, 0x28);
        botw::abi::call<void>(0x037946f0u, self, val_54, static_cast<u32>(flag_53), val_50, val_52,
                              -1.0f);
        if (val_4 == 0x0u) {
        } else {
            if (val_2 == 0x0u) {
            } else {
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1009c670u);
                botw::abi::call<void>(0x0370e85cu, val_2, detail::addOffset(stack_buf.ptr(), 0x38));
                botw::abi::call<void>(0x03712e18u, val_2, detail::addOffset(stack_buf.ptr(), 0x78),
                                      0x1u, 0.0f);
                f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0xa4);
                f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x84);
                detail::writeField<u32>(stack_buf.ptr(), 0x70, 0xffffu);
                f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x94);
                detail::writeField<u32>(stack_buf.ptr(), 0x74, 0x3715f50u);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_59);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_58);
                u32 val_60 = detail::readField<u32>(self, 0x10);
                u32 val_61 = detail::readField<u32>(self, 0x14);
                detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_57);
                u32 val_62 = detail::readField<u32>(detail::globalPtr(val_60), 0x0);
                u32 val_63 = detail::readField<u32>(detail::globalPtr(val_61), 0x0);
                f32 fres_64 = botw::abi::call<f32>(0x03712cfcu, val_2, val_62, val_63,
                                                   detail::addOffset(stack_buf.ptr(), 0x70));
                botw::abi::call<void>(0x03712e18u, val_2, detail::addOffset(stack_buf.ptr(), 0x78),
                                      0x1u, fres_64);
                botw::abi::call<void>(0x0370e50cu, val_2, 0x0u, 0x0u);
                f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x94);
                f32 fval_67 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_66);
                f32 fval_69 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                f32 fval_70 = detail::readField<f32>(stack_buf.ptr(), 0x84);
                f32 fval_71 = detail::readField<f32>(stack_buf.ptr(), 0xa4);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_70);
                f32 fval_72 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 fval_73 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_74 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_71 - fval_69));
                u32 val_75 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fval_72 - fval_67));
                detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_73 - fval_68));
                u32 val_76 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                u32 val_77 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_76);
                f32 fval_78 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_77);
                f32 fval_79 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 fval_80 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_78);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_74);
                f32 fval_81 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_82 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_83 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_75);
                f32 fval_84 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_83);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_81 + fval_79));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_82 + fval_80));
                f32 fval_85 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_86 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_85);
                detail::writeField<f32>(stack_buf.ptr(), 0x5c, fval_86);
                detail::writeField<f32>(stack_buf.ptr(), 0x6c, static_cast<f32>(fval_83 + fval_84));
            }
        }
    }
    u32 val_90 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_90 == 0x0u)) {
        u32 res_91 = botw::abi::call<u32>(0x03485c18u, val_90);
        if (res_91 != 0x0u) {
            detail::vcallAt<void>(detail::globalPtr(val_1), 0xe8, 0x2ac,
                                  detail::addOffset(stack_buf.ptr(), 0x40), 0x0u, 0x1u);
            botw::abi::call<void>(0x03489708u, val_90, 0x10549dd0u, 1.1920929e-07f);
            botw::abi::call<void>(0x03489868u, val_90, 0x10549dd0u);
        } else {
            detail::vcallAt<void>(detail::globalPtr(val_1), 0xe8, 0x2ac,
                                  detail::addOffset(stack_buf.ptr(), 0x40), 0x1u, 0x1u);
            botw::abi::call<void>(0x037b4ddcu, val_1);
            botw::abi::call<void>(0x03489708u, val_90, 0x10549dd0u, 1.1920929e-07f);
            botw::abi::call<void>(0x03489868u, val_90, 0x10549dd0u);
        }
    }
    u8 flag_93 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_93) | 0x4u)));
}
BOTW_EXPORT(0x023a9c3c, &action_SetTargetFrameMtx_enter__023a9c3c);

void action_SetTreasureBoxOpenAndClose_enter__023aac20(ksys::act::ai::ActionBase* self,
                                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(self, 0x14);
    if (val_2 != 0x0u) {
        u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        if (static_cast<u32>(flag_5) == 0x0u) {
            detail::setFinished(self);
            u8 flag_6 = detail::readField<u8>(self, 0xb);
            detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_6) | 0x4u)));
        } else {
            botw::abi::call<void>(0x0339a0c4u, val_3);
            u32 val_7 = detail::readField<u32>(self, 0x14);
            detail::writeField<u8>(detail::globalPtr(val_7), 0x0, static_cast<u8>(0x0u));
            botw::abi::call<void>(0x037946f0u, self, 0x1009caa0u, 0x1u, 0x0u, 0x0u, -1.0f);
            u8 flag_8 = detail::readField<u8>(self, 0xb);
            detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_8) | 0x4u)));
        }
    } else {
        u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        if (static_cast<u32>(flag_9) != 0x0u) {
            detail::setFinished(self);
            u8 flag_10 = detail::readField<u8>(self, 0xb);
            detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_10) | 0x4u)));
        } else {
            detail::writeField<u8>(detail::globalPtr(val_4), 0x0, static_cast<u8>(0x1u));
            botw::abi::call<void>(0x037946f0u, self, 0x1009caa8u, 0x1u, 0x0u, 0x0u, -1.0f);
            u8 flag_11 = detail::readField<u8>(self, 0xb);
            detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_11) | 0x4u)));
        }
    }
}
BOTW_EXPORT(0x023aac20, &action_SetTreasureBoxOpenAndClose_enter__023aac20);

void action_ShockDynamicWeapon_enter__023ae178(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023ad478u, self);
    detail::writeField<u8>(self, 0x48, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x023ae178, &action_ShockDynamicWeapon_enter__023ae178);

void action_ShootArrow_enter__023afb3c(ksys::act::ai::ActionBase* self,
                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fres_1 = detail::vcallAt<f32>(self, 0xc, 0x104);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x25c);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x260);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_4);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_2), 0x264);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_5);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fmv_11 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                    static_cast<f64>(static_cast<f32>(fval_6 * fval_6)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_11 =
            static_cast<f32>(std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                          static_cast<f64>(static_cast<f32>(fval_6 * fval_6)))))));
    } else {
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_9 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_6 * fval_6))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_6 * fval_6))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                         static_cast<f64>(static_cast<f32>(fval_6 * fval_6)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                     static_cast<f64>(static_cast<f32>(fval_6 * fval_6))))))))))) *
                        0.5f))));
        fmv_11 = static_cast<f32>(
            static_cast<f32>(std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                          static_cast<f64>(static_cast<f32>(fval_6 * fval_6))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                     static_cast<f64>(static_cast<f32>(fval_6 * fval_6))))))))))) *
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                     static_cast<f64>(static_cast<f32>(fval_6 * fval_6))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                     static_cast<f64>(static_cast<f32>(fval_6 * fval_6)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                      static_cast<f64>(static_cast<f32>(fval_6 * fval_6))))))))))) *
                    0.5f)));
    }
    detail::writeField<f32>(self, 0x3c, fmv_11);
    detail::writeField<f32>(self, 0x40, fmv_11);
    u32 val_12 = detail::readField<u32>(detail::globalPtr(val_2), 0x268);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_12);
    u32 val_13 = detail::readField<u32>(detail::globalPtr(val_2), 0x26c);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_13);
    u32 val_14 = detail::readField<u32>(detail::globalPtr(val_2), 0x270);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_14);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    f32 fres_15 =
        botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x8), fres_1);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x4c, fval_17);
    detail::writeField<f32>(self, 0x48, fval_18);
    detail::writeField<f32>(self, 0x50, fval_16);
    detail::writeField<f32>(self, 0x5c, fval_16);
    detail::writeField<u8>(self, 0x70, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x58, fval_17);
    detail::writeField<f32>(self, 0x6c, fres_15);
    detail::writeField<f32>(self, 0x54, fval_18);
}
BOTW_EXPORT(0x023afb3c, &action_ShootArrow_enter__023afb3c);

void action_ShootingStarBrightTower_enter__023b0f20(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_2 | 0x20u));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x398);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x90);
    detail::writeField<u32>(detail::globalPtr(val_4), 0x90, (val_5 & 0xfff7ffffu));
    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, detail::addOffset(self, 0x3c));
    u32 val_7 = detail::readField<u32>(self, 0x0);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x204);
    u32 gval_9 = detail::readGlobal<u32>(0x1047be88u);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_8);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_7), 0x214);
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_10);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_7), 0x224);
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_12);
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_13);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_11);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_14);
    if (gval_9 == 0x0u) {
    } else {
        u32 val_15 = detail::readField<u32>(detail::globalPtr(gval_9), 0x45c);
        u32 mval_18 = 0u;
        if (val_15 <= 0x2u) {
            mval_18 = 0x0u;
        } else {
            u32 val_16 = detail::readField<u32>(detail::globalPtr(gval_9), 0x464);
            u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x8);
            mval_18 = val_17;
        }
        if (mval_18 == 0x0u) {
        } else {
            botw::abi::call<void>(0x0364f0e8u, mval_18, detail::addOffset(stack_buf.ptr(), 0x8));
        }
    }
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    u32 val_23 = detail::readField<u32>(self, 0x14);
    detail::writeField<f32>(self, 0x58, fval_22);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x68, fval_24);
    detail::writeField<f32>(self, 0x48, fval_25);
    f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_23), 0x4);
    f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
    f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_23), 0x8);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                      static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
        f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_23), 0x4);
        detail::writeField<f32>(
            self, 0x6c,
            static_cast<f32>(
                fval_29 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                    static_cast<f64>(static_cast<f32>(fval_26 * fval_26))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            self, 0x70,
            static_cast<f32>(
                fval_30 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                    static_cast<f64>(static_cast<f32>(fval_26 * fval_26))))))))))) *
                        0.5f))));
        f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_23), 0x8);
        detail::writeField<f32>(
            self, 0x74,
            static_cast<f32>(
                fval_31 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                    static_cast<f64>(static_cast<f32>(fval_26 * fval_26))))))))))) *
                        0.5f))));
    }
    u32 val_32 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0383e968u, val_32);
    botw::abi::call<void>(0x0383f49cu, detail::addOffset(self, 0x18),
                          detail::addOffset(self, 0x3c));
    f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x34, fval_34);
    f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(self, 0x30, fval_35);
    detail::writeField<f32>(self, 0x38, fval_36);
    detail::writeField<f32>(self, 0x78, 50.0f);
}
BOTW_EXPORT(0x023b0f20, &action_ShootingStarBrightTower_enter__023b0f20);

void action_SimpleKnockBackShock_enter__023b9b48(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0xb8u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x25c);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x260);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x264);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_4);
    u32 res_5 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_5 != 0x0u) {
        u32 gval_6 = detail::readGlobal<u32>(0x10549dd0u);
        u32 gval_7 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, gval_6);
        u32 gval_8 = detail::readGlobal<u32>(0x10549dd8u);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, gval_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, gval_8);
        u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x3fc);
        u32 gval_10 = detail::readGlobal<u32>(0x10486254u);
        if (!(gval_10 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486254u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486510u), 0x0, 0x1009f8a4u);
        }
        u32 mval_13 = 0u;
        if (res_9 == 0x0u) {
            mval_13 = 0x0u;
        } else {
            u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_9), 0x1c, 0xc, 0x10486510u);
            u32 mval_12 = 0u;
            if (res_11 != 0x0u) {
                mval_12 = res_9;
            } else {
                mval_12 = 0x0u;
            }
            mval_13 = mval_12;
        }
        botw::abi::call<void>(0x02959f64u, detail::addOffset(stack_buf.ptr(), 0x38), val_1,
                              mval_13);
        u32 val_15 = detail::readField<u32>(self, 0x10);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_15), 0x0);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x20,
            static_cast<f32>(std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_17),
                                      static_cast<f64>(fval_19))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x24,
            static_cast<f32>(std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_17),
                                      static_cast<f64>(fval_20))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x28,
            static_cast<f32>(std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_18),
                                      static_cast<f64>(fval_16))));
        botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x5c), val_1);
        u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x60);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_24);
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x64);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_25);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_27);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, (-(fval_26)));
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, (-(fval_28)));
        u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, (-(fval_29)));
        u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_31);
        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_30);
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_32);
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_33);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_35);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_34);
        f32 fmv_39 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                               static_cast<f64>(static_cast<f32>(fval_33 * fval_33)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_39 = static_cast<f32>(
                std::fma(static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                      static_cast<f64>(static_cast<f32>(fval_33 * fval_33)))))));
        } else {
            f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_36 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_33 * fval_33))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_33 * fval_33))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                    static_cast<f64>(static_cast<f32>(fval_33 * fval_33)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_37 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_33 * fval_33))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_33 * fval_33))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                    static_cast<f64>(static_cast<f32>(fval_33 * fval_33)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_38 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_33 * fval_33))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_33 * fval_33))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                    static_cast<f64>(static_cast<f32>(fval_33 * fval_33)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))) *
                            0.5f))));
            fmv_39 = static_cast<f32>(
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                 static_cast<f64>(static_cast<f32>(fval_33 * fval_33))))))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                static_cast<f64>(static_cast<f32>(fval_33 * fval_33)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                    static_cast<f64>(static_cast<f32>(fval_33 * fval_33))))))))))) *
                        0.5f)));
        }
        if (!(static_cast<f64>(fmv_39) < static_cast<f64>(1.1920929e-07f))) {
        } else {
            f32 gfval_41 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_42 = detail::readGlobal<f32>(0x10549decu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_41);
            f32 gfval_43 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_42);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_43);
        }
        u32 val_45 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        u32 val_47 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_45);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_46);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_47);
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x20));
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        u32 val_50 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_49);
        f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_50);
        f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_52);
        f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                               static_cast<f64>(static_cast<f32>(fval_51 * fval_51)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x14,
                static_cast<f32>(
                    fval_55 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_51 * fval_51))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_51 * fval_51))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                    static_cast<f64>(static_cast<f32>(fval_51 * fval_51)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_51 * fval_51))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x18,
                static_cast<f32>(
                    fval_56 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_51 * fval_51))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_51 * fval_51))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                    static_cast<f64>(static_cast<f32>(fval_51 * fval_51)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_51 * fval_51))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x1c,
                static_cast<f32>(
                    fval_57 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_51 * fval_51))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_51 * fval_51))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                    static_cast<f64>(static_cast<f32>(fval_51 * fval_51)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_54), static_cast<f64>(fval_54),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_51 * fval_51))))))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x02b63230u, res_5, detail::addOffset(stack_buf.ptr(), 0x14));
        botw::abi::call<void>(0x02b738c0u, res_5);
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x023b9b48, &action_SimpleKnockBackShock_enter__023b9b48);

void action_SimpleLineBeam_enter__023ba388(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    detail::writeField<f32>(self, 0x28, -1.0f);
    detail::writeField<f32>(self, 0x20, -1.0f);
    detail::writeField<f32>(self, 0x24, -1.0f);
    u32 gval_2 = detail::readGlobal<u32>(0x1048797cu);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x1048797cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488f7cu), 0x0, 0x1009fa5cu);
    }
    if (val_3 == 0x0u) {
        detail::setFailed(self);
        return;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x10488f7cu);
        if (res_4 == 0x0u) {
            detail::setFailed(self);
            return;
        } else {
            if (val_3 != 0x0u) {
                u32 val_5 = detail::readField<u32>(self, 0x1c);
                u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
                if (!(static_cast<u32>(flag_6) == 0x0u)) {
                    u32 val_7 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x02c1b4fcu, val_7, 0x1u);
                }
                botw::abi::call<void>(0x02002d24u, val_3);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1009fa74u);
                botw::abi::call<void>(0x02c19ac4u, val_3, detail::addOffset(stack_buf.ptr(), 0x8),
                                      (val_3 + 0x1f8u));
                detail::vcallAt<void>(self, 0xc, 0x104);
                return;
            } else {
                detail::setFailed(self);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x023ba388, &action_SimpleLineBeam_enter__023ba388);

void action_SiteBossBowBlowOff_enter__023bda58(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x022ce3c4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
    u32 mval_9 = 0u;
    if (val_3 == 0x0u) {
        mval_9 = val_2;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x034878b0u, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x4u);
        botw::abi::call<void>(0x034878b0u, val_3, detail::addOffset(stack_buf.ptr(), 0xc));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x5u);
        botw::abi::call<void>(0x034878b0u, val_3, detail::addOffset(stack_buf.ptr(), 0x10));
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xdu);
        botw::abi::call<void>(0x034878b0u, val_3, detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_8 = detail::readField<u32>(self, 0x0);
        mval_9 = val_8;
    }
    u32 res_11 = botw::abi::call<u32>(0x037966a8u, mval_9);
    if (!(res_11 == 0x0u)) {
        u32 val_12 = detail::readField<u32>(self, 0x0);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x3a0);
        if (!(val_13 == 0x0u)) {
            u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0xd8);
            u32 res_15 = botw::abi::call<u32>(0x0344c5c4u, res_11);
            if (!(res_15 == 0x0u)) {
                detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x13u);
                botw::abi::call<void>(0x034875c8u, res_15, detail::addOffset(stack_buf.ptr(), 0x18),
                                      val_14);
            }
        }
    }
    botw::abi::call<void>(0x037946f0u, self, 0x100a02ecu, 0x0u, 0x2u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x023bda58, &action_SiteBossBowBlowOff_enter__023bda58);

void action_SiteBossBowChildDeviceBreak_enter__023be5f0(ksys::act::ai::ActionBase* self,
                                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(self, 0x20, -1.0f);
    detail::writeField<f32>(self, 0x18, fval_3);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(self, 0x1c, fval_3);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 2.0f);
    u32 res_4 = botw::abi::call<u32>(0x02b62bc8u, val_2);
    if (!(res_4 == 0x0u)) {
        detail::vcallAt<void>(detail::globalPtr(res_4), 0x1c, 0xe4,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fmv_13 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                           static_cast<f64>(static_cast<f32>(
                               std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_13 = fval_5;
        } else {
            f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_9 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                    static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_10 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                    static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))) *
                            0.5f))));
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_8 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                    static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))) *
                            0.5f))));
            fmv_13 = fval_11;
        }
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fmv_13 * 1.10000002f));
    }
    u32 val_14 = detail::readField<u32>(self, 0x0);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x204);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_15);
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_14), 0x214);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_17);
    f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_14), 0x224);
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_21 + fval_18));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_22 + fval_19));
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_20 + fval_16));
    u32 val_23 = detail::readField<u32>(detail::globalPtr(val_14), 0xf4);
    if (!(val_23 == 0x0u)) {
        botw::abi::call<void>(0x0348a4bcu, val_23, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u,
                              1.1920929e-07f);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, 2.5f);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, 2.5f);
        botw::abi::call<void>(0x03489868u, val_23, detail::addOffset(stack_buf.ptr(), 0x20));
        botw::abi::call<void>(0x0348cfa4u, val_23, 1.0f);
    }
}
BOTW_EXPORT(0x023be5f0, &action_SiteBossBowChildDeviceBreak_enter__023be5f0);

void action_SiteBossBowMoveForArrowRain_enter__023bf0f0(ksys::act::ai::ActionBase* self,
                                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
    u32 val_1 = detail::readField<u32>(self, 0x20);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_6);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0x1f8);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_3), 0x1fc);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_7);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_3), 0x208);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_3), 0x20c);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_9);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_3), 0x218);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_3), 0x21c);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_11);
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_12);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_3), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_13);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_3), 0x210);
    u32 val_15 = detail::readField<u32>(self, 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_14);
    f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_3), 0x220);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_16);
    u32 val_18 = detail::readField<u32>(detail::globalPtr(val_15), 0x0);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_18);
    u32 val_20 = detail::readField<u32>(detail::globalPtr(val_15), 0x4);
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_20);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    u32 val_24 = detail::readField<u32>(detail::globalPtr(val_15), 0x8);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_24);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x8,
        static_cast<f32>(std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_26),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_17), static_cast<f64>(fval_21),
                                      static_cast<f64>(static_cast<f32>(fval_19 * fval_22))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0xc,
        static_cast<f32>(std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_26),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_23), static_cast<f64>(fval_21),
                                      static_cast<f64>(static_cast<f32>(fval_25 * fval_22))))))));
    f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0x44, static_cast<f32>(fval_29 + fval_31));
    detail::writeField<f32>(stack_buf.ptr(), 0x48, static_cast<f32>(fval_30 + fval_32));
    u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x44);
    detail::writeField<f32>(self, 0x40, 120.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, val_34);
    f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x50);
    u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x48);
    detail::writeField<f32>(self, 0x30, fval_35);
    detail::writeField<u32>(stack_buf.ptr(), 0x54, val_36);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x4c,
        static_cast<f32>(
            fval_33 + static_cast<f32>(
                          std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_26),
                                   static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_28), static_cast<f64>(fval_21),
                                       static_cast<f64>(static_cast<f32>(fval_27 * fval_22)))))))));
    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
    f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x54);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, val_37);
    f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x58);
    detail::writeField<f32>(self, 0x34, fval_38);
    u32 val_40 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x10,
        static_cast<f32>(std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_26),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_28), static_cast<f64>(fval_21),
                                      static_cast<f64>(static_cast<f32>(fval_27 * fval_22))))))));
    detail::writeField<f32>(self, 0x38, fval_39);
    u32 res_41 = botw::abi::call<u32>(0x037966a8u, val_40);
    if (!(res_41 == 0x0u)) {
        botw::abi::call<void>(0x0344afc8u, res_41, 0x10549dd0u);
    }
}
BOTW_EXPORT(0x023bf0f0, &action_SiteBossBowMoveForArrowRain_enter__023bf0f0);

void action_SiteBossChemicalPlus_enter__023bfa48(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, self);
    detail::writeField<u8>(self, 0x30, static_cast<u8>(0x0u));
    detail::vcallWithThis<void>(self, 0x2c, 0x1c, detail::addOffset(self, 0x28));
    u32 val_1 = detail::readField<u32>(self, 0x28);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    u32 mval_7 = 0u;
    if (val_4 == 0x0u) {
        mval_7 = val_3;
    } else {
        botw::abi::call<void>(0x0370d910u, val_4, 0x3u, 0x0u, 0x1u);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        mval_7 = val_6;
    }
    botw::abi::call<void>(0x029508d8u, mval_7);
}
BOTW_EXPORT(0x023bfa48, &action_SiteBossChemicalPlus_enter__023bfa48);

void action_SiteBossCreateChildDevice_enter__023c09a4(ksys::act::ai::ActionBase* self,
                                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(self, 0x21, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x20, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x22, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xfc);
    if (!(val_2 != 0x0u)) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4fc);
        if (val_3 == 0x0u) {
            botw::abi::call<void>(0x023c0684u, self);
        } else {
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
            if (!(((val_4 >> 17u) & 0x1u) != 0x0u)) {
                botw::abi::call<void>(0x023c0684u, self);
            }
        }
    }
    u32 res_5 = detail::vcallAt<u32>(self, 0xc, 0x104);
    detail::writeField<u32>(self, 0x24, res_5);
    detail::writeField<f32>(self, 0x2c, 30.0f);
    detail::writeField<f32>(self, 0x30, -1.0f);
    detail::writeField<f32>(self, 0x28, 30.0f);
}
BOTW_EXPORT(0x023c09a4, &action_SiteBossCreateChildDevice_enter__023c09a4);

void action_SiteBossLswordAttack_enter__023c6a88(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 gval_4 = detail::readGlobal<u32>(0x10549decu);
        u32 gval_5 = detail::readGlobal<u32>(0x10549de8u);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, gval_4);
        u32 gval_6 = detail::readGlobal<u32>(0x10549df0u);
        detail::writeField<f32>(self, 0x5c, 0.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, gval_6);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, gval_5);
        detail::writeField<f32>(self, 0x58, 0.0f);
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x64), val_3);
        u32 val_8 = detail::readField<u32>(self, 0x54);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_9);
        u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x4);
        u32 val_11 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_10);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_8), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_12);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_11), 0x204);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_13);
        f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_11), 0x214);
        u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_15);
        f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_11), 0x224);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_16);
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_17);
        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_18);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_19);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_14 - fval_20));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_23 - fval_21));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_24 - fval_22));
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                 static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_29 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_26 * fval_26))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_26 * fval_26))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                    static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_30 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_26 * fval_26))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_26 * fval_26))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                    static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_31 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_26 * fval_26))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_26 * fval_26))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                    static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26))))))))))) *
                            0.5f))));
        }
        u32 val_32 = detail::readField<u32>(self, 0x0);
        f32 fval_33 = detail::readField<f32>(detail::globalPtr(val_32), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_33);
        f32 fval_34 = detail::readField<f32>(detail::globalPtr(val_32), 0x210);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_34);
        f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_32), 0x220);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_35);
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14));
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                               static_cast<f64>(static_cast<f32>(fval_37 * fval_37)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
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
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_37 * fval_37))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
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
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_37 * fval_37))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x14,
                static_cast<f32>(
                    fval_41 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_37 * fval_37))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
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
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_37 * fval_37))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x18,
                static_cast<f32>(
                    fval_42 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_37 * fval_37))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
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
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_39), static_cast<f64>(fval_39),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_38), static_cast<f64>(fval_38),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_37 * fval_37))))))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x48),
                              detail::addOffset(stack_buf.ptr(), 0x2c),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x2c);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x4c);
        u32 val_46 = detail::readField<u32>(self, 0x0);
        u32 val_47 = detail::readField<u32>(detail::globalPtr(val_46), 0x394);
        botw::abi::call<void>(0x03713060u, val_47, 0x9u);
        detail::vcallWithThis<void>(self, 0x50, 0x1c, detail::addOffset(self, 0x4c));
        u32 val_48 = detail::readField<u32>(self, 0x4c);
        botw::abi::call<void>(0x037946f0u, self, val_48, 0x0u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x023c6a88, &action_SiteBossLswordAttack_enter__023c6a88);

void action_SiteBossLswordFireBall_enter__023c86ec(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x20);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    if (static_cast<u32>(flag_2) == static_cast<u32>(gflag_3)) {
        u8 flag_4 = detail::readField<u8>(self, 0xb);
        u32 val_5 = detail::readField<u32>(self, 0x10);
        detail::writeField<u8>(self, 0xb,
                               static_cast<u8>((static_cast<u32>(flag_4) & 0xfffffffbu)));
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<f32>(self, 0x3c, -1.0f);
        detail::writeField<f32>(self, 0x38, fval_6);
        detail::writeField<u8>(self, 0x30, static_cast<u8>(0x0u));
        detail::writeField<f32>(self, 0x34, fval_6);
    } else {
        detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
        u32 val_7 = detail::readField<u32>(self, 0x20);
        botw::abi::call<void>(0x037946f0u, self, val_7, 0x1u, 0x0u, 0x0u, -1.0f);
        u8 flag_8 = detail::readField<u8>(self, 0xb);
        u32 val_9 = detail::readField<u32>(self, 0x10);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_8) | 0x4u)));
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
        detail::writeField<f32>(self, 0x3c, -1.0f);
        detail::writeField<f32>(self, 0x38, fval_10);
        detail::writeField<u8>(self, 0x30, static_cast<u8>(0x0u));
        detail::writeField<f32>(self, 0x34, fval_10);
    }
}
BOTW_EXPORT(0x023c86ec, &action_SiteBossLswordFireBall_enter__023c86ec);

void action_SiteBossShootIceSplinter_enter__023d34dc(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x03794838u, self);
    u32 val_2 = detail::readField<u32>(self, 0x10);
    detail::writeField<u8>(self, 0x30, static_cast<u8>(res_1));
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u8>(self, 0x32, static_cast<u8>(0x1u));
    detail::writeField<u8>(self, 0x31, static_cast<u8>(0x0u));
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    botw::abi::call<void>(0x023d3424u, self, val_3);
    u32 val_4 = detail::readField<u32>(self, 0x34);
    detail::writeField<u32>(self, 0x34, (val_4 + 0x1u));
}
BOTW_EXPORT(0x023d34dc, &action_SiteBossShootIceSplinter_enter__023d34dc);

void action_SiteBossSpearChangeWaterLevel_enter__023d911c(ksys::act::ai::ActionBase* self,
                                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::vcallWithThis<void>(self, 0x18, 0x1c, detail::addOffset(self, 0x14));
    u32 val_1 = detail::readField<u32>(self, 0x14);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
    detail::writeField<f32>(self, 0x20, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
    detail::writeField<f32>(self, 0x24, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
    detail::writeField<f32>(self, 0x2c, 240.0f);
    detail::writeField<f32>(self, 0x28, fval_6);
    detail::writeField<f32>(self, 0x30, 240.0f);
    detail::writeField<f32>(self, 0x34, -1.0f);
    u32 res_7 = botw::abi::call<u32>(0x037966a8u, val_3);
    if (!(res_7 == 0x0u)) {
        botw::abi::call<void>(0x0344afc8u, res_7, 0x10549dd0u);
    }
    detail::writeField<u8>(self, 0x1c, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x023d911c, &action_SiteBossSpearChangeWaterLevel_enter__023d911c);

void action_SiteBossSwordGuardBreak_enter__023e01d4(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100a5720u);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    botw::abi::call<void>(0x0370ee34u, val_2, 0x2fu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_4 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0383e968u, val_4);
    u32 gval_6 = detail::readGlobal<u32>(0x10487aa4u);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    if (!(gval_6 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a5700u);
    }
    if (!(val_7 == 0x0u)) {
        u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_7), 0xe8, 0xc, 0x10487aa0u);
        if (!(res_8 == 0x0u)) {
            if (!(val_7 == 0x0u)) {
                u16 hval_9 = detail::readField<u16>(detail::globalPtr(val_7), 0xea4);
                detail::writeField<u16>(detail::globalPtr(val_7), 0xea4,
                                        static_cast<u16>((static_cast<u32>(hval_9) | 0x4u)));
                botw::abi::call<void>(0x024875c8u, val_7);
                botw::abi::call<void>(0x024873e8u, val_7, 0x0u);
                u32 val_12 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x02488680u, val_7, val_12);
            }
        }
    }
    botw::abi::call<void>(0x037946f0u, self, 0x100a5720u, 0x0u, 0x3u, 0x0u, -1.0f);
    botw::abi::call<void>(0x02344914u, self, params);
}
BOTW_EXPORT(0x023e01d4, &action_SiteBossSwordGuardBreak_enter__023e01d4);

void action_StalPartCatch_enter__023f6eb4(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u32>(self, 0x9c, 0x0u);
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x100a8bd4u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0xa18);
                detail::writeField<u32>(self, 0x6c, val_4);
                detail::writeField<u32>(detail::globalPtr(val_2), 0xa18, 0x1u);
            }
        }
    }
    botw::abi::call<void>(0x023f55f0u, self);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    u32 res_7 = botw::abi::call<u32>(0x037966a8u, val_6);
    if (!(res_7 == 0x0u)) {
        botw::abi::call<void>(0x0344e9e0u, res_7, 0x0u);
        botw::abi::call<void>(0x02b73a54u, res_7, 0.0f);
        botw::abi::call<void>(0x02b744a0u, res_7, 0.0f);
    }
    u32 val_9 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339bd70u, val_9);
    u32 gval_11 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_12 = detail::readField<u32>(self, 0x0);
    if (!(gval_11 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x100a8bb4u);
    }
    if (!(val_12 == 0x0u)) {
        u32 res_13 = detail::vcallAt<u32>(detail::globalPtr(val_12), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_13 == 0x0u)) {
            if (!(val_12 == 0x0u)) {
                u32 val_14 = detail::readField<u32>(detail::globalPtr(val_12), 0x550);
                if (!(val_14 == 0x0u)) {
                    botw::abi::call<void>(0x02b0b674u, val_14);
                }
                u32 val_16 = detail::readField<u32>(detail::globalPtr(val_12), 0x3a0);
                if (!(val_16 == 0x0u)) {
                    u32 res_17 =
                        botw::abi::call<u32>(0x034c3a18u, val_16, detail::addOffset(self, 0x4c));
                    if (static_cast<s32>(res_17) >= static_cast<s32>(0x0u)) {
                        detail::writeField<u32>(self, 0x80, res_17);
                        botw::abi::call<void>(0x034c1ca8u, val_16, res_17);
                        botw::abi::call<void>(0x023f56d4u, self, 0x1u, 0x1u, 0x0u);
                    } else {
                        u32 val_20 = detail::readField<u32>(self, 0x80);
                        botw::abi::call<void>(0x034c1ca8u, val_16, val_20);
                        botw::abi::call<void>(0x023f56d4u, self, 0x1u, 0x1u, 0x0u);
                    }
                }
                u8 flag_24 = detail::readField<u8>(detail::globalPtr(val_12), 0x708);
                detail::writeField<u8>(detail::globalPtr(val_12), 0x708,
                                       static_cast<u8>((static_cast<u32>(flag_24) & 0xfffffffeu)));
            }
        }
    }
    u32 val_25 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294f720u, val_25, 0x0u, detail::addOffset(self, 0x84));
    botw::abi::call<void>(0x023f58e8u, self, 0x0u);
    botw::abi::call<void>(0x023f5db4u, self, 1.0f);
    botw::abi::call<void>(0x023f5e60u, self, 0.0f);
    botw::abi::call<void>(0x023f6340u, self);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    u32 res_28 = botw::abi::call<u32>(0x023f6368u, self);
    if (res_28 == 0x0u) {
        detail::setFailed(self);
        return;
    } else {
        detail::vcallWithThis<void>(self, 0x48, 0x1c, detail::addOffset(self, 0x44));
        u32 val_29 = detail::readField<u32>(self, 0x44);
        botw::abi::call<void>(0x037946f0u, self, val_29, 0x0u, 0x0u, 0x0u, -1.0f);
        return;
    }
}
BOTW_EXPORT(0x023f6eb4, &action_StalPartCatch_enter__023f6eb4);

void action_StopJump_enter__02400dac(ksys::act::ai::ActionBase* self,
                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, self);
    detail::writeField<u32>(self, 0x2c, 0x0u);
}
BOTW_EXPORT(0x02400dac, &action_StopJump_enter__02400dac);

void action_StrangeBeacon_enter__02403104(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x024030c8u, self);
    if (res_1 == 0x0u) {
        detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
        u32 val_3 = detail::readField<u32>(self, 0x0);
        (void)detail::readField<u32>(self, 0x20);
        botw::abi::call<void>(0x0383e968u, val_3);
    } else {
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        botw::abi::call<void>(0x03138570u, res_1, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        u32 mval_9 = 0u;
        if (val_6 == 0x0u) {
            mval_9 = 0x0u;
        } else {
            u32 res_7 = botw::abi::call<u32>(0x030e0facu, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 mval_8 = 0u;
            if (res_7 == 0x0u) {
                mval_8 = 0x0u;
            } else {
                mval_8 = 0x1u;
            }
            mval_9 = mval_8;
        }
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        if ((mval_9 & 0xffu) == 0x0u) {
            detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
            u32 val_12 = detail::readField<u32>(self, 0x0);
            (void)detail::readField<u32>(self, 0x20);
            botw::abi::call<void>(0x0383e968u, val_12);
        } else {
            u32 res_14 = botw::abi::call<u32>(0x02e1cc84u, detail::addOffset(self, 0x10));
            if (!(((res_14 ^ 0x1u) & 0xffu) != 0x0u)) {
                detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
                u32 val_16 = detail::readField<u32>(self, 0x0);
                (void)detail::readField<u32>(self, 0x20);
                botw::abi::call<void>(0x0383e968u, val_16);
            }
        }
    }
}
BOTW_EXPORT(0x02403104, &action_StrangeBeacon_enter__02403104);

void action_Stun_enter__0240387c(ksys::act::ai::ActionBase* self,
                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x037946f0u, self, 0x100aacc0u, 0x1u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(self, 0x10);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, (val_3 ^ 0x80000000u));
    f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(self, 0x20, static_cast<f32>((dval_4 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x24, static_cast<f32>((dval_4 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x28, -1.0f);
    u32 res_5 = botw::abi::call<u32>(0x024036ccu, self);
    if (!(res_5 != 0x0u)) {
        u32 val_6 = detail::readField<u32>(self, 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x25c);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_7);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0x260);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_8);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_6), 0x264);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_9);
        u32 res_10 = botw::abi::call<u32>(0x037966a8u, val_6);
        if (!(res_10 == 0x0u)) {
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fmv_17 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                   static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))) >
                  static_cast<f64>(0.0f))) {
                fmv_17 = static_cast<f32>(
                    std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                 static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))));
            } else {
                f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x8,
                    static_cast<f32>(
                        fval_14 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_12),
                                                          static_cast<f64>(fval_12),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_11 * fval_11))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_12),
                                                          static_cast<f64>(fval_12),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_11 * fval_11))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                        static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(
                        fval_15 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_12),
                                                          static_cast<f64>(fval_12),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_11 * fval_11))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_12),
                                                          static_cast<f64>(fval_12),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_11 * fval_11))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                        static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_16 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_12),
                                                          static_cast<f64>(fval_12),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_11 * fval_11))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_12),
                                                          static_cast<f64>(fval_12),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_11 * fval_11))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                        static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                0.5f))));
                fmv_17 = static_cast<f32>(
                    static_cast<f32>(
                        std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                     static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))) *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f)));
            }
            detail::writeField<f32>(self, 0x2c, fmv_17);
            detail::writeField<f32>(self, 0x30, fmv_17);
            botw::abi::call<void>(0x02b63230u, res_10, detail::addOffset(stack_buf.ptr(), 0x8));
        }
        u32 val_18 = detail::readField<u32>(self, 0x0);
        f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_18), 0x268);
        detail::writeField<f32>(self, 0x38, fval_19);
        f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_18), 0x26c);
        detail::writeField<f32>(self, 0x3c, fval_20);
        f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_18), 0x270);
        detail::writeField<f32>(self, 0x40, fval_21);
        f32 fval_22 = detail::readField<f32>(detail::globalPtr(val_18), 0x268);
        detail::writeField<f32>(self, 0x44, fval_22);
        f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_18), 0x26c);
        detail::writeField<f32>(self, 0x48, fval_23);
        f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_18), 0x270);
        detail::writeField<f32>(self, 0x4c, fval_24);
    }
    u8 flag_25 = detail::readField<u8>(self, 0xb);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_25) | 0x4u)));
}
BOTW_EXPORT(0x0240387c, &action_Stun_enter__0240387c);

void action_SwimNoticeTurn_enter__02411e3c(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0245ca10u, self);
    detail::vcallWithThis<void>(self, 0x3c, 0x1c, detail::addOffset(self, 0x38));
    u32 val_1 = detail::readField<u32>(self, 0x38);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    if (!(val_3 == 0x0u)) {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
        if (!(val_4 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10263a00u);
            u32 res_5 = botw::abi::call<u32>(0x02953354u, val_3, 0x29u,
                                             detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u);
            if (!(res_5 == 0x0u)) {
                f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                botw::abi::call<void>(0x02411ae8u, self, val_3, fval_6);
            }
        }
    }
    u8 flag_7 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_7) & 0xfffffffbu)));
}
BOTW_EXPORT(0x02411e3c, &action_SwimNoticeTurn_enter__02411e3c);

void action_SwitchElectricOff_enter__024149b4(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339a0c4u, val_1);
    u8 flag_2 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_2) | 0x4u)));
    botw::abi::call<void>(0x037946f0u, self, 0x100ae0fcu, 0x1u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x18);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
    if (!(static_cast<u32>(flag_4) == 0x0u)) {
        botw::abi::call<void>(0x037946f0u, self, 0x100ae100u, 0x1u, 0x1u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x024149b4, &action_SwitchElectricOff_enter__024149b4);

void action_SwitchElectricOn_enter__02414ed0(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339a080u, val_1);
    botw::abi::call<void>(0x037946f0u, self, 0x100ae278u, 0x1u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(self, 0x20);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<u32>(flag_3) == 0x0u)) {
        botw::abi::call<void>(0x037946f0u, self, 0x100ae27cu, 0x1u, 0x1u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x02414ed0, &action_SwitchElectricOn_enter__02414ed0);

void action_SystemWarp_enter__0241afb0(ksys::act::ai::ActionBase* self,
                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x037985e0u, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_3 = detail::readField<u32>(self, 0x10);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x4);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_5);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_7);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0x3a0);
    if (val_8 == 0x0u) {
    } else {
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_6), 0x274);
        botw::abi::call<void>(0x034bfe18u, val_8, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u,
                              0x0u, fval_9);
    }
    detail::setFinished(self);
}
BOTW_EXPORT(0x0241afb0, &action_SystemWarp_enter__0241afb0);

void action_TackleMove_enter__0241bd3c(ksys::act::ai::ActionBase* self,
                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_3);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                 static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_6 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                    static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_4 * fval_4))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_7 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                    static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_4 * fval_4))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_8 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                    static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_4 * fval_4))))))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x38), val_1);
        detail::writeField<f32>(self, 0x30, 0.0f);
        detail::writeField<f32>(self, 0x2c, 0.0f);
        detail::writeField<f32>(self, 0x34, 1.0f);
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x0241bd3c, &action_TackleMove_enter__0241bd3c);

void action_TakeoffFromCeilLook_enter__0241d15c(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x28), val_1);
    botw::abi::call<void>(0x037946f0u, self, 0x100afb10u, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
    if (res_4 != 0x0u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0344a898u, res_4, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x200);
        detail::writeField<f32>(self, 0x4c, fval_6);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0x210);
        detail::writeField<f32>(self, 0x50, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_3), 0x220);
        f32 fval_9 = detail::readField<f32>(self, 0x4c);
        f32 fval_10 = detail::readField<f32>(self, 0x50);
        detail::writeField<f32>(self, 0x54, (-(fval_8)));
        detail::writeField<f32>(self, 0x4c, static_cast<f32>(fval_9 * -1.0f));
        detail::writeField<f32>(self, 0x50, static_cast<f32>(fval_10 * -1.0f));
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(self, 0x4c));
        f32 fval_11 = detail::readField<f32>(self, 0x50);
        f32 fval_12 = detail::readField<f32>(self, 0x4c);
        f32 fval_13 = detail::readField<f32>(self, 0x54);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                 static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_14 = detail::readField<f32>(self, 0x54);
            f32 fval_15 = detail::readField<f32>(self, 0x4c);
            f32 fval_16 = detail::readField<f32>(self, 0x50);
            detail::writeField<f32>(
                self, 0x54,
                static_cast<f32>(
                    fval_14 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                self, 0x4c,
                static_cast<f32>(
                    fval_15 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                self, 0x50,
                static_cast<f32>(
                    fval_16 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f))));
        }
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x0241d15c, &action_TakeoffFromCeilLook_enter__0241d15c);

void action_TeleportForceApperPosition_enter__0242258c(ksys::act::ai::ActionBase* self,
                                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x54);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x364);
        if (!(((val_5 >> 5u) & 0x1u) != 0x0u)) {
            detail::vcallWithThis<void>(self, 0x58, 0x1c, detail::addOffset(self, 0x54));
            (void)detail::readField<u32>(self, 0x54);
            botw::abi::call<void>(0x0383e968u, val_4);
        }
    }
    botw::abi::call<void>(0x024211fcu, self);
    u32 val_9 = detail::readField<u32>(self, 0x48);
    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_10 ^ 0x80000000u));
    f64 dval_11 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<u8>(self, 0x6c, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x60, static_cast<f32>((dval_11 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x64, static_cast<f32>((dval_11 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x68, -1.0f);
}
BOTW_EXPORT(0x0242258c, &action_TeleportForceApperPosition_enter__0242258c);

void action_TimeredNeckSpin_enter__0242ae90(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02309a88u, self);
    u32 val_1 = detail::readField<u32>(self, 0x3c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    u32 val_4 = detail::readField<u32>(self, 0x44);
    detail::writeField<f32>(self, 0x54, static_cast<f32>((dval_3 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x58, static_cast<f32>((dval_3 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x5c, -1.0f);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<f32>(self, 0x48, static_cast<f32>(fval_5 / 30.0f));
    detail::writeField<f32>(self, 0x4c, static_cast<f32>(fval_5 / 30.0f));
}
BOTW_EXPORT(0x0242ae90, &action_TimeredNeckSpin_enter__0242ae90);

void action_TurnAndChargeAndShoot_enter__02430df4(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020e0d38u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0xa8, 0x0u);
    f32 fres_3 = botw::abi::call<f32>(0x02b7f998u, detail::addOffset(self, 0x78), val_2);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    f32 fres_5 = botw::abi::call<f32>(0x03c6fcf0u, (val_4 + 0x268u), fres_3);
    detail::writeField<f32>(self, 0x9c, fres_5);
    detail::writeField<f32>(self, 0xa0, fres_5);
}
BOTW_EXPORT(0x02430df4, &action_TurnAndChargeAndShoot_enter__02430df4);

void action_TurnAndLookAtToObjectNow_enter__02431720(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallAt<void>(self, 0xc, 0x10c);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x14));
    f32 gfval_3 = detail::readGlobal<f32>(0x10549dd0u);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549dd4u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_3);
    u32 val_5 = detail::readField<u32>(self, 0x24);
    f32 gfval_6 = detail::readGlobal<f32>(0x10549dd8u);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_4);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_6);
    if (val_5 != 0x0u) {
        if (!(val_5 != 0x4u)) {
            u32 res_7 =
                detail::vcallAt<u32>(self, 0xc, 0x11c, detail::addOffset(stack_buf.ptr(), 0x14),
                                     detail::addOffset(stack_buf.ptr(), 0x8),
                                     detail::addOffset(self, 0x3c), detail::addOffset(self, 0x44));
            if (!(res_7 != 0x0u)) {
                detail::writeField<u8>(self, 0x84, static_cast<u8>(0x1u));
                detail::writeField<u32>(self, 0x28, 0x0u);
            }
        }
    } else {
        u32 res_8 =
            detail::vcallAt<u32>(self, 0xc, 0x114, detail::addOffset(stack_buf.ptr(), 0x14),
                                 detail::addOffset(stack_buf.ptr(), 0x8),
                                 detail::addOffset(self, 0x3c), detail::addOffset(self, 0x44));
        if (res_8 == 0x0u) {
            detail::writeField<u8>(self, 0x84, static_cast<u8>(0x1u));
            detail::writeField<u32>(self, 0x28, 0x0u);
        }
    }
    u32 res_9 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(stack_buf.ptr(), 0x14));
    u32 mval_17 = 0u;
    if (res_9 == 0x0u) {
        detail::vcallAt<void>(self, 0xc, 0x124, 0x0u, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 gval_11 = detail::readGlobal<u32>(0x104868f4u);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        if (!(gval_11 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x100b415cu);
        }
        mval_17 = val_12;
    } else {
        detail::vcallAt<void>(self, 0xc, 0x124, detail::addOffset(stack_buf.ptr(), 0x14),
                              0x10549dd0u);
        u32 gval_14 = detail::readGlobal<u32>(0x104868f4u);
        u32 val_15 = detail::readField<u32>(self, 0x0);
        if (!(gval_14 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x100b415cu);
        }
        mval_17 = val_15;
    }
    if (mval_17 == 0x0u) {
        detail::setFailed(self);
        detail::vcallAt<void>(self, 0xc, 0x144);
        botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
    } else {
        u32 res_20 = detail::vcallAt<u32>(detail::globalPtr(mval_17), 0xe8, 0xc, 0x104868f8u);
        if (res_20 == 0x0u) {
            detail::setFailed(self);
            detail::vcallAt<void>(self, 0xc, 0x144);
            botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
        } else {
            if (mval_17 == 0x0u) {
                detail::setFailed(self);
                detail::vcallAt<void>(self, 0xc, 0x144);
                botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
            } else {
                u32 val_23 = detail::readField<u32>(self, 0x28);
                if (val_23 != 0x0u) {
                    if (val_23 != 0x1u) {
                        detail::vcallAt<void>(self, 0xc, 0x144);
                        botw::abi::call<void>(0x0378da14u,
                                              detail::addOffset(stack_buf.ptr(), 0x14));
                    } else {
                        u8 flag_25 = detail::readField<u8>(self, 0x39);
                        botw::abi::call<void>(0x0202c208u, mval_17, static_cast<u32>(flag_25), 0x0u,
                                              0x10549dd0u, 0x0u, 0x10549dd0u);
                        detail::vcallAt<void>(self, 0xc, 0x144);
                        botw::abi::call<void>(0x0378da14u,
                                              detail::addOffset(stack_buf.ptr(), 0x14));
                    }
                } else {
                    u8 flag_28 = detail::readField<u8>(self, 0x39);
                    botw::abi::call<void>(0x0202c3e4u, mval_17, static_cast<u32>(flag_28));
                    detail::vcallAt<void>(self, 0xc, 0x144);
                    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
                }
            }
        }
    }
}
BOTW_EXPORT(0x02431720, &action_TurnAndLookAtToObjectNow_enter__02431720);

void action_TurnAndLookToObject_enter__0243579c(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallAt<void>(self, 0xc, 0x10c);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x14));
    f32 gfval_3 = detail::readGlobal<f32>(0x10549dd0u);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549dd4u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_3);
    u32 val_5 = detail::readField<u32>(self, 0x24);
    f32 gfval_6 = detail::readGlobal<f32>(0x10549dd8u);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_4);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_6);
    if (val_5 != 0x0u) {
        if (!(val_5 != 0x4u)) {
            u32 res_7 =
                detail::vcallAt<u32>(self, 0xc, 0x11c, detail::addOffset(stack_buf.ptr(), 0x14),
                                     detail::addOffset(stack_buf.ptr(), 0x8),
                                     detail::addOffset(self, 0x3c), detail::addOffset(self, 0x44));
            if (!(res_7 != 0x0u)) {
                detail::writeField<u8>(self, 0x84, static_cast<u8>(0x1u));
                detail::writeField<u32>(self, 0x28, 0x0u);
            }
        }
    } else {
        u32 res_8 =
            detail::vcallAt<u32>(self, 0xc, 0x114, detail::addOffset(stack_buf.ptr(), 0x14),
                                 detail::addOffset(stack_buf.ptr(), 0x8),
                                 detail::addOffset(self, 0x3c), detail::addOffset(self, 0x44));
        if (res_8 == 0x0u) {
            detail::writeField<u8>(self, 0x84, static_cast<u8>(0x1u));
            detail::writeField<u32>(self, 0x28, 0x0u);
        }
    }
    u32 res_9 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(stack_buf.ptr(), 0x14));
    u32 mval_17 = 0u;
    if (res_9 == 0x0u) {
        detail::vcallAt<void>(self, 0xc, 0x124, 0x0u, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 gval_11 = detail::readGlobal<u32>(0x104868f4u);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        if (!(gval_11 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x100b4794u);
        }
        mval_17 = val_12;
    } else {
        detail::vcallAt<void>(self, 0xc, 0x124, detail::addOffset(stack_buf.ptr(), 0x14),
                              0x10549dd0u);
        u32 gval_14 = detail::readGlobal<u32>(0x104868f4u);
        u32 val_15 = detail::readField<u32>(self, 0x0);
        if (!(gval_14 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x100b4794u);
        }
        mval_17 = val_15;
    }
    if (mval_17 == 0x0u) {
        detail::setFailed(self);
        detail::vcallAt<void>(self, 0xc, 0x144);
        botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
    } else {
        u32 res_20 = detail::vcallAt<u32>(detail::globalPtr(mval_17), 0xe8, 0xc, 0x104868f8u);
        if (res_20 == 0x0u) {
            detail::setFailed(self);
            detail::vcallAt<void>(self, 0xc, 0x144);
            botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
        } else {
            if (mval_17 == 0x0u) {
                detail::setFailed(self);
                detail::vcallAt<void>(self, 0xc, 0x144);
                botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
            } else {
                u32 val_23 = detail::readField<u32>(self, 0x28);
                if (val_23 != 0x0u) {
                    if (val_23 != 0x1u) {
                        detail::vcallAt<void>(self, 0xc, 0x144);
                        botw::abi::call<void>(0x0378da14u,
                                              detail::addOffset(stack_buf.ptr(), 0x14));
                    } else {
                        u8 flag_25 = detail::readField<u8>(self, 0x39);
                        botw::abi::call<void>(0x0202c208u, mval_17, static_cast<u32>(flag_25), 0x0u,
                                              0x10549dd0u, 0x0u, 0x10549dd0u);
                        detail::vcallAt<void>(self, 0xc, 0x144);
                        botw::abi::call<void>(0x0378da14u,
                                              detail::addOffset(stack_buf.ptr(), 0x14));
                    }
                } else {
                    u8 flag_28 = detail::readField<u8>(self, 0x39);
                    botw::abi::call<void>(0x0202c3e4u, mval_17, static_cast<u32>(flag_28));
                    detail::vcallAt<void>(self, 0xc, 0x144);
                    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
                }
            }
        }
    }
}
BOTW_EXPORT(0x0243579c, &action_TurnAndLookToObject_enter__0243579c);

void action_TurnAndLookToObjNotAnimDriven_enter__02436b2c(ksys::act::ai::ActionBase* self,
                                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallAt<void>(self, 0xc, 0x10c);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x20));
    u32 val_3 = detail::readField<u32>(self, 0x24);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549dd0u);
    f32 gfval_5 = detail::readGlobal<f32>(0x10549dd8u);
    f32 gfval_6 = detail::readGlobal<f32>(0x10549dd4u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, gfval_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, gfval_4);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, gfval_6);
    if (val_3 != 0x0u) {
        if (val_3 != 0x4u) {
            detail::writeField<u8>(self, 0x95, static_cast<u8>(0x0u));
            u32 res_7 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(stack_buf.ptr(), 0x20));
            if (res_7 == 0x0u) {
                detail::vcallAt<void>(self, 0xc, 0x124, 0x0u,
                                      detail::addOffset(stack_buf.ptr(), 0x14));
                u32 val_9 = detail::readField<u32>(self, 0x28);
                if (val_9 < 0x1u) {
                    u32 val_10 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x02b757f0u, val_10);
                    detail::vcallAt<void>(self, 0xc, 0x144);
                    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x20));
                } else {
                    if (val_9 == 0x1u) {
                        u32 val_13 = detail::readField<u32>(self, 0x0);
                        u32 res_14 = botw::abi::call<u32>(0x02b75794u, val_13);
                        if (res_14 == 0x0u) {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            botw::abi::call<void>(0x03188ae0u, res_14);
                            botw::abi::call<void>(0x03188c88u, res_14);
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    } else {
                        if (val_9 == 0x2u) {
                            u32 val_19 = detail::readField<u32>(self, 0x0);
                            u32 res_20 = botw::abi::call<u32>(0x02b75794u, val_19);
                            if (!(res_20 == 0x0u)) {
                                u32 val_21 = detail::readField<u32>(self, 0x0);
                                f32 fval_22 =
                                    detail::readField<f32>(detail::globalPtr(val_21), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_22);
                                f32 fval_23 =
                                    detail::readField<f32>(detail::globalPtr(val_21), 0x214);
                                f32 fval_24 = detail::readField<f32>(self, 0x34);
                                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_23);
                                f32 fval_25 =
                                    detail::readField<f32>(detail::globalPtr(val_21), 0x224);
                                f32 fval_26 = detail::readField<f32>(self, 0x2c);
                                f32 fval_27 = detail::readField<f32>(self, 0x30);
                                f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                        static_cast<f32>(fval_25 + fval_24));
                                detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                        static_cast<f32>(fval_28 + fval_26));
                                detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                        static_cast<f32>(fval_29 + fval_27));
                                botw::abi::call<void>(0x03188bd0u, res_20,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                            }
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    }
                }
            } else {
                detail::vcallAt<void>(self, 0xc, 0x124, detail::addOffset(stack_buf.ptr(), 0x20),
                                      0x10549dd0u);
                u32 val_34 = detail::readField<u32>(self, 0x28);
                if (val_34 < 0x1u) {
                    u32 val_35 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x02b757f0u, val_35);
                    detail::vcallAt<void>(self, 0xc, 0x144);
                    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x20));
                } else {
                    if (val_34 == 0x1u) {
                        u32 val_38 = detail::readField<u32>(self, 0x0);
                        u32 res_39 = botw::abi::call<u32>(0x02b75794u, val_38);
                        if (res_39 == 0x0u) {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            botw::abi::call<void>(0x03188ae0u, res_39);
                            botw::abi::call<void>(0x03188c88u, res_39);
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    } else {
                        if (val_34 == 0x2u) {
                            u32 val_44 = detail::readField<u32>(self, 0x0);
                            u32 res_45 = botw::abi::call<u32>(0x02b75794u, val_44);
                            if (!(res_45 == 0x0u)) {
                                u32 val_46 = detail::readField<u32>(self, 0x0);
                                f32 fval_47 =
                                    detail::readField<f32>(detail::globalPtr(val_46), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_47);
                                f32 fval_48 =
                                    detail::readField<f32>(detail::globalPtr(val_46), 0x214);
                                f32 fval_49 = detail::readField<f32>(self, 0x34);
                                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_48);
                                f32 fval_50 =
                                    detail::readField<f32>(detail::globalPtr(val_46), 0x224);
                                f32 fval_51 = detail::readField<f32>(self, 0x2c);
                                f32 fval_52 = detail::readField<f32>(self, 0x30);
                                f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                        static_cast<f32>(fval_50 + fval_49));
                                detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                        static_cast<f32>(fval_53 + fval_51));
                                detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                        static_cast<f32>(fval_54 + fval_52));
                                botw::abi::call<void>(0x03188bd0u, res_45,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                            }
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    }
                }
            }
        } else {
            u32 res_58 =
                detail::vcallAt<u32>(self, 0xc, 0x11c, detail::addOffset(stack_buf.ptr(), 0x20),
                                     detail::addOffset(stack_buf.ptr(), 0x14),
                                     detail::addOffset(self, 0x3c), detail::addOffset(self, 0x44));
            if (res_58 != 0x0u) {
                detail::writeField<u8>(self, 0x95, static_cast<u8>(0x0u));
                u32 res_59 =
                    botw::abi::call<u32>(0x0378da88u, detail::addOffset(stack_buf.ptr(), 0x20));
                if (res_59 == 0x0u) {
                    detail::vcallAt<void>(self, 0xc, 0x124, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x14));
                    u32 val_61 = detail::readField<u32>(self, 0x28);
                    if (val_61 < 0x1u) {
                        u32 val_62 = detail::readField<u32>(self, 0x0);
                        botw::abi::call<void>(0x02b757f0u, val_62);
                        detail::vcallAt<void>(self, 0xc, 0x144);
                        botw::abi::call<void>(0x0378da14u,
                                              detail::addOffset(stack_buf.ptr(), 0x20));
                    } else {
                        if (val_61 == 0x1u) {
                            u32 val_65 = detail::readField<u32>(self, 0x0);
                            u32 res_66 = botw::abi::call<u32>(0x02b75794u, val_65);
                            if (res_66 == 0x0u) {
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            } else {
                                botw::abi::call<void>(0x03188ae0u, res_66);
                                botw::abi::call<void>(0x03188c88u, res_66);
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            }
                        } else {
                            if (val_61 == 0x2u) {
                                u32 val_71 = detail::readField<u32>(self, 0x0);
                                u32 res_72 = botw::abi::call<u32>(0x02b75794u, val_71);
                                if (!(res_72 == 0x0u)) {
                                    u32 val_73 = detail::readField<u32>(self, 0x0);
                                    f32 fval_74 =
                                        detail::readField<f32>(detail::globalPtr(val_73), 0x204);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_74);
                                    f32 fval_75 =
                                        detail::readField<f32>(detail::globalPtr(val_73), 0x214);
                                    f32 fval_76 = detail::readField<f32>(self, 0x34);
                                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_75);
                                    f32 fval_77 =
                                        detail::readField<f32>(detail::globalPtr(val_73), 0x224);
                                    f32 fval_78 = detail::readField<f32>(self, 0x2c);
                                    f32 fval_79 = detail::readField<f32>(self, 0x30);
                                    f32 fval_80 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                    f32 fval_81 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                            static_cast<f32>(fval_77 + fval_76));
                                    detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                            static_cast<f32>(fval_80 + fval_78));
                                    detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                            static_cast<f32>(fval_81 + fval_79));
                                    botw::abi::call<void>(0x03188bd0u, res_72,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                                }
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            } else {
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            }
                        }
                    }
                } else {
                    detail::vcallAt<void>(self, 0xc, 0x124,
                                          detail::addOffset(stack_buf.ptr(), 0x20), 0x10549dd0u);
                    u32 val_86 = detail::readField<u32>(self, 0x28);
                    if (val_86 < 0x1u) {
                        u32 val_87 = detail::readField<u32>(self, 0x0);
                        botw::abi::call<void>(0x02b757f0u, val_87);
                        detail::vcallAt<void>(self, 0xc, 0x144);
                        botw::abi::call<void>(0x0378da14u,
                                              detail::addOffset(stack_buf.ptr(), 0x20));
                    } else {
                        if (val_86 == 0x1u) {
                            u32 val_90 = detail::readField<u32>(self, 0x0);
                            u32 res_91 = botw::abi::call<u32>(0x02b75794u, val_90);
                            if (res_91 == 0x0u) {
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            } else {
                                botw::abi::call<void>(0x03188ae0u, res_91);
                                botw::abi::call<void>(0x03188c88u, res_91);
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            }
                        } else {
                            if (val_86 == 0x2u) {
                                u32 val_96 = detail::readField<u32>(self, 0x0);
                                u32 res_97 = botw::abi::call<u32>(0x02b75794u, val_96);
                                if (!(res_97 == 0x0u)) {
                                    u32 val_98 = detail::readField<u32>(self, 0x0);
                                    f32 fval_99 =
                                        detail::readField<f32>(detail::globalPtr(val_98), 0x204);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_99);
                                    f32 fval_100 =
                                        detail::readField<f32>(detail::globalPtr(val_98), 0x214);
                                    f32 fval_101 = detail::readField<f32>(self, 0x34);
                                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_100);
                                    f32 fval_102 =
                                        detail::readField<f32>(detail::globalPtr(val_98), 0x224);
                                    f32 fval_103 = detail::readField<f32>(self, 0x2c);
                                    f32 fval_104 = detail::readField<f32>(self, 0x30);
                                    f32 fval_105 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                    f32 fval_106 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                            static_cast<f32>(fval_102 + fval_101));
                                    detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                            static_cast<f32>(fval_105 + fval_103));
                                    detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                            static_cast<f32>(fval_106 + fval_104));
                                    botw::abi::call<void>(0x03188bd0u, res_97,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                                }
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            } else {
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            }
                        }
                    }
                }
            } else {
                detail::writeField<u32>(self, 0x28, 0x0u);
                detail::writeField<u8>(self, 0x95, static_cast<u8>(0x1u));
                u32 res_110 =
                    botw::abi::call<u32>(0x0378da88u, detail::addOffset(stack_buf.ptr(), 0x20));
                if (res_110 == 0x0u) {
                    detail::vcallAt<void>(self, 0xc, 0x124, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x14));
                    u32 val_112 = detail::readField<u32>(self, 0x28);
                    if (val_112 < 0x1u) {
                        u32 val_113 = detail::readField<u32>(self, 0x0);
                        botw::abi::call<void>(0x02b757f0u, val_113);
                        detail::vcallAt<void>(self, 0xc, 0x144);
                        botw::abi::call<void>(0x0378da14u,
                                              detail::addOffset(stack_buf.ptr(), 0x20));
                    } else {
                        if (val_112 == 0x1u) {
                            u32 val_116 = detail::readField<u32>(self, 0x0);
                            u32 res_117 = botw::abi::call<u32>(0x02b75794u, val_116);
                            if (res_117 == 0x0u) {
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            } else {
                                botw::abi::call<void>(0x03188ae0u, res_117);
                                botw::abi::call<void>(0x03188c88u, res_117);
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            }
                        } else {
                            if (val_112 == 0x2u) {
                                u32 val_122 = detail::readField<u32>(self, 0x0);
                                u32 res_123 = botw::abi::call<u32>(0x02b75794u, val_122);
                                if (!(res_123 == 0x0u)) {
                                    u32 val_124 = detail::readField<u32>(self, 0x0);
                                    f32 fval_125 =
                                        detail::readField<f32>(detail::globalPtr(val_124), 0x204);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_125);
                                    f32 fval_126 =
                                        detail::readField<f32>(detail::globalPtr(val_124), 0x214);
                                    f32 fval_127 = detail::readField<f32>(self, 0x34);
                                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_126);
                                    f32 fval_128 =
                                        detail::readField<f32>(detail::globalPtr(val_124), 0x224);
                                    f32 fval_129 = detail::readField<f32>(self, 0x2c);
                                    f32 fval_130 = detail::readField<f32>(self, 0x30);
                                    f32 fval_131 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                    f32 fval_132 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                            static_cast<f32>(fval_128 + fval_127));
                                    detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                            static_cast<f32>(fval_131 + fval_129));
                                    detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                            static_cast<f32>(fval_132 + fval_130));
                                    botw::abi::call<void>(0x03188bd0u, res_123,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                                }
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            } else {
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            }
                        }
                    }
                } else {
                    detail::vcallAt<void>(self, 0xc, 0x124,
                                          detail::addOffset(stack_buf.ptr(), 0x20), 0x10549dd0u);
                    u32 val_137 = detail::readField<u32>(self, 0x28);
                    if (val_137 < 0x1u) {
                        u32 val_138 = detail::readField<u32>(self, 0x0);
                        botw::abi::call<void>(0x02b757f0u, val_138);
                        detail::vcallAt<void>(self, 0xc, 0x144);
                        botw::abi::call<void>(0x0378da14u,
                                              detail::addOffset(stack_buf.ptr(), 0x20));
                    } else {
                        if (val_137 == 0x1u) {
                            u32 val_141 = detail::readField<u32>(self, 0x0);
                            u32 res_142 = botw::abi::call<u32>(0x02b75794u, val_141);
                            if (res_142 == 0x0u) {
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            } else {
                                botw::abi::call<void>(0x03188ae0u, res_142);
                                botw::abi::call<void>(0x03188c88u, res_142);
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            }
                        } else {
                            if (val_137 == 0x2u) {
                                u32 val_147 = detail::readField<u32>(self, 0x0);
                                u32 res_148 = botw::abi::call<u32>(0x02b75794u, val_147);
                                if (!(res_148 == 0x0u)) {
                                    u32 val_149 = detail::readField<u32>(self, 0x0);
                                    f32 fval_150 =
                                        detail::readField<f32>(detail::globalPtr(val_149), 0x204);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_150);
                                    f32 fval_151 =
                                        detail::readField<f32>(detail::globalPtr(val_149), 0x214);
                                    f32 fval_152 = detail::readField<f32>(self, 0x34);
                                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_151);
                                    f32 fval_153 =
                                        detail::readField<f32>(detail::globalPtr(val_149), 0x224);
                                    f32 fval_154 = detail::readField<f32>(self, 0x2c);
                                    f32 fval_155 = detail::readField<f32>(self, 0x30);
                                    f32 fval_156 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                    f32 fval_157 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                    detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                            static_cast<f32>(fval_153 + fval_152));
                                    detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                            static_cast<f32>(fval_156 + fval_154));
                                    detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                            static_cast<f32>(fval_157 + fval_155));
                                    botw::abi::call<void>(0x03188bd0u, res_148,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                                }
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            } else {
                                detail::vcallAt<void>(self, 0xc, 0x144);
                                botw::abi::call<void>(0x0378da14u,
                                                      detail::addOffset(stack_buf.ptr(), 0x20));
                            }
                        }
                    }
                }
            }
        }
    } else {
        u32 res_161 =
            detail::vcallAt<u32>(self, 0xc, 0x114, detail::addOffset(stack_buf.ptr(), 0x20),
                                 detail::addOffset(stack_buf.ptr(), 0x14),
                                 detail::addOffset(self, 0x3c), detail::addOffset(self, 0x44));
        if (res_161 == 0x0u) {
            detail::writeField<u32>(self, 0x28, 0x0u);
            detail::writeField<u8>(self, 0x95, static_cast<u8>(0x1u));
            u32 res_162 =
                botw::abi::call<u32>(0x0378da88u, detail::addOffset(stack_buf.ptr(), 0x20));
            if (res_162 == 0x0u) {
                detail::vcallAt<void>(self, 0xc, 0x124, 0x0u,
                                      detail::addOffset(stack_buf.ptr(), 0x14));
                u32 val_164 = detail::readField<u32>(self, 0x28);
                if (val_164 < 0x1u) {
                    u32 val_165 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x02b757f0u, val_165);
                    detail::vcallAt<void>(self, 0xc, 0x144);
                    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x20));
                } else {
                    if (val_164 == 0x1u) {
                        u32 val_168 = detail::readField<u32>(self, 0x0);
                        u32 res_169 = botw::abi::call<u32>(0x02b75794u, val_168);
                        if (res_169 == 0x0u) {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            botw::abi::call<void>(0x03188ae0u, res_169);
                            botw::abi::call<void>(0x03188c88u, res_169);
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    } else {
                        if (val_164 == 0x2u) {
                            u32 val_174 = detail::readField<u32>(self, 0x0);
                            u32 res_175 = botw::abi::call<u32>(0x02b75794u, val_174);
                            if (!(res_175 == 0x0u)) {
                                u32 val_176 = detail::readField<u32>(self, 0x0);
                                f32 fval_177 =
                                    detail::readField<f32>(detail::globalPtr(val_176), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_177);
                                f32 fval_178 =
                                    detail::readField<f32>(detail::globalPtr(val_176), 0x214);
                                f32 fval_179 = detail::readField<f32>(self, 0x34);
                                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_178);
                                f32 fval_180 =
                                    detail::readField<f32>(detail::globalPtr(val_176), 0x224);
                                f32 fval_181 = detail::readField<f32>(self, 0x2c);
                                f32 fval_182 = detail::readField<f32>(self, 0x30);
                                f32 fval_183 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                f32 fval_184 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                        static_cast<f32>(fval_180 + fval_179));
                                detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                        static_cast<f32>(fval_183 + fval_181));
                                detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                        static_cast<f32>(fval_184 + fval_182));
                                botw::abi::call<void>(0x03188bd0u, res_175,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                            }
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    }
                }
            } else {
                detail::vcallAt<void>(self, 0xc, 0x124, detail::addOffset(stack_buf.ptr(), 0x20),
                                      0x10549dd0u);
                u32 val_189 = detail::readField<u32>(self, 0x28);
                if (val_189 < 0x1u) {
                    u32 val_190 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x02b757f0u, val_190);
                    detail::vcallAt<void>(self, 0xc, 0x144);
                    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x20));
                } else {
                    if (val_189 == 0x1u) {
                        u32 val_193 = detail::readField<u32>(self, 0x0);
                        u32 res_194 = botw::abi::call<u32>(0x02b75794u, val_193);
                        if (res_194 == 0x0u) {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            botw::abi::call<void>(0x03188ae0u, res_194);
                            botw::abi::call<void>(0x03188c88u, res_194);
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    } else {
                        if (val_189 == 0x2u) {
                            u32 val_199 = detail::readField<u32>(self, 0x0);
                            u32 res_200 = botw::abi::call<u32>(0x02b75794u, val_199);
                            if (!(res_200 == 0x0u)) {
                                u32 val_201 = detail::readField<u32>(self, 0x0);
                                f32 fval_202 =
                                    detail::readField<f32>(detail::globalPtr(val_201), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_202);
                                f32 fval_203 =
                                    detail::readField<f32>(detail::globalPtr(val_201), 0x214);
                                f32 fval_204 = detail::readField<f32>(self, 0x34);
                                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_203);
                                f32 fval_205 =
                                    detail::readField<f32>(detail::globalPtr(val_201), 0x224);
                                f32 fval_206 = detail::readField<f32>(self, 0x2c);
                                f32 fval_207 = detail::readField<f32>(self, 0x30);
                                f32 fval_208 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                f32 fval_209 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                        static_cast<f32>(fval_205 + fval_204));
                                detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                        static_cast<f32>(fval_208 + fval_206));
                                detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                        static_cast<f32>(fval_209 + fval_207));
                                botw::abi::call<void>(0x03188bd0u, res_200,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                            }
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    }
                }
            }
        } else {
            detail::writeField<u8>(self, 0x95, static_cast<u8>(0x0u));
            u32 res_213 =
                botw::abi::call<u32>(0x0378da88u, detail::addOffset(stack_buf.ptr(), 0x20));
            if (res_213 == 0x0u) {
                detail::vcallAt<void>(self, 0xc, 0x124, 0x0u,
                                      detail::addOffset(stack_buf.ptr(), 0x14));
                u32 val_215 = detail::readField<u32>(self, 0x28);
                if (val_215 < 0x1u) {
                    u32 val_216 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x02b757f0u, val_216);
                    detail::vcallAt<void>(self, 0xc, 0x144);
                    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x20));
                } else {
                    if (val_215 == 0x1u) {
                        u32 val_219 = detail::readField<u32>(self, 0x0);
                        u32 res_220 = botw::abi::call<u32>(0x02b75794u, val_219);
                        if (res_220 == 0x0u) {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            botw::abi::call<void>(0x03188ae0u, res_220);
                            botw::abi::call<void>(0x03188c88u, res_220);
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    } else {
                        if (val_215 == 0x2u) {
                            u32 val_225 = detail::readField<u32>(self, 0x0);
                            u32 res_226 = botw::abi::call<u32>(0x02b75794u, val_225);
                            if (!(res_226 == 0x0u)) {
                                u32 val_227 = detail::readField<u32>(self, 0x0);
                                f32 fval_228 =
                                    detail::readField<f32>(detail::globalPtr(val_227), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_228);
                                f32 fval_229 =
                                    detail::readField<f32>(detail::globalPtr(val_227), 0x214);
                                f32 fval_230 = detail::readField<f32>(self, 0x34);
                                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_229);
                                f32 fval_231 =
                                    detail::readField<f32>(detail::globalPtr(val_227), 0x224);
                                f32 fval_232 = detail::readField<f32>(self, 0x2c);
                                f32 fval_233 = detail::readField<f32>(self, 0x30);
                                f32 fval_234 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                f32 fval_235 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                        static_cast<f32>(fval_231 + fval_230));
                                detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                        static_cast<f32>(fval_234 + fval_232));
                                detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                        static_cast<f32>(fval_235 + fval_233));
                                botw::abi::call<void>(0x03188bd0u, res_226,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                            }
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    }
                }
            } else {
                detail::vcallAt<void>(self, 0xc, 0x124, detail::addOffset(stack_buf.ptr(), 0x20),
                                      0x10549dd0u);
                u32 val_240 = detail::readField<u32>(self, 0x28);
                if (val_240 < 0x1u) {
                    u32 val_241 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x02b757f0u, val_241);
                    detail::vcallAt<void>(self, 0xc, 0x144);
                    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x20));
                } else {
                    if (val_240 == 0x1u) {
                        u32 val_244 = detail::readField<u32>(self, 0x0);
                        u32 res_245 = botw::abi::call<u32>(0x02b75794u, val_244);
                        if (res_245 == 0x0u) {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            botw::abi::call<void>(0x03188ae0u, res_245);
                            botw::abi::call<void>(0x03188c88u, res_245);
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    } else {
                        if (val_240 == 0x2u) {
                            u32 val_250 = detail::readField<u32>(self, 0x0);
                            u32 res_251 = botw::abi::call<u32>(0x02b75794u, val_250);
                            if (!(res_251 == 0x0u)) {
                                u32 val_252 = detail::readField<u32>(self, 0x0);
                                f32 fval_253 =
                                    detail::readField<f32>(detail::globalPtr(val_252), 0x204);
                                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_253);
                                f32 fval_254 =
                                    detail::readField<f32>(detail::globalPtr(val_252), 0x214);
                                f32 fval_255 = detail::readField<f32>(self, 0x34);
                                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_254);
                                f32 fval_256 =
                                    detail::readField<f32>(detail::globalPtr(val_252), 0x224);
                                f32 fval_257 = detail::readField<f32>(self, 0x2c);
                                f32 fval_258 = detail::readField<f32>(self, 0x30);
                                f32 fval_259 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                f32 fval_260 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                        static_cast<f32>(fval_256 + fval_255));
                                detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                        static_cast<f32>(fval_259 + fval_257));
                                detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                        static_cast<f32>(fval_260 + fval_258));
                                botw::abi::call<void>(0x03188bd0u, res_251,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                            }
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        } else {
                            detail::vcallAt<void>(self, 0xc, 0x144);
                            botw::abi::call<void>(0x0378da14u,
                                                  detail::addOffset(stack_buf.ptr(), 0x20));
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02436b2c, &action_TurnAndLookToObjNotAnimDriven_enter__02436b2c);

void action_WaitForFrame_enter__02448ed0(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    u32 val_4 = detail::readField<u32>(self, 0x10);
    detail::writeField<f32>(self, 0x18, static_cast<f32>((dval_3 - 4503601774854144.0)));
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    if (!(val_5 != 0x1u)) {
        detail::writeField<u32>(self, 0x1c, 0xff062ffu);
    }
}
BOTW_EXPORT(0x02448ed0, &action_WaitForFrame_enter__02448ed0);

} // namespace uking::action
