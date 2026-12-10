// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_FollowAttack_enter__021dbaa8(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x020ebafcu, self);
    detail::vcallAt<void>(self, 0xc, 0x11c);
    u32 val_1 = detail::readField<u32>(self, 0x9c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u8>(self, 0x50, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x95, static_cast<u8>(static_cast<u32>(flag_2)));
    detail::vcallWithThis<void>(self, 0x54, 0x44, detail::addOffset(self, 0x4c), params);
}
BOTW_EXPORT(0x021dbaa8, &action_FollowAttack_enter__021dbaa8);

void action_FollowDungeonRotate_enter__021dbf10(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x03489294u, val_2, 0x2u);
        u32 val_4 = detail::readField<u32>(self, 0x14);
        u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        if (!(static_cast<u32>(flag_5) == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x13u);
            botw::abi::call<void>(0x03487360u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
        }
    }
    u32 val_6 = detail::readField<u32>(self, 0x10);
    u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_6), 0x0);
    if (!(static_cast<u32>(flag_7) == 0x0u)) {
        u8 flag_8 = detail::readField<u8>(self, 0xb);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_8) | 0x4u)));
    }
}
BOTW_EXPORT(0x021dbf10, &action_FollowDungeonRotate_enter__021dbf10);

void action_FollowDungeonRotateASPlay_enter__021dc384(ksys::act::ai::ActionBase* self,
                                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021dbf10u, self);
    u32 val_2 = detail::readField<u32>(self, 0x30);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    if (static_cast<u32>(flag_4) == static_cast<u32>(gflag_3)) {
    } else {
        detail::vcallWithThis<void>(self, 0x34, 0x1c, detail::addOffset(self, 0x30));
        u32 val_6 = detail::readField<u32>(self, 0x20);
        u32 val_7 = detail::readField<u32>(self, 0x30);
        u32 val_8 = detail::readField<u32>(self, 0x18);
        u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_6), 0x0);
        u32 val_10 = detail::readField<u32>(self, 0x1c);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
        botw::abi::call<void>(0x037946f0u, self, val_7, static_cast<u32>(flag_9), val_11, val_12,
                              -1.0f);
    }
    u32 val_15 = detail::readField<u32>(self, 0x28);
    u8 flag_16 = detail::readField<u8>(detail::globalPtr(val_15), 0x0);
    if (static_cast<u32>(flag_16) == 0x0u) {
    } else {
        botw::abi::call<void>(0x0379a9fcu, val_5, 0x1u);
    }
    u32 val_19 = detail::readField<u32>(self, 0x2c);
    u8 flag_20 = detail::readField<u8>(detail::globalPtr(val_19), 0x0);
    if (!(static_cast<u32>(flag_20) == 0x0u)) {
        botw::abi::call<void>(0x0339a080u, val_5);
    }
}
BOTW_EXPORT(0x021dc384, &action_FollowDungeonRotateASPlay_enter__021dc384);

void action_FollowIgniteToSelfPos_enter__021dc8ec(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x020ebafcu, self);
    detail::writeField<u8>(self, 0x50, static_cast<u8>(0x0u));
    detail::vcallWithThis<void>(self, 0x54, 0x44, detail::addOffset(self, 0x4c), params);
}
BOTW_EXPORT(0x021dc8ec, &action_FollowIgniteToSelfPos_enter__021dc8ec);

void action_ForceGetUpFreeze_enter__021dd978(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    detail::vcallWithThis<void>(self, 0x44, 0x1c, detail::addOffset(self, 0x40));
    u32 val_1 = detail::readField<u32>(self, 0x40);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x1u, 0x0u, 0x0u, -1.0f);
    u32 gval_3 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x10049930u);
    }
    if (!(val_4 == 0x0u)) {
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_5 == 0x0u)) {
            if (!(val_4 == 0x0u)) {
                botw::abi::call<void>(0x02af4174u, val_4);
            }
        }
    }
    u32 val_7 = detail::readField<u32>(self, 0x0);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_7), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_7), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_11);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_7), 0x210);
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_12);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_7), 0x220);
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_15);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_14);
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_13);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_16);
    botw::abi::call<void>(0x037d02b4u, detail::addOffset(stack_buf.ptr(), 0x50),
                          detail::addOffset(stack_buf.ptr(), 0x2c), 0x10549de8u,
                          detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_18 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339dfccu, val_18, detail::addOffset(stack_buf.ptr(), 0x50));
    u32 val_20 = detail::readField<u32>(self, 0x0);
    u32 res_21 = botw::abi::call<u32>(0x037966a8u, val_20);
    if (!(res_21 == 0x0u)) {
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x68);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_22);
        u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x78);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_23);
        u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_25);
        u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_24);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_27);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_26);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_26);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_24);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_27);
        botw::abi::call<void>(0x02b63230u, res_21, detail::addOffset(stack_buf.ptr(), 0x38));
    }
    detail::writeField<u32>(self, 0x48, 0x0u);
    botw::abi::call<void>(0x02231d20u, self);
}
BOTW_EXPORT(0x021dd978, &action_ForceGetUpFreeze_enter__021dd978);

void action_ForceGetUpWaterFloatFreeze_enter__021ddf94(ksys::act::ai::ActionBase* self,
                                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    detail::vcallWithThis<void>(self, 0x44, 0x1c, detail::addOffset(self, 0x40));
    u32 val_1 = detail::readField<u32>(self, 0x40);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x1u, 0x0u, 0x0u, -1.0f);
    u32 gval_3 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x10049ac4u);
    }
    if (!(val_4 == 0x0u)) {
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_5 == 0x0u)) {
            if (!(val_4 == 0x0u)) {
                botw::abi::call<void>(0x02af4174u, val_4);
            }
        }
    }
    u32 val_7 = detail::readField<u32>(self, 0x0);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_7), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_7), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_11);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_7), 0x210);
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_12);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_7), 0x220);
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_15);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_14);
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_13);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_16);
    botw::abi::call<void>(0x037d02b4u, detail::addOffset(stack_buf.ptr(), 0x50),
                          detail::addOffset(stack_buf.ptr(), 0x2c), 0x10549de8u,
                          detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_18 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339dfccu, val_18, detail::addOffset(stack_buf.ptr(), 0x50));
    u32 val_20 = detail::readField<u32>(self, 0x0);
    u32 res_21 = botw::abi::call<u32>(0x037966a8u, val_20);
    if (!(res_21 == 0x0u)) {
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x68);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_22);
        u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x78);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_23);
        u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_25);
        u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_24);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_27);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_26);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_26);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_24);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_27);
        botw::abi::call<void>(0x02b63230u, res_21, detail::addOffset(stack_buf.ptr(), 0x38));
    }
    detail::writeField<u32>(self, 0x48, 0x0u);
    botw::abi::call<void>(0x0245d738u, self);
}
BOTW_EXPORT(0x021ddf94, &action_ForceGetUpWaterFloatFreeze_enter__021ddf94);

void action_ForkAddLinearImpulse_enter__021e28f4(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x10);
        u32 val_4 = detail::readField<u32>(self, 0x14);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x4);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_6 * fval_5));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_7 * fval_5));
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_4), 0x8);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_9);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_8 * fval_5));
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_11);
        botw::abi::call<void>(0x0348ca28u, val_2, detail::addOffset(stack_buf.ptr(), 0x14));
    }
    u8 flag_12 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_12) | 0x4u)));
}
BOTW_EXPORT(0x021e28f4, &action_ForkAddLinearImpulse_enter__021e28f4);

void action_ForkAITreeValWeakPointTimer_enter__021e32e8(ksys::act::ai::ActionBase* self,
                                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0221d9f4u, self);
    u32 val_1 = detail::readField<u32>(self, 0x1c);
    u32 gval_2 = detail::readGlobal<u32>(0x104887c4u);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (gval_2 != 0x0u) {
    } else {
        detail::writeField<u32>(detail::globalPtr(0x104887c4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104887c8u), 0x0, 0x1004ae68u);
    }
    if (!(val_3 == 0x0u)) {
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc, 0x104887c8u);
        if (!(res_5 == 0x0u)) {
            if (!(val_3 == 0x0u)) {
                f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x4);
                if (!(static_cast<f64>(fval_6) > static_cast<f64>(0.0f))) {
                    u32 val_7 = detail::readField<u32>(self, 0x18);
                    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_8 ^ 0x80000000u));
                    f64 dval_9 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                    detail::writeField<f32>(detail::globalPtr((val_3 + 0x4u)), 0x0,
                                            static_cast<f32>((dval_9 - 4503601774854144.0)));
                }
            }
        }
    }
}
BOTW_EXPORT(0x021e32e8, &action_ForkAITreeValWeakPointTimer_enter__021e32e8);

void action_ForkAlwaysForceGetUp_enter__021e45b4(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x20);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_2) == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x54);
        u32 gval_4 = detail::readGlobal<u32>(0x10487b54u);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        if (gval_4 != 0x0u) {
        } else {
            detail::writeField<u32>(detail::globalPtr(0x10487b54u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10488774u), 0x0, 0x1004b430u);
        }
        u32 mval_9 = 0u;
        if (val_5 == 0x0u) {
            mval_9 = 0x0u;
        } else {
            u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_5), 0x0, 0xc, 0x10488774u);
            u32 mval_8 = 0u;
            if (res_7 != 0x0u) {
                mval_8 = val_5;
            } else {
                mval_8 = 0x0u;
            }
            mval_9 = mval_8;
        }
        if (!(mval_9 == 0x0u)) {
            if (!((mval_9 + 0x4u) == 0x0u)) {
                u32 val_10 = detail::readField<u32>(detail::globalPtr((mval_9 + 0x4u)), 0x78);
                u32 val_11 = detail::readField<u32>(self, 0x0);
                u32 mval_13 = 0u;
                if (static_cast<s32>(val_10) > static_cast<s32>(0x0u)) {
                    mval_13 = val_10;
                } else {
                    botw::abi::call<void>(0x0379888cu, val_11, (mval_9 + 0x4u), 0x0u);
                    u32 val_12 = detail::readField<u32>(detail::globalPtr((mval_9 + 0x4u)), 0x78);
                    mval_13 = val_12;
                }
                detail::writeField<u32>(detail::globalPtr((mval_9 + 0x4u)), 0x78, (mval_13 + 0x1u));
            }
        }
    }
    detail::vcallAt<void>(self, 0xc, 0x104, detail::addOffset(self, 0x24));
    u8 flag_14 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0x58, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_14) | 0x4u)));
}
BOTW_EXPORT(0x021e45b4, &action_ForkAlwaysForceGetUp_enter__021e45b4);

void action_ForkAlwaysHoverTurn_enter__021e534c(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021e7094u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
    u32 res_3 = botw::abi::call<u32>(0x02b61950u, detail::addOffset(self, 0x80), val_2);
    botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x80), res_3,
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x021e534c, &action_ForkAlwaysHoverTurn_enter__021e534c);

void action_ForkAlwaysSetModelEffect_enter__021e6370(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x14, 0.0f);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = val_1;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3715ea8u);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
        botw::abi::call<void>(0x0370e720u, val_3, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_4 = detail::readField<u32>(self, 0x0);
        mval_5 = val_4;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_5), 0x3a0);
    if (!(val_6 == 0x0u)) {
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_6), 0x10, (val_7 | 0x20000u));
    }
}
BOTW_EXPORT(0x021e6370, &action_ForkAlwaysSetModelEffect_enter__021e6370);

void action_ForkAnimDriveTurn_enter__021e8f50(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    botw::abi::call<void>(0x021e8a08u, self);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x4);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_2), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_7);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x214);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_8);
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_5), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_10);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_9);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_11);
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_14 - fval_12));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_15 - fval_13));
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_16);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_17 - fval_19));
    u32 mval_26 = 0u;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                       static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))) >
          static_cast<f64>(0.0f))) {
        mval_26 = val_5;
    } else {
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_24 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_21 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                            static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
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
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                            static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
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
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                            static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                static_cast<f64>(static_cast<f32>(fval_17 - fval_19)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_18 * fval_18))))))))))) *
                        0.5f))));
        mval_26 = val_24;
    }
    f32 fval_27 = detail::readField<f32>(detail::globalPtr(mval_26), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_27);
    f32 fval_28 = detail::readField<f32>(detail::globalPtr(mval_26), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_28);
    f32 fval_29 = detail::readField<f32>(detail::globalPtr(mval_26), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_29);
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x40);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x2c);
    u32 val_32 = detail::readField<u32>(self, 0x0);
    u32 val_33 = detail::readField<u32>(detail::globalPtr(val_32), 0x394);
    botw::abi::call<void>(0x03713060u, val_33, 0x9u);
}
BOTW_EXPORT(0x021e8f50, &action_ForkAnimDriveTurn_enter__021e8f50);

