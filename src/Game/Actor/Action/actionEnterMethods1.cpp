// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_ChangeFreeMovingForDemo_enter__0206f758(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (val_2 == 0x0u) {
        u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_1);
        if (res_3 == 0x0u) {
            detail::setFinished(self);
        } else {
            u32 val_4 = detail::readField<u32>(self, 0x10);
            u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
            if (static_cast<u32>(flag_5) == 0x0u) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                botw::abi::call<void>(0x0344a898u, res_3, detail::addOffset(stack_buf.ptr(), 0xc));
                botw::abi::call<void>(0x0344a37cu, res_3, 1.0f);
                detail::setFinished(self);
            } else {
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
                botw::abi::call<void>(0x0344a898u, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
                botw::abi::call<void>(0x0344a37cu, res_3, 0.0f);
                detail::setFinished(self);
            }
        }
    } else {
        u32 val_8 = detail::readField<u32>(self, 0x10);
        u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
        if (static_cast<u32>(flag_9) == 0x0u) {
            botw::abi::call<void>(0x0348cfa4u, val_2, 1.0f);
            detail::setFinished(self);
        } else {
            botw::abi::call<void>(0x0348cfa4u, val_2, 0.0f);
            detail::setFinished(self);
        }
    }
}
BOTW_EXPORT(0x0206f758, &action_ChangeFreeMovingForDemo_enter__0206f758);

void action_DgnObj_DLC_CogWheel_ASPlay_enter__020761e0(ksys::act::ai::ActionBase* self,
                                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(self, 0x10, static_cast<u8>(0x1u));
}
BOTW_EXPORT(0x020761e0, &action_DgnObj_DLC_CogWheel_ASPlay_enter__020761e0);

void action_DgnObj_DLC_CogWheel_Reject_enter__0207651c(ksys::act::ai::ActionBase* self,
                                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    if (!(val_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
        if (!(val_2 == 0x0u)) {
            botw::abi::call<void>(0x03489294u, val_2, 0x2u);
            botw::abi::call<void>(0x03489868u, val_2, 0x10549dd0u, 1.1920929e-07f);
            botw::abi::call<void>(0x03489708u, val_2, 0x10549dd0u, 1.1920929e-07f);
        }
    }
    botw::abi::call<void>(0x037946f0u, self, 0x1000cda8u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0207651c, &action_DgnObj_DLC_CogWheel_Reject_enter__0207651c);

void action_FollowIgniteToBonePos_enter__0207b204(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x020ebafcu, self);
    detail::writeField<u8>(self, 0x74, static_cast<u8>(0x0u));
    detail::vcallWithThis<void>(self, 0x78, 0x44, detail::addOffset(self, 0x70), params);
}
BOTW_EXPORT(0x0207b204, &action_FollowIgniteToBonePos_enter__0207b204);

void action_ForkAITreeVariableMove_enter__0207d0f0(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    u32 val_3 = detail::readField<u32>(self, 0x3c);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_6);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_9);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x0, fval_8);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, fval_10);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, fval_11);
    botw::abi::call<void>(0x0207c1a0u, self);
    u32 val_13 = detail::readField<u32>(self, 0x20);
    u8 flag_14 = detail::readField<u8>(detail::globalPtr(val_13), 0x0);
    if (!(static_cast<u32>(flag_14) == 0x0u)) {
        u8 flag_15 = detail::readField<u8>(self, 0xb);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_15) | 0x4u)));
    }
    u32 res_16 = botw::abi::call<u32>(0x037966a8u, val_1);
    u32 val_17 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (res_16 == 0x0u) {
        if (!(val_17 == 0x0u)) {
            detail::writeField<u32>(self, 0x68, 0x2u);
        }
    } else {
        detail::writeField<u32>(self, 0x68, 0x1u);
    }
    u32 val_18 = detail::readField<u32>(self, 0x3c);
    u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x0);
    detail::writeField<u32>(self, 0x44, val_19);
    u32 val_20 = detail::readField<u32>(detail::globalPtr(val_18), 0x4);
    detail::writeField<u32>(self, 0x48, val_20);
    u32 val_21 = detail::readField<u32>(detail::globalPtr(val_18), 0x8);
    u32 val_22 = detail::readField<u32>(self, 0x34);
    detail::writeField<u32>(self, 0x4c, val_21);
    detail::writeField<u8>(detail::globalPtr(val_22), 0x0, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x6d, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x6c, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x0207d0f0, &action_ForkAITreeVariableMove_enter__0207d0f0);

void action_IncreaseNumHeroSeal_enter__0208068c(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 gval_2 = detail::readGlobal<u32>(0x1049bf04u);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(self, 0x14);
    u32 gval_5 = detail::readGlobal<u32>(0x1049bf08u);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    u32 mval_7 = 0u;
    if (val_3 >= gval_2) {
        mval_7 = gval_5;
    } else {
        mval_7 = (gval_5 + ((val_3 << 3u) & 0xfffffff8u));
    }
    u32 res_8 = botw::abi::call<u32>(0x0307cd30u, mval_7, val_6);
    u32 val_9 = detail::readField<u32>(self, 0x10);
    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
    if (res_8 == 0x0u) {
        u32 gval_11 = detail::readGlobal<u32>(0x1049bf04u);
        u32 gval_12 = detail::readGlobal<u32>(0x1049bf08u);
        u32 mval_13 = 0u;
        if (val_10 >= gval_11) {
            mval_13 = gval_12;
        } else {
            mval_13 = (gval_12 + ((val_10 << 3u) & 0xfffffff8u));
        }
        botw::abi::call<void>(0x0307cda0u, mval_13);
        detail::setFailed(self);
        return;
    } else {
        botw::abi::call<void>(0x030751f0u, val_10);
        u32 val_16 = detail::readField<u32>(self, 0x10);
        u32 gval_17 = detail::readGlobal<u32>(0x1049bf04u);
        u32 val_18 = detail::readField<u32>(detail::globalPtr(val_16), 0x0);
        u32 gval_19 = detail::readGlobal<u32>(0x1049bf08u);
        u32 val_20 = detail::readField<u32>(self, 0x14);
        u32 mval_22 = 0u;
        if (val_18 >= gval_17) {
            mval_22 = gval_19;
        } else {
            mval_22 = (gval_19 + ((val_18 << 3u) & 0xfffffff8u));
        }
        botw::abi::call<void>(0x0307cd5cu, mval_22,
                              detail::readField<u32>(detail::globalPtr(val_20), 0x0));
        return;
    }
}
BOTW_EXPORT(0x0208068c, &action_IncreaseNumHeroSeal_enter__0208068c);

void action_MotorcycleWaitForEvent_enter__02086820(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(self, 0x10, static_cast<u8>(0x0u));
    u32 gval_1 = detail::readGlobal<u32>(0x10486d90u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (gval_1 != 0x0u) {
    } else {
        detail::writeField<u32>(detail::globalPtr(0x10486d90u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486d94u), 0x0, 0x1000fe98u);
    }
    u32 mval_7 = 0u;
    if (val_2 == 0x0u) {
        mval_7 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10486d94u);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = val_2;
        } else {
            mval_5 = 0x0u;
        }
        mval_7 = mval_5;
    }
    if (!(mval_7 == 0x0u)) {
        u32 val_8 = detail::readField<u32>(detail::globalPtr(mval_7), 0xb7c);
        if (!((val_8 & 0x100000u) != 0x0u)) {
            botw::abi::call<void>(0x0209bc3cu, mval_7);
            detail::writeField<u8>(self, 0x10, static_cast<u8>(0x1u));
        }
    }
}
BOTW_EXPORT(0x02086820, &action_MotorcycleWaitForEvent_enter__02086820);