void action_ForkASTrgRemainsHowl_enter__021ef940(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021eef20u, self, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    u32 res_2 = botw::abi::call<u32>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x80000b2u);
        botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x030e9a28u, self);
    }
    u8 flag_5 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_5) | 0x4u)));
    botw::abi::call<void>(0x021ef6d0u, self);
    botw::abi::call<void>(0x021ef81cu, self);
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
}
BOTW_EXPORT(0x021ef940, &action_ForkASTrgRemainsHowl_enter__021ef940);

void action_ForkASTrgTurnGround_enter__021f44d4(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x20);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    botw::abi::call<void>(0x02000afcu, detail::addOffset(self, 0x30), val_1, val_2);
    u32 val_4 = detail::readField<u32>(self, 0x2c);
    detail::writeField<u8>(self, 0x64, static_cast<u8>(0x0u));
    u32 gval_5 = detail::readGlobal<u32>(0x10487b54u);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    if (!(gval_5 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10487b54u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488774u), 0x0, 0x1004ebe8u);
    }
    u32 mval_9 = 0u;
    if (val_6 == 0x0u) {
        mval_9 = 0x0u;
    } else {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0x0, 0xc, 0x10488774u, 0x0u,
                                         val_4, gval_5);
        u32 mval_8 = 0u;
        if (res_7 != 0x0u) {
            mval_8 = val_6;
        } else {
            mval_8 = 0x0u;
        }
        mval_9 = mval_8;
    }
    if (!(mval_9 == 0x0u)) {
        if (!((mval_9 + 0x4u) == 0x0u)) {
            u32 val_10 = detail::readField<u32>(detail::globalPtr((mval_9 + 0x4u)), 0x78);
            u32 val_11 = detail::readField<u32>(self, 0x0);
            u32 mval_14 = 0u;
            if (static_cast<s32>(val_10) > static_cast<s32>(0x0u)) {
                mval_14 = val_10;
            } else {
                botw::abi::call<void>(0x0379888cu, val_11, (mval_9 + 0x4u), 0x0u);
                u32 val_13 = detail::readField<u32>(detail::globalPtr((mval_9 + 0x4u)), 0x78);
                mval_14 = val_13;
            }
            detail::writeField<u32>(detail::globalPtr((mval_9 + 0x4u)), 0x78, (mval_14 + 0x1u));
        }
    }
    u32 val_15 = detail::readField<u32>(self, 0x0);
    u32 res_16 = botw::abi::call<u32>(0x037966a8u, val_15);
    if (!(res_16 == 0x0u)) {
        f32 fval_17 = detail::readField<f32>(detail::globalPtr(res_16), 0xe0);
        detail::writeField<f32>(self, 0x68, fval_17);
    }
}
BOTW_EXPORT(0x021f44d4, &action_ForkASTrgTurnGround_enter__021f44d4);

void action_ForkCapsuleWindFollow_enter__021f858c(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_4);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fmv_12 = 0.0f;
    f32 fmv_13 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                    static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_12 = fval_7;
        fmv_13 = fval_6;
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
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_10 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))))))))) *
                        0.5f))));
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_8 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))))))))) *
                        0.5f))));
        fmv_12 = static_cast<f32>(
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
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))))))))) *
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                      static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))))))))) *
                    0.5f)));
        fmv_13 = fval_11;
    }
    if (static_cast<f64>(fmv_13) != static_cast<f64>(0.0f)) {
    } else {
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        if (static_cast<f64>(fval_14) != static_cast<f64>(0.0f)) {
        } else {
            if (static_cast<f64>(fmv_12) != static_cast<f64>(0.0f)) {
            } else {
                f32 gfval_15 = detail::readGlobal<f32>(0x10549df4u);
                f32 gfval_16 = detail::readGlobal<f32>(0x10549df8u);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_15);
                f32 gfval_17 = detail::readGlobal<f32>(0x10549dfcu);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_16);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_17);
            }
        }
    }
    botw::abi::call<void>(0x021f8b1cu, detail::addOffset(self, 0x84), 0x10549df4u,
                          detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_21 = detail::readField<u32>(self, 0x0);
    f32 fval_22 = detail::readField<f32>(self, 0x98);
    f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_21), 0x1fc);
    f32 fval_24 = detail::readField<f32>(self, 0x8c);
    f32 fval_25 = detail::readField<f32>(self, 0x9c);
    f32 fval_26 = detail::readField<f32>(self, 0xa0);
    f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_21), 0x1f8);
    f32 fval_28 = detail::readField<f32>(self, 0xa4);
    f32 fval_29 = detail::readField<f32>(self, 0x84);
    f32 fval_30 = detail::readField<f32>(self, 0x88);
    f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_21), 0x200);
    f32 fval_32 = detail::readField<f32>(detail::globalPtr(val_21), 0x1f8);
    f32 fval_33 = detail::readField<f32>(detail::globalPtr(val_21), 0x1fc);
    f32 fval_34 = detail::readField<f32>(self, 0x90);
    f32 fval_35 = detail::readField<f32>(self, 0x94);
    f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_21), 0x200);
    (void)detail::readField<f32>(detail::globalPtr(val_21), 0x204);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x1c,
        static_cast<f32>(std::fma(static_cast<f64>(fval_31), static_cast<f64>(fval_28),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_27), static_cast<f64>(fval_24),
                                      static_cast<f64>(static_cast<f32>(fval_23 * fval_22))))))));
    f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_21), 0x204);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x14,
        static_cast<f32>(std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_36),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_34), static_cast<f64>(fval_33),
                                      static_cast<f64>(static_cast<f32>(fval_29 * fval_32))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x18,
        static_cast<f32>(std::fma(static_cast<f64>(fval_26), static_cast<f64>(fval_36),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_35), static_cast<f64>(fval_33),
                                      static_cast<f64>(static_cast<f32>(fval_30 * fval_32))))))));
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_38);
    f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_21), 0x20c);
    f32 fval_40 = detail::readField<f32>(detail::globalPtr(val_21), 0x208);
    f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_21), 0x208);
    f32 fval_42 = detail::readField<f32>(detail::globalPtr(val_21), 0x20c);
    f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_21), 0x210);
    f32 fval_44 = detail::readField<f32>(detail::globalPtr(val_21), 0x210);
    (void)detail::readField<f32>(detail::globalPtr(val_21), 0x214);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x2c,
        static_cast<f32>(std::fma(static_cast<f64>(fval_43), static_cast<f64>(fval_28),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_40), static_cast<f64>(fval_24),
                                      static_cast<f64>(static_cast<f32>(fval_39 * fval_22))))))));
    f32 fval_46 = detail::readField<f32>(detail::globalPtr(val_21), 0x214);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x24,
        static_cast<f32>(std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_44),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_34), static_cast<f64>(fval_42),
                                      static_cast<f64>(static_cast<f32>(fval_29 * fval_41))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x28,
        static_cast<f32>(std::fma(static_cast<f64>(fval_26), static_cast<f64>(fval_44),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_35), static_cast<f64>(fval_42),
                                      static_cast<f64>(static_cast<f32>(fval_30 * fval_41))))))));
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_46);
    f32 fval_47 = detail::readField<f32>(detail::globalPtr(val_21), 0x21c);
    f32 fval_48 = detail::readField<f32>(detail::globalPtr(val_21), 0x218);
    f32 fval_49 = detail::readField<f32>(detail::globalPtr(val_21), 0x218);
    f32 fval_50 = detail::readField<f32>(detail::globalPtr(val_21), 0x21c);
    f32 fval_51 = detail::readField<f32>(detail::globalPtr(val_21), 0x220);
    u32 val_52 = detail::readField<u32>(self, 0x10);
    u32 val_53 = detail::readField<u32>(self, 0x18);
    u32 val_54 = detail::readField<u32>(self, 0x14);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x3c,
        static_cast<f32>(std::fma(static_cast<f64>(fval_51), static_cast<f64>(fval_28),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_48), static_cast<f64>(fval_24),
                                      static_cast<f64>(static_cast<f32>(fval_47 * fval_22))))))));
    f32 fval_55 = detail::readField<f32>(detail::globalPtr(val_21), 0x224);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x34,
        static_cast<f32>(std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_51),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_34), static_cast<f64>(fval_50),
                                      static_cast<f64>(static_cast<f32>(fval_29 * fval_49))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x38,
        static_cast<f32>(std::fma(static_cast<f64>(fval_26), static_cast<f64>(fval_51),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_35), static_cast<f64>(fval_50),
                                      static_cast<f64>(static_cast<f32>(fval_30 * fval_49))))))));
    detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_55);
    f32 fval_56 = detail::readField<f32>(detail::globalPtr(val_52), 0x0);
    f32 fval_57 = detail::readField<f32>(detail::globalPtr(val_21), 0x278);
    f32 fval_58 = detail::readField<f32>(detail::globalPtr(val_53), 0x0);
    f32 fval_59 = detail::readField<f32>(detail::globalPtr(val_54), 0x0);
    botw::abi::call<void>(0x0362bd1cu, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x14), fval_58,
                          static_cast<f32>(fval_56 * fval_57), fval_59);
}
BOTW_EXPORT(0x021f858c, &action_ForkCapsuleWindFollow_enter__021f858c);

void action_ForkChemicalChuchuAttack_enter__021f9828(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02216f80u, self);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<f32>(self, 0x6c, 0.0f);
}
BOTW_EXPORT(0x021f9828, &action_ForkChemicalChuchuAttack_enter__021f9828);

void action_ForkFlyToTargetDirect_enter__02204850(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fres_1 = botw::abi::call<f32>(0x0223174cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    f32 fres_3 = botw::abi::call<f32>(0x03c6fcf0u, (val_2 + 0x25cu), fres_1);
    u8 flag_4 = detail::readField<u8>(self, 0xb);
    detail::writeField<f32>(self, 0x34, fres_3);
    detail::writeField<f32>(self, 0x38, fres_3);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_4) | 0x4u)));
}
BOTW_EXPORT(0x02204850, &action_ForkFlyToTargetDirect_enter__02204850);

void action_ForkForceIgniteCarriedActor_enter__022060f4(ksys::act::ai::ActionBase* self,
                                                        ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0221d9f4u, self);
    detail::writeField<u8>(self, 0x20, static_cast<u8>(0x0u));
    detail::vcallWithThis<void>(self, 0x24, 0x44, detail::addOffset(self, 0x1c), params);
}
BOTW_EXPORT(0x022060f4, &action_ForkForceIgniteCarriedActor_enter__022060f4);

void action_ForkHoverKeepRotateTurn_enter__0220e51c(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0221018cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
    botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x4c), res_3,
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x0220e51c, &action_ForkHoverKeepRotateTurn_enter__0220e51c);

void action_ForkIgniteCarriedActor_enter__0220e938(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0221d9f4u, self);
    detail::writeField<u8>(self, 0x1c, static_cast<u8>(0x0u));
    detail::vcallWithThis<void>(self, 0x20, 0x44, detail::addOffset(self, 0x18), params);
}
BOTW_EXPORT(0x0220e938, &action_ForkIgniteCarriedActor_enter__0220e938);

void action_ForkLodTimer_enter__0221153c(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0221d9f4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    if (static_cast<s32>(val_3) <= static_cast<s32>(0x0u)) {
        detail::writeField<f32>(self, 0x24, -1.0f);
        detail::writeField<f32>(self, 0x20, -1.0f);
        detail::writeField<f32>(self, 0x28, 0.0f);
        botw::abi::call<void>(0x0221da90u, self);
        return;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_3 ^ 0x80000000u));
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(self, 0x24, static_cast<f32>((dval_4 - 4503601774854144.0)));
        detail::writeField<f32>(self, 0x20, static_cast<f32>((dval_4 - 4503601774854144.0)));
        detail::writeField<f32>(self, 0x28, -1.0f);
        return;
    }
}
BOTW_EXPORT(0x0221153c, &action_ForkLodTimer_enter__0221153c);

void action_ForkNeckRotateDynPosBasic_enter__02214e74(ksys::act::ai::ActionBase* self,
                                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
}
BOTW_EXPORT(0x02214e74, &action_ForkNeckRotateDynPosBasic_enter__02214e74);

void action_ForkNoHitGroundCrawl_enter__022159f8(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x264);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x25c);
    f32 fmv_4 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(std::fma(
              static_cast<f64>(fval_3), static_cast<f64>(fval_3),
              static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))) > static_cast<f64>(0.0f))) {
        fmv_4 = 0.0f;
    } else {
        fmv_4 = static_cast<f32>(
            static_cast<f32>(-std::fma(
                static_cast<f64>(static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                   static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) *
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                   static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))))),
                static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                             static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))),
                -static_cast<f64>(3.0f))) *
            static_cast<f32>(
                static_cast<f32>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                               std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                        static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) *
                0.5f));
    }
    u8 flag_5 = detail::readField<u8>(self, 0xb);
    detail::writeField<f32>(
        self, 0x1c,
        static_cast<f32>(fmv_4 * static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))));
    detail::writeField<f32>(
        self, 0x20,
        static_cast<f32>(fmv_4 * static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))));
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_5) | 0x4u)));
}
BOTW_EXPORT(0x022159f8, &action_ForkNoHitGroundCrawl_enter__022159f8);

void action_ForkOctarockEnterReloadWig_enter__02218f84(ksys::act::ai::ActionBase* self,
                                                       ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0221d9f4u, self);
    detail::writeField<u8>(self, 0x24, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0x1c, static_cast<u8>(0x0u));
    detail::vcallWithThis<void>(self, 0x28, 0x44, detail::addOffset(self, 0x20), params);
}
BOTW_EXPORT(0x02218f84, &action_ForkOctarockEnterReloadWig_enter__02218f84);

void action_ForkOnEnterWeaponUse_enter__02219860(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    botw::abi::call<void>(0x0294caa0u, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
    u8 flag_6 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_6) | 0x4u)));
}
BOTW_EXPORT(0x02219860, &action_ForkOnEnterWeaponUse_enter__02219860);

void action_ForkOnLeaveChildDelete_enter__02219bd4(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
}
BOTW_EXPORT(0x02219bd4, &action_ForkOnLeaveChildDelete_enter__02219bd4);

void action_ForkTurn_enter__02226ed8(ksys::act::ai::ActionBase* self,
                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x80u>> stack_buf{};
    detail::vcallAt<void>(self, 0xc, 0x11c, detail::addOffset(stack_buf.ptr(), 0x30));
    f32 fres_2 = detail::vcallAt<f32>(self, 0xc, 0x124, detail::addOffset(self, 0x70));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_6);
    f32 fres_7 = botw::abi::call<f32>(0x03c6fcf0u, (val_3 + 0x268u), fres_2);
    detail::writeField<f32>(self, 0x40, fres_7);
    detail::writeField<f32>(self, 0x44, fres_7);
    botw::abi::call<void>(0x02b816e8u, detail::addOffset(self, 0x4c), val_3);
    u32 val_9 = detail::readField<u32>(self, 0x78);
    u32 val_10 = detail::readField<u32>(self, 0x70);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_9);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_10);
    u32 val_12 = detail::readField<u32>(self, 0x74);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_12);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_11 - fval_13));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_14 - fval_16));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_15 - fval_17));
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                      static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_22 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_19 * fval_19))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_19 * fval_19))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_19 * fval_19))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_23 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_19 * fval_19))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_19 * fval_19))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_19 * fval_19))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_24 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_19 * fval_19))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_19 * fval_19))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_19 * fval_19))))))))))) *
                        0.5f))));
    }
    f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_3), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_25);
    f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_3), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_26);
    f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_3), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_27);
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14));
    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                      static_cast<f64>(static_cast<f32>(fval_29 * fval_29)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_32 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_29 * fval_29))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_29 * fval_29))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                static_cast<f64>(static_cast<f32>(fval_29 * fval_29)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                    static_cast<f64>(static_cast<f32>(fval_29 * fval_29))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_33 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_29 * fval_29))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_29 * fval_29))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                static_cast<f64>(static_cast<f32>(fval_29 * fval_29)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                    static_cast<f64>(static_cast<f32>(fval_29 * fval_29))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_34 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_29 * fval_29))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_29 * fval_29))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                static_cast<f64>(static_cast<f32>(fval_29 * fval_29)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_30), static_cast<f64>(fval_30),
                                    static_cast<f64>(static_cast<f32>(fval_29 * fval_29))))))))))) *
                        0.5f))));
    }
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x2c);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x40);
    u32 val_37 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    botw::abi::call<void>(0x03713060u, val_37, 0x9u);
    u32 val_38 = detail::readField<u32>(self, 0x38);
    u8 flag_39 = detail::readField<u8>(detail::globalPtr(val_38), 0x0);
    if (!(static_cast<u32>(flag_39) == 0x0u)) {
        u8 flag_40 = detail::readField<u8>(self, 0xb);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_40) | 0x4u)));
    }
}
BOTW_EXPORT(0x02226ed8, &action_ForkTurn_enter__02226ed8);

void action_FreeMoveToTarget_enter__0222f1fc(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0222a860u, self);
    u32 val_1 = detail::readField<u32>(self, 0x74);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(
        self, 0x80, static_cast<f32>(static_cast<f32>((dval_3 - 4503601774854144.0)) + 0.5f));
    detail::writeField<f32>(
        self, 0x84, static_cast<f32>(static_cast<f32>((dval_3 - 4503601774854144.0)) + 0.5f));
    detail::writeField<f32>(self, 0x88, -1.0f);
}
BOTW_EXPORT(0x0222f1fc, &action_FreeMoveToTarget_enter__0222f1fc);

void action_FreeMoveToTargetInWataer_enter__0222fc14(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0222f1fcu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (res_3 != 0x0u) {
        u32 val_4 = detail::readField<u32>(self, 0xa4);
        u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        if (!(static_cast<u32>(flag_5) == 0x0u)) {
            u32 val_6 = detail::readField<u32>(self, 0x0);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x200);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_7);
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x210);
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_8);
            f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_6), 0x220);
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_10);
            u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_11);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_9);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_12);
            botw::abi::call<void>(0x0344a29cu, res_3, detail::addOffset(stack_buf.ptr(), 0x14));
        }
        u32 val_13 = detail::readField<u32>(self, 0x0);
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_13), 0x200);
        detail::writeField<f32>(self, 0xa8, fval_14);
        f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_13), 0x210);
        detail::writeField<f32>(self, 0xac, fval_15);
        f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_13), 0x220);
        detail::writeField<f32>(self, 0xb0, fval_16);
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x0222fc14, &action_FreeMoveToTargetInWataer_enter__0222fc14);

void action_FreezedInIceWeapon_enter__02232c20(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1005d380u);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 res_3 = botw::abi::call<u32>(0x0370d704u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x037946f0u, self, 0x1005d380u, 0x0u, 0x0u, 0x0u, -1.0f);
    }
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x3a0);
    u32 mval_9 = 0u;
    if (val_6 == 0x0u) {
        mval_9 = val_5;
    } else {
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_6), 0x10, (val_7 | 0x20000u));
        u32 val_8 = detail::readField<u32>(self, 0x0);
        mval_9 = val_8;
    }
    u32 val_10 = detail::readField<u32>(detail::globalPtr(mval_9), 0xf4);
    u32 mval_13 = 0u;
    if (val_10 == 0x0u) {
        mval_13 = mval_9;
    } else {
        botw::abi::call<void>(0x03485f68u, val_10);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        mval_13 = val_12;
    }
    botw::abi::call<void>(0x0339de98u, mval_13);
    u32 val_14 = detail::readField<u32>(self, 0x0);
    u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x398);
    if (!(val_15 == 0x0u)) {
        u32 val_16 = detail::readField<u32>(detail::globalPtr(val_14), 0x398);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x90);
        detail::writeField<u32>(detail::globalPtr(val_16), 0x90, (val_17 | 0x800u));
    }
}
BOTW_EXPORT(0x02232c20, &action_FreezedInIceWeapon_enter__02232c20);

void action_GanonChangeState_enter__0223f0ec(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    botw::abi::call<void>(0x037946f0u, self, 0x1005f808u, 0x0u, 0x0u, 0x0u, -1.0f);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    detail::writeField<f32>(self, 0x4c, gfval_2);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x50, gfval_3);
    f32 gfval_5 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(self, 0x54, gfval_5);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_4);
    if (!(res_6 == 0x0u)) {
        botw::abi::call<void>(0x0344a2d0u, res_6, 0x10549de8u);
        botw::abi::call<void>(0x03448a5cu, res_6, 0x0u);
    }
    u32 val_9 = detail::readField<u32>(self, 0x0);
    u32 res_10 = botw::abi::call<u32>(0x02b757a8u, val_9);
    if (!(res_10 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1005f810u);
        u32 res_11 =
            botw::abi::call<u32>(0x0318d85cu, res_10, detail::addOffset(stack_buf.ptr(), 0x14));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, res_11);
        f32 gfval_12 = detail::readGlobal<f32>(0x104aec7cu);
        f32 gfval_13 = detail::readGlobal<f32>(0x104aec80u);
        f32 gfval_14 = detail::readGlobal<f32>(0x104aec78u);
        f32 gfval_15 = detail::readGlobal<f32>(0x104aec74u);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, gfval_12);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, gfval_15);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, gfval_13);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, gfval_14);
        botw::abi::call<void>(0x0318e3a8u, res_10, detail::addOffset(stack_buf.ptr(), 0x1c),
                              detail::addOffset(stack_buf.ptr(), 0xc));
        botw::abi::call<void>(0x0318e4a0u, res_10, detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0xc));
        botw::abi::call<void>(0x0318e594u, res_10, detail::addOffset(stack_buf.ptr(), 0x24),
                              detail::addOffset(stack_buf.ptr(), 0xc));
        botw::abi::call<void>(0x0318e628u, res_10, detail::addOffset(stack_buf.ptr(), 0x28),
                              detail::addOffset(stack_buf.ptr(), 0xc));
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1005f800u);
        u32 res_20 =
            botw::abi::call<u32>(0x0318d85cu, res_10, detail::addOffset(stack_buf.ptr(), 0x14));
        detail::writeField<u32>(stack_buf.ptr(), 0x8, res_20);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x5u);
        botw::abi::call<void>(0x0318dd28u, res_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x3u);
        botw::abi::call<void>(0x0318dd6cu, res_10);
        f32 gfval_23 = detail::readGlobal<f32>(0x104aec8cu);
        f32 gfval_24 = detail::readGlobal<f32>(0x104aec84u);
        f32 gfval_25 = detail::readGlobal<f32>(0x104aec88u);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, gfval_24);
        f32 gfval_26 = detail::readGlobal<f32>(0x104aec90u);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, gfval_23);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, gfval_26);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, gfval_25);
        botw::abi::call<void>(0x0318e3a8u, res_10, detail::addOffset(stack_buf.ptr(), 0x2c),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0318e4a0u, res_10, detail::addOffset(stack_buf.ptr(), 0x30),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0318e594u, res_10, detail::addOffset(stack_buf.ptr(), 0x34),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0318e628u, res_10, detail::addOffset(stack_buf.ptr(), 0x38),
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 val_30 = detail::readField<u32>(self, 0x0);
    f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_30), 0x204);
    detail::writeField<f32>(self, 0x1c, fval_31);
    f32 fval_32 = detail::readField<f32>(detail::globalPtr(val_30), 0x214);
    detail::writeField<f32>(self, 0x20, fval_32);
    f32 fval_33 = detail::readField<f32>(detail::globalPtr(val_30), 0x224);
    detail::writeField<f32>(self, 0x18, 0.100000001f);
    detail::writeField<f32>(self, 0x24, fval_33);
    detail::writeField<u8>(self, 0x14, static_cast<u8>(0x0u));
    u32 gval_34 = detail::readGlobal<u32>(0x10488f34u);
    if (!(gval_34 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10488f34u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488f38u), 0x0, 0x1005f7e4u);
    }
    if (!(val_30 == 0x0u)) {
        u32 res_35 = detail::vcallAt<u32>(detail::globalPtr(val_30), 0xe8, 0xc, 0x10488f38u);
        if (!(res_35 == 0x0u)) {
            if (!(val_30 == 0x0u)) {
                u32 val_36 = detail::readField<u32>(detail::globalPtr(val_30), 0xea4);
                detail::writeField<u32>(detail::globalPtr(val_30), 0xea4, (val_36 | 0x8u));
            }
        }
    }
}
BOTW_EXPORT(0x0223f0ec, &action_GanonChangeState_enter__0223f0ec);