void action_NotStopXLinkWithDemoVisibleOff_enter__02087d14(ksys::act::ai::ActionBase* self,
                                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_2 | 0x20u));
    u32 res_3 = botw::abi::call<u32>(0x03798e3cu, val_1);
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x03489708u, res_3, 0x10549dd0u, 1.1920929e-07f);
        botw::abi::call<void>(0x03489868u, res_3, 0x10549dd0u, 1.1920929e-07f);
    }
    u32 val_5 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0379c1b4u, val_5, 0x2bu, 0x1u);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x394);
    if (!(val_8 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10010624u);
        botw::abi::call<void>(0x0370ea1cu, val_8, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x02087d14, &action_NotStopXLinkWithDemoVisibleOff_enter__02087d14);

void action_PriestBossBeamMove_enter__0208a3bc(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x25c);
    detail::writeField<f32>(self, 0x38, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x260);
    detail::writeField<f32>(self, 0x3c, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x264);
    detail::writeField<f32>(self, 0x40, fval_4);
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
        f32 fval_5 = detail::readField<f32>(self, 0x38);
        f32 fval_6 = detail::readField<f32>(self, 0x3c);
        f32 fval_7 = detail::readField<f32>(self, 0x40);
        detail::writeField<f32>(
            self, 0x38,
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
            self, 0x3c,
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
            self, 0x40,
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
    detail::writeField<u8>(self, 0x98, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x9a, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x9c, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x99, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x84, static_cast<f32>(fmv_8 * 30.0f));
    detail::writeField<u8>(self, 0x9b, static_cast<u8>(0x0u));
    detail::writeField<u32>(self, 0x88, 0x0u);
    botw::abi::call<void>(0x0208a2c4u, self);
    botw::abi::call<void>(0x03c6fe5cu, (val_1 + 0x1f8u), detail::addOffset(self, 0x44));
    u32 val_11 = detail::readField<u32>(self, 0x8c);
    botw::abi::call<void>(0x03486cd4u, val_11, detail::addOffset(self, 0x44), 0x1u);
    u32 val_13 = detail::readField<u32>(self, 0x90);
    botw::abi::call<void>(0x03486cd4u, val_13, detail::addOffset(self, 0x44), 0x1u);
    u32 val_15 = detail::readField<u32>(self, 0x94);
    botw::abi::call<void>(0x03486cd4u, val_15, detail::addOffset(self, 0x44), 0x1u);
    f32 fval_16 = detail::readField<f32>(self, 0x40);
    f32 fval_17 = detail::readField<f32>(self, 0x84);
    f32 fval_18 = detail::readField<f32>(self, 0x38);
    f32 fval_19 = detail::readField<f32>(self, 0x3c);
    u32 val_20 = detail::readField<u32>(self, 0x8c);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_18 * fval_17));
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fval_19 * fval_17));
    u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_16 * fval_17));
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_21);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_23);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_22);
    botw::abi::call<void>(0x03489708u, val_20, detail::addOffset(stack_buf.ptr(), 0x34),
                          1.1920929e-07f);
    u32 val_24 = detail::readField<u32>(self, 0x8c);
    botw::abi::call<void>(0x0348cfa4u, val_24, 0.0f);
    u32 val_25 = detail::readField<u32>(self, 0x90);
    botw::abi::call<void>(0x03489708u, val_25, detail::addOffset(stack_buf.ptr(), 0x34),
                          1.1920929e-07f);
    u32 val_26 = detail::readField<u32>(self, 0x94);
    botw::abi::call<void>(0x03489708u, val_26, detail::addOffset(stack_buf.ptr(), 0x34),
                          1.1920929e-07f);
    u32 res_28 = botw::abi::call<u32>(0x02c199c0u, val_1);
    if (!(res_28 == 0x0u)) {
        u32 val_29 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
        u32 val_30 = detail::readField<u32>(detail::globalPtr(val_29), 0x78);
        u32 val_31 = detail::readField<u32>(detail::globalPtr(val_30), 0x240);
        u32 val_32 = detail::readField<u32>(detail::globalPtr(val_30), 0x244);
        u32 mval_33 = 0u;
        if (val_31 <= 0x8u) {
            mval_33 = val_32;
        } else {
            mval_33 = (val_32 + 0x20u);
        }
        u32 val_34 = detail::readField<u32>(detail::globalPtr(mval_33), 0x0);
        u32 val_35 = detail::readField<u32>(detail::globalPtr(val_30), 0x240);
        u32 val_36 = detail::readField<u32>(detail::globalPtr(val_30), 0x244);
        u32 mval_37 = 0u;
        if (val_35 <= 0x8u) {
            mval_37 = val_36;
        } else {
            mval_37 = (val_36 + 0x20u);
        }
        u32 val_38 = detail::readField<u32>(detail::globalPtr(mval_37), 0x0);
        u32 val_39 = detail::readField<u32>(self, 0x20);
        u32 val_40 = detail::readField<u32>(detail::globalPtr(val_38), 0x6c);
        u32 val_41 = detail::readField<u32>(self, 0x14);
        u32 val_42 = detail::readField<u32>(detail::globalPtr(val_39), 0x0);
        u32 val_43 = detail::readField<u32>(detail::globalPtr(val_41), 0x0);
        u32 val_44 = detail::readField<u32>(detail::globalPtr((val_34 + 0x4cu)), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        u32 val_45 = detail::readField<u32>(self, 0x10);
        u32 val_46 = detail::readField<u32>(detail::globalPtr(val_45), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_46);
        u32 val_47 = detail::readField<u32>(self, 0x24);
        u32 val_48 = detail::readField<u32>(detail::globalPtr(val_47), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_48);
        botw::abi::call<void>(0x02c14f90u, res_28, 0x1000u, 0x2u, val_42, val_44, val_40, val_43,
                              0xffffffffu, 0.0f);
    }
    u32 val_50 = detail::readField<u32>(self, 0x8c);
    u32 val_51 = detail::readField<u32>(detail::globalPtr(val_50), 0x64);
    if (!(val_51 == 0x0u)) {
        u32 val_52 = detail::readField<u32>(detail::globalPtr(val_50), 0x64);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3u);
        u32 res_53 = botw::abi::call<u32>(0x0332ec0cu, detail::addOffset(stack_buf.ptr(), 0x14));
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x3u);
        u32 res_54 = botw::abi::call<u32>(0x0332ebe4u, detail::addOffset(stack_buf.ptr(), 0x18));
        u32 mval_55 = 0u;
        if (res_54 >= 0x2u) {
            mval_55 = (val_52 + 0xcu);
        } else {
            mval_55 = ((val_52 + 0xcu) + ((res_54 << 2u) & 0xfffffffcu));
        }
        u32 val_56 = detail::readField<u32>(detail::globalPtr(mval_55), 0x0);
        detail::writeField<u32>(detail::globalPtr(mval_55), 0x0, (val_56 | res_53));
        u32 mval_57 = 0u;
        if (res_54 >= 0x2u) {
            mval_57 = (val_52 + 0x14u);
        } else {
            mval_57 = ((val_52 + 0x14u) + ((res_54 << 2u) & 0xfffffffcu));
        }
        u32 val_58 = detail::readField<u32>(detail::globalPtr(mval_57), 0x0);
        detail::writeField<u32>(detail::globalPtr(mval_57), 0x0, (val_58 & ~res_53));
        u32 val_59 = detail::readField<u32>(self, 0x8c);
        u32 val_60 = detail::readField<u32>(detail::globalPtr(val_59), 0x64);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x4u);
        u32 res_61 = botw::abi::call<u32>(0x0332ec0cu, detail::addOffset(stack_buf.ptr(), 0x1c));
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x4u);
        u32 res_62 = botw::abi::call<u32>(0x0332ebe4u, detail::addOffset(stack_buf.ptr(), 0x20));
        u32 mval_63 = 0u;
        if (res_62 >= 0x2u) {
            mval_63 = (val_60 + 0xcu);
        } else {
            mval_63 = ((val_60 + 0xcu) + ((res_62 << 2u) & 0xfffffffcu));
        }
        u32 val_64 = detail::readField<u32>(detail::globalPtr(mval_63), 0x0);
        detail::writeField<u32>(detail::globalPtr(mval_63), 0x0, (val_64 | res_61));
        u32 mval_65 = 0u;
        if (res_62 >= 0x2u) {
            mval_65 = (val_60 + 0x14u);
        } else {
            mval_65 = ((val_60 + 0x14u) + ((res_62 << 2u) & 0xfffffffcu));
        }
        u32 val_66 = detail::readField<u32>(detail::globalPtr(mval_65), 0x0);
        detail::writeField<u32>(detail::globalPtr(mval_65), 0x0, (val_66 & ~res_61));
    }
    u32 val_67 = detail::readField<u32>(self, 0x90);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x23u);
    botw::abi::call<void>(0x034878b0u, val_67, detail::addOffset(stack_buf.ptr(), 0x24));
    u8 flag_68 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_68) & 0xfffffffbu)));
}
BOTW_EXPORT(0x0208a3bc, &action_PriestBossBeamMove_enter__0208a3bc);

void action_PriestBossSideMove_enter__020903f0(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x022f89fcu, self);
    u32 val_2 = detail::readField<u32>(self, 0x90);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 mval_7 = 0u;
    if (val_3 != 0x1u) {
        mval_7 = val_3;
    } else {
        u32 gval_4 = detail::readGlobal<u32>(0x1046c948u);
        u32 res_5 = botw::abi::call<u32>(0x030c499cu, gval_4);
        u32 mval_6 = 0u;
        if ((res_5 >> 31u) == 0x0u) {
            mval_6 = 0x2u;
        } else {
            mval_6 = 0x0u;
        }
        mval_7 = mval_6;
    }
    u32 val_8 = detail::readField<u32>(self, 0x98);
    detail::writeField<u32>(self, 0xa0, mval_7);
    u8 gflag_9 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_10 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
    if (!(static_cast<u32>(flag_10) == static_cast<u32>(gflag_9))) {
        u32 val_11 = detail::readField<u32>(self, 0xa0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, ((val_11 - 0x1u) ^ 0x80000000u));
        (void)detail::readField<f64>(stack_buf.ptr(), 0x8);
        u32 val_13 = detail::readField<u32>(self, 0x0);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x394);
        botw::abi::call<void>(0x03713060u, val_14, 0x9u,
                              static_cast<f32>(static_cast<s32>((val_11 - 0x1u))) * 90.0f);
        detail::vcallWithThis<void>(self, 0x9c, 0x1c, detail::addOffset(self, 0x98));
        u32 val_15 = detail::readField<u32>(self, 0x94);
        u32 val_16 = detail::readField<u32>(self, 0x98);
        u8 flag_17 = detail::readField<u8>(detail::globalPtr(val_15), 0x0);
        botw::abi::call<void>(0x037946f0u, self, val_16, static_cast<u32>(flag_17), 0x0u, 0x0u,
                              -1.0f);
    }
}
BOTW_EXPORT(0x020903f0, &action_PriestBossSideMove_enter__020903f0);

void action_WaterSurfaceModelOnly_enter__02093b20(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (!(val_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10012858u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        botw::abi::call<void>(0x0370dcf8u, val_2, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u,
                              0x0u, 0x1u, -1.0f, -1.0f);
        u32 val_3 = detail::readField<u32>(self, 0x10);
        (void)detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3715de4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
        botw::abi::call<void>(0x0370e720u, val_2, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x10),
                              detail::readField<f32>(detail::globalPtr(val_3), 0x0));
    }
}
BOTW_EXPORT(0x02093b20, &action_WaterSurfaceModelOnly_enter__02093b20);

void action_AnimalEatAction_enter__020c2b5c(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x424);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    if (res_2 == 0x0u) {
        detail::setFailed(self);
        return;
    } else {
        if (val_4 != 0x0u) {
            detail::writeField<u32>(detail::globalPtr(res_2), 0xb8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_2), 0xbc, 0x0u);
            u32 val_5 = detail::readField<u32>(self, 0x0);
            u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x394);
            botw::abi::call<void>(0x03713060u, val_6, 0x1u, 0.0f, 0x0u);
            u32 val_7 = detail::readField<u32>(self, 0x0);
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x394);
            botw::abi::call<void>(0x03713060u, val_8, 0x2u, 0.0f, 0x0u);
            botw::abi::call<void>(0x032fe034u, (res_2 + 0x8u), 0x1054d6c8u, 0x0u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
            u32 val_10 = detail::readField<u32>(self, 0x10);
            detail::writeField<u8>(self, 0x18, static_cast<u8>(0x1u));
            f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
            (void)detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(self, 0x20, fval_11);
            detail::writeField<f32>(self, 0x1c, fval_11);
            return;
        } else {
            detail::setFailed(self);
            return;
        }
    }
}
BOTW_EXPORT(0x020c2b5c, &action_AnimalEatAction_enter__020c2b5c);

void action_AnmDrivenHoverBase_enter__020cf5f4(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    u8 gflag_4 = detail::readGlobal<u8>(0x10263a00u);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_4))) {
        detail::vcallWithThis<void>(self, 0x1c, 0x1c, detail::addOffset(self, 0x18));
        u32 val_5 = detail::readField<u32>(self, 0x18);
        botw::abi::call<void>(0x037946f0u, self, val_5, 0x1u, 0x0u, 0x0u, -1.0f);
    }
    u32 val_7 = detail::readField<u32>(self, 0x0);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x394);
    if (val_8 == 0x0u) {
        detail::setFailed(self);
        return;
    } else {
        u32 res_9 = botw::abi::call<u32>(0x037966a8u, val_7);
        if (res_9 != 0x0u) {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
            botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x24), res_9,
                                  detail::addOffset(stack_buf.ptr(), 0x8));
            return;
        } else {
            detail::setFailed(self);
            return;
        }
    }
}
BOTW_EXPORT(0x020cf5f4, &action_AnmDrivenHoverBase_enter__020cf5f4);

void action_AnmToRagdollDie_enter__020d2b18(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u8>(self, 0x39, static_cast<u8>(0x1u));
    detail::writeField<u8>(self, 0x38, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x2c, 1.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    u32 gval_1 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (gval_1 != 0x0u) {
    } else {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x10019dc8u);
    }
    if (val_2 == 0x0u) {
        detail::setFailed(self);
        return;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u, 0x1u);
        if (res_4 == 0x0u) {
            detail::setFailed(self);
            return;
        } else {
            if (val_2 == 0x0u) {
                detail::setFailed(self);
                return;
            } else {
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_2), 0x550);
                if (val_5 != 0x0u) {
                    u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_2), 0x708);
                    detail::writeField<u8>(
                        detail::globalPtr(val_2), 0x708,
                        static_cast<u8>((static_cast<u32>(flag_6) & 0xfffffffeu)));
                    u32 res_7 = botw::abi::call<u32>(0x02b0bd8cu, val_5);
                    if (res_7 == 0x0u) {
                        u32 res_8 = botw::abi::call<u32>(0x03798de0u, val_2);
                        if (!(res_8 == 0x0u)) {
                            botw::abi::call<void>(0x02b0bc7cu, val_5);
                        }
                        detail::vcallWithThis<void>(self, 0x18, 0x1c,
                                                    detail::addOffset(self, 0x14));
                        u32 val_9 = detail::readField<u32>(self, 0x14);
                        botw::abi::call<void>(0x037946f0u, self, val_9, 0x0u, 0x0u, 0x0u, -1.0f);
                    } else {
                        u32 res_10 = botw::abi::call<u32>(0x03798d08u, val_2);
                        botw::abi::call<void>(0x0380f834u, res_10, 0xffffffffu,
                                              detail::readField<f32>(self, 0x30));
                        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_2), 0x3a0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10019de4u);
                        u32 res_14 = botw::abi::call<u32>(0x034c3a18u, val_13,
                                                          detail::addOffset(stack_buf.ptr(), 0xc));
                        botw::abi::call<void>(0x034c1ca8u, val_13, res_14);
                        botw::abi::call<void>(0x034c3d30u, val_13, res_14,
                                              detail::addOffset(self, 0x1c), 0.0f);
                        detail::writeField<f32>(self, 0x2c, -1.0f);
                        u8 flag_15 = detail::readField<u8>(detail::globalPtr(val_13), 0x9a);
                        botw::abi::call<void>(0x034c3c64u, val_13,
                                              static_cast<u32>(static_cast<s32>(
                                                  static_cast<s8>(static_cast<u32>(flag_15)))),
                                              -1.0f);
                        u32 val_17 = detail::readField<u32>(self, 0x0);
                        u32 res_18 = botw::abi::call<u32>(0x037966a8u, val_17);
                        if (!(res_18 == 0x0u)) {
                            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
                            botw::abi::call<void>(0x0344a898u, res_18,
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                            botw::abi::call<void>(0x0344bac4u, res_18);
                            botw::abi::call<void>(0x0344e6a0u, res_18,
                                                  detail::addOffset(stack_buf.ptr(), 0x14));
                            botw::abi::call<void>(0x0344b07cu, res_18,
                                                  detail::addOffset(stack_buf.ptr(), 0x14));
                        }
                        detail::writeField<u8>(self, 0x38, static_cast<u8>(0x1u));
                        detail::vcallWithThis<void>(self, 0x18, 0x1c,
                                                    detail::addOffset(self, 0x14));
                        u32 val_22 = detail::readField<u32>(self, 0x14);
                        botw::abi::call<void>(0x037946f0u, self, val_22, 0x0u, 0x0u, 0x0u, -1.0f);
                    }
                    return;
                } else {
                    detail::setFailed(self);
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x020d2b18, &action_AnmToRagdollDie_enter__020d2b18);

void action_AnmUpDownMove_enter__020d3858(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        u8 flag_3 = detail::readField<u8>(self, 0xb);
        detail::writeField<u8>(self, 0xb,
                               static_cast<u8>((static_cast<u32>(flag_3) & 0xfffffffbu)));
        detail::vcallWithThis<void>(self, 0x20, 0x1c, detail::addOffset(self, 0x1c));
        u32 val_4 = detail::readField<u32>(self, 0x1c);
        botw::abi::call<void>(0x037946f0u, self, val_4, 0x0u, 0x0u, 0x0u, -1.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x30), res_2,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x020d3858, &action_AnmUpDownMove_enter__020d3858);

void action_AppearGameOver_enter__020d5700(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<u8>(self, 0x18, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x14, static_cast<f32>((dval_3 - 4503601774854144.0)));
}
BOTW_EXPORT(0x020d5700, &action_AppearGameOver_enter__020d5700);

void action_ApplyHorizontalImpulse_enter__020dac10(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x034898ecu, val_2, detail::addOffset(stack_buf.ptr(), 0x2c));
        botw::abi::call<void>(0x03489294u, val_2, 0x0u);
        u32 val_4 = detail::readField<u32>(self, 0x10);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x4);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_5 * 30.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_6 * 30.0f));
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x8);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_7 * 30.0f));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_9);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_10);
        botw::abi::call<void>(0x03489708u, val_2, detail::addOffset(stack_buf.ptr(), 0x20),
                              1.1920929e-07f);
        u32 val_11 = detail::readField<u32>(self, 0x14);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_11), 0x4);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_12 * 30.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_13 * 30.0f));
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_11), 0x8);
        u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_15);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_14 * 30.0f));
        u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_16);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_17);
        botw::abi::call<void>(0x03489868u, val_2, detail::addOffset(stack_buf.ptr(), 0x20),
                              1.1920929e-07f);
    }
    u8 flag_18 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0x2c, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_18) | 0x4u)));
}
BOTW_EXPORT(0x020dac10, &action_ApplyHorizontalImpulse_enter__020dac10);

void action_ArrowShootMove_enter__020e3f5c(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    u32 gval_2 = detail::readGlobal<u32>(0x104864c8u);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104864c8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864ccu), 0x0, 0x1001cb80u);
    }
    u32 mval_6 = 0u;
    if (val_3 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x104864ccu);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = val_3;
        } else {
            mval_5 = 0x0u;
        }
        mval_6 = mval_5;
    }
    u32 mval_9 = 0u;
    if (mval_6 == 0x0u) {
        mval_9 = 0x0u;
    } else {
        u16 hval_7 = detail::readField<u16>(detail::globalPtr(mval_6), 0x90c);
        u32 mval_8 = 0u;
        if (((static_cast<u32>(hval_7) >> 1u) & 0x1u) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            mval_8 = 0x1u;
        }
        mval_9 = mval_8;
    }
    detail::writeField<u8>(self, 0xf0, static_cast<u8>(mval_9));
    botw::abi::call<void>(0x020e3d54u, self);
    u32 val_10 = detail::readField<u32>(self, 0x10);
    detail::writeField<u8>(self, 0xe8, static_cast<u8>(0xffffffffu));
    u8 flag_11 = detail::readField<u8>(detail::globalPtr(val_10), 0x0);
    detail::writeField<u8>(self, 0xf2, static_cast<u8>(static_cast<u32>(flag_11)));
}
BOTW_EXPORT(0x020e3f5c, &action_ArrowShootMove_enter__020e3f5c);