void action_GanonTurnOnWall_enter__0224b93c(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        return;
    } else {
        f32 fres_3 =
            detail::vcallAt<f32>(self, 0xc, 0x10c, detail::addOffset(stack_buf.ptr(), 0x20));
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                           static_cast<f64>(static_cast<f32>(
                               std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                        static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x28,
                static_cast<f32>(
                    fval_7 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                    static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_4 * fval_4))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x20,
                static_cast<f32>(
                    fval_8 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                    static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_4 * fval_4))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x24,
                static_cast<f32>(
                    fval_9 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_4 * fval_4))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                    static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_4 * fval_4))))))))))) *
                            0.5f))));
        }
        u32 val_12 = detail::readField<u32>(self, 0x0);
        f32 fres_13 = botw::abi::call<f32>(0x03c6fcf0u, (val_12 + 0x268u), fres_3);
        detail::writeField<f32>(self, 0x28, fres_13);
        u32 val_14 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(self, 0x2c, fres_13);
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x34), val_14);
        u32 val_16 = detail::readField<u32>(self, 0x24);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_17);
        u32 val_18 = detail::readField<u32>(detail::globalPtr(val_16), 0x4);
        u32 val_19 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_18);
        u32 val_20 = detail::readField<u32>(detail::globalPtr(val_16), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_20);
        f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_19), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_21);
        f32 fval_22 = detail::readField<f32>(detail::globalPtr(val_19), 0x214);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_22);
        f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_19), 0x224);
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_24);
        u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_25);
        u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_26);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_27);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_23 - fval_28));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_31 - fval_29));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_32 - fval_30));
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                 static_cast<f64>(static_cast<f32>(fval_34 * fval_34)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_37 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_34 * fval_34))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_34 * fval_34))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                    static_cast<f64>(static_cast<f32>(fval_34 * fval_34)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_34 * fval_34))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_38 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_34 * fval_34))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_34 * fval_34))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                    static_cast<f64>(static_cast<f32>(fval_34 * fval_34)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_34 * fval_34))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_39 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_34 * fval_34))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_34 * fval_34))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                    static_cast<f64>(static_cast<f32>(fval_34 * fval_34)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_36), static_cast<f64>(fval_36),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_34 * fval_34))))))))))) *
                            0.5f))));
        }
        u32 val_40 = detail::readField<u32>(self, 0x0);
        f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_40), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_41);
        f32 fval_42 = detail::readField<f32>(detail::globalPtr(val_40), 0x210);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_42);
        f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_40), 0x220);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_43);
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14));
        f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                 static_cast<f64>(static_cast<f32>(fval_45 * fval_45)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x1c,
                static_cast<f32>(
                    fval_48 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_45 * fval_45))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_45 * fval_45))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                    static_cast<f64>(static_cast<f32>(fval_45 * fval_45)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_45 * fval_45))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x14,
                static_cast<f32>(
                    fval_49 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_45 * fval_45))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_45 * fval_45))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                    static_cast<f64>(static_cast<f32>(fval_45 * fval_45)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_45 * fval_45))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x18,
                static_cast<f32>(
                    fval_50 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_45 * fval_45))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_45 * fval_45))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                    static_cast<f64>(static_cast<f32>(fval_45 * fval_45)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_47), static_cast<f64>(fval_47),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_45 * fval_45))))))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x48),
                              detail::addOffset(stack_buf.ptr(), 0x38),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x38);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x4c);
        u32 val_53 = detail::readField<u32>(self, 0x0);
        u32 val_54 = detail::readField<u32>(detail::globalPtr(val_53), 0x394);
        botw::abi::call<void>(0x03713060u, val_54, 0x9u);
        botw::abi::call<void>(0x037946f0u, self, 0x10060e38u, 0x0u, 0x0u, 0x0u, -1.0f);
        u32 val_55 = detail::readField<u32>(self, 0x20);
        u8 flag_56 = detail::readField<u8>(detail::globalPtr(val_55), 0x0);
        u8 flag_57 = detail::readField<u8>(self, 0xb);
        if (static_cast<u32>(flag_56) == 0x0u) {
            detail::writeField<u8>(self, 0xb,
                                   static_cast<u8>((static_cast<u32>(flag_57) & 0xfffffffbu)));
            return;
        } else {
            detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_57) | 0x4u)));
            return;
        }
    }
}
BOTW_EXPORT(0x0224b93c, &action_GanonTurnOnWall_enter__0224b93c);

void action_GearStop_enter__0224e8c0(ksys::act::ai::ActionBase* self,
                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        f32 fres_3 =
            botw::abi::call<f32>(0x03488be0u, detail::addOffset(stack_buf.ptr(), 0x8), val_2);
        f32 fres_4 =
            botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x8), fres_3);
        detail::writeField<f32>(self, 0x1c, fres_4);
        detail::writeField<f32>(self, 0x18, fres_4);
    }
    botw::abi::call<void>(0x0339a0c4u, val_1);
}
BOTW_EXPORT(0x0224e8c0, &action_GearStop_enter__0224e8c0);

void action_GelJumpBase_enter__022502b0(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::vcallWithThis<void>(self, 0x2c, 0x1c, detail::addOffset(self, 0x28));
    u32 val_2 = detail::readField<u32>(self, 0x28);
    botw::abi::call<void>(0x037946f0u, self, val_2, 0x0u, 0x0u, 0x0u, -1.0f);
    detail::writeField<u32>(self, 0x34, 0x0u);
    f32 fres_4 = botw::abi::call<f32>(0x02b7f998u, detail::addOffset(self, 0x38), val_1);
    f32 fres_5 = botw::abi::call<f32>(0x03c6fcf0u, (val_1 + 0x268u), fres_4);
    detail::writeField<f32>(self, 0x84, fres_5);
    detail::writeField<f32>(self, 0x80, fres_5);
    u32 gval_6 = detail::readGlobal<u32>(0x10486b28u);
    if (!(gval_6 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486b28u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486b24u), 0x0, 0x10061be4u);
    }
    if (!(val_1 == 0x0u)) {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0xc, 0x10486b24u);
        if (!(res_7 == 0x0u)) {
            if (!(val_1 == 0x0u)) {
                botw::abi::call<void>(0x03c6fe5cu, (val_1 + 0xec4u),
                                      detail::addOffset(stack_buf.ptr(), 0x8));
                botw::abi::call<void>(0x02b7f99cu, detail::addOffset(self, 0x5c),
                                      detail::addOffset(stack_buf.ptr(), 0x8));
                u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_1), 0xfb8);
                detail::writeField<u8>(detail::globalPtr(val_1), 0xfb8,
                                       static_cast<u8>((static_cast<u32>(flag_9) | 0x1u)));
                detail::writeField<f32>(detail::globalPtr(val_1), 0xf6c, 0.800000012f);
                detail::writeField<f32>(detail::globalPtr(val_1), 0xf68, 0.800000012f);
            }
        }
    }
}
BOTW_EXPORT(0x022502b0, &action_GelJumpBase_enter__022502b0);

void action_GetCapturedActor_enter__0225276c(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x037946f0u, self, 0x100621e4u, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3715ea8u);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    botw::abi::call<void>(0x0370e720u, val_2, 0x0u, 0x0u, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x022532c0u, self);
}
BOTW_EXPORT(0x0225276c, &action_GetCapturedActor_enter__0225276c);

void action_GiantArmorElectric_enter__02258728(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02257a2cu, self);
    u32 val_1 = detail::readField<u32>(self, 0x38);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x3c, static_cast<f32>((dval_3 - 4503601774854144.0)));
}
BOTW_EXPORT(0x02258728, &action_GiantArmorElectric_enter__02258728);

void action_GraveAttack_enter__0226a684(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x20);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x274, 1.0f);
    detail::writeField<f32>(
        detail::globalPtr(val_4), 0x278,
        static_cast<f32>(1.0f / static_cast<f32>((dval_3 - 4503601774854144.0))));
    detail::writeField<f32>(detail::globalPtr(val_4), 0x27c, 1.0f);
    u32 val_5 = detail::readField<u32>(self, 0x14);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, (val_6 ^ 0x80000000u));
    f64 dval_7 = detail::readField<f64>(stack_buf.ptr(), 0x20);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x1c, static_cast<f32>((dval_7 - 4503601774854144.0)));
    u32 res_9 = botw::abi::call<u32>(0x02c199c0u, val_8);
    u32 val_10 = detail::readField<u32>(self, 0x10);
    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffffffu);
    botw::abi::call<void>(0x02c14f90u, res_9, 0x2000u, 0x400cu, val_11, 0x3e8u, 0x270fu, 0x1u, 0x5u,
                          0.0f);
    u32 val_13 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10067490u);
    botw::abi::call<void>(0x02c19ac4u, val_13, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263910u);
    u32 val_15 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10067490u);
    botw::abi::call<void>(0x02c19ee0u, val_15, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
}
BOTW_EXPORT(0x0226a684, &action_GraveAttack_enter__0226a684);

void action_GuardianAimBeamWithAS_enter__0226d834(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0226cfd8u, self);
    detail::vcallWithThis<void>(self, 0xe0, 0x1c, detail::addOffset(self, 0xdc));
    u32 val_1 = detail::readField<u32>(self, 0xdc);
    botw::abi::call<void>(0x037946f0u, self, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(self, 0xd8);
    detail::writeField<u8>(self, 0xe4, static_cast<u8>(0x0u));
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<u32>(flag_3) == 0x0u)) {
        u8 flag_4 = detail::readField<u8>(self, 0xb);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_4) | 0x4u)));
    }
}
BOTW_EXPORT(0x0226d834, &action_GuardianAimBeamWithAS_enter__0226d834);

void action_GuardianMiniLineBeam_enter__02272c5c(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023ba388u, self);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x30));
    u32 val_2 = detail::readField<u32>(self, 0x2c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_3 ^ 0x80000000u));
    f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x3c, static_cast<f32>((dval_4 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x40, static_cast<f32>((dval_4 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x44, -1.0f);
}
BOTW_EXPORT(0x02272c5c, &action_GuardianMiniLineBeam_enter__02272c5c);

void action_GuardianMiniNeckSpinBeam_enter__02273c9c(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021125c4u, self);
    u32 val_2 = detail::readField<u32>(self, 0xfc);
    detail::writeField<f32>(self, 0x108, 0.0f);
    detail::writeField<f32>(self, 0x10c, 6.28318548f);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, (val_3 ^ 0x80000000u));
    f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x18);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(
        self, 0x10c,
        static_cast<f32>(6.28318548f * static_cast<f32>((dval_4 - 4503601774854144.0))));
    f32 fres_6 = botw::abi::call<f32>(0x02950a18u, val_5);
    detail::writeField<f32>(self, 0x110, fres_6);
    u32 res_7 = botw::abi::call<u32>(0x02273888u, self, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_7 == 0x0u)) {
        botw::abi::call<void>(0x02b144e4u, detail::addOffset(self, 0x64),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(self, 0x114, fval_8);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(self, 0x118, fval_9);
        detail::writeField<f32>(self, 0x11c, fval_10);
    }
}
BOTW_EXPORT(0x02273c9c, &action_GuardianMiniNeckSpinBeam_enter__02273c9c);

void action_GuardianSearch_enter__02277e94(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0226c9f4u, self);
    botw::abi::call<void>(0x037946f0u, self, 0x10069f00u, 0x1u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_3 ^ 0x80000000u));
    f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    u8 flag_5 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_5) | 0x4u)));
    detail::writeField<f32>(self, 0x14, static_cast<f32>((dval_4 - 4503601774854144.0)));
    u32 res_6 = botw::abi::call<u32>(0x0226cb04u, self);
    if (!(res_6 == 0x0u)) {
        u32 val_7 = detail::readField<u32>(self, 0x1c);
        u8 flag_8 = detail::readField<u8>(detail::globalPtr(val_7), 0x0);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(res_6), 0xe9c);
        u32 mval_10 = 0u;
        if (static_cast<u32>(flag_8) == 0x0u) {
            mval_10 = 0x1u;
        } else {
            mval_10 = 0x6u;
        }
        u32 mval_12 = 0u;
        if (mval_10 != val_9) {
            mval_12 = mval_10;
        } else {
            u32 mval_11 = 0u;
            if (mval_10 != 0x6u) {
                mval_11 = mval_10;
            } else {
                mval_11 = 0x7u;
            }
            mval_12 = mval_11;
        }
        botw::abi::call<void>(0x020411fcu, res_6, mval_12);
    }
}
BOTW_EXPORT(0x02277e94, &action_GuardianSearch_enter__02277e94);