void action_ArrowShootMoveForLargeObject_enter__020e846c(ksys::act::ai::ActionBase* self,
                                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020e3f5cu, self);
    detail::writeField<u8>(self, 0x104, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x020e846c, &action_ArrowShootMoveForLargeObject_enter__020e846c);

void action_ArrowSkyShootMove_enter__020e92e0(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020e3f5cu, self);
    detail::writeField<u8>(self, 0x104, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x020e92e0, &action_ArrowSkyShootMove_enter__020e92e0);

void action_ASPlaySimpleAnmDriven_enter__020ed188(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 gval_2 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x1001da40u);
    }
    u32 mval_9 = 0u;
    if (val_1 == 0x0u) {
        mval_9 = 0x0u;
    } else {
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0xc, 0x104867b8u);
        u32 mval_8 = 0u;
        if (res_5 == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 mval_7 = 0u;
            if (val_1 == 0x0u) {
                mval_7 = 0x0u;
            } else {
                u16 hval_6 = detail::readField<u16>(detail::globalPtr(val_1), 0xa0a);
                mval_7 = ((static_cast<u32>(hval_6) >> 10u) & 0x1u);
            }
            mval_8 = mval_7;
        }
        mval_9 = mval_8;
    }
    detail::vcallWithThis<void>(self, 0x20, 0x1c, detail::addOffset(self, 0x1c));
    u32 val_10 = detail::readField<u32>(self, 0x1c);
    u32 val_11 = detail::readField<u32>(self, 0x10);
    if (mval_9 == 0x0u) {
        u8 flag_12 = detail::readField<u8>(detail::globalPtr(val_11), 0x0);
        botw::abi::call<void>(0x037946f0u, self, val_10, static_cast<u32>(flag_12), 0x0u, 0x0u,
                              -1.0f);
        if (!(val_4 == 0x0u)) {
            if (!(val_3 == 0x0u)) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1001da54u);
                botw::abi::call<void>(0x0370e85cu, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
            }
        }
    } else {
        u8 flag_14 = detail::readField<u8>(detail::globalPtr(val_11), 0x0);
        botw::abi::call<void>(0x037946f0u, self, val_10, static_cast<u32>(flag_14), 0x0u, 0x0u,
                              0.0f);
        if (!(val_4 == 0x0u)) {
            if (!(val_3 == 0x0u)) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1001da54u);
                botw::abi::call<void>(0x0370e85cu, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
            }
        }
    }
    u32 val_16 = detail::readField<u32>(self, 0x14);
    u8 flag_17 = detail::readField<u8>(detail::globalPtr(val_16), 0x0);
    if (!(static_cast<u32>(flag_17) == 0x0u)) {
        u8 flag_18 = detail::readField<u8>(self, 0xb);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_18) | 0x4u)));
    }
}
BOTW_EXPORT(0x020ed188, &action_ASPlaySimpleAnmDriven_enter__020ed188);

void action_AtOnWaitNoHitRope_enter__020f2688(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 res_5 = botw::abi::call<u32>(0x037a7ef0u, val_1,
                                     detail::readField<u32>(detail::globalPtr(res_2), 0x0));
    if (!(res_5 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x26u);
        botw::abi::call<void>(0x034a9eacu, res_5, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    botw::abi::call<void>(0x020f2038u, self);
}
BOTW_EXPORT(0x020f2688, &action_AtOnWaitNoHitRope_enter__020f2688);

void action_Attack_enter__020f2a04(ksys::act::ai::ActionBase* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0240216cu, self, params);
    detail::vcallAt<void>(self, 0xc, 0x10c);
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x104);
    if (res_1 == 0x0u) {
    } else {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x11c);
        detail::writeField<u32>(detail::globalPtr(res_1), 0x2c, res_2);
    }
    u8 flag_4 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_4) & 0xfffffffbu)));
}
BOTW_EXPORT(0x020f2a04, &action_Attack_enter__020f2a04);

void action_BackWalkBase_enter__020ff8c8(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x1c);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_4 ^ 0x80000000u));
        f64 dval_5 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(self, 0x64, static_cast<f32>((dval_5 - 4503601774854144.0)));
        detail::writeField<f32>(self, 0x68, static_cast<f32>((dval_5 - 4503601774854144.0)));
        detail::writeField<f32>(self, 0x6c, -1.0f);
        detail::writeField<f32>(self, 0x70, 20.0f);
        detail::writeField<f32>(self, 0x74, 20.0f);
        detail::writeField<f32>(self, 0x78, -1.0f);
        botw::abi::call<void>(0x02b816e8u, detail::addOffset(self, 0x40), val_6);
        u32 val_8 = detail::readField<u32>(self, 0x0);
        f32 fres_9 = botw::abi::call<f32>(0x03c6fcf0u, (val_8 + 0x268u));
        u8 flag_10 = detail::readField<u8>(self, 0xb);
        detail::writeField<f32>(self, 0x34, fres_9);
        detail::writeField<f32>(self, 0x38, fres_9);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_10) | 0x4u)));
    }
}
BOTW_EXPORT(0x020ff8c8, &action_BackWalkBase_enter__020ff8c8);

void action_Balloon_enter__02101300(ksys::act::ai::ActionBase* self,
                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02101b50u, self);
    u32 res_2 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(self, 0xa8));
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0xa4);
        if (!(val_3 == 0x0u)) {
            u32 val_4 = detail::readField<u32>(self, 0x0);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x4fc);
            u32 mval_27 = 0u;
            u32 mval_28 = 0u;
            u32 mval_29 = 0u;
            if (val_5 == 0x0u) {
                mval_27 = val_3;
                mval_28 = 0x0u;
                mval_29 = 0x0u;
            } else {
                u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x28);
                u32 mval_24 = 0u;
                u32 mval_25 = 0u;
                u32 mval_26 = 0u;
                if (val_6 == 0x0u) {
                    mval_24 = val_3;
                    mval_25 = 0x0u;
                    mval_26 = 0x0u;
                } else {
                    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x8);
                    u32 mval_21 = 0u;
                    u32 mval_22 = 0u;
                    u32 mval_23 = 0u;
                    if (static_cast<s32>(val_7) <= static_cast<s32>(0x0u)) {
                        mval_21 = val_3;
                        mval_22 = 0x0u;
                        mval_23 = 0x0u;
                    } else {
                        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0xc);
                        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
                        u32 res_10 = botw::abi::call<u32>(0x0313c2dcu, val_9, 0x0u);
                        u32 mval_19 = 0u;
                        u32 mval_20 = 0u;
                        if (res_10 == 0x0u) {
                            u32 val_11 = detail::readField<u32>(self, 0xa4);
                            mval_19 = val_11;
                            mval_20 = 0x0u;
                        } else {
                            u32 res_12 = botw::abi::call<u32>(0x037966a8u, res_10);
                            u32 mval_17 = 0u;
                            u32 mval_18 = 0u;
                            if (res_12 == 0x0u) {
                                u32 val_13 =
                                    detail::readField<u32>(detail::globalPtr(res_10), 0xf4);
                                u32 val_14 = detail::readField<u32>(self, 0xa4);
                                mval_17 = val_14;
                                mval_18 = val_13;
                            } else {
                                u32 res_15 = botw::abi::call<u32>(0x0344c5c4u, res_12);
                                u32 val_16 = detail::readField<u32>(self, 0xa4);
                                mval_17 = val_16;
                                mval_18 = res_15;
                            }
                            mval_19 = mval_17;
                            mval_20 = mval_18;
                        }
                        mval_21 = mval_19;
                        mval_22 = res_10;
                        mval_23 = mval_20;
                    }
                    mval_24 = mval_21;
                    mval_25 = mval_22;
                    mval_26 = mval_23;
                }
                mval_27 = mval_24;
                mval_28 = mval_25;
                mval_29 = mval_26;
            }
            u32 val_30 = detail::readField<u32>(self, 0xa0);
            botw::abi::call<void>(0x021030b8u, self, mval_28, mval_29, val_30, mval_27);
            u32 val_32 = detail::readField<u32>(self, 0xa4);
            botw::abi::call<void>(0x0378a540u, val_32, 0x0u);
            detail::writeField<u32>(self, 0xa4, 0x0u);
            botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xa8));
        }
    }
}
BOTW_EXPORT(0x02101300, &action_Balloon_enter__02101300);

void action_BalloonRopeBase_enter__02103bcc(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02101b50u, self);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0210340cu, self, 0.1f);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    botw::abi::call<void>(0x021019f4u, self, fval_2);
    u32 res_4 = botw::abi::call<u32>(0x0378af4cu, val_1);
    u32 gval_5 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_5 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x100216c8u);
    }
    u32 mval_8 = 0u;
    if (res_4 == 0x0u) {
        mval_8 = 0x0u;
    } else {
        u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(res_4), 0xe8, 0xc, 0x10485cdcu);
        u32 mval_7 = 0u;
        if (res_6 != 0x0u) {
            mval_7 = res_4;
        } else {
            mval_7 = 0x0u;
        }
        mval_8 = mval_7;
    }
    u32 mval_12 = 0u;
    if (mval_8 == 0x0u) {
        mval_12 = 0x0u;
    } else {
        detail::vcallWithThis<void>(self, 0xa4, 0x1c, detail::addOffset(self, 0xa0));
        u32 val_10 = detail::readField<u32>(self, 0xa0);
        u32 res_11 = botw::abi::call<u32>(0x037a7f44u, mval_8, 0x10021714u, val_10);
        mval_12 = res_11;
    }
    u32 val_13 = detail::readField<u32>(self, 0xac);
    u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
    if (val_14 == 0x0u) {
        detail::writeField<f32>(self, 0xb4, 0.0f);
        detail::writeField<f32>(self, 0xb0, 0.0f);
        detail::writeField<f32>(self, 0xb8, 0.0f);
        botw::abi::call<void>(0x0378b19cu, val_1, 0x0u);
    } else {
        u32 res_15 = botw::abi::call<u32>(0x0378c87cu, val_14);
        u32 gval_16 = detail::readGlobal<u32>(0x10486b10u);
        if (!(gval_16 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486b10u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486b0cu), 0x0, 0x100216f8u);
        }
        if (res_15 == 0x0u) {
            detail::writeField<f32>(self, 0xb4, 0.0f);
            detail::writeField<f32>(self, 0xb0, 0.0f);
            detail::writeField<f32>(self, 0xb8, 0.0f);
            botw::abi::call<void>(0x0378b19cu, val_1, 0x0u);
        } else {
            u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(res_15), 0xe8, 0xc, 0x10486b0cu);
            if (res_17 == 0x0u) {
                detail::writeField<f32>(self, 0xb4, 0.0f);
                detail::writeField<f32>(self, 0xb0, 0.0f);
                detail::writeField<f32>(self, 0xb8, 0.0f);
                botw::abi::call<void>(0x0378b19cu, val_1, 0x0u);
            } else {
                if (res_15 == 0x0u) {
                    detail::writeField<f32>(self, 0xb4, 0.0f);
                    detail::writeField<f32>(self, 0xb0, 0.0f);
                    detail::writeField<f32>(self, 0xb8, 0.0f);
                    botw::abi::call<void>(0x0378b19cu, val_1, 0x0u);
                } else {
                    u32 val_18 = detail::readField<u32>(self, 0xa8);
                    botw::abi::call<void>(0x021030b8u, self, mval_8, mval_12, val_18, res_15);
                    detail::writeField<u8>(detail::globalPtr(res_15), 0x62e, static_cast<u8>(0x0u));
                    botw::abi::call<void>(0x0378c980u, val_14);
                    u32 val_20 = detail::readField<u32>(self, 0x94);
                    f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_20), 0x0);
                    detail::writeField<f32>(self, 0xb8, -1.0f);
                    detail::writeField<f32>(self, 0xb0, fval_21);
                    detail::writeField<f32>(self, 0xb4, fval_21);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02103bcc, &action_BalloonRopeBase_enter__02103bcc);

void action_BattleCloseExplosivesAvoidRun_enter__02109430(ksys::act::ai::ActionBase* self,
                                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021081b8u, self);
    botw::abi::call<void>(0x037946f0u, self, 0x1002283cu, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02109430, &action_BattleCloseExplosivesAvoidRun_enter__02109430);

void action_BeamTailDelete_enter__021133c4(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 gval_1 = detail::readGlobal<u32>(0x10486470u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486470u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486474u), 0x0, 0x100249f8u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10486474u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                botw::abi::call<void>(0x02002f24u, val_2);
            }
        }
    }
}
BOTW_EXPORT(0x021133c4, &action_BeamTailDelete_enter__021133c4);

void action_BeeAttack_enter__02113ce4(ksys::act::ai::ActionBase* self,
                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021da62cu, self);
    botw::abi::call<void>(0x021db32cu, self, detail::addOffset(stack_buf.ptr(), 0x20));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_6);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_7);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_5);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_8);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_10 - fval_12));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_11 - fval_13));
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_9 - fval_8));
    f32 fmv_19 = 0.0f;
    f32 fmv_20 = 0.0f;
    f32 fmv_21 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                       static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_19 = static_cast<f32>(fval_10 - fval_12);
        fmv_20 = static_cast<f32>(fval_11 - fval_13);
        fmv_21 = static_cast<f32>(fval_9 - fval_8);
    } else {
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_16 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_14 * fval_14))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_14 * fval_14))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                            static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))))))))) *
                        0.5f))));
        fmv_19 = static_cast<f32>(
            fval_17 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                       static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_14 * fval_14))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                 static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                             static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                 static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))))))))) *
                    0.5f)));
        fmv_20 = static_cast<f32>(
            fval_18 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                       static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_14 * fval_14))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                 static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                             static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                 static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))))))))) *
                    0.5f)));
        fmv_21 = static_cast<f32>(
            fval_16 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                       static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_14 * fval_14))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                 static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                             static_cast<f64>(static_cast<f32>(fval_9 - fval_8)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                 static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))))))))) *
                    0.5f)));
    }
    u32 val_22 = detail::readField<u32>(self, 0x8c);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_22), 0x0);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(
        self, 0x90,
        static_cast<f32>(std::fma(static_cast<f64>(fmv_19), static_cast<f64>(fval_24),
                                  static_cast<f64>(fval_25))));
    detail::writeField<f32>(
        self, 0x94,
        static_cast<f32>(std::fma(static_cast<f64>(fmv_20), static_cast<f64>(fval_24),
                                  static_cast<f64>(fval_26))));
    detail::writeField<f32>(
        self, 0x98,
        static_cast<f32>(std::fma(static_cast<f64>(fval_24), static_cast<f64>(fmv_21),
                                  static_cast<f64>(fval_23))));
}
BOTW_EXPORT(0x02113ce4, &action_BeeAttack_enter__02113ce4);

void action_BlownOff_enter__0211bd20(ksys::act::ai::ActionBase* self,
                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0236b44cu, self);
    detail::writeField<u8>(self, 0xd0, static_cast<u8>(0x1u));
    u32 res_2 = botw::abi::call<u32>(0x0211bba0u, self);
    detail::writeField<u32>(self, 0xcc, res_2);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294f720u, val_3, 0x0u, detail::addOffset(self, 0xb8));
}
BOTW_EXPORT(0x0211bd20, &action_BlownOff_enter__0211bd20);

void action_Bolt_enter__0211ce6c(ksys::act::ai::ActionBase* self,
                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x4fc);
    if (!(val_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4fc);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x28);
        if (!(val_4 == 0x0u)) {
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x4fc);
            u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x28);
            u32 res_7 = botw::abi::call<u32>(0x0313dde0u, val_6, 0x1bu);
            if (!(res_7 == 0x0u)) {
                u32 res_8 = botw::abi::call<u32>(0x0313d02cu, res_7);
                if (!(res_8 == 0x0u)) {
                    botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0x14), res_8, 0x0u);
                }
            }
        }
    }
}
BOTW_EXPORT(0x0211ce6c, &action_Bolt_enter__0211ce6c);

void action_BowChildDeviceAppear_enter__021274bc(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(self, 0x18, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x037946f0u, self, 0x10027bc0u, 0x1u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
    u32 mval_6 = 0u;
    if (val_3 == 0x0u) {
        mval_6 = val_2;
    } else {
        botw::abi::call<void>(0x0348799cu, val_3);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        mval_6 = val_5;
    }
    u32 val_8 = detail::readField<u32>(detail::globalPtr(mval_6), 0xf8);
    if (!(val_8 == 0x0u)) {
        botw::abi::call<void>(0x0348799cu, val_8);
    }
}
BOTW_EXPORT(0x021274bc, &action_BowChildDeviceAppear_enter__021274bc);

void action_BowChildDeviceGaleArrow_enter__02127b14(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x24);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<u8>(self, 0x34, static_cast<u8>(0x0u));
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<f32>(
        self, 0x38,
        static_cast<f32>(static_cast<f32>((dval_3 - 4503601774854144.0)) * 1.57079637f));
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.100000001f);
}
BOTW_EXPORT(0x02127b14, &action_BowChildDeviceGaleArrow_enter__02127b14);

void action_ChangeSceneBase_enter__021399cc(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if ((val_2 + 0x1u) >= 0x4u) {
        detail::setFailed(self);
        return;
    } else {
        detail::writeField<u32>(self, 0x24, val_2);
        return;
    }
}
BOTW_EXPORT(0x021399cc, &action_ChangeSceneBase_enter__021399cc);

void action_Chemicalward_enter__02142948(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023fe95cu, self);
    botw::abi::call<void>(0x037946f0u, self, 0x1002be90u, 0x0u, 0x0u, 0x0u, -1.0f);
    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, detail::addOffset(self, 0xc0));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x330);
    u32 res_5 = botw::abi::call<u32>(0x03985f28u, val_4, detail::addOffset(self, 0x38));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, res_5);
    detail::writeField<u32>(self, 0xbc, res_5);
    s16 sval_6 = detail::readField<s16>(self, 0xbc);
    if (!(static_cast<u32>(static_cast<s32>(sval_6)) == 0xffffffffu)) {
        s16 sval_7 = detail::readField<s16>(self, 0xbe);
        if (!(static_cast<u32>(static_cast<s32>(sval_7)) == 0xffffffffu)) {
            botw::abi::call<void>(0x03124a4cu, detail::addOffset(self, 0x48),
                                  detail::addOffset(self, 0x38));
            botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(self, 0xc0),
                                  detail::addOffset(self, 0x80));
            u32 val_10 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x0379888cu, val_10, detail::addOffset(self, 0x48), 0x0u);
            u32 val_11 = detail::readField<u32>(self, 0x20);
            detail::writeField<f32>(self, 0x100, 0.0f);
            detail::writeField<u32>(self, 0xf0, 0x0u);
            u32 val_12 = detail::readField<u32>(detail::globalPtr(val_11), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_12 ^ 0x80000000u));
            f64 dval_13 = detail::readField<f64>(stack_buf.ptr(), 0x8);
            u32 val_14 = detail::readField<u32>(self, 0x24);
            detail::writeField<f32>(self, 0xf4, static_cast<f32>((dval_13 - 4503601774854144.0)));
            u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_15 ^ 0x80000000u));
            f64 dval_16 = detail::readField<f64>(stack_buf.ptr(), 0x8);
            u32 val_17 = detail::readField<u32>(self, 0x28);
            detail::writeField<f32>(self, 0xf8, static_cast<f32>((dval_16 - 4503601774854144.0)));
            u32 val_18 = detail::readField<u32>(detail::globalPtr(val_17), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_18 ^ 0x80000000u));
            f64 dval_19 = detail::readField<f64>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(self, 0xfc, static_cast<f32>((dval_19 - 4503601774854144.0)));
        }
    }
}
BOTW_EXPORT(0x02142948, &action_Chemicalward_enter__02142948);