void action_HideBarrelCarried_enter__0227a87c(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 gval_2 = detail::readGlobal<u32>(0x10486e54u);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486e54u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104893bcu), 0x0, 0x1006aaf4u);
    }
    if (!(val_3 == 0x0u)) {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xc, 0x14, 0x104893bcu);
        if (!(res_4 == 0x0u)) {
            if (!(val_3 == 0x0u)) {
                botw::abi::call<void>(0x03491ad0u, val_3);
                u32 val_6 = detail::readField<u32>(self, 0x104);
                u32 val_7 = detail::readField<u32>(self, 0x108);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_6);
                u32 val_8 = detail::readField<u32>(self, 0x10c);
                u32 val_9 = detail::readField<u32>(self, 0xf8);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_7);
                f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_9);
                u32 val_11 = detail::readField<u32>(self, 0xfc);
                u32 val_12 = detail::readField<u32>(self, 0x100);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_11);
                f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_12);
                u32 val_14 = detail::readField<u32>(self, 0xf4);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_8);
                f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
                if (!(static_cast<f64>(fval_13) < static_cast<f64>(fval_10))) {
                    detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                            static_cast<f32>(fval_10 + fval_15));
                    botw::abi::call<void>(0x03491a88u, val_3);
                } else {
                    detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                            static_cast<f32>(fval_13 + fval_15));
                    botw::abi::call<void>(0x03491a88u, val_3);
                }
            }
        }
    }
    botw::abi::call<void>(0x02132a6cu, self);
}
BOTW_EXPORT(0x0227a87c, &action_HideBarrelCarried_enter__0227a87c);

void action_HideHover_enter__0227ae2c(ksys::act::ai::ActionBase* self,
                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x1c);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(self, 0x14);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
    botw::abi::call<void>(0x02b62e68u, val_5, detail::addOffset(self, 0x38),
                          static_cast<u32>(flag_6),
                          ((((static_cast<u32>(flag_3) ^ static_cast<u32>(gflag_2))) == 0u
                                ? 32u
                                : static_cast<u32>(__builtin_clz(
                                      (static_cast<u32>(flag_3) ^ static_cast<u32>(gflag_2))))) >>
                           5u));
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x3b0);
    if (!(val_7 == 0x0u)) {
        u16 hval_8 = detail::readField<u16>(detail::globalPtr(val_7), 0x26);
        detail::writeField<u16>(detail::globalPtr(val_7), 0x26,
                                static_cast<u16>((static_cast<u32>(hval_8) | 0x1u)));
    }
    u32 val_9 = detail::readField<u32>(self, 0x10);
    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_10 ^ 0x80000000u));
    f64 dval_11 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<u8>(self, 0x44, static_cast<u8>(0x1u));
    u32 val_12 = detail::readField<u32>(self, 0x18);
    detail::writeField<u8>(self, 0x45, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x24, static_cast<f32>((dval_11 - 4503601774854144.0)));
    u8 flag_13 = detail::readField<u8>(detail::globalPtr(val_12), 0x0);
    if (!(static_cast<u32>(flag_13) == 0x0u)) {
        u8 flag_14 = detail::readField<u8>(self, 0xb);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_14) | 0x4u)));
    }
}
BOTW_EXPORT(0x0227ae2c, &action_HideHover_enter__0227ae2c);

void action_HideShootArrow_enter__0227b4a0(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023afb3cu, self);
    botw::abi::call<void>(0x0227b444u, self);
    detail::writeField<u8>(self, 0x90, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x0227b4a0, &action_HideShootArrow_enter__0227b4a0);

void action_HoldArrow_enter__0227bce8(ksys::act::ai::ActionBase* self,
                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    botw::abi::call<void>(0x0227bcc8u, self);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
    u8 flag_7 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_7) | 0x4u)));
}
BOTW_EXPORT(0x0227bce8, &action_HoldArrow_enter__0227bce8);

void action_HoldArrowBackWalk_enter__0227c240(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x0230b0ccu, self);
    botw::abi::call<void>(0x0227c220u, self);
    u32 val_3 = detail::readField<u32>(self, 0x88);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    botw::abi::call<void>(0x0294caa0u, val_4, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227c240, &action_HoldArrowBackWalk_enter__0227c240);

void action_HoldArrowTurn_enter__0227c880(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02438238u, self);
    botw::abi::call<void>(0x037946f0u, self, 0x1006b38cu, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(self, 0x60);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227c880, &action_HoldArrowTurn_enter__0227c880);

void action_HoldArrowWalk_enter__0227ceb4(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x022f89fcu, self);
    botw::abi::call<void>(0x037946f0u, self, 0x1006b528u, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(self, 0x90);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227ceb4, &action_HoldArrowWalk_enter__0227ceb4);

void action_HornUse_enter__0227e130(ksys::act::ai::ActionBase* self,
                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02195644u, self);
    u32 val_1 = detail::readField<u32>(self, 0x44);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x120, static_cast<f32>((dval_3 - 4503601774854144.0)));
}
BOTW_EXPORT(0x0227e130, &action_HornUse_enter__0227e130);

void action_HorseDie_enter__0227ed54(ksys::act::ai::ActionBase* self,
                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b62e04u, val_1);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0x41c);
    if (!(res_4 == 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(res_4), 0x100, 0x200u);
        botw::abi::call<void>(0x032fe034u, (res_4 + 0x8u), detail::addOffset(self, 0x18), 0x0u);
    }
    u32 val_6 = detail::readField<u32>(self, 0x0);
    u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0xe8, 0x30c);
    if (!(res_7 == 0x0u)) {
        botw::abi::call<void>(0x03195b04u, res_7);
        u32 gval_9 = detail::readGlobal<u32>(0x1048688cu);
        u32 val_10 = detail::readField<u32>(self, 0x0);
        if (!(gval_9 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68f0, 0x1006bb30u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x688c, 0x1u);
        }
        if (val_10 == 0x0u) {
            botw::abi::call<void>(0x02b17404u, res_7);
        } else {
            u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(val_10), 0xe8, 0xc, 0x104868f0u);
            if (!(res_11 != 0x0u)) {
                botw::abi::call<void>(0x02b17404u, res_7);
            }
        }
    }
    u32 gval_12 = detail::readGlobal<u32>(0x1048688cu);
    u32 val_13 = detail::readField<u32>(self, 0x0);
    if (!(gval_12 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68f0, 0x1006bb30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x688c, 0x1u);
    }
    u32 mval_16 = 0u;
    if (val_13 == 0x0u) {
        mval_16 = 0x0u;
    } else {
        u32 res_14 = detail::vcallAt<u32>(detail::globalPtr(val_13), 0xe8, 0xc, 0x104868f0u);
        u32 mval_15 = 0u;
        if (res_14 != 0x0u) {
            mval_15 = val_13;
        } else {
            mval_15 = 0x0u;
        }
        mval_16 = mval_15;
    }
    if (!(mval_16 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        u8 flag_17 = detail::readField<u8>(detail::globalPtr(mval_16), 0x768);
        (void)detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u8>(detail::globalPtr(mval_16), 0x768,
                               static_cast<u8>((static_cast<u32>(flag_17) | 0x8u)));
        detail::writeField<f32>(detail::globalPtr(mval_16), 0x73c, 1.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x4u);
        u8 flag_19 = detail::readField<u8>(detail::globalPtr(mval_16), 0x768);
        (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u8>(detail::globalPtr(mval_16), 0x768,
                               static_cast<u8>((static_cast<u32>(flag_19) | 0x10u)));
    }
    detail::writeField<u32>(self, 0x24, 0xffffffffu);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<u8>(self, 0x2c, static_cast<u8>(0x1u));
}
BOTW_EXPORT(0x0227ed54, &action_HorseDie_enter__0227ed54);

void action_HorseRideArrowReload_enter__022958e0(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02296ad4u, self);
    detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
    u32 val_3 = detail::readField<u32>(self, 0x20);
    botw::abi::call<void>(0x02296894u, self, val_3);
    u32 val_5 = detail::readField<u32>(self, 0x18);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_6, val_7, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x022958e0, &action_HorseRideArrowReload_enter__022958e0);

void action_HorseRideAttack_enter__022961e0(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022989d4u, self);
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0x38, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) & 0xfffffffbu)));
}
BOTW_EXPORT(0x022961e0, &action_HorseRideAttack_enter__022961e0);

void action_HorseRideLookWait_enter__022989d4(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02296ad4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<u32>(flag_4) == static_cast<u32>(gflag_3))) {
        detail::vcallWithThis<void>(self, 0x20, 0x1c, detail::addOffset(self, 0x1c));
        u32 val_6 = detail::readField<u32>(self, 0x1c);
        botw::abi::call<void>(0x02296894u, self, val_6);
    }
    u8 flag_7 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_7) | 0x4u)));
}
BOTW_EXPORT(0x022989d4, &action_HorseRideLookWait_enter__022989d4);

void action_HorseRodeo_enter__0229d74c(ksys::act::ai::ActionBase* self,
                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x41c);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    botw::abi::call<void>(0x03713060u, val_4, 0x1u);
    if (res_2 == 0x0u) {
        botw::abi::call<void>(0x032fe034u, (res_2 + 0x8u), 0x1054d640u, 0x0u);
    } else {
        u32 val_7 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
        if (((val_7 >> 11u) & 0x1u) == 0x0u) {
            botw::abi::call<void>(0x032fe034u, (res_2 + 0x8u), 0x1054d640u, 0x0u);
        } else {
            botw::abi::call<void>(0x032fe034u, (res_2 + 0x8u), 0x1054d628u, 0x0u);
        }
    }
    u32 gval_12 = detail::readGlobal<u32>(0x1046fefcu);
    u32 val_13 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1006f8f4u);
    botw::abi::call<void>(0x034de3d0u, gval_12, detail::addOffset(stack_buf.ptr(), 0x8),
                          (val_13 + 0x4u));
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u8>(self, 0x14, static_cast<u8>(0x1u));
}
BOTW_EXPORT(0x0229d74c, &action_HorseRodeo_enter__0229d74c);

void action_HoverPredictVacuumShoot_enter__022a0a20(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02361c78u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (res_3 != 0x0u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0xb0), res_3,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x022a0a20, &action_HoverPredictVacuumShoot_enter__022a0a20);

void action_HoverTurn_enter__022a0dfc(ksys::act::ai::ActionBase* self,
                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02438238u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x6c), res_3,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_4 = detail::readField<u32>(self, 0x64);
        u8 gflag_5 = detail::readGlobal<u8>(0x10263a00u);
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        if (!(static_cast<u32>(flag_6) == static_cast<u32>(gflag_5))) {
            detail::vcallWithThis<void>(self, 0x68, 0x1c, detail::addOffset(self, 0x64));
            u32 val_7 = detail::readField<u32>(self, 0x60);
            u32 val_8 = detail::readField<u32>(self, 0x64);
            u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_7), 0x0);
            botw::abi::call<void>(0x037946f0u, self, val_8, static_cast<u32>(flag_9), 0x0u, 0x0u,
                                  -1.0f);
        }
    }
}
BOTW_EXPORT(0x022a0dfc, &action_HoverTurn_enter__022a0dfc);

void action_HuntingDead_enter__022a1464(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10070840u);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    botw::abi::call<void>(0x0370dcf8u, val_2, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u,
                          0x1u);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 res_5 = botw::abi::call<u32>(0x037966a8u, val_4);
    if (res_5 == 0x0u) {
        detail::setFailed(self);
    } else {
        botw::abi::call<void>(0x022a1364u, self, res_5);
        botw::abi::call<void>(0x03448b44u, res_5, 0.0f);
        botw::abi::call<void>(0x0344afc8u, res_5, 0x10549dd0u);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_5), 0x7c);
        detail::writeField<f32>(self, 0x24, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(res_5), 0x8c);
        u32 val_10 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(self, 0x28, fval_9);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_5), 0x9c);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<f32>(self, 0x2c, fval_11);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10070840u);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_10), 0x394);
        u32 res_13 =
            botw::abi::call<u32>(0x0370d704u, val_12, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!((res_13 ^ 0x1u) == 0x0u)) {
            detail::setFailed(self);
        }
    }
}
BOTW_EXPORT(0x022a1464, &action_HuntingDead_enter__022a1464);