void action_ChuchuCommonDownTimer_enter__02143ff8(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0221d9f4u, self);
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 mval_5 = 0u;
    if (static_cast<s32>(val_4) <= static_cast<s32>(val_3)) {
        mval_5 = val_3;
    } else {
        mval_5 = val_4;
    }
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (mval_5 ^ 0x80000000u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    f64 dval_6 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x20, static_cast<f32>((dval_6 - 4503601774854144.0)));
}
BOTW_EXPORT(0x02143ff8, &action_ChuchuCommonDownTimer_enter__02143ff8);

void action_DeleteInGround_enter__02151f98(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b7b6fcu, val_1);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0x3fc);
    if (!(res_4 == 0x0u)) {
        detail::writeField<u8>(detail::globalPtr(res_4), 0x18, static_cast<u8>(0x1u));
    }
    u32 val_5 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02c1a924u, val_5);
    u32 val_7 = detail::readField<u32>(self, 0x10);
    u8 gflag_8 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_7), 0x0);
    u32 val_10 = detail::readField<u32>(self, 0x0);
    if (static_cast<u32>(flag_9) != static_cast<u32>(gflag_8)) {
        u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(val_10), 0xe8, 0x424);
        if (res_11 == 0x0u) {
            detail::vcallWithThis<void>(self, 0x14, 0x1c, detail::addOffset(self, 0x10));
            u32 val_12 = detail::readField<u32>(self, 0x10);
            botw::abi::call<void>(0x037946f0u, self, val_12, 0x0u, 0x0u, 0x0u, -1.0f);
            u32 val_14 = detail::readField<u32>(self, 0x0);
            u32 res_15 = botw::abi::call<u32>(0x037966a8u, val_14);
            if (!(res_15 == 0x0u)) {
                f32 gfval_16 = detail::readGlobal<f32>(0x10549de8u);
                f32 gfval_17 = detail::readGlobal<f32>(0x10549decu);
                f32 gfval_18 = detail::readGlobal<f32>(0x10549df0u);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_16)));
                u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_17)));
                u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_18)));
                u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_20);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_19);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_21);
                botw::abi::call<void>(0x02b73c60u, res_15, detail::addOffset(stack_buf.ptr(), 0x14),
                                      0.0f);
            }
        } else {
            botw::abi::call<void>(0x032ff5a8u, (res_11 + 0x8u), detail::addOffset(self, 0x10));
            u32 val_24 = detail::readField<u32>(self, 0x0);
            u32 res_25 = botw::abi::call<u32>(0x037966a8u, val_24);
            if (!(res_25 == 0x0u)) {
                f32 gfval_26 = detail::readGlobal<f32>(0x10549de8u);
                f32 gfval_27 = detail::readGlobal<f32>(0x10549decu);
                f32 gfval_28 = detail::readGlobal<f32>(0x10549df0u);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_26)));
                u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_27)));
                u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_28)));
                u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_30);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_29);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_31);
                botw::abi::call<void>(0x02b73c60u, res_25, detail::addOffset(stack_buf.ptr(), 0x14),
                                      0.0f);
            }
        }
    } else {
        botw::abi::call<void>(0x0378a374u, val_10, 0x0u);
        detail::setFinished(self);
        u32 val_34 = detail::readField<u32>(self, 0x0);
        u32 res_35 = botw::abi::call<u32>(0x037966a8u, val_34);
        if (!(res_35 == 0x0u)) {
            f32 gfval_36 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_37 = detail::readGlobal<f32>(0x10549decu);
            f32 gfval_38 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_36)));
            u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_37)));
            u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_38)));
            u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_40);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_39);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_41);
            botw::abi::call<void>(0x02b73c60u, res_35, detail::addOffset(stack_buf.ptr(), 0x14),
                                  0.0f);
        }
    }
    u32 val_43 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b62e04u, val_43);
    u32 val_44 = detail::readField<u32>(self, 0x0);
    u32 val_45 = detail::readField<u32>(detail::globalPtr(val_44), 0x388);
    if (!(val_45 == 0x0u)) {
        detail::writeField<u8>(detail::globalPtr(val_45), 0x54, static_cast<u8>(0x1u));
    }
}
BOTW_EXPORT(0x02151f98, &action_DeleteInGround_enter__02151f98);

void action_DemoKokkoAngry_enter__02158e68(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x037946f0u, self, 0x100307e4u, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    u32 mval_12 = 0u;
    if (res_3 == 0x0u) {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0xf4);
        u32 mval_8 = 0u;
        if (val_5 == 0x0u) {
            mval_8 = val_4;
        } else {
            botw::abi::call<void>(0x03489708u, val_5, 0x10549dd0u, 1.1920929e-07f);
            u32 val_7 = detail::readField<u32>(self, 0x0);
            mval_8 = val_7;
        }
        mval_12 = mval_8;
    } else {
        botw::abi::call<void>(0x03448b44u, res_3, 0.0f);
        botw::abi::call<void>(0x0344afc8u, res_3, 0x10549dd0u);
        u32 val_11 = detail::readField<u32>(self, 0x0);
        mval_12 = val_11;
    }
    u32 gval_13 = detail::readGlobal<u32>(0x104867bcu);
    if (!(gval_13 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x100307c8u);
    }
    if (!(mval_12 == 0x0u)) {
        u32 res_14 = detail::vcallAt<u32>(detail::globalPtr(mval_12), 0xe8, 0xc, 0x104867b8u);
        if (!(res_14 == 0x0u)) {
            if (!(mval_12 == 0x0u)) {
                u32 val_15 = detail::readField<u32>(detail::globalPtr(mval_12), 0xa0c);
                detail::writeField<u32>(detail::globalPtr(mval_12), 0xa0c, (val_15 | 0x40u));
            }
        }
    }
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100307ecu);
    u32 res_16 =
        botw::abi::call<u32>(0x02e1cb18u, 0x1u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
    u32 val_17 = detail::readField<u32>(self, 0x10);
    f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
    detail::writeField<f32>(self, 0x1c, -1.0f);
    detail::writeField<f32>(self, 0x18, fval_18);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<f32>(self, 0x14, fval_18);
    u32 res_19 = botw::abi::call<u32>(0x035195f0u, res_16);
    if (!(res_19 == 0x0u)) {
        botw::abi::call<void>(0x03517470u, res_19, 0x1u);
    }
}
BOTW_EXPORT(0x02158e68, &action_DemoKokkoAngry_enter__02158e68);

void action_DemoSweep_enter__0215a2a0(ksys::act::ai::ActionBase* self,
                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10486e3cu);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486e3cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487328u), 0x0, 0x10030afcu);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10487328u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x53c);
                if (!(val_4 == 0x0u)) {
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
                    u32 res_5 = botw::abi::call<u32>(0x034b9fb0u, 0x0u,
                                                     detail::addOffset(stack_buf.ptr(), 0x8));
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x9u);
                    u32 res_6 = botw::abi::call<u32>(0x034b9fb0u, res_5,
                                                     detail::addOffset(stack_buf.ptr(), 0xc));
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x0u);
                    u32 res_7 = botw::abi::call<u32>(0x034b9fb0u, res_6,
                                                     detail::addOffset(stack_buf.ptr(), 0x10));
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x8u);
                    botw::abi::call<void>(0x034877bcu, val_4,
                                          detail::addOffset(stack_buf.ptr(), 0x14), res_7);
                }
            }
        }
    }
}
BOTW_EXPORT(0x0215a2a0, &action_DemoSweep_enter__0215a2a0);

void action_DieHomeRun_enter__02160c00(ksys::act::ai::ActionBase* self,
                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0215fa5cu, self);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(self, 0xdc, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    detail::writeField<f32>(self, 0xe0, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(self, 0xe8, 5.0f);
    detail::writeField<f32>(self, 0xe4, fval_4);
}
BOTW_EXPORT(0x02160c00, &action_DieHomeRun_enter__02160c00);

void action_DragonItemShootUp_enter__0216b61c(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_4);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(self, 0x20, fval_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_7);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(self, 0x24, fval_8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u8>(self, 0x30, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<u8>(self, 0x31, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x28, fval_10);
}
BOTW_EXPORT(0x0216b61c, &action_DragonItemShootUp_enter__0216b61c);

void action_DropBreakWeaponUnEquiped_enter__02170340(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x03488b40u, detail::addOffset(stack_buf.ptr(), 0x28), val_2);
        f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(fval_3)));
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(fval_5)));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(fval_4)));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_6);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_7);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_8);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_9 * 0.5f));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_10 * 0.5f));
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_12);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_11 * 0.5f));
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_14);
        botw::abi::call<void>(0x03489708u, val_2, detail::addOffset(stack_buf.ptr(), 0x40),
                              1.1920929e-07f);
    }
    u32 val_15 = detail::readField<u32>(self, 0x14);
    u32 val_16 = detail::readField<u32>(detail::globalPtr(val_15), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, (val_16 ^ 0x80000000u));
    f64 dval_17 = detail::readField<f64>(stack_buf.ptr(), 0x20);
    u32 val_18 = detail::readField<u32>(self, 0x10);
    detail::writeField<f32>(self, 0x18, static_cast<f32>((dval_17 - 4503601774854144.0)));
    u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x0);
    detail::writeField<u32>(self, 0x1c, val_19);
}
BOTW_EXPORT(0x02170340, &action_DropBreakWeaponUnEquiped_enter__02170340);

void action_DrowningDeath_enter__02171440(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(self, 0x20, static_cast<u8>(0x0u));
    u32 gval_1 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x100353dcu);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x550);
                if (!(val_4 == 0x0u)) {
                    u32 res_5 = botw::abi::call<u32>(0x02b0bd8cu, val_4);
                    detail::writeField<u8>(self, 0x20, static_cast<u8>(res_5));
                }
            }
        }
    }
    u32 gval_6 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    if (!(gval_6 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x100353fcu);
    }
    if (!(val_7 == 0x0u)) {
        u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_7), 0xe8, 0xc, 0x104867b8u);
        if (!(res_8 == 0x0u)) {
            if (!(val_7 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0xa18, 0x1u);
            }
        }
    }
    u8 flag_9 = detail::readField<u8>(self, 0x20);
    u32 mval_10 = 0u;
    if (static_cast<u32>(flag_9) == 0x0u) {
        mval_10 = 0x10035414u;
    } else {
        mval_10 = 0x10035410u;
    }
    botw::abi::call<void>(0x037946f0u, self, mval_10, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_12 = detail::readField<u32>(self, 0x0);
    u32 res_13 = botw::abi::call<u32>(0x037966a8u, val_12);
    if (!(res_13 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x18), res_13,
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 val_15 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294dac4u, val_15, 0x10549dd0u, 0x1u, 0x0u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x02171440, &action_DrowningDeath_enter__02171440);

void action_DungeonEntranceASPlay_enter__021720ac(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_4 = detail::readField<u32>(self, 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263910u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263a00u);
    u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
    u8 gflag_7 = detail::readGlobal<u8>(0x10263a00u);
    if (static_cast<u32>(flag_6) != static_cast<u32>(gflag_7)) {
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
        botw::abi::call<void>(0x0370ee34u, val_8, 0x40u, detail::addOffset(self, 0x24), 0x0u);
    } else {
        u32 res_10 = botw::abi::call<u32>(0x0307dff0u, detail::addOffset(stack_buf.ptr(), 0x14),
                                          detail::addOffset(stack_buf.ptr(), 0x8), 5.0f);
        if (!(res_10 == 0x0u)) {
            u32 val_11 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
            botw::abi::call<void>(0x0370ee34u, val_11, 0x40u,
                                  detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
        }
    }
    botw::abi::call<void>(0x0233c840u, self, params);
}
BOTW_EXPORT(0x021720ac, &action_DungeonEntranceASPlay_enter__021720ac);

void action_ElectricAttack_enter__0217f024(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0242a618u, self);
    u32 val_2 = detail::readField<u32>(self, 0x3c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 mval_4 = 0u;
    if (static_cast<s32>(val_3) > static_cast<s32>(0x0u)) {
        mval_4 = val_3;
    } else {
        mval_4 = 0x1u;
    }
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (mval_4 ^ 0x80000000u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    f64 dval_5 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    u32 val_6 = detail::readField<u32>(self, 0x40);
    detail::writeField<f32>(self, 0x58, static_cast<f32>((dval_5 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x5c, static_cast<f32>((dval_5 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x60, -1.0f);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_7 ^ 0x80000000u));
    f64 dval_8 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<u8>(self, 0x70, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x64, static_cast<f32>((dval_8 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x68, static_cast<f32>((dval_8 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x6c, -1.0f);
    botw::abi::call<void>(0x0217edc8u, self);
}
BOTW_EXPORT(0x0217f024, &action_ElectricAttack_enter__0217f024);

void action_ElectricCableEnergized_enter__02180ccc(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    if (val_1 == 0x0u) {
    } else {
        u32 val_2 = detail::readField<u32>(self, 0x10);
        if (val_2 != 0x0u) {
            u32 val_3 = detail::readField<u32>(self, 0x14);
            if (val_3 != 0x0u) {
            } else {
                u32 res_4 = botw::abi::call<u32>(0x03799d7cu, val_1, 0x1u);
                detail::writeField<u32>(self, 0x14, res_4);
            }
        } else {
            u32 res_6 = botw::abi::call<u32>(0x03799d7cu, val_1, 0x0u);
            detail::writeField<u32>(self, 0x10, res_6);
            if (res_6 == 0x0u) {
            } else {
                u32 val_7 = detail::readField<u32>(self, 0x14);
                u32 mval_9 = 0u;
                (void)mval_9;
                if (val_7 != 0x0u) {
                    mval_9 = res_6;
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x03799d7cu, val_1, 0x1u);
                    detail::writeField<u32>(self, 0x14, res_8);
                    mval_9 = res_8;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02180ccc, &action_ElectricCableEnergized_enter__02180ccc);

void action_EnemyChangeWeapon_enter__0218393c(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(self, 0x60, 0x1u);
    detail::writeField<u32>(self, 0x5c, val_2);
}
BOTW_EXPORT(0x0218393c, &action_EnemyChangeWeapon_enter__0218393c);

void action_EnemyFortressChatTalk_enter__02186788(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u8>(self, 0x3c, static_cast<u8>(0x0u));
    detail::writeField<u32>(self, 0x88, val_2);
    detail::writeField<u8>(self, 0x90, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x91, static_cast<u8>(0x1u));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x20));
    detail::vcallWithThis<void>(self, 0x40, 0x1c, detail::addOffset(self, 0x20));
    detail::writeField<u8>(self, 0x70, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x54));
    detail::vcallWithThis<void>(self, 0x74, 0x1c, detail::addOffset(self, 0x54));
    u32 val_5 = detail::readField<u32>(self, 0x14);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_6 ^ 0x80000000u));
    f64 dval_7 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x8c, static_cast<f32>((dval_7 - 4503601774854144.0)));
}
BOTW_EXPORT(0x02186788, &action_EnemyFortressChatTalk_enter__02186788);

void action_EquipHornUseBase_enter__02195644(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    botw::abi::call<void>(0x0242a618u, self);
    u32 val_2 = detail::readField<u32>(self, 0x34);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
    u32 val_7 = detail::readField<u32>(self, 0x38);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, (val_8 ^ 0x80000000u));
    f64 dval_9 = detail::readField<f64>(stack_buf.ptr(), 0x48);
    detail::writeField<u8>(self, 0x40, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x3c, static_cast<f32>((dval_9 - 4503601774854144.0)));
}
BOTW_EXPORT(0x02195644, &action_EquipHornUseBase_enter__02195644);

void action_EventAutoSaveAtGameClear_enter__02199e4c(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02e1cb18u, 0x1u, detail::addOffset(self, 0x14), 0x1u);
    botw::abi::call<void>(0x0306b6b8u, res_1);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1003c1ccu);
    botw::abi::call<void>(0x02b78780u, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 res_4 = botw::abi::call<u32>(0x02e19674u, 0x0u);
    if (!(res_4 == 0x0u)) {
        u32 res_5 = botw::abi::call<u32>(0x02e17774u, 0x0u);
        botw::abi::call<void>(0x02e17784u, (res_5 - 0x1u), 0x0u);
        botw::abi::call<void>(0x02e19684u, 0x0u, 0x0u);
    }
    u32 gval_8 = detail::readGlobal<u32>(0x10467c80u);
    if (!(gval_8 == 0x0u)) {
        botw::abi::call<void>(0x02e40f54u, gval_8, detail::addOffset(self, 0x14));
    }
}
BOTW_EXPORT(0x02199e4c, &action_EventAutoSaveAtGameClear_enter__02199e4c);

void action_EventHoverNullASPlay_enter__021a73c8(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021aac34u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
    botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x28), res_3,
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x021a73c8, &action_EventHoverNullASPlay_enter__021a73c8);

void action_EventPlayUiBossHpDamage_enter__021b1988(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)self;
    (void)params;
    f32 parts = 0.0f;
    if (botw::abi::call<u32>(0x02e17874u, 0x0u) != 0u)
        parts = 1.0f;
    if (botw::abi::call<u32>(0x02e17864u, 0x0u) != 0u)
        parts += 1.0f;
    if (botw::abi::call<u32>(0x02e17854u, 0x0u) != 0u)
        parts += 1.0f;
    if (botw::abi::call<u32>(0x02e17844u, 0x0u) != 0u)
        parts += 1.0f;
    botw::abi::call<void>(0x02e181e0u, 0x0u, -std::fma(0.125f, parts, -1.0f));
}
BOTW_EXPORT(0x021b1988, &action_EventPlayUiBossHpDamage_enter__021b1988);

void action_ExitGame_enter__021ca618(ksys::act::ai::ActionBase* self,
                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x1c0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 < 0x1u) {
        botw::abi::call<void>(0x02c3630cu, 0x0u, 0x1u);
    } else {
        u32 mval_14 = 0u;
        if (val_2 == 0x1u) {
            mval_14 = 0x0u;
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0x8,
                                    detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14)));
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263950u);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x80u);
            botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x8));
            u8 gflag_4 = detail::readGlobal<u8>(0x10263a00u);
            u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<u8>(detail::globalPtr(val_5), 0x0,
                                   static_cast<u8>(static_cast<u32>(gflag_4)));
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10044ed4u);
            detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10263950u);
            detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x80u);
            detail::writeField<u32>(stack_buf.ptr(), 0x94,
                                    detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xa0)));
            botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x94));
            u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x94);
            detail::writeField<u8>(detail::globalPtr(val_7), 0x0,
                                   static_cast<u8>(static_cast<u32>(gflag_4)));
            u32 val_8 = detail::readField<u32>(self, 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10044ed4u);
            botw::abi::call<void>(0x031f6aa0u, val_8, detail::addOffset(stack_buf.ptr(), 0x8),
                                  detail::addOffset(stack_buf.ptr(), 0x94));
            detail::writeField<u32>(stack_buf.ptr(), 0x124, 0x10263950u);
            detail::writeField<u32>(stack_buf.ptr(), 0x120,
                                    detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x12c)));
            detail::writeField<u32>(stack_buf.ptr(), 0x128, 0x80u);
            botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x120));
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x120);
            detail::writeField<u8>(detail::globalPtr(val_11), 0x0,
                                   static_cast<u8>(static_cast<u32>(gflag_4)));
            u32 val_12 = detail::readField<u32>(self, 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x124, 0x10044ed4u);
            botw::abi::call<void>(0x031f6c6cu, val_12, detail::addOffset(stack_buf.ptr(), 0x120));
            mval_14 = 0x1u;
        }
        botw::abi::call<void>(0x02c3630cu, 0x0u, mval_14);
    }
}
BOTW_EXPORT(0x021ca618, &action_ExitGame_enter__021ca618);