void action_IgniteGrabAndShoot_enter__022a3528(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0x34, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) & 0xfffffffbu)));
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::vcallWithThis<void>(self, 0x38, 0x44, detail::addOffset(self, 0x30));
    botw::abi::call<void>(0x037946f0u, self, 0x10070f1cu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x022a3528, &action_IgniteGrabAndShoot_enter__022a3528);

void action_InCarryBox_enter__022a7f6c(ksys::act::ai::ActionBase* self,
                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    detail::writeField<u8>(detail::globalPtr(val_1), 0x0, static_cast<u8>(0x1u));
    u32 val_2 = detail::readField<u32>(self, 0x14);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 gval_4 = detail::readGlobal<u32>(0x104636b0u);
    if (val_2 != 0x0u) {
        botw::abi::call<void>(0x0379c1b4u, val_3, 0x25u, 0x1u);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x3b0);
        if (!(val_6 == 0x0u)) {
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x10);
            detail::writeField<u32>(detail::globalPtr(val_6), 0x10, (val_7 | 0x40u));
        }
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
        u32 mval_11 = 0u;
        if (val_8 == 0x0u) {
            mval_11 = 0x0u;
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10071be0u);
            u32 res_9 =
                botw::abi::call<u32>(0x0370d704u, val_8, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 mval_10 = 0u;
            if (res_9 == 0x0u) {
                mval_10 = 0x0u;
            } else {
                mval_10 = 0x1u;
            }
            mval_11 = mval_10;
        }
        if (!(mval_11 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10071be0u);
            botw::abi::call<void>(0x0370dcf8u, val_8, detail::addOffset(stack_buf.ptr(), 0x10),
                                  0x0u, 0x0u, 0x1u);
        }
        return;
    } else {
        if (gval_4 == 0x0u) {
            detail::setFailed(self);
            return;
        } else {
            u32 res_12 = botw::abi::call<u32>(0x02a11b50u, gval_4, val_3);
            detail::writeField<u32>(self, 0x14, res_12);
            if (res_12 != 0x0u) {
                botw::abi::call<void>(0x0379c1b4u, val_3, 0x25u, 0x1u);
                u32 val_14 = detail::readField<u32>(detail::globalPtr(val_3), 0x3b0);
                if (!(val_14 == 0x0u)) {
                    u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x10);
                    detail::writeField<u32>(detail::globalPtr(val_14), 0x10, (val_15 | 0x40u));
                }
                u32 val_16 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
                u32 mval_19 = 0u;
                if (val_16 == 0x0u) {
                    mval_19 = 0x0u;
                } else {
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10071be0u);
                    u32 res_17 = botw::abi::call<u32>(0x0370d704u, val_16,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                    u32 mval_18 = 0u;
                    if (res_17 == 0x0u) {
                        mval_18 = 0x0u;
                    } else {
                        mval_18 = 0x1u;
                    }
                    mval_19 = mval_18;
                }
                if (!(mval_19 == 0x0u)) {
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10071be0u);
                    botw::abi::call<void>(0x0370dcf8u, val_16,
                                          detail::addOffset(stack_buf.ptr(), 0x10), 0x0u, 0x0u,
                                          0x1u);
                }
                return;
            } else {
                detail::setFailed(self);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x022a7f6c, &action_InCarryBox_enter__022a7f6c);

void action_KeepStandingPosture_enter__022c2dd8(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0379c1b4u, val_1, 0x3au, 0x1u);
}
BOTW_EXPORT(0x022c2dd8, &action_KeepStandingPosture_enter__022c2dd8);

void action_Kick_enter__022c3128(ksys::act::ai::ActionBase* self,
                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    f32 fres_1 = botw::abi::call<f32>(0x037946f0u, self, 0x10074f28u, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(self, 0x28, static_cast<u8>(0x0u));
    detail::writeField<u32>(self, 0x2c, 0x0u);
    f32 fres_3 = botw::abi::call<f32>(0x03c6fcf0u, (val_2 + 0x268u), fres_1);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x54, fres_3);
    detail::writeField<f32>(self, 0x58, fres_3);
    botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x30), val_4);
}
BOTW_EXPORT(0x022c3128, &action_Kick_enter__022c3128);

void action_KnockBackHitImpactForce_enter__022c4950(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 gval_2 = detail::readGlobal<u32>(0x10549dfcu);
    u32 gval_3 = detail::readGlobal<u32>(0x10549df4u);
    u32 gval_4 = detail::readGlobal<u32>(0x10549df8u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_2);
    u32 res_5 = botw::abi::call<u32>(0x02b62bc8u, val_1);
    if (res_5 == 0x0u) {
        u32 val_6 = detail::readField<u32>(self, 0x0);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x210);
        u32 gval_9 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_8);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_6), 0x220);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_7)));
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_8)));
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_10)));
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_12);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_11);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_13);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        u32 gval_17 = detail::readGlobal<u32>(0x10549dd8u);
        u32 gval_18 = detail::readGlobal<u32>(0x10549dd0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, gval_17);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, gval_18);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_14);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_15);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, gval_9);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_16);
        if (!(0x0u != 0x0u)) {
            botw::abi::call<void>(0x022c4730u, self);
            (void)detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02959ee0u, detail::addOffset(stack_buf.ptr(), 0x20));
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            detail::writeField<f32>(self, 0x48, fval_22);
            detail::writeField<f32>(self, 0x44, fval_23);
            detail::writeField<f32>(self, 0x3c, fval_22);
            detail::writeField<f32>(self, 0x38, fval_23);
            f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            u32 val_25 = detail::readField<u32>(self, 0x0);
            detail::writeField<f32>(self, 0x34, fval_24);
            detail::writeField<f32>(self, 0x40, fval_24);
            u32 res_26 = botw::abi::call<u32>(0x037966a8u, val_25);
            if (!(res_26 != 0x0u)) {
                f32 fres_27 = botw::abi::call<f32>(0x022c4730u, self);
                f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fval_28 * fres_27));
                detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_29 * fres_27));
                u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                detail::writeField<u32>(stack_buf.ptr(), 0x50, val_31);
                detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_30 * fres_27));
                u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                detail::writeField<u32>(stack_buf.ptr(), 0x48, val_32);
                detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_33);
                detail::writeField<u32>(stack_buf.ptr(), 0x44, val_31);
                detail::writeField<u32>(stack_buf.ptr(), 0x54, val_32);
                detail::writeField<u32>(stack_buf.ptr(), 0x58, val_33);
                botw::abi::call<void>(0x022c48c0u, self);
            }
        }
        return;
    } else {
        u32 res_34 = detail::vcallAt<u32>(self, 0xc, 0x124);
        if (res_34 == 0x0u) {
            u32 val_35 = detail::readField<u32>(self, 0x0);
            detail::vcallAt<void>(self, 0xc, 0x104, detail::addOffset(stack_buf.ptr(), 0x8), val_35,
                                  res_5);
            u32 gval_37 = detail::readGlobal<u32>(0x10549dd8u);
            u32 gval_38 = detail::readGlobal<u32>(0x10549dd0u);
            u32 gval_39 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, gval_38);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, gval_39);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, gval_37);
            if (0x0u == 0x0u) {
                botw::abi::call<void>(0x022c4730u, self);
                (void)detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x02959ee0u, detail::addOffset(stack_buf.ptr(), 0x20));
                f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                detail::writeField<f32>(self, 0x48, fval_43);
                detail::writeField<f32>(self, 0x44, fval_44);
                detail::writeField<f32>(self, 0x3c, fval_43);
                detail::writeField<f32>(self, 0x38, fval_44);
                f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                u32 val_46 = detail::readField<u32>(self, 0x0);
                detail::writeField<f32>(self, 0x34, fval_45);
                detail::writeField<f32>(self, 0x40, fval_45);
                u32 res_47 = botw::abi::call<u32>(0x037966a8u, val_46);
                if (!(res_47 != 0x0u)) {
                    f32 fres_48 = botw::abi::call<f32>(0x022c4730u, self);
                    f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    detail::writeField<f32>(stack_buf.ptr(), 0x2c,
                                            static_cast<f32>(fval_49 * fres_48));
                    detail::writeField<f32>(stack_buf.ptr(), 0x30,
                                            static_cast<f32>(fval_50 * fres_48));
                    u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                    u32 val_53 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                    detail::writeField<u32>(stack_buf.ptr(), 0x50, val_52);
                    detail::writeField<f32>(stack_buf.ptr(), 0x34,
                                            static_cast<f32>(fval_51 * fres_48));
                    u32 val_54 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_53);
                    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_54);
                    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_52);
                    detail::writeField<u32>(stack_buf.ptr(), 0x54, val_53);
                    detail::writeField<u32>(stack_buf.ptr(), 0x58, val_54);
                    botw::abi::call<void>(0x022c48c0u, self);
                }
            }
            return;
        } else {
            u32 res_55 = detail::vcallAt<u32>(detail::globalPtr(res_5), 0x1c, 0x13c);
            if (res_55 == 0x0u) {
                u32 val_56 = detail::readField<u32>(self, 0x0);
                detail::vcallAt<void>(self, 0xc, 0x104, detail::addOffset(stack_buf.ptr(), 0x8),
                                      val_56, res_5);
                u32 gval_58 = detail::readGlobal<u32>(0x10549dd8u);
                u32 gval_59 = detail::readGlobal<u32>(0x10549dd0u);
                u32 gval_60 = detail::readGlobal<u32>(0x10549dd4u);
                detail::writeField<u32>(stack_buf.ptr(), 0x20, gval_59);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, gval_60);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, gval_58);
                if (0x0u == 0x0u) {
                    botw::abi::call<void>(0x022c4730u, self);
                    (void)detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x02959ee0u, detail::addOffset(stack_buf.ptr(), 0x20));
                    f32 fval_64 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                    f32 fval_65 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                    detail::writeField<f32>(self, 0x48, fval_64);
                    detail::writeField<f32>(self, 0x44, fval_65);
                    detail::writeField<f32>(self, 0x3c, fval_64);
                    detail::writeField<f32>(self, 0x38, fval_65);
                    f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                    u32 val_67 = detail::readField<u32>(self, 0x0);
                    detail::writeField<f32>(self, 0x34, fval_66);
                    detail::writeField<f32>(self, 0x40, fval_66);
                    u32 res_68 = botw::abi::call<u32>(0x037966a8u, val_67);
                    if (!(res_68 != 0x0u)) {
                        f32 fres_69 = botw::abi::call<f32>(0x022c4730u, self);
                        f32 fval_70 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 fval_71 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        f32 fval_72 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        detail::writeField<f32>(stack_buf.ptr(), 0x2c,
                                                static_cast<f32>(fval_70 * fres_69));
                        detail::writeField<f32>(stack_buf.ptr(), 0x30,
                                                static_cast<f32>(fval_71 * fres_69));
                        u32 val_73 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                        u32 val_74 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_73);
                        detail::writeField<f32>(stack_buf.ptr(), 0x34,
                                                static_cast<f32>(fval_72 * fres_69));
                        u32 val_75 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_74);
                        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_75);
                        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_73);
                        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_74);
                        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_75);
                        botw::abi::call<void>(0x022c48c0u, self);
                    }
                }
                return;
            } else {
                u32 gval_76 = detail::readGlobal<u32>(0x10549dd0u);
                u32 gval_77 = detail::readGlobal<u32>(0x10549dd8u);
                detail::writeField<u32>(stack_buf.ptr(), 0x20, gval_76);
                u32 gval_78 = detail::readGlobal<u32>(0x10549dd4u);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, gval_77);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, gval_78);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x022c4950, &action_KnockBackHitImpactForce_enter__022c4950);