void action_Explode_enter__021ccbd8(ksys::act::ai::ActionBase* self,
                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::vcallAt<void>(self, 0xc, 0x10c);
    botw::abi::call<void>(0x021ccb18u, self);
    u32 val_4 = detail::readField<u32>(self, 0x28);
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
    if (static_cast<u32>(flag_5) == 0x0u) {
    } else {
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
        if (val_6 == 0x0u) {
        } else {
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x1c);
            u32 mval_10 = 0u;
            if (val_7 == 0x0u) {
                mval_10 = 0x0u;
            } else {
                u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0x24);
                u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
                mval_10 = val_9;
            }
            u8 flag_11 = detail::readField<u8>(detail::globalPtr(mval_10), 0x12);
            detail::writeField<u8>(detail::globalPtr(mval_10), 0x12,
                                   static_cast<u8>((static_cast<u32>(flag_11) & 0xffffffdfu)));
        }
    }
    botw::abi::call<void>(0x0339bd70u, val_1);
    u32 val_15 = detail::readField<u32>(self, 0x14);
    u32 val_16 = detail::readField<u32>(detail::globalPtr(val_15), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_16 ^ 0x80000000u));
    f64 dval_17 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x34, static_cast<f32>((dval_17 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x38, static_cast<f32>((dval_17 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x3c, -1.0f);
    u32 res_18 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x30c);
    if (!(res_18 == 0x0u)) {
        u8 flag_19 = detail::readField<u8>(detail::globalPtr(res_18), 0x88);
        if (!(static_cast<u32>(flag_19) == 0x4u)) {
            botw::abi::call<void>(0x03197c64u, res_18);
        }
    }
}
BOTW_EXPORT(0x021ccbd8, &action_Explode_enter__021ccbd8);

void action_ExplodeReserved_enter__021cd664(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023fe5b0u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
    u32 mval_7 = 0u;
    if (val_3 == 0x0u) {
        mval_7 = val_2;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x13u);
        botw::abi::call<void>(0x03487360u, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0348cfa4u, val_3, 0.0f);
        botw::abi::call<void>(0x03489294u, val_3, 0x2u);
        botw::abi::call<void>(0x03489708u, val_3, 0x10549dd0u, 1.1920929e-07f);
        botw::abi::call<void>(0x03489868u, val_3, 0x10549dd0u, 1.1920929e-07f);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        mval_7 = val_6;
    }
    botw::abi::call<void>(0x0379c1b4u, mval_7, 0x20u, 0x1u);
}
BOTW_EXPORT(0x021cd664, &action_ExplodeReserved_enter__021cd664);

void action_FadeoutDelete_enter__021ce9f0(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x18, static_cast<f32>((dval_3 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x1c, static_cast<f32>((dval_3 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x20, -1.0f);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x3d0);
    if (!(val_5 == 0x0u)) {
        botw::abi::call<void>(0x03171e9cu, val_5);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
}
BOTW_EXPORT(0x021ce9f0, &action_FadeoutDelete_enter__021ce9f0);

void action_FishOnGround_enter__021d1fdc(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023fe95cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        u32 res_4 = botw::abi::call<u32>(0x0344a464u, res_3);
        detail::writeField<u32>(self, 0x20, res_4);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0344a898u, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u8 flag_5 = detail::readField<u8>(self, 0xb);
    u32 val_6 = detail::readField<u32>(self, 0x18);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_5) & 0xfffffffbu)));
    u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_6), 0x0);
    u8 gflag_8 = detail::readGlobal<u8>(0x10263a00u);
    if (!(static_cast<u32>(flag_7) == static_cast<u32>(gflag_8))) {
        detail::vcallWithThis<void>(self, 0x1c, 0x1c, detail::addOffset(self, 0x18));
        u32 val_9 = detail::readField<u32>(self, 0x18);
        botw::abi::call<void>(0x037946f0u, self, val_9, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x021d1fdc, &action_FishOnGround_enter__021d1fdc);

void action_FloatDrownDeath_enter__021d42e0(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallWithThis<void>(self, 0x1c, 0x1c, detail::addOffset(self, 0x18));
    u32 val_1 = detail::readField<u32>(self, 0x18);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294dac4u, val_3, 0x10549dd0u, 0x1u, 0x0u, 0x0u, 0x0u);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
    if (!(res_6 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x20), res_6,
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x021d42e0, &action_FloatDrownDeath_enter__021d42e0);

void action_FloatWait_enter__021d496c(ksys::act::ai::ActionBase* self,
                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0245ca10u, self);
    u8 flag_2 = detail::readField<u8>(self, 0xb);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_2) & 0xfffffffbu)));
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
    if (!(res_4 == 0x0u)) {
        u32 res_5 = botw::abi::call<u32>(0x021d4904u, self);
        if (res_5 == 0x0u) {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
            botw::abi::call<void>(0x0344a898u, res_4, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x03448b44u, res_4, 0.0f);
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
            botw::abi::call<void>(0x0344a898u, res_4, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x03448b44u, res_4, 0.0f);
        }
    }
    u32 val_6 = detail::readField<u32>(self, 0x38);
    u8 gflag_7 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_8 = detail::readField<u8>(detail::globalPtr(val_6), 0x0);
    if (!(static_cast<u32>(flag_8) == static_cast<u32>(gflag_7))) {
        detail::vcallWithThis<void>(self, 0x3c, 0x1c, detail::addOffset(self, 0x38));
        u32 val_9 = detail::readField<u32>(self, 0x38);
        botw::abi::call<void>(0x037946f0u, self, val_9, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x021d496c, &action_FloatWait_enter__021d496c);

void action_FlyingActorDamageBase_enter__021d5860(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021d830cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 gval_5 = detail::readGlobal<u32>(0x10549dfcu);
        u32 gval_6 = detail::readGlobal<u32>(0x10549df4u);
        u32 gval_7 = detail::readGlobal<u32>(0x10549df8u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_6);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_5);
        u32 res_8 = botw::abi::call<u32>(0x02b62bc8u, val_4);
        u32 val_9 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02959f64u, detail::addOffset(stack_buf.ptr(), 0x8), val_9, res_8);
        botw::abi::call<void>(0x021d5668u, self, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x021d5860, &action_FlyingActorDamageBase_enter__021d5860);

void action_FlyingCharacterFreeFallBase_enter__021d830c(ksys::act::ai::ActionBase* self,
                                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        return;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x48), res_2,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_4 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x20), val_4);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        u32 res_7 = botw::abi::call<u32>(0x02c1b6c0u, val_6, 0x0u);
        detail::writeField<u8>(self, 0x44, static_cast<u8>(res_7));
        if (res_7 == 0x0u) {
            botw::abi::call<void>(0x021d8298u, self);
            return;
        } else {
            botw::abi::call<void>(0x021d8210u, self);
            return;
        }
    }
}
BOTW_EXPORT(0x021d830c, &action_FlyingCharacterFreeFallBase_enter__021d830c);

void action_FlyingCharacterFreeze_enter__021d94f4(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021d830cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    u32 mval_7 = 0u;
    if (val_3 == 0x0u) {
        mval_7 = val_2;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x3715ea8u);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
        botw::abi::call<void>(0x0370e720u, val_4, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0xc), 0.0f);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        mval_7 = val_6;
    }
    u32 res_9 = botw::abi::call<u32>(0x037966a8u, mval_7);
    if (!(res_9 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0344a898u, res_9, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 val_10 = detail::readField<u32>(self, 0x50);
    u32 val_11 = detail::readField<u32>(self, 0x0);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    detail::writeField<f32>(self, 0x54, fval_12);
    detail::writeField<f32>(self, 0x5c, -1.0f);
    detail::writeField<f32>(self, 0x58, fval_12);
    u32 val_13 = detail::readField<u32>(detail::globalPtr(val_11), 0x398);
    if (!(val_13 == 0x0u)) {
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_11), 0x398);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x90);
        detail::writeField<u32>(detail::globalPtr(val_14), 0x90, (val_15 | 0x800u));
    }
}
BOTW_EXPORT(0x021d94f4, &action_FlyingCharacterFreeze_enter__021d94f4);
} // namespace uking::action