void action_LandTeleport_enter__022cc1cc(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0xa8u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x54);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_2) == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
        if (!(res_4 == 0x0u)) {
            u32 val_5 = detail::readField<u32>(self, 0x0);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x200);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_6);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x210);
            u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_7);
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_5), 0x220);
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_9);
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            detail::writeField<u32>(stack_buf.ptr(), 0x48, val_10);
            detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_11);
            detail::writeField<u32>(stack_buf.ptr(), 0x44, val_8);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(res_4), 0x4c);
            detail::writeField<f32>(stack_buf.ptr(), 0x2c, (-(fval_12)));
            f32 fval_13 = detail::readField<f32>(detail::globalPtr(res_4), 0x50);
            u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
            detail::writeField<f32>(stack_buf.ptr(), 0x30, (-(fval_13)));
            f32 fval_15 = detail::readField<f32>(detail::globalPtr(res_4), 0x54);
            u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x50, val_14);
            detail::writeField<u32>(stack_buf.ptr(), 0x54, val_16);
            detail::writeField<f32>(stack_buf.ptr(), 0x34, (-(fval_15)));
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x34);
            detail::writeField<u32>(stack_buf.ptr(), 0x58, val_17);
            f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_5), 0x204);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_18);
            f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_5), 0x214);
            u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_19);
            f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_5), 0x224);
            detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_20);
            u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_21);
            u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0x60, val_22);
            detail::writeField<u32>(stack_buf.ptr(), 0x64, val_23);
            botw::abi::call<void>(0x037d02b4u, detail::addOffset(stack_buf.ptr(), 0x68),
                                  detail::addOffset(stack_buf.ptr(), 0x44),
                                  detail::addOffset(stack_buf.ptr(), 0x50),
                                  detail::addOffset(stack_buf.ptr(), 0x5c));
            botw::abi::call<void>(0x0344b964u, res_4);
        }
    }
    u32 val_26 = detail::readField<u32>(self, 0x0);
    f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_26), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_27);
    f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_26), 0x214);
    u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_28);
    u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_26), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_30);
    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_29);
    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_31);
    u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(self, 0x70, fval_33);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_34);
    f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    detail::writeField<f32>(self, 0x74, fval_32);
    detail::writeField<f32>(self, 0x78, fval_35);
    botw::abi::call<void>(0x024211fcu, self);
    detail::vcallAt<void>(self, 0xc, 0x144);
    u32 gval_38 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_39 = detail::readField<u32>(self, 0x0);
    if (!(gval_38 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x10076910u);
    }
    if (!(val_39 == 0x0u)) {
        u32 res_40 = detail::vcallAt<u32>(detail::globalPtr(val_39), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_40 == 0x0u)) {
            if (!(val_39 == 0x0u)) {
                u32 val_41 = detail::readField<u32>(detail::globalPtr(val_39), 0x550);
                if (!(val_41 == 0x0u)) {
                    u32 res_42 = botw::abi::call<u32>(0x02b0bd8cu, val_41);
                    if (!(res_42 == 0x0u)) {
                        botw::abi::call<void>(0x02b0bc7cu, val_41);
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x022cc1cc, &action_LandTeleport_enter__022cc1cc);

void action_LargeDamage_enter__022cdd8c(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x037946f0u, self, 0x10076d68u, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02b62bc8u, val_2);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0295a0bcu, detail::addOffset(self, 0x2c), val_4, res_3);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    u32 res_7 = botw::abi::call<u32>(0x037966a8u, val_6);
    if (!(res_7 == 0x0u)) {
        botw::abi::call<void>(0x0344a3e8u, res_7, 0x1u);
    }
    u32 val_8 = detail::readField<u32>(self, 0x10);
    detail::writeField<f32>(self, 0x20, 0.5f);
    detail::writeField<f32>(self, 0x24, 0.5f);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_9 ^ 0x80000000u));
    f64 dval_10 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x14, static_cast<f32>((dval_10 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x18, static_cast<f32>((dval_10 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x1c, -1.0f);
}
BOTW_EXPORT(0x022cdd8c, &action_LargeDamage_enter__022cdd8c);

void action_LastBossChemicalPillarAttack_enter__022ce8e8(ksys::act::ai::ActionBase* self,
                                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x18);
    detail::writeField<u32>(self, 0x20, 0x0u);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(self, 0x38, -1.0f);
    detail::writeField<f32>(self, 0x34, fval_2);
    detail::writeField<f32>(self, 0x30, fval_2);
    botw::abi::call<void>(0x037946f0u, self, 0x10077178u, 0x1u, 0x0u, 0x0u, -1.0f);
    detail::writeField<u8>(self, 0x2c, static_cast<u8>(0x0u));
    detail::writeField<u32>(self, 0x28, 0xffffffffu);
    detail::writeField<f32>(self, 0x3c, 300.0f);
    detail::writeField<u8>(self, 0x2e, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x44, -1.0f);
    detail::writeField<f32>(self, 0x40, 300.0f);
}
BOTW_EXPORT(0x022ce8e8, &action_LastBossChemicalPillarAttack_enter__022ce8e8);

void action_LastBossDemoWarp_enter__022cff0c(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x98u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344bac4u, res_2);
        botw::abi::call<void>(0x03448a68u, res_2, 0x0u);
        botw::abi::call<void>(0x0344e9e0u, res_2, 0x0u);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x3a0);
        if (val_7 == 0x0u) {
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x8u);
            botw::abi::call<void>(0x034c0d48u, val_7, detail::addOffset(stack_buf.ptr(), 0x8));
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x2u);
            botw::abi::call<void>(0x034c0d48u, val_7, detail::addOffset(stack_buf.ptr(), 0xc));
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xau);
            botw::abi::call<void>(0x034c0d48u, val_7, detail::addOffset(stack_buf.ptr(), 0x10));
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x9u);
            botw::abi::call<void>(0x034c0d48u, val_7, detail::addOffset(stack_buf.ptr(), 0x14));
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x4u);
            botw::abi::call<void>(0x034c0d48u, val_7, detail::addOffset(stack_buf.ptr(), 0x18));
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0xdu);
            botw::abi::call<void>(0x034c0d48u, val_7, detail::addOffset(stack_buf.ptr(), 0x1c));
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x3u);
            botw::abi::call<void>(0x034c0d48u, val_7, detail::addOffset(stack_buf.ptr(), 0x20));
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x0u);
            botw::abi::call<void>(0x034c0d48u, val_7, detail::addOffset(stack_buf.ptr(), 0x24));
            detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x1u);
            botw::abi::call<void>(0x034c0d48u, val_7, detail::addOffset(stack_buf.ptr(), 0x28));
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x5u);
            botw::abi::call<void>(0x034c0d48u, val_7, detail::addOffset(stack_buf.ptr(), 0x2c));
        }
        u32 val_19 = detail::readField<u32>(self, 0x10);
        f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
        detail::writeField<f32>(self, 0x28, -1.0f);
        detail::writeField<f32>(self, 0x24, fval_20);
        u32 val_21 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(self, 0x20, fval_20);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x100773f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x10263910u);
        u32 res_22 =
            botw::abi::call<u32>(0x0339a630u, val_21, detail::addOffset(stack_buf.ptr(), 0x30),
                                 detail::addOffset(self, 0x18), 0x0u);
        u32 mval_37 = 0u;
        if (res_22 != 0x0u) {
            botw::abi::call<void>(0x031380f0u, detail::addOffset(stack_buf.ptr(), 0x38), res_22);
            u32 val_24 = detail::readField<u32>(detail::globalPtr(res_22), 0x38);
            detail::writeField<u32>(stack_buf.ptr(), 0x44, val_24);
            u32 val_25 = detail::readField<u32>(detail::globalPtr(res_22), 0x3c);
            detail::writeField<u32>(stack_buf.ptr(), 0x48, val_25);
            u32 val_26 = detail::readField<u32>(detail::globalPtr(res_22), 0x40);
            detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_26);
            botw::abi::call<void>(0x02000afcu, detail::addOffset(stack_buf.ptr(), 0x50),
                                  detail::addOffset(stack_buf.ptr(), 0x38),
                                  detail::addOffset(stack_buf.ptr(), 0x44));
            botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(stack_buf.ptr(), 0x50),
                                  detail::addOffset(self, 0x34));
            u32 gval_29 = detail::readGlobal<u32>(0x10487aa4u);
            u32 val_30 = detail::readField<u32>(self, 0x0);
            if (!(gval_29 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100773d0u);
            }
            mval_37 = val_30;
        } else {
            u32 val_31 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x03c6fe5cu, (val_31 + 0x1f8u),
                                  detail::addOffset(stack_buf.ptr(), 0x50));
            botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(stack_buf.ptr(), 0x50),
                                  detail::addOffset(self, 0x34));
            u32 gval_34 = detail::readGlobal<u32>(0x10487aa4u);
            u32 val_35 = detail::readField<u32>(self, 0x0);
            if (!(gval_34 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100773d0u);
            }
            mval_37 = val_35;
        }
        if (!(mval_37 == 0x0u)) {
            u32 res_39 = detail::vcallAt<u32>(detail::globalPtr(mval_37), 0xe8, 0xc, 0x10487aa0u);
            if (!(res_39 == 0x0u)) {
                if (!(mval_37 == 0x0u)) {
                    botw::abi::call<void>(0x02488fc8u, mval_37);
                }
            }
        }
        u32 val_41 = detail::readField<u32>(self, 0x14);
        u8 flag_42 = detail::readField<u8>(detail::globalPtr(val_41), 0x0);
        if (!(static_cast<u32>(flag_42) == 0x0u)) {
            u32 val_43 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x037986e4u, val_43, detail::addOffset(stack_buf.ptr(), 0x50));
        }
        u32 val_45 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(self, 0x2c, 0.0f);
        detail::writeField<f32>(self, 0x30, 0.0f);
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x64), val_45);
        botw::abi::call<void>(0x037946f0u, self, 0x100773e8u, 0x1u, 0x2u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x022cff0c, &action_LastBossDemoWarp_enter__022cff0c);

void action_LastBossRandomHighWarp_enter__022dda74(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022dd910u, self);
    botw::abi::call<void>(0x022d42b0u, self);
}
BOTW_EXPORT(0x022dda74, &action_LastBossRandomHighWarp_enter__022dda74);

void action_LevelFlyRise_enter__022e391c(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x74), res_3,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_5 = detail::readField<u32>(self, 0x0);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x260);
        detail::writeField<f32>(self, 0x28, fval_6);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x260);
        detail::writeField<f32>(self, 0x2c, fval_7);
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x34), val_5);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x204);
        detail::writeField<f32>(self, 0x58, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_5), 0x214);
        detail::writeField<f32>(self, 0x5c, fval_9);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_5), 0x224);
        detail::writeField<f32>(self, 0x64, 8.0f);
        detail::writeField<f32>(self, 0x60, fval_10);
        detail::writeField<f32>(self, 0x6c, -1.0f);
        detail::writeField<f32>(self, 0x68, 8.0f);
        detail::writeField<f32>(self, 0x70, fval_9);
        detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
        u32 val_11 = detail::readField<u32>(self, 0x20);
        botw::abi::call<void>(0x037946f0u, self, val_11, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x022e391c, &action_LevelFlyRise_enter__022e391c);

void action_LinearFlyAttackBase_enter__022e6408(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x14));
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x40), val_1);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
        detail::writeField<f32>(self, 0x70, fval_5);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
        detail::writeField<f32>(self, 0x74, fval_6);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
        detail::writeField<f32>(self, 0x78, fval_7);
        botw::abi::call<void>(0x022e6214u, self, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_9 = detail::readField<f32>(self, 0x70);
        f32 fval_10 = detail::readField<f32>(self, 0x74);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_13 = detail::readField<f32>(self, 0x78);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_11 - fval_9));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_12 - fval_10));
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_15 - fval_13));
        f32 fmv_23 = 0.0f;
        f32 fmv_26 = 0.0f;
        f32 fmv_27 = 0.0f;
        f32 fmv_28 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                               static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_23 = fval_14;
            fmv_26 = fval_16;
            fmv_27 = static_cast<f32>(fval_15 - fval_13);
            fmv_28 = static_cast<f32>(
                std::fma(static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                      static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))));
        } else {
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_18 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_14 * fval_14))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_14 * fval_14))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_14 * fval_14))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_19 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_14 * fval_14))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_14 * fval_14))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_14 * fval_14))))))))))) *
                            0.5f))));
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_17 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_14 * fval_14))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_14 * fval_14))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_14 * fval_14))))))))))) *
                            0.5f))));
            fmv_23 = fval_21;
            fmv_26 = fval_20;
            fmv_27 = static_cast<f32>(
                fval_17 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_14 * fval_14))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_14 * fval_14))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                            static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))))))))) *
                        0.5f)));
            fmv_28 = static_cast<f32>(
                static_cast<f32>(
                    std::fma(static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                             static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                 static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_14 * fval_14))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_14 * fval_14))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                            static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(fval_14 * fval_14)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_13)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))))))))) *
                        0.5f)));
        }
        u32 val_29 = detail::readField<u32>(self, 0x20);
        detail::writeField<f32>(self, 0x7c, fmv_28);
        f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_29), 0x0);
        detail::writeField<f32>(self, 0x80, fmv_26);
        detail::writeField<f32>(self, 0x7c, static_cast<f32>(fmv_28 + fval_30));
        detail::writeField<f32>(self, 0x84, fmv_23);
        detail::writeField<f32>(self, 0x88, fmv_27);
        f32 fres_31 = botw::abi::call<f32>(0x0344a890u, res_2);
        u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x44);
        u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x48);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_32);
        u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_33);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_34);
        f32 fres_35 =
            botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x38), fres_31);
        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(self, 0x8c, static_cast<f32>(fres_35 / 30.0f));
        detail::writeField<f32>(self, 0x90, static_cast<f32>(fres_35 / 30.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                static_cast<f32>(fval_36 * static_cast<f32>(fres_35 / 30.0f)));
        detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                static_cast<f32>(fval_37 * static_cast<f32>(fres_35 / 30.0f)));
        u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_39);
        detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                static_cast<f32>(fval_38 * static_cast<f32>(fres_35 / 30.0f)));
        u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_40);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_41);
        botw::abi::call<void>(0x02b738c8u, res_2, detail::addOffset(stack_buf.ptr(), 0x50));
        botw::abi::call<void>(0x022e6250u, self);
        botw::abi::call<void>(0x022e63a4u, self);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x3u);
        botw::abi::call<void>(0x0344ba94u, res_2, detail::addOffset(stack_buf.ptr(), 0x18));
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x4u);
        botw::abi::call<void>(0x0344ba94u, res_2, detail::addOffset(stack_buf.ptr(), 0x1c));
        u32 val_47 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0294f720u, val_47, 0x4u, detail::addOffset(self, 0x28));
        u32 val_48 = detail::readField<u32>(self, 0x10);
        u32 val_49 = detail::readField<u32>(detail::globalPtr(val_48), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, (val_49 ^ 0x80000000u));
        f64 dval_50 = detail::readField<f64>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(self, 0x64, static_cast<f32>((dval_50 - 4503601774854144.0)));
        detail::writeField<f32>(self, 0x68, static_cast<f32>((dval_50 - 4503601774854144.0)));
        detail::writeField<f32>(self, 0x6c, -1.0f);
    }
}
BOTW_EXPORT(0x022e6408, &action_LinearFlyAttackBase_enter__022e6408);

void action_LynelBreathMove_enter__022ec04c(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_2), 0x364, (val_3 | 0x2000u));
    u32 val_4 = detail::readField<u32>(self, 0x0);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x25c);
    detail::writeField<f32>(self, 0x10, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x260);
    detail::writeField<f32>(self, 0x14, fval_6);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x264);
    detail::writeField<f32>(self, 0x18, fval_7);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_4), 0xf4);
    if (!(val_8 == 0x0u)) {
        botw::abi::call<void>(0x03489294u, val_8, 0x0u);
        botw::abi::call<void>(0x0348cfa4u, val_8, 0.0f);
        botw::abi::call<void>(0x0348e490u, val_8, 0.0f);
    }
    detail::writeField<f32>(self, 0x9c, 0.0f);
    f32 fval_9 = detail::readField<f32>(self, 0xa4);
    detail::writeField<f32>(self, 0xbc, -3.40282347e+38f);
    detail::writeField<u8>(self, 0xc4, static_cast<u8>(0x1u));
    detail::writeField<f32>(self, 0xb4, 3.40282347e+38f);
    detail::writeField<f32>(self, 0xb0, 3.40282347e+38f);
    detail::writeField<u8>(self, 0xa8, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0xc0, -3.40282347e+38f);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<f32>(self, 0xb8, -3.40282347e+38f);
    detail::writeField<f32>(self, 0x94, fval_9);
    detail::writeField<f32>(self, 0xac, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ec04c, &action_LynelBreathMove_enter__022ec04c);

void action_LynelRodeo_enter__022ee574(ksys::act::ai::ActionBase* self,
                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x41c);
    if (res_3 != 0x0u) {
        botw::abi::call<void>(0x032ffb74u, (res_3 + 0x8u));
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
        botw::abi::call<void>(0x03713060u, val_4, 0x1u);
        botw::abi::call<void>(0x032ff5a8u, (res_3 + 0x8u), 0x1054d648u);
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x022ee574, &action_LynelRodeo_enter__022ee574);

void action_MoonMove_enter__022f7878(ksys::act::ai::ActionBase* self,
                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = val_1;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1007c9b8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        botw::abi::call<void>(0x0370dcf8u, val_2, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u,
                              0x0u, 0x1u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3716258u);
        botw::abi::call<void>(0x0370e720u, val_2, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x10));
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1007c9c0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        botw::abi::call<void>(0x0370dcf8u, val_2, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u,
                              0x0u, 0x1u, 0x1007c9c0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x3716258u);
        botw::abi::call<void>(0x0370e720u, val_2, 0x1u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x18));
        u32 val_4 = detail::readField<u32>(self, 0x0);
        mval_5 = val_4;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_5), 0x330);
    u32 gval_7 = detail::readGlobal<u32>(0x1046f37cu);
    botw::abi::call<void>(0x033ee718u, gval_7, val_6);
    u32 val_9 = detail::readField<u32>(self, 0x0);
    u32 gval_10 = detail::readGlobal<u32>(0x1046f37cu);
    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_9), 0x330);
    botw::abi::call<void>(0x033ee8d0u, gval_10, val_11, 0x0u);
}
BOTW_EXPORT(0x022f7878, &action_MoonMove_enter__022f7878);

void action_Move2HomePos_enter__022f834c(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0xd0u>> stack_buf{};
    botw::abi::call<void>(0x022fc804u, self);
    detail::writeField<u32>(self, 0x48, 0xffffffffu);
    u32 gval_2 = detail::readGlobal<u32>(0x10549dd0u);
    detail::writeField<u32>(self, 0x28, gval_2);
    u32 gval_3 = detail::readGlobal<u32>(0x10549dd4u);
    detail::writeField<u32>(self, 0x2c, gval_3);
    u32 gval_4 = detail::readGlobal<u32>(0x10549dd8u);
    u32 val_5 = detail::readField<u32>(self, 0x14);
    detail::writeField<u32>(self, 0x30, gval_4);
    f32 gfval_6 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_7 = detail::readGlobal<f32>(0x10549decu);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    f32 gfval_9 = detail::readGlobal<f32>(0x10549df0u);
    f32 fval_10 = detail::readField<f32>(self, 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(gfval_6 * fval_8));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(gfval_7 * fval_8));
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_11);
    f32 fval_13 = detail::readField<f32>(self, 0x28);
    f32 fval_14 = detail::readField<f32>(self, 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, val_12);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x58);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
    u32 val_17 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(gfval_9 * fval_8));
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_13 - fval_15));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_14 - fval_16));
    detail::writeField<u32>(stack_buf.ptr(), 0x60, val_18);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x60);
    u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(self, 0x1c, val_20);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_10 - fval_19));
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(self, 0x20, val_21);
    detail::writeField<u32>(self, 0x24, val_22);
    botw::abi::call<void>(0x0379864cu, val_17, detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 res_24 = detail::vcallAt<u32>(self, 0xc, 0x104);
    if (!(res_24 == 0x0u)) {
        u32 res_25 = botw::abi::call<u32>(0x03485c18u, res_24);
        if (!(res_25 != 0x0u)) {
            botw::abi::call<void>(0x037985e0u, val_17, detail::addOffset(stack_buf.ptr(), 0x64));
            f32 fval_26 = detail::readField<f32>(self, 0x24);
            f32 fval_27 = detail::readField<f32>(self, 0x1c);
            f32 fval_28 = detail::readField<f32>(self, 0x20);
            botw::abi::call<void>(0x03c7006cu, detail::addOffset(stack_buf.ptr(), 0x94), fval_27,
                                  fval_28, fval_26);
            botw::abi::call<void>(0x03c6fe90u, detail::addOffset(stack_buf.ptr(), 0x64),
                                  detail::addOffset(stack_buf.ptr(), 0x94),
                                  detail::addOffset(stack_buf.ptr(), 0x64));
            detail::vcallAt<void>(detail::globalPtr(val_17), 0xe8, 0x2ac,
                                  detail::addOffset(stack_buf.ptr(), 0x64), 0x1u, 0x1u);
            botw::abi::call<void>(0x037b4ddcu, val_17);
            botw::abi::call<void>(0x03486cd4u, res_24, detail::addOffset(stack_buf.ptr(), 0x64),
                                  0x1u);
        }
    }
    u32 val_34 = detail::readField<u32>(self, 0x44);
    u8 flag_35 = detail::readField<u8>(detail::globalPtr(val_34), 0x0);
    if (!(static_cast<u32>(flag_35) == 0x0u)) {
        botw::abi::call<void>(0x03621440u, detail::addOffset(stack_buf.ptr(), 0x20));
        u32 val_37 = detail::readField<u32>(self, 0x38);
        u32 val_38 = detail::readField<u32>(self, 0x3c);
        u32 val_39 = detail::readField<u32>(detail::globalPtr(val_37), 0x0);
        f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_39);
        f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_38), 0x0);
        u32 val_42 = detail::readField<u32>(self, 0x40);
        u32 val_43 = detail::readField<u32>(self, 0x34);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_41);
        f32 fval_44 = detail::readField<f32>(detail::globalPtr(val_42), 0x0);
        f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x54);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_44);
        u32 val_46 = detail::readField<u32>(detail::globalPtr(val_43), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_46);
        u32 val_47 = detail::readField<u32>(detail::globalPtr(val_43), 0x4);
        u32 gval_48 = detail::readGlobal<u32>(0x1047b444u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_47);
        u32 val_49 = detail::readField<u32>(detail::globalPtr(val_43), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_40);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_45);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, (val_17 + 0x3d4u));
        detail::writeField<u8>(stack_buf.ptr(), 0x3d, static_cast<u8>(0x1u));
        f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_49);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_50);
        botw::abi::call<void>(0x0361fbb8u, gval_48, detail::addOffset(stack_buf.ptr(), 0x20));
    }
}
BOTW_EXPORT(0x022f834c, &action_Move2HomePos_enter__022f834c);

void action_NavMeshFly_enter__0230526c(ksys::act::ai::ActionBase* self,
                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023067f8u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
    botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x7c), res_3,
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x0230526c, &action_NavMeshFly_enter__0230526c);

void action_NavMeshSwim_enter__02308cdc(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023067f8u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
    botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x84), res_3,
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02308cdc, &action_NavMeshSwim_enter__02308cdc);

void action_NeckSpin_enter__02309a88(ksys::act::ai::ActionBase* self,
                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023fe5b0u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x029509e0u, detail::addOffset(stack_buf.ptr(), 0x8), val_2);
    u32 val_4 = detail::readField<u32>(self, 0x24);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<f32>(self, 0x2c, static_cast<f32>(fval_5 / 30.0f));
    detail::writeField<f32>(self, 0x30, static_cast<f32>(fval_5 / 30.0f));
    f32 fres_6 = botw::abi::call<f32>(0x02950a18u, val_2);
    detail::writeField<f32>(self, 0x38, fres_6);
    detail::vcallAt<void>(self, 0xc, 0x10c);
    u8 flag_7 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_7) | 0x4u)));
}
BOTW_EXPORT(0x02309a88, &action_NeckSpin_enter__02309a88);

void action_NoCountDead_enter__0230a37c(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x037970d4u, val_3, 0x2u);
        return;
    } else {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x03797a04u, val_4, 0x5u, 0x0u, 0x0u);
        return;
    }
}
BOTW_EXPORT(0x0230a37c, &action_NoCountDead_enter__0230a37c);
} // namespace uking::action
