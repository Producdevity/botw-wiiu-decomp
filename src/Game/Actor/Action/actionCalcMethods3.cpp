// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_ScrapEquip_calc__02398ee4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    botw::abi::call<void>(0x0234565cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x37165dcu);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0xffffu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x2c), 0x1u);
    if (!(res_4 == 0x0u)) {
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x200);
        u32 val_6 = detail::readField<u32>(self, 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_5);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_2), 0x210);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_7);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_2), 0x220);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_9);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_11);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_8);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
        u32 val_13 = detail::readField<u32>(self, 0x18);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_14 * (-(fval_12))));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_15 * (-(fval_12))));
        u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_17);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_16 * (-(fval_12))));
        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_18);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_19);
        u32 val_20 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
        botw::abi::call<void>(0x0294d96cu, val_2, detail::addOffset(stack_buf.ptr(), 0x34), val_20,
                              0x0u, 0x0u, 0x0u, 0x0u);
    }
}
BOTW_EXPORT(0x02398ee4, &action_ScrapEquip_calc__02398ee4);

void action_SellPictureBookUIDemo_calc__02399900(ksys::act::ai::ActionBase* self) {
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
    u32 res_10 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_10 != 0x0u)) {
        u32 res_11 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(res_11 != 0x0u)) {
            u32 val_12 = detail::readField<u32>(self, 0x14);
            u32 mval_18 = 0u;
            if (val_12 != 0x1u) {
                u32 mval_16 = 0u;
                if (val_12 == 0x0u) {
                    mval_16 = val_12;
                } else {
                    u32 res_13 = botw::abi::call<u32>(0x0307d9d4u, res_11);
                    if (!(res_13 == 0x0u)) {
                        detail::setFinished(self);
                        u8 flag_14 = detail::readField<u8>(self, 0xb);
                        detail::writeField<u8>(self, 0xb,
                                               static_cast<u8>((static_cast<u32>(flag_14) | 0x4u)));
                    }
                    u32 val_15 = detail::readField<u32>(self, 0x14);
                    mval_16 = val_15;
                }
                mval_18 = mval_16;
            } else {
                botw::abi::call<void>(0x0307d994u, res_11);
                u32 val_17 = detail::readField<u32>(self, 0x14);
                mval_18 = val_17;
            }
            detail::writeField<u32>(self, 0x14, (mval_18 + 0x1u));
        }
    }
}
BOTW_EXPORT(0x02399900, &action_SellPictureBookUIDemo_calc__02399900);

void action_SetBloodyMoonEnv_calc__0239e284(ksys::act::ai::ActionBase* self) {
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        detail::vcallAt<void>(self, 0xc, 0x24);
    }
}
BOTW_EXPORT(0x0239e284, &action_SetBloodyMoonEnv_calc__0239e284);

void action_SetWorldRotOffsetFromTransBone_calc__023abf90(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037a4ed8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
        botw::abi::call<void>(0x020227f0u, detail::addOffset(stack_buf.ptr(), 0x8),
                              (val_4 + 0x60u));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
        botw::abi::call<void>(0x0318f2f4u, res_2, detail::addOffset(stack_buf.ptr(), 0xc), 0x0u);
    }
}
BOTW_EXPORT(0x023abf90, &action_SetWorldRotOffsetFromTransBone_calc__023abf90);

void action_Shock_calc__023ad950(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        f32 fval_3 = detail::readField<f32>(self, 0x34);
        if (static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f)) {
            u32 val_4 = detail::readField<u32>(self, 0x1c);
            f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
            botw::abi::call<void>(0x02b73a54u, res_2, fval_5);
            u32 val_6 = detail::readField<u32>(self, 0x1c);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
            botw::abi::call<void>(0x02b744a0u, res_2, fval_7);
            botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x34));
            u32 res_10 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
            if (!(res_10 == 0x0u)) {
                detail::setFinished(self);
            }
        } else {
            botw::abi::call<void>(0x03448b44u, res_2, 0.0f);
            u32 val_11 = detail::readField<u32>(self, 0x1c);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
            botw::abi::call<void>(0x02b744a0u, res_2, fval_12);
            u32 res_14 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
            if (!(res_14 == 0x0u)) {
                detail::setFinished(self);
            }
        }
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x023ad950, &action_Shock_calc__023ad950);

void action_ShockDynamicWeapon_calc__023ae370(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023ad950u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    if (!(val_3 == 0x0u)) {
        u32 val_4 = detail::readField<u32>(self, 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        u32 res_6 = botw::abi::call<u32>(0x0370f324u, val_3, 0x47u, 0x0u, val_5, 0x0u,
                                         detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        if (!(res_6 == 0x0u)) {
            botw::abi::call<void>(0x023ae1acu, self);
        }
    }
}
BOTW_EXPORT(0x023ae370, &action_ShockDynamicWeapon_calc__023ae370);

void action_ShopFixedItemNum_calc__023b2f70(ksys::act::ai::ActionBase* self) {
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
    u32 res_10 = botw::abi::call<u32>(0x02e1ab6cu, 0x0u);
    if (!(static_cast<s32>(res_10) <= static_cast<s32>(0x0u))) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x023b2f70, &action_ShopFixedItemNum_calc__023b2f70);

void action_ShutterCloseWait_calc__023b4f9c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x037985e0u, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x03489a80u, val_2, detail::addOffset(stack_buf.ptr(), 0x8),
                              1.1920929e-07f);
    }
}
BOTW_EXPORT(0x023b4f9c, &action_ShutterCloseWait_calc__023b4f9c);

void action_ShutterOpenWait_calc__023b5de8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x98u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x037985e0u, val_1, detail::addOffset(stack_buf.ptr(), 0x20));
        u32 val_3 = detail::readField<u32>(self, 0x1c);
        f32 fval_4 = detail::readField<f32>(self, 0x20);
        f32 fval_5 = detail::readField<f32>(self, 0x24);
        u32 gval_6 = detail::readGlobal<u32>(0x10549dd0u);
        u32 gval_7 = detail::readGlobal<u32>(0x10549dd8u);
        u32 gval_8 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, gval_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, gval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, gval_6);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        f32 fval_10 = detail::readField<f32>(self, 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_4 * fval_9));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_5 * fval_9));
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_11);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_10 * fval_9));
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_14);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        botw::abi::call<void>(0x03c7006cu, detail::addOffset(stack_buf.ptr(), 0x5c), fval_13,
                              fval_15, fval_16);
        botw::abi::call<void>(0x03c6fe90u, detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x5c),
                              detail::addOffset(stack_buf.ptr(), 0x20));
        botw::abi::call<void>(0x03489a80u, val_2, detail::addOffset(stack_buf.ptr(), 0x20),
                              1.1920929e-07f);
    }
}
BOTW_EXPORT(0x023b5de8, &action_ShutterOpenWait_calc__023b5de8);

void action_SimpleKnockBackShock_calc__023b9ebc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (res_1 != 0x0u) {
        return;
    } else {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (res_2 != 0x0u) {
            return;
        } else {
            u32 val_3 = detail::readField<u32>(self, 0x0);
            u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
            if (res_4 != 0x0u) {
                u32 res_5 = botw::abi::call<u32>(0x02c1b6c0u, val_3, 0x0u);
                f32 gfval_6 = detail::readGlobal<f32>(0x10549de8u);
                if (res_5 == 0x0u) {
                    f32 gfval_7 = detail::readGlobal<f32>(0x10549decu);
                    u32 val_8 = detail::readField<u32>(self, 0x14);
                    f32 gfval_9 = detail::readGlobal<f32>(0x10549df0u);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(gfval_6)));
                    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(gfval_7)));
                    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(gfval_9)));
                    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_10);
                    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_12);
                    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_11);
                    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
                    botw::abi::call<void>(0x02b73c60u, res_4,
                                          detail::addOffset(stack_buf.ptr(), 0x20), fval_13);
                    return;
                } else {
                    f32 gfval_14 = detail::readGlobal<f32>(0x10549decu);
                    f32 gfval_15 = detail::readGlobal<f32>(0x10549df0u);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_6)));
                    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_14)));
                    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_16);
                    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_17);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_15)));
                    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                    u32 val_19 = detail::readField<u32>(self, 0x18);
                    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_18);
                    f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
                    botw::abi::call<void>(0x02b73c60u, res_4,
                                          detail::addOffset(stack_buf.ptr(), 0x2c), fval_20);
                    return;
                }
            } else {
                detail::setFailed(self);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x023b9ebc, &action_SimpleKnockBackShock_calc__023b9ebc);

void action_SiteBossChemicalPlus_calc__023bfc44(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023fe96cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10263a00u);
    u32 res_3 = botw::abi::call<u32>(0x02953498u, val_2, 0x51u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u);
    if (!(res_3 == 0x0u)) {
        detail::writeField<u8>(self, 0x30, static_cast<u8>(0x1u));
        botw::abi::call<void>(0x023bfae4u, self);
    }
    u32 res_5 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    if (!(res_5 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x023bfc44, &action_SiteBossChemicalPlus_calc__023bfc44);

void action_SiteBossLswordThrowFireBall_calc__023cbdec(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_3 = botw::abi::call<u32>(0x0370f324u, val_2, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_3 == 0x0u)) {
        detail::writeField<u8>(self, 0x40, static_cast<u8>(0x1u));
        botw::abi::call<void>(0x023cb6f8u, self);
    }
    u32 res_5 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    if (!(res_5 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x023cbdec, &action_SiteBossLswordThrowFireBall_calc__023cbdec);

void action_SiteBossMoveAndAttack_calc__023d09e8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023cf3f0u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_4 == 0x0u)) {
        u32 gval_5 = detail::readGlobal<u32>(0x10487aa4u);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        if (!(gval_5 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a3014u);
        }
        if (!(val_6 == 0x0u)) {
            u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0xe8, 0xc, 0x10487aa0u);
            if (!(res_7 == 0x0u)) {
                if (!(val_6 == 0x0u)) {
                    if (!((val_6 + 0xf04u) == 0x0u)) {
                        u32 res_8 = botw::abi::call<u32>(0x02a1db18u, (val_6 + 0xf04u));
                        if (!(res_8 <= 0x0u)) {
                            u32 res_9 = detail::vcallAt<u32>(self, 0xc, 0x104);
                            botw::abi::call<void>(0x02a1ecc8u, (val_6 + 0xf04u), res_9,
                                                  0.800000012f, 0.400000006f);
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x023d09e8, &action_SiteBossMoveAndAttack_calc__023d09e8);

void action_SiteBossShieldBashAttack_calc__023d1318(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x100u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, (-(fval_5)));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, (-(fval_6)));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_8);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_9);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_7);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_11);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, (-(fval_12)));
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, val_13);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_14);
        f32 fmv_20 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                               static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_20 = static_cast<f32>(
                std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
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
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_16 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_17 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f))));
            fmv_20 = static_cast<f32>(
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                 static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                        0.5f)));
        }
        u32 val_21 = detail::readField<u32>(self, 0x0);
        if (!(!(static_cast<f64>(fmv_20) < static_cast<f64>(1.1920929e-07f)))) {
            f32 gfval_22 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_23 = detail::readGlobal<f32>(0x10549decu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_22);
            f32 gfval_24 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_23);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_24);
        }
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, val_26);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, val_27);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, val_25);
        botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x34), val_21);
        u32 val_29 = detail::readField<u32>(self, 0x20);
        u32 val_30 = detail::readField<u32>(detail::globalPtr(val_29), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_30);
        u32 val_31 = detail::readField<u32>(detail::globalPtr(val_29), 0x4);
        u32 val_32 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_31);
        u32 val_33 = detail::readField<u32>(detail::globalPtr(val_29), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_33);
        f32 fval_34 = detail::readField<f32>(detail::globalPtr(val_32), 0x204);
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_34);
        f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_32), 0x214);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_37);
        f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_32), 0x224);
        f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_38);
        f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_35 - fval_39));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_36 - fval_40));
        f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_41 - fval_38));
        f32 fmv_49 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                               static_cast<f64>(static_cast<f32>(fval_42 * fval_42)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_49 = static_cast<f32>(
                std::fma(static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                      static_cast<f64>(static_cast<f32>(fval_42 * fval_42)))))));
        } else {
            f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x14,
                static_cast<f32>(
                    fval_44 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_42 * fval_42))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_42 * fval_42))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                    static_cast<f64>(static_cast<f32>(fval_42 * fval_42)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_42 * fval_42))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x18,
                static_cast<f32>(
                    fval_45 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_42 * fval_42))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_42 * fval_42))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                    static_cast<f64>(static_cast<f32>(fval_42 * fval_42)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_42 * fval_42))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x1c,
                static_cast<f32>(
                    fval_46 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_42 * fval_42))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_42 * fval_42))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                    static_cast<f64>(static_cast<f32>(fval_42 * fval_42)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_42 * fval_42))))))))))) *
                            0.5f))));
            fmv_49 = static_cast<f32>(
                static_cast<f32>(
                    std::fma(static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                             static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                 static_cast<f64>(static_cast<f32>(fval_42 * fval_42))))))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_42 * fval_42))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_42 * fval_42))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                            static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                static_cast<f64>(static_cast<f32>(fval_42 * fval_42)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                static_cast<f64>(static_cast<f32>(fval_41 - fval_38)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                    static_cast<f64>(static_cast<f32>(fval_42 * fval_42))))))))))) *
                        0.5f)));
        }
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x94));
        botw::abi::call<void>(
            0x02b7fe28u, detail::addOffset(self, 0x34), detail::addOffset(stack_buf.ptr(), 0x14),
            detail::addOffset(stack_buf.ptr(), 0x94), 0x1u, 0.159999996f, 6.28318548f, 0.0f);
        u32 val_51 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x10263a00u);
        u32 res_52 = botw::abi::call<u32>(0x029534d8u, val_51, 0xeu,
                                          detail::addOffset(stack_buf.ptr(), 0x3c), 0x0u, 0x0u);
        if (res_52 != 0x0u) {
            botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x28), 0.860000014f);
            u32 val_54 = detail::readField<u32>(self, 0x18);
            f32 fval_55 = detail::readField<f32>(detail::globalPtr(val_54), 0x0);
            if (!(static_cast<f64>(static_cast<f32>(fval_55 * 1.10000002f)) <
                  static_cast<f64>(fmv_49))) {
                if (!(static_cast<f64>(static_cast<f32>(fval_55 * 0.899999976f)) >
                      static_cast<f64>(fmv_49))) {
                } else {
                    u32 val_56 = detail::readField<u32>(self, 0x1c);
                    botw::abi::call<void>(0x03794188u, detail::addOffset(self, 0x28), val_56);
                }
            } else {
                u32 val_59 = detail::readField<u32>(self, 0x1c);
                f32 fval_60 = detail::readField<f32>(detail::globalPtr(val_59), 0x0);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x38,
                    static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(
                             fval_60 - static_cast<f32>(fmv_49 * 0.800000012f)))) >= 0.0
                             ? (static_cast<f64>(static_cast<f32>(fmv_49 * 0.800000012f)))
                             : (static_cast<f64>(fval_60)))));
                botw::abi::call<void>(0x03794188u, detail::addOffset(self, 0x28),
                                      detail::addOffset(stack_buf.ptr(), 0x38));
            }
            botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x28));
            f32 fval_64 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_65 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_66 = detail::readField<f32>(self, 0x28);
            f32 fval_67 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fval_69 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            detail::writeField<f32>(stack_buf.ptr(), 0x4c, static_cast<f32>(fval_64 * fval_66));
            detail::writeField<f32>(stack_buf.ptr(), 0x50, static_cast<f32>(fval_65 * fval_66));
            u32 val_70 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
            u32 val_71 = detail::readField<u32>(stack_buf.ptr(), 0x50);
            detail::writeField<f32>(stack_buf.ptr(), 0x54, static_cast<f32>(fval_67 * fval_66));
            u32 val_72 = detail::readField<u32>(stack_buf.ptr(), 0x54);
            detail::writeField<u32>(stack_buf.ptr(), 0xa0, val_70);
            detail::writeField<u32>(stack_buf.ptr(), 0xa4, val_71);
            f32 fval_73 = detail::readField<f32>(stack_buf.ptr(), 0xa0);
            f32 fval_74 = detail::readField<f32>(stack_buf.ptr(), 0xa4);
            f32 fval_75 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            detail::writeField<u32>(stack_buf.ptr(), 0xa8, val_72);
            f32 fval_76 = detail::readField<f32>(stack_buf.ptr(), 0xa8);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_68 + fval_73));
            detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_69 + fval_74));
            f32 fval_77 = detail::readField<f32>(self, 0x34);
            f32 fval_78 = detail::readField<f32>(self, 0x38);
            f32 fval_79 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(stack_buf.ptr(), 0x64, fval_77);
            detail::writeField<f32>(stack_buf.ptr(), 0x68, fval_78);
            f32 fval_80 = detail::readField<f32>(self, 0x3c);
            detail::writeField<f32>(stack_buf.ptr(), 0x70, fval_79);
            detail::writeField<f32>(stack_buf.ptr(), 0x6c, fval_80);
            f32 fval_81 = detail::readField<f32>(self, 0x40);
            f32 fval_82 = detail::readField<f32>(self, 0x44);
            f32 fval_83 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            detail::writeField<f32>(stack_buf.ptr(), 0x74, fval_81);
            detail::writeField<f32>(stack_buf.ptr(), 0x78, fval_82);
            f32 fval_84 = detail::readField<f32>(self, 0x48);
            detail::writeField<f32>(stack_buf.ptr(), 0x80, fval_83);
            detail::writeField<f32>(stack_buf.ptr(), 0x7c, fval_84);
            f32 fval_85 = detail::readField<f32>(self, 0x4c);
            f32 fval_86 = detail::readField<f32>(self, 0x50);
            detail::writeField<f32>(stack_buf.ptr(), 0x84, fval_85);
            detail::writeField<f32>(stack_buf.ptr(), 0x88, fval_86);
            f32 fval_87 = detail::readField<f32>(self, 0x54);
            detail::writeField<f32>(stack_buf.ptr(), 0x90, static_cast<f32>(fval_75 + fval_76));
            detail::writeField<f32>(stack_buf.ptr(), 0x8c, fval_87);
        } else {
            f32 fval_88 = detail::readField<f32>(self, 0x34);
            f32 fval_89 = detail::readField<f32>(self, 0x38);
            f32 fval_90 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(stack_buf.ptr(), 0x64, fval_88);
            detail::writeField<f32>(stack_buf.ptr(), 0x68, fval_89);
            f32 fval_91 = detail::readField<f32>(self, 0x3c);
            detail::writeField<f32>(stack_buf.ptr(), 0x70, fval_90);
            detail::writeField<f32>(stack_buf.ptr(), 0x6c, fval_91);
            f32 fval_92 = detail::readField<f32>(self, 0x40);
            f32 fval_93 = detail::readField<f32>(self, 0x44);
            f32 fval_94 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            detail::writeField<f32>(stack_buf.ptr(), 0x74, fval_92);
            detail::writeField<f32>(stack_buf.ptr(), 0x78, fval_93);
            f32 fval_95 = detail::readField<f32>(self, 0x48);
            detail::writeField<f32>(stack_buf.ptr(), 0x80, fval_94);
            detail::writeField<f32>(stack_buf.ptr(), 0x7c, fval_95);
            f32 fval_96 = detail::readField<f32>(self, 0x4c);
            f32 fval_97 = detail::readField<f32>(self, 0x50);
            f32 fval_98 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            detail::writeField<f32>(stack_buf.ptr(), 0x84, fval_96);
            detail::writeField<f32>(stack_buf.ptr(), 0x88, fval_97);
            f32 fval_99 = detail::readField<f32>(self, 0x54);
            detail::writeField<f32>(stack_buf.ptr(), 0x90, fval_98);
            detail::writeField<f32>(stack_buf.ptr(), 0x8c, fval_99);
        }
        botw::abi::call<void>(0x0344b07cu, res_2, detail::addOffset(stack_buf.ptr(), 0x64));
        u32 val_103 = detail::readField<u32>(self, 0x0);
        u32 res_104 = botw::abi::call<u32>(0x02953430u, val_103,
                                           detail::addOffset(stack_buf.ptr(), 0x3c), 0x0u, 0x0u);
        if (res_104 == 0x0u) {
            u32 val_105 = detail::readField<u32>(self, 0x0);
            u32 res_106 = botw::abi::call<u32>(0x02953484u, val_105, 0x0u, 0x0u, 0x0u);
            if (!(res_106 == 0x0u)) {
                detail::vcallAt<void>(self, 0xc, 0x11c);
            }
            u8 flag_108 = detail::readField<u8>(self, 0x58);
            if (!(static_cast<u32>(flag_108) == 0x0u)) {
                u32 val_109 = detail::readField<u32>(self, 0x0);
                u32 res_110 =
                    botw::abi::call<u32>(0x02953444u, val_109, 0xeu,
                                         detail::addOffset(stack_buf.ptr(), 0x3c), 0x0u, 0x0u);
                if (!(res_110 == 0x0u)) {
                    detail::writeField<u8>(self, 0x58, static_cast<u8>(0x0u));
                    detail::vcallAt<void>(self, 0xc, 0x104);
                }
            }
        } else {
            detail::vcallAt<void>(self, 0xc, 0x114, detail::addOffset(stack_buf.ptr(), 0x3c));
            u8 flag_113 = detail::readField<u8>(self, 0x58);
            if (!(static_cast<u32>(flag_113) == 0x0u)) {
                u32 val_114 = detail::readField<u32>(self, 0x0);
                u32 res_115 =
                    botw::abi::call<u32>(0x02953444u, val_114, 0xeu,
                                         detail::addOffset(stack_buf.ptr(), 0x3c), 0x0u, 0x0u);
                if (!(res_115 == 0x0u)) {
                    detail::writeField<u8>(self, 0x58, static_cast<u8>(0x0u));
                    detail::vcallAt<void>(self, 0xc, 0x104);
                }
            }
        }
        u32 res_117 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        if (res_117 == 0x0u) {
            u32 val_118 = detail::readField<u32>(self, 0x0);
            u32 res_119 = botw::abi::call<u32>(0x02c19940u, val_118);
            u8 flag_120 = detail::readField<u8>(self, 0x59);
            detail::writeField<u8>(self, 0x59,
                                   static_cast<u8>((static_cast<u32>(flag_120) | res_119)));
            if (!(((static_cast<u32>(flag_120) | res_119) & 0xffu) == 0x0u)) {
                u32 val_121 = detail::readField<u32>(self, 0x0);
                u32 res_122 =
                    botw::abi::call<u32>(0x029534d8u, val_121, 0x2u,
                                         detail::addOffset(stack_buf.ptr(), 0x3c), 0x0u, 0x0u);
                if (!(res_122 == 0x0u)) {
                    detail::setFinished(self);
                    u32 gval_123 = detail::readGlobal<u32>(0x10487aa4u);
                    u32 val_124 = detail::readField<u32>(self, 0x0);
                    if (!(gval_123 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a31fcu);
                        detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
                    }
                    if (!(val_124 == 0x0u)) {
                        u32 res_125 = detail::vcallAt<u32>(detail::globalPtr(val_124), 0xe8, 0xc,
                                                           0x10487aa0u);
                        if (!(res_125 == 0x0u)) {
                            if (!(val_124 == 0x0u)) {
                                u32 val_126 =
                                    detail::readField<u32>(detail::globalPtr(val_124), 0xf00);
                                detail::writeField<u32>(detail::globalPtr(val_124), 0xf00,
                                                        (val_126 & 0xfffffffbu));
                            }
                        }
                    }
                }
            }
            return;
        } else {
            detail::setFailed(self);
            u32 gval_127 = detail::readGlobal<u32>(0x10487aa4u);
            u32 val_128 = detail::readField<u32>(self, 0x0);
            if (!(gval_127 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a31fcu);
                detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
            }
            if (val_128 == 0x0u) {
                return;
            } else {
                u32 res_129 =
                    detail::vcallAt<u32>(detail::globalPtr(val_128), 0xe8, 0xc, 0x10487aa0u);
                if (res_129 == 0x0u) {
                    return;
                } else {
                    if (val_128 == 0x0u) {
                        return;
                    } else {
                        u32 val_130 = detail::readField<u32>(detail::globalPtr(val_128), 0xf00);
                        detail::writeField<u32>(detail::globalPtr(val_128), 0xf00,
                                                (val_130 & 0xfffffffbu));
                        return;
                    }
                }
            }
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x023d1318, &action_SiteBossShieldBashAttack_calc__023d1318);

void action_SiteBossShootIceSplinter_calc__023d3544(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x30);
    if (static_cast<u32>(flag_1) != 0x0u) {
        u32 val_2 = detail::readField<u32>(self, 0x0);
        detail::writeField<u8>(self, 0x31, static_cast<u8>(0x0u));
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x47u, 0x0u, 0x0u, 0x0u,
                                         detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        if (!(res_4 == 0x0u)) {
            u32 val_5 = detail::readField<u32>(self, 0x10);
            u32 val_6 = detail::readField<u32>(self, 0x34);
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
            botw::abi::call<void>(0x023d3424u, self, (val_7 + val_6));
            u32 val_9 = detail::readField<u32>(self, 0x34);
            detail::writeField<u32>(self, 0x34, (val_9 + 0x1u));
        }
        u32 res_10 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        if (!(res_10 == 0x0u)) {
            detail::setFinished(self);
        }
        return;
    } else {
        u32 res_11 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        if (res_11 == 0x0u) {
            return;
        } else {
            detail::writeField<u8>(self, 0x31, static_cast<u8>(0x1u));
            detail::writeField<u8>(self, 0x30, static_cast<u8>(0x1u));
            detail::vcallWithThis<void>(self, 0x1c, 0x1c, detail::addOffset(self, 0x18));
            u32 val_12 = detail::readField<u32>(self, 0x18);
            botw::abi::call<void>(0x037946f0u, self, val_12, 0x1u, 0x0u, 0x0u, -1.0f);
            return;
        }
    }
}
BOTW_EXPORT(0x023d3544, &action_SiteBossShootIceSplinter_calc__023d3544);

void action_SiteBossSwordAfterImageMove_calc__023da398(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x40);
    if (!(static_cast<u32>(flag_1) == 0x0u)) {
        u8 flag_2 = detail::readField<u8>(self, 0x43);
        if (!(static_cast<u32>(flag_2) == 0x0u)) {
            u8 flag_3 = detail::readField<u8>(self, 0x42);
            detail::writeField<u8>(self, 0x43, static_cast<u8>(0x0u));
            u32 mval_4 = 0u;
            if (static_cast<u32>(flag_3) == 0x0u) {
                mval_4 = 0x100a4700u;
            } else {
                mval_4 = 0x100a46f0u;
            }
            botw::abi::call<void>(0x037946f0u, self, mval_4, 0x0u, 0x0u, 0x0u, -1.0f);
        }
        u32 val_6 = detail::readField<u32>(self, 0x34);
        u32 val_7 = detail::readField<u32>(self, 0x3c);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_6);
        u32 val_8 = detail::readField<u32>(self, 0x38);
        f32 fval_9 = detail::readField<f32>(self, 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_8);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_12 = detail::readField<f32>(self, 0x28);
        f32 fval_13 = detail::readField<f32>(self, 0x2c);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_7);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_15 = detail::readField<f32>(self, 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_10 - fval_12));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_11 - fval_13));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_14 - fval_15));
        if (static_cast<f64>(fval_9) > static_cast<f64>(1.0f)) {
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fmv_25 = 0.0f;
            f32 fmv_26 = 0.0f;
            f32 fmv_27 = 0.0f;
            f32 fmv_28 = 0.0f;
            f32 fmv_29 = 0.0f;
            f32 fmv_30 = 0.0f;
            f32 fmv_31 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                               static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                   static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))) >
                  static_cast<f64>(0.0f))) {
                fmv_25 = static_cast<f32>(fval_10 - fval_12);
                fmv_26 = static_cast<f32>(fval_11 - fval_13);
                fmv_27 = static_cast<f32>(fval_14 - fval_15);
                fmv_28 = static_cast<f32>(
                    std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                             static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                 static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))));
                fmv_29 = fval_12;
                fmv_30 = fval_13;
                fmv_31 = fval_9;
            } else {
                f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_21 = detail::readField<f32>(self, 0x1c);
                f32 fval_22 = detail::readField<f32>(self, 0x28);
                f32 fval_23 = detail::readField<f32>(self, 0x2c);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_20 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                             static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_17),
                                                          static_cast<f64>(fval_17),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_16 * fval_16))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                             static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_17),
                                                          static_cast<f64>(fval_17),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_16 * fval_16))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                    static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                        static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_16 * fval_16))))))))))) *
                                0.5f))));
                fmv_25 = static_cast<f32>(
                    fval_18 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_16 * fval_16))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_16 * fval_16))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))) *
                            0.5f)));
                fmv_26 = static_cast<f32>(
                    fval_19 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_16 * fval_16))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_16 * fval_16))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))) *
                            0.5f)));
                fmv_27 = static_cast<f32>(
                    fval_20 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_16 * fval_16))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_16 * fval_16))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))) *
                            0.5f)));
                fmv_28 = static_cast<f32>(
                    static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                 static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                     static_cast<f64>(static_cast<f32>(fval_16 * fval_16))))))) *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_16 * fval_16))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_16 * fval_16))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_15)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))) *
                            0.5f)));
                fmv_29 = fval_22;
                fmv_30 = fval_23;
                fmv_31 = fval_21;
            }
            u32 val_32 = detail::readField<u32>(self, 0x10);
            f32 fval_33 = detail::readField<f32>(detail::globalPtr(val_32), 0x0);
            f32 fval_34 = detail::readField<f32>(self, 0x30);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x20,
                static_cast<f32>(
                    fmv_25 *
                    static_cast<f32>(
                        fmv_28 * static_cast<f32>(static_cast<f32>(fval_33 - fmv_31) / fval_33))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x24,
                static_cast<f32>(
                    fmv_26 *
                    static_cast<f32>(
                        fmv_28 * static_cast<f32>(static_cast<f32>(fval_33 - fmv_31) / fval_33))));
            u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            detail::writeField<u32>(stack_buf.ptr(), 0x44, val_35);
            detail::writeField<u32>(stack_buf.ptr(), 0x48, val_36);
            f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x44);
            f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x48);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x28,
                static_cast<f32>(
                    fmv_27 *
                    static_cast<f32>(
                        fmv_28 * static_cast<f32>(static_cast<f32>(fval_33 - fmv_31) / fval_33))));
            u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_39);
            f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
            detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fmv_29 + fval_37));
            detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fmv_30 + fval_38));
            u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
            u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x38, val_41);
            f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x38);
            detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_42);
            f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_34 + fval_40));
            u32 val_45 = detail::readField<u32>(stack_buf.ptr(), 0x34);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_44);
            detail::writeField<u32>(stack_buf.ptr(), 0x40, val_45);
            f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x40);
            u32 val_47 = detail::readField<u32>(self, 0x0);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_46);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_43);
            u32 val_48 = detail::readField<u32>(detail::globalPtr(val_47), 0xf4);
            if (!(val_48 == 0x0u)) {
                botw::abi::call<void>(0x0348a4bcu, val_48, detail::addOffset(stack_buf.ptr(), 0x14),
                                      0x1u, 1.1920929e-07f);
            }
        } else {
            f32 fval_50 = detail::readField<f32>(self, 0x3c);
            f32 fval_51 = detail::readField<f32>(self, 0x34);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_50);
            f32 fval_52 = detail::readField<f32>(self, 0x38);
            u32 val_53 = detail::readField<u32>(self, 0x0);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_52);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_51);
            u32 val_54 = detail::readField<u32>(detail::globalPtr(val_53), 0xf4);
            if (!(val_54 == 0x0u)) {
                botw::abi::call<void>(0x0348a4bcu, val_54, detail::addOffset(stack_buf.ptr(), 0x14),
                                      0x1u, 1.1920929e-07f);
            }
        }
        botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x1c));
        f32 fval_57 = detail::readField<f32>(self, 0x1c);
        if (!(static_cast<f64>(fval_57) > static_cast<f64>(1.1920929e-07f))) {
            detail::setFinished(self);
        }
    }
}
BOTW_EXPORT(0x023da398, &action_SiteBossSwordAfterImageMove_calc__023da398);

void action_SiteBossSwordGuard_calc__023df808(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x0226b360u, self);
    u32 val_2 = detail::readField<u32>(self, 0x68);
    u32 val_3 = detail::readField<u32>(self, 0x64);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_2);
    u32 val_4 = detail::readField<u32>(self, 0x60);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_3);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_6);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_7);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_8);
    botw::abi::call<void>(0x037d045cu, detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x14), 0x10549de8u,
                          detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_10 = detail::readField<u32>(self, 0x0);
    u32 res_11 = botw::abi::call<u32>(0x037966a8u, val_10);
    if (!(res_11 == 0x0u)) {
        botw::abi::call<void>(0x0344b1dcu, res_11, detail::addOffset(stack_buf.ptr(), 0x20));
    }
}
BOTW_EXPORT(0x023df808, &action_SiteBossSwordGuard_calc__023df808);

void action_SiteBossThrowParts_calc__023e6178(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_3 = botw::abi::call<u32>(0x0370f324u, val_2, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_3 == 0x0u)) {
        detail::vcallAt<void>(self, 0xc, 0x11c);
    }
    u32 res_5 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    if (!(res_5 == 0x0u)) {
        detail::setFinished(self);
    }
    u32 val_6 = detail::readField<u32>(self, 0x54);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    detail::writeField<f32>(self, 0x5c, fval_7);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x4);
    detail::writeField<f32>(self, 0x60, fval_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_6), 0x8);
    detail::writeField<f32>(self, 0x64, fval_9);
}
BOTW_EXPORT(0x023e6178, &action_SiteBossThrowParts_calc__023e6178);

void action_Sleep_calc__023e7c4c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023fe96cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x46u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x10), 0x1u);
    if (!(res_4 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100a675cu);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        detail::writeField<u8>(stack_buf.ptr(), 0xc, static_cast<u8>(0x1u));
        botw::abi::call<void>(0x0294d96cu, val_5, 0x10549dd0u, 0x0u, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
        u32 val_7 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0294d96cu, val_7, 0x10549dd0u, 0x1u, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
    }
}
BOTW_EXPORT(0x023e7c4c, &action_Sleep_calc__023e7c4c);

void action_StalEnemyHeadShotReaction_calc__023f43fc(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x023fe96cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x48);
    if (static_cast<s32>(val_2) <= static_cast<s32>(0x0u)) {
    } else {
        detail::writeField<u32>(self, 0x48, (val_2 - 0x1u));
        if ((val_2 - 0x1u) != 0x0u) {
        } else {
            u32 val_3 = detail::readField<u32>(self, 0x0);
            u32 res_4 = botw::abi::call<u32>(0x02b5bb34u, val_3);
            botw::abi::call<void>(0x02b5dab8u, res_4);
        }
    }
    u32 val_8 = detail::readField<u32>(self, 0x30);
    u8 gflag_9 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_10 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
    if (!(static_cast<u32>(flag_10) == static_cast<u32>(gflag_9))) {
        u32 res_11 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        if (!(res_11 == 0x0u)) {
            detail::setFinished(self);
        }
    }
}
BOTW_EXPORT(0x023f43fc, &action_StalEnemyHeadShotReaction_calc__023f43fc);

void action_StartLifeUpDemo_calc__023f83f8(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x10);
    if (static_cast<u32>(flag_1) == 0x0u) {
        botw::abi::call<void>(0x030725e8u, 0x1u);
        detail::writeField<u8>(self, 0x10, static_cast<u8>(0x1u));
        return;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03072588u, self);
        botw::abi::call<void>(0x030727ccu, res_2);
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x023f83f8, &action_StartLifeUpDemo_calc__023f83f8);

void action_StopASIgnite_calc__023fd8fc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0234498cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_4 == 0x0u)) {
        u32 val_5 = detail::readField<u32>(self, 0x38);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        detail::vcallAt<void>(self, 0xc, 0x104, val_6);
    }
}
BOTW_EXPORT(0x023fd8fc, &action_StopASIgnite_calc__023fd8fc);

void action_SwarmAreaDamaged_calc__02405d3c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0240827cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        f32 gfval_4 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_5 = detail::readGlobal<f32>(0x10549decu);
        f32 gfval_6 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_4)));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_5)));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_7);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_6)));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
        botw::abi::call<void>(0x02b73c60u, res_3, detail::addOffset(stack_buf.ptr(), 0x14),
                              0.200000003f);
    }
}
BOTW_EXPORT(0x02405d3c, &action_SwarmAreaDamaged_calc__02405d3c);

void action_SwarmChemicalDamaged_calc__024066a4(ksys::act::ai::ActionBase* self) {
    f32 fval_1 = detail::readField<f32>(self, 0xfc);
    if (!(!(static_cast<f64>(fval_1) > static_cast<f64>(1.1920929e-07f)))) {
        botw::abi::call<void>(0x03125264u, detail::addOffset(self, 0xf8));
        f32 fval_3 = detail::readField<f32>(self, 0xfc);
        if (static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f)) {
        } else {
            botw::abi::call<void>(0x0240639cu, self);
        }
    }
    botw::abi::call<void>(0x024073d4u, self);
}
BOTW_EXPORT(0x024066a4, &action_SwarmChemicalDamaged_calc__024066a4);

void action_SwimNoticeTurn_calc__02411f90(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0245cc44u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (val_2 == 0x0u) {
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
        if (val_3 == 0x0u) {
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10263a00u);
            u32 res_4 = botw::abi::call<u32>(0x02953354u, val_2, 0x29u,
                                             detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u);
            if (res_4 == 0x0u) {
                detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffu);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x3716640u);
                u32 res_5 = botw::abi::call<u32>(0x0370f324u, val_3, 0x29u, 0x0u, 0x0u, 0x0u,
                                                 detail::addOffset(stack_buf.ptr(), 0x18), 0x1u);
                f32 fmv_10 = 0.0f;
                (void)fmv_10;
                if (res_5 == 0x0u) {
                    botw::abi::call<void>(0x02b746c0u, val_2, 0.400000006f);
                    f32 fres_7 = botw::abi::call<f32>(0x02411f20u, self);
                    fmv_10 = fres_7;
                } else {
                    botw::abi::call<void>(0x02411f10u, self);
                    f32 fres_9 = botw::abi::call<f32>(0x02411f20u, self);
                    fmv_10 = fres_9;
                }
            } else {
                f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                botw::abi::call<void>(0x02411ae8u, self, val_2, fval_11);
                botw::abi::call<void>(0x02411f20u, self);
            }
        }
    }
    u32 res_17 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    if (!(res_17 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x02411f90, &action_SwimNoticeTurn_calc__02411f90);

void action_SystemHide_calc__02419ed4(ksys::act::ai::ActionBase* self) {
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            u32 res_3 = detail::vcallAt<u32>(self, 0xc, 0x104);
            if (!(res_3 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x0378a374u, val_4, 0x0u);
                detail::setFailed(self);
            }
        }
    }
}
BOTW_EXPORT(0x02419ed4, &action_SystemHide_calc__02419ed4);

void action_SystemHideChase_calc__0241a71c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02419ed4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x24);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339ded4u, val_3, val_2);
}
BOTW_EXPORT(0x0241a71c, &action_SystemHideChase_calc__0241a71c);

void action_TakeoffFromCeilLookTarget_calc__0241dab0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_4 = detail::readField<u32>(self, 0x58);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_5);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_6);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_4), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_7);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_4), 0x8);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_8);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_11 - fval_5));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_9 - fval_12));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_10 - fval_13));
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x50), val_1, val_7,
                          val_4);
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x50);
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x54);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_15);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x58);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_16);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_18);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, (-(fval_19)));
    u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, (-(fval_17)));
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_21);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_22);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, (-(fval_20)));
    u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_25);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_23);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_26);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_24);
    f32 fmv_30 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_30 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                  static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))));
    } else {
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_27 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_28 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_29 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_23 * fval_23))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23))))))))))) *
                        0.5f))));
        fmv_30 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                      static_cast<f64>(static_cast<f32>(fval_23 * fval_23))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_23 * fval_23))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                     static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                static_cast<f64>(static_cast<f32>(fval_23 * fval_23))))))))))) *
                    0.5f)));
    }
    if (!(static_cast<f64>(fmv_30) < static_cast<f64>(1.1920929e-07f))) {
    } else {
        f32 gfval_31 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_32 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_31);
        f32 gfval_33 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_32);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_33);
    }
    u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_35);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_36);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_37);
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x44));
    f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                      static_cast<f64>(static_cast<f32>(fval_39 * fval_39)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_42 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                static_cast<f64>(static_cast<f32>(fval_39 * fval_39)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_43 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                static_cast<f64>(static_cast<f32>(fval_39 * fval_39)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_44 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                static_cast<f64>(static_cast<f32>(fval_39 * fval_39)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_41), static_cast<f64>(fval_41),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))))))))) *
                        0.5f))));
    }
    u32 val_45 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    u32 val_47 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(self, 0x50, val_46);
    detail::writeField<u32>(self, 0x4c, val_47);
    detail::writeField<u32>(self, 0x54, val_45);
    botw::abi::call<void>(0x0241d2d4u, self);
}
BOTW_EXPORT(0x0241dab0, &action_TakeoffFromCeilLookTarget_calc__0241dab0);

void action_TimeredNeckSpin_calc__0242af18(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x24);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(self, 0x40);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_2 / 30.0f));
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    botw::abi::call<void>(0x037941f0u, detail::addOffset(self, 0x48),
                          detail::addOffset(stack_buf.ptr(), 0x8), fval_4);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x48));
    botw::abi::call<void>(0x02309b14u, self);
    botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x54));
    f32 fval_9 = detail::readField<f32>(self, 0x54);
    if (!(static_cast<f64>(fval_9) > static_cast<f64>(1.1920929e-07f))) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x0242af18, &action_TimeredNeckSpin_calc__0242af18);

void action_TreasureBoxBurnedOut_calc__0242eccc(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (val_1 != 0x0u) {
        u32 res_3 = botw::abi::call<u32>(0x0378c788u, detail::addOffset(self, 0x10));
        if (res_3 == 0x0u) {
            u32 res_4 = botw::abi::call<u32>(0x0378c7b0u, detail::addOffset(self, 0x10));
            if (res_4 == 0x0u) {
                return;
            } else {
                botw::abi::call<void>(0x0378c840u, detail::addOffset(self, 0x10));
                botw::abi::call<void>(0x0242e644u, self);
                return;
            }
        } else {
            u32 res_6 = botw::abi::call<u32>(0x0378c980u, detail::addOffset(self, 0x10));
            u32 gval_7 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_7 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x100b3684u);
            }
            u32 mval_10 = 0u;
            if (res_6 == 0x0u) {
                mval_10 = 0x0u;
            } else {
                u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(res_6), 0xe8, 0xc, 0x10485cdcu);
                u32 mval_9 = 0u;
                if (res_8 != 0x0u) {
                    mval_9 = res_6;
                } else {
                    mval_9 = 0x0u;
                }
                mval_10 = mval_9;
            }
            botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0x18), mval_10, 0x0u);
            return;
        }
    } else {
        u8 flag_11 = detail::readField<u8>(self, 0x14);
        if (static_cast<u32>(flag_11) == 0x0u) {
            u32 val_12 = detail::readField<u32>(detail::globalPtr(val_2), 0x364);
            detail::writeField<u32>(detail::globalPtr(val_2), 0x364, (val_12 & 0xffffdfffu));
            botw::abi::call<void>(0x0378a374u, val_2, 0x0u);
            return;
        } else {
            u32 res_13 = botw::abi::call<u32>(0x0378c788u, detail::addOffset(self, 0x10));
            if (res_13 == 0x0u) {
                u32 res_14 = botw::abi::call<u32>(0x0378c7b0u, detail::addOffset(self, 0x10));
                if (res_14 == 0x0u) {
                    return;
                } else {
                    botw::abi::call<void>(0x0378c840u, detail::addOffset(self, 0x10));
                    botw::abi::call<void>(0x0242e644u, self);
                    return;
                }
            } else {
                u32 res_16 = botw::abi::call<u32>(0x0378c980u, detail::addOffset(self, 0x10));
                u32 gval_17 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_17 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x100b3684u);
                }
                u32 mval_20 = 0u;
                if (res_16 == 0x0u) {
                    mval_20 = 0x0u;
                } else {
                    u32 res_18 =
                        detail::vcallAt<u32>(detail::globalPtr(res_16), 0xe8, 0xc, 0x10485cdcu);
                    u32 mval_19 = 0u;
                    if (res_18 != 0x0u) {
                        mval_19 = res_16;
                    } else {
                        mval_19 = 0x0u;
                    }
                    mval_20 = mval_19;
                }
                botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0x18), mval_20, 0x0u);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0242eccc, &action_TreasureBoxBurnedOut_calc__0242eccc);

void action_TurnAndLookAtToObjectNow_calc__02431958(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02432950u, self);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_9 = detail::readField<u32>(self, 0x0);
    u32 res_10 = botw::abi::call<u32>(0x037966a8u, val_9);
    u32 res_11 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (res_11 != 0x0u) {
        u32 val_12 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b746c0u, val_12, 0.0f);
        return;
    } else {
        u32 res_13 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (res_13 == 0x0u) {
            if (!(res_10 == 0x0u)) {
                detail::vcallAt<void>(self, 0xc, 0x14c, res_10);
            }
            return;
        } else {
            u32 val_14 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02b746c0u, val_14, 0.0f);
            return;
        }
    }
}
BOTW_EXPORT(0x02431958, &action_TurnAndLookAtToObjectNow_calc__02431958);

void action_TurnAndLookToObject_calc__024359d4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02432950u, self);
    f32 gfval_1 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549df0u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_1)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_2)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b74230u, val_4, 0.0f);
    u32 val_9 = detail::readField<u32>(self, 0x0);
    u32 res_10 = botw::abi::call<u32>(0x037966a8u, val_9);
    u32 res_11 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_11 == 0x0u)) {
        botw::abi::call<void>(0x037946f0u, self, 0x100b47ccu, 0x1u, 0x0u, 0x0u, -1.0f);
    }
    u32 res_12 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (res_12 != 0x0u) {
        u32 val_13 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b746c0u, val_13, 0.0f);
        return;
    } else {
        u32 res_14 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (res_14 == 0x0u) {
            if (!(res_10 == 0x0u)) {
                detail::vcallAt<void>(self, 0xc, 0x14c, res_10);
            }
            return;
        } else {
            u32 val_15 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02b746c0u, val_15, 0.0f);
            return;
        }
    }
}
BOTW_EXPORT(0x024359d4, &action_TurnAndLookToObject_calc__024359d4);

void action_TurnIgnite_calc__0243a148(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    botw::abi::call<void>(0x023fd8fcu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_3), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(res_3), 0x44);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_5);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(res_3), 0x48);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, (-(fval_6)));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, (-(fval_7)));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_9);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_8);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_11);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_10);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, (-(fval_12)));
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_14);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_15);
        f32 fmv_21 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                               static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_21 = static_cast<f32>(
                std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                      static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))));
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
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_13 * fval_13))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_13 * fval_13))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_17 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_13 * fval_13))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_13 * fval_13))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_18 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_13 * fval_13))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_13 * fval_13))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            0.5f))));
            fmv_21 = static_cast<f32>(
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                 static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                        0.5f)));
        }
        u32 val_22 = detail::readField<u32>(self, 0x0);
        if (!(static_cast<f64>(fmv_21) < static_cast<f64>(1.1920929e-07f))) {
        } else {
            f32 gfval_23 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_24 = detail::readGlobal<f32>(0x10549decu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_23);
            f32 gfval_25 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_24);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_25);
        }
        u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_28);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_29);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_27);
        botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x54), val_22);
        botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x78), 0.699999988f);
        botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x78));
        u32 val_32 = detail::readField<u32>(self, 0x44);
        u32 val_33 = detail::readField<u32>(detail::globalPtr(val_32), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_33);
        u32 val_34 = detail::readField<u32>(detail::globalPtr(val_32), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_34);
        u32 val_35 = detail::readField<u32>(detail::globalPtr(val_32), 0x8);
        u32 val_36 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_35);
        f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_36), 0x204);
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_37);
        f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_36), 0x214);
        u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_39);
        f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_36), 0x224);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_40);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_41);
        u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        u32 val_45 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_42);
        f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_45);
        f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_38 - fval_46));
        detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_43 - fval_47));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_44 - fval_48));
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x50));
        f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                 static_cast<f64>(static_cast<f32>(fval_49 * fval_49)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x1c,
                static_cast<f32>(
                    fval_52 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_49 * fval_49))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_49 * fval_49))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                    static_cast<f64>(static_cast<f32>(fval_49 * fval_49)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_49 * fval_49))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x14,
                static_cast<f32>(
                    fval_53 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_49 * fval_49))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_49 * fval_49))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                    static_cast<f64>(static_cast<f32>(fval_49 * fval_49)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_49 * fval_49))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x18,
                static_cast<f32>(
                    fval_54 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_49 * fval_49))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_49 * fval_49))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                    static_cast<f64>(static_cast<f32>(fval_49 * fval_49)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_51), static_cast<f64>(fval_51),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_50), static_cast<f64>(fval_50),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_49 * fval_49))))))))))) *
                            0.5f))));
        }
        u32 val_55 = detail::readField<u32>(self, 0x40);
        f32 fval_56 = detail::readField<f32>(detail::globalPtr(val_55), 0x0);
        botw::abi::call<void>(0x037942c0u, detail::addOffset(self, 0x48), val_55, 0.159999996f,
                              static_cast<f32>(fval_56 / 10.0f));
        botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x48));
        f32 fval_58 = detail::readField<f32>(self, 0x48);
        botw::abi::call<void>(0x02b7fe28u, detail::addOffset(self, 0x54),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x50), 0x1u, 0.159999996f, fval_58,
                              static_cast<f32>(fval_58 / 10.0f));
        f32 fval_59 = detail::readField<f32>(self, 0x78);
        botw::abi::call<void>(0x03448b44u, res_3, static_cast<f32>(fval_59 * 30.0f));
        botw::abi::call<void>(0x02b81480u, detail::addOffset(self, 0x54), res_3);
    }
}
BOTW_EXPORT(0x0243a148, &action_TurnIgnite_calc__0243a148);

void action_WaitForKeyInput_calc__02449678(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (res_1 != 0x0u) {
    } else {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (res_2 != 0x0u) {
        } else {
            u32 val_3 = detail::readField<u32>(self, 0x14);
            u32 gval_4 = detail::readGlobal<u32>(0x104640d0u);
            if (val_3 == 0x0u) {
                u32 val_5 = detail::readField<u32>(self, 0x18);
                u32 mval_31 = 0u;
                (void)mval_31;
                if (val_5 == 0x0u) {
                    u32 res_6 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                    u32 mval_10 = 0u;
                    if (res_6 != 0x0u) {
                        u8 flag_7 = detail::readField<u8>(self, 0xb);
                        detail::writeField<u8>(self, 0xb,
                                               static_cast<u8>((static_cast<u32>(flag_7) | 0x4u)));
                        mval_10 = res_6;
                    } else {
                        u32 res_8 = detail::vcallAt<u32>(self, 0xc, 0x24);
                        if (!(res_8 == 0x0u)) {
                            u8 flag_9 = detail::readField<u8>(self, 0xb);
                            detail::writeField<u8>(
                                self, 0xb, static_cast<u8>((static_cast<u32>(flag_9) | 0x4u)));
                        }
                        mval_10 = res_8;
                    }
                    mval_31 = mval_10;
                } else {
                    u32 mval_30 = 0u;
                    if (gval_4 == 0x0u) {
                        detail::setFailed(self);
                        u32 res_11 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                        u32 mval_15 = 0u;
                        if (res_11 != 0x0u) {
                            u8 flag_12 = detail::readField<u8>(self, 0xb);
                            detail::writeField<u8>(
                                self, 0xb, static_cast<u8>((static_cast<u32>(flag_12) | 0x4u)));
                            mval_15 = res_11;
                        } else {
                            u32 res_13 = detail::vcallAt<u32>(self, 0xc, 0x24);
                            if (!(res_13 == 0x0u)) {
                                u8 flag_14 = detail::readField<u8>(self, 0xb);
                                detail::writeField<u8>(
                                    self, 0xb, static_cast<u8>((static_cast<u32>(flag_14) | 0x4u)));
                            }
                            mval_15 = res_13;
                        }
                        mval_30 = mval_15;
                    } else {
                        u32 res_16 = botw::abi::call<u32>(0x02de2e40u, gval_4);
                        u32 mval_29 = 0u;
                        if (res_16 != 0x0u) {
                            u32 val_17 = detail::readField<u32>(self, 0x18);
                            u32 val_18 = detail::readField<u32>(detail::globalPtr(res_16), 0x0);
                            if (!((val_17 & val_18) == 0x0u)) {
                                detail::setFinished(self);
                            }
                            u32 res_19 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                            u32 mval_23 = 0u;
                            if (res_19 != 0x0u) {
                                u8 flag_20 = detail::readField<u8>(self, 0xb);
                                detail::writeField<u8>(
                                    self, 0xb, static_cast<u8>((static_cast<u32>(flag_20) | 0x4u)));
                                mval_23 = res_19;
                            } else {
                                u32 res_21 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                if (!(res_21 == 0x0u)) {
                                    u8 flag_22 = detail::readField<u8>(self, 0xb);
                                    detail::writeField<u8>(
                                        self, 0xb,
                                        static_cast<u8>((static_cast<u32>(flag_22) | 0x4u)));
                                }
                                mval_23 = res_21;
                            }
                            mval_29 = mval_23;
                        } else {
                            detail::setFailed(self);
                            u32 res_24 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                            u32 mval_28 = 0u;
                            if (res_24 != 0x0u) {
                                u8 flag_25 = detail::readField<u8>(self, 0xb);
                                detail::writeField<u8>(
                                    self, 0xb, static_cast<u8>((static_cast<u32>(flag_25) | 0x4u)));
                                mval_28 = res_24;
                            } else {
                                u32 res_26 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                if (!(res_26 == 0x0u)) {
                                    u8 flag_27 = detail::readField<u8>(self, 0xb);
                                    detail::writeField<u8>(
                                        self, 0xb,
                                        static_cast<u8>((static_cast<u32>(flag_27) | 0x4u)));
                                }
                                mval_28 = res_26;
                            }
                            mval_29 = mval_28;
                        }
                        mval_30 = mval_29;
                    }
                    mval_31 = mval_30;
                }
            } else {
                u32 mval_117 = 0u;
                (void)mval_117;
                if (gval_4 == 0x0u) {
                    detail::setFailed(self);
                    u32 val_32 = detail::readField<u32>(self, 0x18);
                    u32 mval_58 = 0u;
                    if (val_32 == 0x0u) {
                        u32 res_33 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                        u32 mval_37 = 0u;
                        if (res_33 != 0x0u) {
                            u8 flag_34 = detail::readField<u8>(self, 0xb);
                            detail::writeField<u8>(
                                self, 0xb, static_cast<u8>((static_cast<u32>(flag_34) | 0x4u)));
                            mval_37 = res_33;
                        } else {
                            u32 res_35 = detail::vcallAt<u32>(self, 0xc, 0x24);
                            if (!(res_35 == 0x0u)) {
                                u8 flag_36 = detail::readField<u8>(self, 0xb);
                                detail::writeField<u8>(
                                    self, 0xb, static_cast<u8>((static_cast<u32>(flag_36) | 0x4u)));
                            }
                            mval_37 = res_35;
                        }
                        mval_58 = mval_37;
                    } else {
                        u32 mval_57 = 0u;
                        if (gval_4 == 0x0u) {
                            detail::setFailed(self);
                            u32 res_38 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                            u32 mval_42 = 0u;
                            if (res_38 != 0x0u) {
                                u8 flag_39 = detail::readField<u8>(self, 0xb);
                                detail::writeField<u8>(
                                    self, 0xb, static_cast<u8>((static_cast<u32>(flag_39) | 0x4u)));
                                mval_42 = res_38;
                            } else {
                                u32 res_40 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                if (!(res_40 == 0x0u)) {
                                    u8 flag_41 = detail::readField<u8>(self, 0xb);
                                    detail::writeField<u8>(
                                        self, 0xb,
                                        static_cast<u8>((static_cast<u32>(flag_41) | 0x4u)));
                                }
                                mval_42 = res_40;
                            }
                            mval_57 = mval_42;
                        } else {
                            u32 res_43 = botw::abi::call<u32>(0x02de2e40u, gval_4);
                            u32 mval_56 = 0u;
                            if (res_43 != 0x0u) {
                                u32 val_44 = detail::readField<u32>(self, 0x18);
                                u32 val_45 = detail::readField<u32>(detail::globalPtr(res_43), 0x0);
                                if (!((val_44 & val_45) == 0x0u)) {
                                    detail::setFinished(self);
                                }
                                u32 res_46 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                                u32 mval_50 = 0u;
                                if (res_46 != 0x0u) {
                                    u8 flag_47 = detail::readField<u8>(self, 0xb);
                                    detail::writeField<u8>(
                                        self, 0xb,
                                        static_cast<u8>((static_cast<u32>(flag_47) | 0x4u)));
                                    mval_50 = res_46;
                                } else {
                                    u32 res_48 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                    if (!(res_48 == 0x0u)) {
                                        u8 flag_49 = detail::readField<u8>(self, 0xb);
                                        detail::writeField<u8>(
                                            self, 0xb,
                                            static_cast<u8>((static_cast<u32>(flag_49) | 0x4u)));
                                    }
                                    mval_50 = res_48;
                                }
                                mval_56 = mval_50;
                            } else {
                                detail::setFailed(self);
                                u32 res_51 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                                u32 mval_55 = 0u;
                                if (res_51 != 0x0u) {
                                    u8 flag_52 = detail::readField<u8>(self, 0xb);
                                    detail::writeField<u8>(
                                        self, 0xb,
                                        static_cast<u8>((static_cast<u32>(flag_52) | 0x4u)));
                                    mval_55 = res_51;
                                } else {
                                    u32 res_53 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                    if (!(res_53 == 0x0u)) {
                                        u8 flag_54 = detail::readField<u8>(self, 0xb);
                                        detail::writeField<u8>(
                                            self, 0xb,
                                            static_cast<u8>((static_cast<u32>(flag_54) | 0x4u)));
                                    }
                                    mval_55 = res_53;
                                }
                                mval_56 = mval_55;
                            }
                            mval_57 = mval_56;
                        }
                        mval_58 = mval_57;
                    }
                    mval_117 = mval_58;
                } else {
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x2u);
                    u32 res_59 = botw::abi::call<u32>(0x02de2e08u, gval_4,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                    u32 mval_116 = 0u;
                    if (res_59 != 0x0u) {
                        u32 val_60 = detail::readField<u32>(self, 0x14);
                        u32 val_61 = detail::readField<u32>(detail::globalPtr(res_59), 0x0);
                        if (!((val_60 & val_61) == 0x0u)) {
                            detail::setFinished(self);
                        }
                        u32 val_62 = detail::readField<u32>(self, 0x18);
                        u32 mval_88 = 0u;
                        if (val_62 == 0x0u) {
                            u32 res_63 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                            u32 mval_67 = 0u;
                            if (res_63 != 0x0u) {
                                u8 flag_64 = detail::readField<u8>(self, 0xb);
                                detail::writeField<u8>(
                                    self, 0xb, static_cast<u8>((static_cast<u32>(flag_64) | 0x4u)));
                                mval_67 = res_63;
                            } else {
                                u32 res_65 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                if (!(res_65 == 0x0u)) {
                                    u8 flag_66 = detail::readField<u8>(self, 0xb);
                                    detail::writeField<u8>(
                                        self, 0xb,
                                        static_cast<u8>((static_cast<u32>(flag_66) | 0x4u)));
                                }
                                mval_67 = res_65;
                            }
                            mval_88 = mval_67;
                        } else {
                            u32 mval_87 = 0u;
                            if (gval_4 == 0x0u) {
                                detail::setFailed(self);
                                u32 res_68 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                                u32 mval_72 = 0u;
                                if (res_68 != 0x0u) {
                                    u8 flag_69 = detail::readField<u8>(self, 0xb);
                                    detail::writeField<u8>(
                                        self, 0xb,
                                        static_cast<u8>((static_cast<u32>(flag_69) | 0x4u)));
                                    mval_72 = res_68;
                                } else {
                                    u32 res_70 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                    if (!(res_70 == 0x0u)) {
                                        u8 flag_71 = detail::readField<u8>(self, 0xb);
                                        detail::writeField<u8>(
                                            self, 0xb,
                                            static_cast<u8>((static_cast<u32>(flag_71) | 0x4u)));
                                    }
                                    mval_72 = res_70;
                                }
                                mval_87 = mval_72;
                            } else {
                                u32 res_73 = botw::abi::call<u32>(0x02de2e40u, gval_4);
                                u32 mval_86 = 0u;
                                if (res_73 != 0x0u) {
                                    u32 val_74 = detail::readField<u32>(self, 0x18);
                                    u32 val_75 =
                                        detail::readField<u32>(detail::globalPtr(res_73), 0x0);
                                    if (!((val_74 & val_75) == 0x0u)) {
                                        detail::setFinished(self);
                                    }
                                    u32 res_76 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                                    u32 mval_80 = 0u;
                                    if (res_76 != 0x0u) {
                                        u8 flag_77 = detail::readField<u8>(self, 0xb);
                                        detail::writeField<u8>(
                                            self, 0xb,
                                            static_cast<u8>((static_cast<u32>(flag_77) | 0x4u)));
                                        mval_80 = res_76;
                                    } else {
                                        u32 res_78 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                        if (!(res_78 == 0x0u)) {
                                            u8 flag_79 = detail::readField<u8>(self, 0xb);
                                            detail::writeField<u8>(
                                                self, 0xb,
                                                static_cast<u8>(
                                                    (static_cast<u32>(flag_79) | 0x4u)));
                                        }
                                        mval_80 = res_78;
                                    }
                                    mval_86 = mval_80;
                                } else {
                                    detail::setFailed(self);
                                    u32 res_81 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                                    u32 mval_85 = 0u;
                                    if (res_81 != 0x0u) {
                                        u8 flag_82 = detail::readField<u8>(self, 0xb);
                                        detail::writeField<u8>(
                                            self, 0xb,
                                            static_cast<u8>((static_cast<u32>(flag_82) | 0x4u)));
                                        mval_85 = res_81;
                                    } else {
                                        u32 res_83 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                        if (!(res_83 == 0x0u)) {
                                            u8 flag_84 = detail::readField<u8>(self, 0xb);
                                            detail::writeField<u8>(
                                                self, 0xb,
                                                static_cast<u8>(
                                                    (static_cast<u32>(flag_84) | 0x4u)));
                                        }
                                        mval_85 = res_83;
                                    }
                                    mval_86 = mval_85;
                                }
                                mval_87 = mval_86;
                            }
                            mval_88 = mval_87;
                        }
                        mval_116 = mval_88;
                    } else {
                        detail::setFailed(self);
                        u32 val_89 = detail::readField<u32>(self, 0x18);
                        u32 mval_115 = 0u;
                        if (val_89 == 0x0u) {
                            u32 res_90 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                            u32 mval_94 = 0u;
                            if (res_90 != 0x0u) {
                                u8 flag_91 = detail::readField<u8>(self, 0xb);
                                detail::writeField<u8>(
                                    self, 0xb, static_cast<u8>((static_cast<u32>(flag_91) | 0x4u)));
                                mval_94 = res_90;
                            } else {
                                u32 res_92 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                if (!(res_92 == 0x0u)) {
                                    u8 flag_93 = detail::readField<u8>(self, 0xb);
                                    detail::writeField<u8>(
                                        self, 0xb,
                                        static_cast<u8>((static_cast<u32>(flag_93) | 0x4u)));
                                }
                                mval_94 = res_92;
                            }
                            mval_115 = mval_94;
                        } else {
                            u32 mval_114 = 0u;
                            if (gval_4 == 0x0u) {
                                detail::setFailed(self);
                                u32 res_95 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                                u32 mval_99 = 0u;
                                if (res_95 != 0x0u) {
                                    u8 flag_96 = detail::readField<u8>(self, 0xb);
                                    detail::writeField<u8>(
                                        self, 0xb,
                                        static_cast<u8>((static_cast<u32>(flag_96) | 0x4u)));
                                    mval_99 = res_95;
                                } else {
                                    u32 res_97 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                    if (!(res_97 == 0x0u)) {
                                        u8 flag_98 = detail::readField<u8>(self, 0xb);
                                        detail::writeField<u8>(
                                            self, 0xb,
                                            static_cast<u8>((static_cast<u32>(flag_98) | 0x4u)));
                                    }
                                    mval_99 = res_97;
                                }
                                mval_114 = mval_99;
                            } else {
                                u32 res_100 = botw::abi::call<u32>(0x02de2e40u, gval_4);
                                u32 mval_113 = 0u;
                                if (res_100 != 0x0u) {
                                    u32 val_101 = detail::readField<u32>(self, 0x18);
                                    u32 val_102 =
                                        detail::readField<u32>(detail::globalPtr(res_100), 0x0);
                                    if (!((val_101 & val_102) == 0x0u)) {
                                        detail::setFinished(self);
                                    }
                                    u32 res_103 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                                    u32 mval_107 = 0u;
                                    if (res_103 != 0x0u) {
                                        u8 flag_104 = detail::readField<u8>(self, 0xb);
                                        detail::writeField<u8>(
                                            self, 0xb,
                                            static_cast<u8>((static_cast<u32>(flag_104) | 0x4u)));
                                        mval_107 = res_103;
                                    } else {
                                        u32 res_105 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                        if (!(res_105 == 0x0u)) {
                                            u8 flag_106 = detail::readField<u8>(self, 0xb);
                                            detail::writeField<u8>(
                                                self, 0xb,
                                                static_cast<u8>(
                                                    (static_cast<u32>(flag_106) | 0x4u)));
                                        }
                                        mval_107 = res_105;
                                    }
                                    mval_113 = mval_107;
                                } else {
                                    detail::setFailed(self);
                                    u32 res_108 = detail::vcallAt<u32>(self, 0xc, 0x2c);
                                    u32 mval_112 = 0u;
                                    if (res_108 != 0x0u) {
                                        u8 flag_109 = detail::readField<u8>(self, 0xb);
                                        detail::writeField<u8>(
                                            self, 0xb,
                                            static_cast<u8>((static_cast<u32>(flag_109) | 0x4u)));
                                        mval_112 = res_108;
                                    } else {
                                        u32 res_110 = detail::vcallAt<u32>(self, 0xc, 0x24);
                                        if (!(res_110 == 0x0u)) {
                                            u8 flag_111 = detail::readField<u8>(self, 0xb);
                                            detail::writeField<u8>(
                                                self, 0xb,
                                                static_cast<u8>(
                                                    (static_cast<u32>(flag_111) | 0x4u)));
                                        }
                                        mval_112 = res_110;
                                    }
                                    mval_113 = mval_112;
                                }
                                mval_114 = mval_113;
                            }
                            mval_115 = mval_114;
                        }
                        mval_116 = mval_115;
                    }
                    mval_117 = mval_116;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02449678, &action_WaitForKeyInput_calc__02449678);

void action_WaterFloatIgniteToTarget_calc__0245e514(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02345a3cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_4 == 0x0u)) {
        u32 val_5 = detail::readField<u32>(self, 0x74);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x0245e04cu, self, val_6);
    }
}
BOTW_EXPORT(0x0245e514, &action_WaterFloatIgniteToTarget_calc__0245e514);

void action_WeaponDrawn_calc__02462c04(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0234498cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x53u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_4 == 0x0u)) {
        u32 val_5 = detail::readField<u32>(self, 0x24);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x02950b50u, val_6, val_7);
    }
}
BOTW_EXPORT(0x02462c04, &action_WeaponDrawn_calc__02462c04);

void action_WeaponHold_calc__024630a8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0234498cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x54u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_4 == 0x0u)) {
        u32 val_5 = detail::readField<u32>(self, 0x24);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x02950cacu, val_6, val_7);
    }
}
BOTW_EXPORT(0x024630a8, &action_WeaponHold_calc__024630a8);

void action_WillBallAvoidCenterDist_calc__02465930(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02466798u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
    u32 val_6 = detail::readField<u32>(self, 0x68);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_7);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_8);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_6), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
    f32 fres_10 = botw::abi::call<f32>(0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x14),
                                       detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_11 = detail::readField<u32>(self, 0x60);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
    if (!(!(static_cast<f64>(fres_10) > static_cast<f64>(fval_12)))) {
        detail::setFailed(self);
    }
}
BOTW_EXPORT(0x02465930, &action_WillBallAvoidCenterDist_calc__02465930);

void action_WizzrobeVisibleWalk_calc__0246c778(ksys::act::ai::ActionBase* self) {
    f32 fval_1 = detail::readField<f32>(self, 0xec);
    if (!(!(static_cast<f64>(fval_1) > static_cast<f64>(1.1920929e-07f)))) {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0xec));
    }
    u8 flag_3 = detail::readField<u8>(self, 0xb);
    if ((static_cast<u32>(flag_3) & 0x1u) != 0x0u) {
        u32 val_4 = detail::readField<u32>(self, 0xdc);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        if (!(static_cast<f64>(fval_5) > static_cast<f64>(0.0f))) {
            botw::abi::call<void>(0x022e1394u, self);
            u8 flag_7 = detail::readField<u8>(self, 0xb);
            if ((static_cast<u32>(flag_7) & 0x1u) != 0x0u) {
                u32 val_8 = detail::readField<u32>(self, 0xdc);
                f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
                if (!(!(static_cast<f64>(fval_9) > static_cast<f64>(0.0f)))) {
                    botw::abi::call<void>(0x022e24ccu, self);
                }
            } else {
                if (!(((static_cast<u32>(flag_7) >> 1u) & 0x1u) == 0x0u)) {
                    u32 val_10 = detail::readField<u32>(self, 0xdc);
                    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
                    if (!(!(static_cast<f64>(fval_11) > static_cast<f64>(0.0f)))) {
                        botw::abi::call<void>(0x022e24ccu, self);
                    }
                }
            }
        } else {
            botw::abi::call<void>(0x022e1f00u, self);
            botw::abi::call<void>(0x022e24ccu, self);
        }
    } else {
        if (((static_cast<u32>(flag_3) >> 1u) & 0x1u) == 0x0u) {
            botw::abi::call<void>(0x022e1394u, self);
            u8 flag_14 = detail::readField<u8>(self, 0xb);
            if ((static_cast<u32>(flag_14) & 0x1u) != 0x0u) {
                u32 val_15 = detail::readField<u32>(self, 0xdc);
                f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_15), 0x0);
                if (!(!(static_cast<f64>(fval_16) > static_cast<f64>(0.0f)))) {
                    botw::abi::call<void>(0x022e24ccu, self);
                }
            } else {
                if (!(((static_cast<u32>(flag_14) >> 1u) & 0x1u) == 0x0u)) {
                    u32 val_17 = detail::readField<u32>(self, 0xdc);
                    f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
                    if (!(!(static_cast<f64>(fval_18) > static_cast<f64>(0.0f)))) {
                        botw::abi::call<void>(0x022e24ccu, self);
                    }
                }
            }
        } else {
            u32 val_19 = detail::readField<u32>(self, 0xdc);
            f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
            if (!(static_cast<f64>(fval_20) > static_cast<f64>(0.0f))) {
                botw::abi::call<void>(0x022e1394u, self);
                u8 flag_22 = detail::readField<u8>(self, 0xb);
                if ((static_cast<u32>(flag_22) & 0x1u) != 0x0u) {
                    u32 val_23 = detail::readField<u32>(self, 0xdc);
                    f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
                    if (!(!(static_cast<f64>(fval_24) > static_cast<f64>(0.0f)))) {
                        botw::abi::call<void>(0x022e24ccu, self);
                    }
                } else {
                    if (!(((static_cast<u32>(flag_22) >> 1u) & 0x1u) == 0x0u)) {
                        u32 val_25 = detail::readField<u32>(self, 0xdc);
                        f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_25), 0x0);
                        if (!(!(static_cast<f64>(fval_26) > static_cast<f64>(0.0f)))) {
                            botw::abi::call<void>(0x022e24ccu, self);
                        }
                    }
                }
            } else {
                botw::abi::call<void>(0x022e1f00u, self);
                botw::abi::call<void>(0x022e24ccu, self);
            }
        }
    }
}
BOTW_EXPORT(0x0246c778, &action_WizzrobeVisibleWalk_calc__0246c778);

void action_AssassinBossIronBallAttack_calc__024f1d18(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0xd4);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xc, 0x2c);
    if (res_2 != 0x0u) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100ce788u);
        u32 res_3 =
            botw::abi::call<u32>(0x037b82e8u, self, detail::addOffset(stack_buf.ptr(), 0x8));
        if (res_3 == 0x0u) {
            detail::setFinished(self);
            return;
        } else {
            detail::setFailed(self);
            return;
        }
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xc, 0x24);
        if (res_4 == 0x0u) {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xc, 0x34);
            if (!(res_5 == 0x0u)) {
                u32 res_6 = botw::abi::call<u32>(0x024f1a28u, self);
                u32 mval_10 = 0u;
                if (res_6 == 0x0u) {
                    mval_10 = 0x0u;
                } else {
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x100ce780u);
                    u32 res_7 = botw::abi::call<u32>(0x037b82e8u, self,
                                                     detail::addOffset(stack_buf.ptr(), 0x10));
                    u32 mval_8 = 0u;
                    if (res_7 != 0x0u) {
                        mval_8 = 0x0u;
                    } else {
                        mval_8 = 0x1u;
                    }
                    mval_10 = mval_8;
                }
                if (!(mval_10 == 0x0u)) {
                    botw::abi::call<void>(0x037b8284u, self, 0x100ce780u, 0x0u);
                }
            }
            return;
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100ce788u);
            u32 res_11 =
                botw::abi::call<u32>(0x037b82e8u, self, detail::addOffset(stack_buf.ptr(), 0x8));
            if (res_11 == 0x0u) {
                detail::setFinished(self);
                return;
            } else {
                detail::setFailed(self);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x024f1d18, &action_AssassinBossIronBallAttack_calc__024f1d18);

void action_StalEnemyBlownOff_calc__028eb6f8(ksys::act::ai::ActionBase* self) {
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0xd4);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xc, 0x2c);
    if (res_2 != 0x0u) {
        u32 res_3 = detail::vcallAt<u32>(self, 0xc, 0xd4);
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xc, 0x2c);
        if (res_4 == 0x0u) {
            u32 res_5 = detail::vcallAt<u32>(self, 0xc, 0xd4);
            u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(res_5), 0xc, 0x24);
            if (!(res_6 == 0x0u)) {
                detail::setFailed(self);
            }
            return;
        } else {
            detail::setFinished(self);
            return;
        }
    } else {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xc, 0x24);
        if (res_7 == 0x0u) {
            return;
        } else {
            u32 res_8 = detail::vcallAt<u32>(self, 0xc, 0xd4);
            u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(res_8), 0xc, 0x2c);
            if (res_9 == 0x0u) {
                u32 res_10 = detail::vcallAt<u32>(self, 0xc, 0xd4);
                u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_10), 0xc, 0x24);
                if (!(res_11 == 0x0u)) {
                    detail::setFailed(self);
                }
                return;
            } else {
                detail::setFinished(self);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x028eb6f8, &action_StalEnemyBlownOff_calc__028eb6f8);

void action_PlayerCaught_calc__02c67a38(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0378af6cu, val_1);
    if (res_2 != 0x0u) {
        u32 res_3 = botw::abi::call<u32>(0x0378af6cu, val_1);
        u32 gval_4 = detail::readGlobal<u32>(0x10485cd8u);
        if (!(gval_4 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101c9568u);
        }
        if (!(res_3 == 0x0u)) {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xe8, 0xc, 0x10485cdcu);
            if (!(res_5 == 0x0u)) {
                if (!(res_3 == 0x0u)) {
                    u32 val_6 = detail::readField<u32>(detail::globalPtr(res_3), 0x364);
                    if (!(((val_6 >> 6u) & 0x1u) == 0x0u)) {
                        botw::abi::call<void>(0x0378b1f0u, val_1, 0x0u);
                    }
                }
            }
        }
        u32 res_8 = botw::abi::call<u32>(0x037966a8u, val_1);
        if (!(res_8 == 0x0u)) {
            u32 res_9 = botw::abi::call<u32>(0x0344c5c4u, res_8);
            u32 res_10 =
                botw::abi::call<u32>(0x033a5b88u, res_9, detail::addOffset(stack_buf.ptr(), 0x20),
                                     0x0u, 0x0u, 0x0u, 0x0u, 0x0u);
            if (!(res_10 == 0x0u)) {
                f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_11);
                f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_12);
                f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_13);
                botw::abi::call<void>(0x0344c0b8u, res_8, detail::addOffset(stack_buf.ptr(), 0x14));
                f32 fres_15 =
                    botw::abi::call<f32>(0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x8),
                                         detail::addOffset(stack_buf.ptr(), 0x14));
                if (!(!(static_cast<f64>(fres_15) > static_cast<f64>(3.0f)))) {
                    u32 val_16 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x0378b1f0u, val_16, 0x0u);
                    detail::setFailed(self);
                }
            }
        }
    } else {
        detail::setFinished(self);
        u32 res_18 = botw::abi::call<u32>(0x037966a8u, val_1);
        if (!(res_18 == 0x0u)) {
            u32 res_19 = botw::abi::call<u32>(0x0344c5c4u, res_18);
            u32 res_20 =
                botw::abi::call<u32>(0x033a5b88u, res_19, detail::addOffset(stack_buf.ptr(), 0x20),
                                     0x0u, 0x0u, 0x0u, 0x0u, 0x0u);
            if (!(res_20 == 0x0u)) {
                f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_21);
                f32 fval_22 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_22);
                f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_23);
                botw::abi::call<void>(0x0344c0b8u, res_18,
                                      detail::addOffset(stack_buf.ptr(), 0x14));
                f32 fres_25 =
                    botw::abi::call<f32>(0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x8),
                                         detail::addOffset(stack_buf.ptr(), 0x14));
                if (!(!(static_cast<f64>(fres_25) > static_cast<f64>(3.0f)))) {
                    u32 val_26 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x0378b1f0u, val_26, 0x0u);
                    detail::setFailed(self);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02c67a38, &action_PlayerCaught_calc__02c67a38);

void action_PlayerCleaningAround_calc__02c68328(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x12fc);
    if (static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f)) {
        botw::abi::call<void>(0x037924b4u, (val_1 + 0x12fcu));
        return;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101c9748u);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
        u32 res_4 =
            botw::abi::call<u32>(0x034bcbbcu, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_4 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x101c9750u);
            u32 res_5 =
                botw::abi::call<u32>(0x034a9a10u, res_4, detail::addOffset(stack_buf.ptr(), 0x10));
            if (!(res_5 == 0x0u)) {
                u32 res_6 = botw::abi::call<u32>(0x03485c18u, res_5);
                if (!(res_6 == 0x0u)) {
                    botw::abi::call<void>(0x03485f68u, res_5);
                }
            }
        }
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x02c68328, &action_PlayerCleaningAround_calc__02c68328);

void action_PlayerCutAfterJump_calc__02c6a69c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x80u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02da4a04u, val_1);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d7a7d4u, val_3);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
    if (!(res_6 == 0x0u)) {
        u32 res_7 =
            botw::abi::call<u32>(0x0344a538u, res_6, detail::addOffset(stack_buf.ptr(), 0x38));
        if (!(res_7 == 0x0u)) {
            u32 val_8 = detail::readField<u32>(self, 0x0);
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x38);
            detail::writeField<f32>(detail::globalPtr(val_8), 0x12c8, fval_9);
            f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            detail::writeField<f32>(detail::globalPtr(val_8), 0x12cc, fval_10);
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x40);
            detail::writeField<f32>(detail::globalPtr(val_8), 0x12d0, fval_11);
        }
        u32 val_12 = detail::readField<u32>(self, 0x0);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_12), 0x12cc);
        botw::abi::call<void>(0x02d89598u, val_12, 0x0u, fval_13);
    }
    u32 val_15 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_15);
    detail::vcallAt<void>(self, 0xc, 0x104);
    u32 val_18 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x10263a00u);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x10263910u);
    u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x54, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x37166a4u);
    u32 res_20 =
        botw::abi::call<u32>(0x0370f324u, val_19, 0x3u, detail::addOffset(stack_buf.ptr(), 0x44),
                             0x0u, 0x0u, detail::addOffset(stack_buf.ptr(), 0x54), 0x1u);
    u32 val_21 = detail::readField<u32>(self, 0x0);
    if (res_20 == 0x0u) {
        u32 val_22 = detail::readField<u32>(detail::globalPtr(val_21), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x3716708u);
        u32 res_23 = botw::abi::call<u32>(0x0370f324u, val_22, 0x3u, 0x0u, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x5c), 0x1u);
        if (!(res_23 == 0x0u)) {
            u32 val_24 = detail::readField<u32>(self, 0x0);
            u32 res_25 = botw::abi::call<u32>(0x02da588cu, val_24);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x0u);
            detail::writeField<u8>(stack_buf.ptr(), 0x20, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0xffffffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x1u);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x1u);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1u);
            detail::writeField<u8>(stack_buf.ptr(), 0x34, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x0u);
            botw::abi::call<void>(0x0294cbccu, val_24, res_25,
                                  detail::addOffset(stack_buf.ptr(), 0xc));
        }
        u32 val_27 = detail::readField<u32>(self, 0x0);
        u32 res_28 = botw::abi::call<u32>(0x02c19940u, val_27);
        if (!(res_28 == 0x0u)) {
            u32 val_29 = detail::readField<u32>(self, 0x0);
            u32 val_30 = detail::readField<u32>(detail::globalPtr(val_29), 0x39c);
            u32 val_31 = detail::readField<u32>(detail::globalPtr(val_30), 0x78);
            u32 val_32 = detail::readField<u32>(detail::globalPtr(val_31), 0x240);
            u32 val_33 = detail::readField<u32>(detail::globalPtr(val_31), 0x244);
            u32 mval_34 = 0u;
            if (val_32 <= 0x15u) {
                mval_34 = val_33;
            } else {
                mval_34 = (val_33 + 0x54u);
            }
            u32 val_35 = detail::readField<u32>(detail::globalPtr(mval_34), 0x0);
            u32 val_36 = detail::readField<u32>(detail::globalPtr(val_31), 0x240);
            f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_35), 0x61c);
            u32 val_38 = detail::readField<u32>(detail::globalPtr(val_31), 0x244);
            u32 mval_39 = 0u;
            if (val_36 <= 0x15u) {
                mval_39 = val_38;
            } else {
                mval_39 = (val_38 + 0x54u);
            }
            u32 val_40 = detail::readField<u32>(detail::globalPtr(mval_39), 0x0);
            f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_40), 0x64c);
            detail::writeField<f32>(detail::globalPtr((val_29 + 0x17e4u)), 0x8, -1.0f);
            detail::writeField<f32>(detail::globalPtr((val_29 + 0x17e4u)), 0x0,
                                    static_cast<f32>(fval_37 * fval_41));
            detail::writeField<f32>(detail::globalPtr((val_29 + 0x17e4u)), 0x4,
                                    static_cast<f32>(fval_37 * fval_41));
            u32 val_42 = detail::readField<u32>(self, 0x0);
            u32 val_43 = detail::readField<u32>(detail::globalPtr(val_42), 0x8e8);
            detail::writeField<u32>(detail::globalPtr(val_42), 0x8e8, (val_43 | 0x4u));
        }
    } else {
        botw::abi::call<void>(0x02da3470u, val_21, detail::addOffset(stack_buf.ptr(), 0x44));
        u32 val_45 = detail::readField<u32>(self, 0x0);
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x10u));
        u32 res_46 = botw::abi::call<u32>(0x02da588cu, val_45);
        botw::abi::call<void>(0x0294d2d4u, val_45, res_46, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x44),
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x1u, 1.0f, 1.0f);
        u32 val_48 = detail::readField<u32>(self, 0x0);
        u32 res_49 = botw::abi::call<u32>(0x02c19940u, val_48);
        if (!(res_49 == 0x0u)) {
            u32 val_50 = detail::readField<u32>(self, 0x0);
            u32 val_51 = detail::readField<u32>(detail::globalPtr(val_50), 0x39c);
            u32 val_52 = detail::readField<u32>(detail::globalPtr(val_51), 0x78);
            u32 val_53 = detail::readField<u32>(detail::globalPtr(val_52), 0x240);
            u32 val_54 = detail::readField<u32>(detail::globalPtr(val_52), 0x244);
            u32 mval_55 = 0u;
            if (val_53 <= 0x15u) {
                mval_55 = val_54;
            } else {
                mval_55 = (val_54 + 0x54u);
            }
            u32 val_56 = detail::readField<u32>(detail::globalPtr(mval_55), 0x0);
            u32 val_57 = detail::readField<u32>(detail::globalPtr(val_52), 0x240);
            f32 fval_58 = detail::readField<f32>(detail::globalPtr(val_56), 0x61c);
            u32 val_59 = detail::readField<u32>(detail::globalPtr(val_52), 0x244);
            u32 mval_60 = 0u;
            if (val_57 <= 0x15u) {
                mval_60 = val_59;
            } else {
                mval_60 = (val_59 + 0x54u);
            }
            u32 val_61 = detail::readField<u32>(detail::globalPtr(mval_60), 0x0);
            f32 fval_62 = detail::readField<f32>(detail::globalPtr(val_61), 0x64c);
            detail::writeField<f32>(detail::globalPtr((val_50 + 0x17e4u)), 0x8, -1.0f);
            detail::writeField<f32>(detail::globalPtr((val_50 + 0x17e4u)), 0x0,
                                    static_cast<f32>(fval_58 * fval_62));
            detail::writeField<f32>(detail::globalPtr((val_50 + 0x17e4u)), 0x4,
                                    static_cast<f32>(fval_58 * fval_62));
            u32 val_63 = detail::readField<u32>(self, 0x0);
            u32 val_64 = detail::readField<u32>(detail::globalPtr(val_63), 0x8e8);
            detail::writeField<u32>(detail::globalPtr(val_63), 0x8e8, (val_64 | 0x4u));
        }
    }
    u32 val_65 = detail::readField<u32>(self, 0x0);
    u32 res_66 = botw::abi::call<u32>(0x02d72a38u, val_65, 0x0u, 0x0u);
    if (!(res_66 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x02c6a69c, &action_PlayerCutAfterJump_calc__02c6a69c);

void action_PlayerCutDash_calc__02c6cd00(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x80u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02da4a04u, val_1);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x10263a00u);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x10263910u);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x54, 0x37166a4u);
    u32 res_5 =
        botw::abi::call<u32>(0x0370f324u, val_4, 0x3u, detail::addOffset(stack_buf.ptr(), 0x40),
                             0x0u, 0x0u, detail::addOffset(stack_buf.ptr(), 0x50), 0x1u);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    if (res_5 == 0x0u) {
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x3716708u);
        u32 res_8 = botw::abi::call<u32>(0x0370f324u, val_7, 0x3u, 0x0u, 0x0u, 0x0u,
                                         detail::addOffset(stack_buf.ptr(), 0x58), 0x1u);
        if (!(res_8 == 0x0u)) {
            u32 val_9 = detail::readField<u32>(self, 0x0);
            u32 res_10 = botw::abi::call<u32>(0x02da588cu, val_9);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
            detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
            detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
            botw::abi::call<void>(0x0294cbccu, val_9, res_10,
                                  detail::addOffset(stack_buf.ptr(), 0x8));
        }
        u32 val_12 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d7a7d4u, val_12);
        u32 val_14 = detail::readField<u32>(self, 0x0);
        u32 res_15 = botw::abi::call<u32>(0x02c19940u, val_14);
        if (!(res_15 == 0x0u)) {
            u32 val_16 = detail::readField<u32>(self, 0x0);
            u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x39c);
            u32 val_18 = detail::readField<u32>(detail::globalPtr(val_17), 0x78);
            u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x240);
            u32 val_20 = detail::readField<u32>(detail::globalPtr(val_18), 0x244);
            u32 mval_21 = 0u;
            if (val_19 <= 0x15u) {
                mval_21 = val_20;
            } else {
                mval_21 = (val_20 + 0x54u);
            }
            u32 val_22 = detail::readField<u32>(detail::globalPtr(mval_21), 0x0);
            u32 val_23 = detail::readField<u32>(detail::globalPtr(val_18), 0x240);
            f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_22), 0x61c);
            u32 val_25 = detail::readField<u32>(detail::globalPtr(val_18), 0x244);
            u32 mval_26 = 0u;
            if (val_23 <= 0x15u) {
                mval_26 = val_25;
            } else {
                mval_26 = (val_25 + 0x54u);
            }
            u32 val_27 = detail::readField<u32>(detail::globalPtr(mval_26), 0x0);
            f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_27), 0x64c);
            detail::writeField<f32>(detail::globalPtr((val_16 + 0x17e4u)), 0x8, -1.0f);
            detail::writeField<f32>(detail::globalPtr((val_16 + 0x17e4u)), 0x0,
                                    static_cast<f32>(fval_24 * fval_28));
            detail::writeField<f32>(detail::globalPtr((val_16 + 0x17e4u)), 0x4,
                                    static_cast<f32>(fval_24 * fval_28));
            u32 val_29 = detail::readField<u32>(self, 0x0);
            u32 val_30 = detail::readField<u32>(detail::globalPtr(val_29), 0x8e8);
            detail::writeField<u32>(detail::globalPtr(val_29), 0x8e8, (val_30 | 0x4u));
        }
    } else {
        botw::abi::call<void>(0x02da3470u, val_6, detail::addOffset(stack_buf.ptr(), 0x40));
        u32 val_32 = detail::readField<u32>(self, 0x0);
        u32 res_33 = botw::abi::call<u32>(0x02da588cu, val_32);
        botw::abi::call<void>(0x0294d2d4u, val_32, res_33, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x40), 0x0u, 0x1u, 1.0f, 1.0f);
        u32 val_35 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d7a7d4u, val_35);
        u32 val_37 = detail::readField<u32>(self, 0x0);
        u32 res_38 = botw::abi::call<u32>(0x02c19940u, val_37);
        if (!(res_38 == 0x0u)) {
            u32 val_39 = detail::readField<u32>(self, 0x0);
            u32 val_40 = detail::readField<u32>(detail::globalPtr(val_39), 0x39c);
            u32 val_41 = detail::readField<u32>(detail::globalPtr(val_40), 0x78);
            u32 val_42 = detail::readField<u32>(detail::globalPtr(val_41), 0x240);
            u32 val_43 = detail::readField<u32>(detail::globalPtr(val_41), 0x244);
            u32 mval_44 = 0u;
            if (val_42 <= 0x15u) {
                mval_44 = val_43;
            } else {
                mval_44 = (val_43 + 0x54u);
            }
            u32 val_45 = detail::readField<u32>(detail::globalPtr(mval_44), 0x0);
            u32 val_46 = detail::readField<u32>(detail::globalPtr(val_41), 0x240);
            f32 fval_47 = detail::readField<f32>(detail::globalPtr(val_45), 0x61c);
            u32 val_48 = detail::readField<u32>(detail::globalPtr(val_41), 0x244);
            u32 mval_49 = 0u;
            if (val_46 <= 0x15u) {
                mval_49 = val_48;
            } else {
                mval_49 = (val_48 + 0x54u);
            }
            u32 val_50 = detail::readField<u32>(detail::globalPtr(mval_49), 0x0);
            f32 fval_51 = detail::readField<f32>(detail::globalPtr(val_50), 0x64c);
            detail::writeField<f32>(detail::globalPtr((val_39 + 0x17e4u)), 0x8, -1.0f);
            detail::writeField<f32>(detail::globalPtr((val_39 + 0x17e4u)), 0x0,
                                    static_cast<f32>(fval_47 * fval_51));
            detail::writeField<f32>(detail::globalPtr((val_39 + 0x17e4u)), 0x4,
                                    static_cast<f32>(fval_47 * fval_51));
            u32 val_52 = detail::readField<u32>(self, 0x0);
            u32 val_53 = detail::readField<u32>(detail::globalPtr(val_52), 0x8e8);
            detail::writeField<u32>(detail::globalPtr(val_52), 0x8e8, (val_53 | 0x4u));
        }
    }
    detail::vcallAt<void>(self, 0xc, 0x104);
    u32 val_55 = detail::readField<u32>(self, 0x0);
    u32 res_56 = botw::abi::call<u32>(0x037966a8u, val_55);
    if (!(res_56 == 0x0u)) {
        u32 res_57 =
            botw::abi::call<u32>(0x0344a538u, res_56, detail::addOffset(stack_buf.ptr(), 0x34));
        if (!(res_57 == 0x0u)) {
            u32 val_58 = detail::readField<u32>(self, 0x0);
            f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            detail::writeField<f32>(detail::globalPtr(val_58), 0x12c8, fval_59);
            f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x38);
            detail::writeField<f32>(detail::globalPtr(val_58), 0x12cc, fval_60);
            f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            detail::writeField<f32>(detail::globalPtr(val_58), 0x12d0, fval_61);
        }
        u32 val_62 = detail::readField<u32>(self, 0x0);
        f32 fval_63 = detail::readField<f32>(detail::globalPtr(val_62), 0x12cc);
        botw::abi::call<void>(0x02d89598u, val_62, 0x0u, fval_63);
    }
    u32 val_65 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_65);
    u32 val_67 = detail::readField<u32>(self, 0x0);
    u32 res_68 = botw::abi::call<u32>(0x02d72a38u, val_67, 0x0u, 0x0u);
    if (!(res_68 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x02c6cd00, &action_PlayerCutDash_calc__02c6cd00);

void action_PlayerCutHorseJumpLand_calc__02c6f84c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 res_3 = botw::abi::call<u32>(0x0370e3bcu, val_2, 0x0u, 0x0u);
    if (res_3 == 0x0u) {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37166a4u);
        u32 res_6 = botw::abi::call<u32>(0x0370f324u, val_5, 0x2u, 0x0u, 0x0u, 0x0u,
                                         detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        if (!(res_6 == 0x0u)) {
            u32 val_7 = detail::readField<u32>(self, 0x0);
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x8dc);
            detail::writeField<u32>(detail::globalPtr(val_7), 0x8dc, (val_8 | 0x8000000u));
            detail::writeField<u8>(self, 0x10, static_cast<u8>(0x1u));
        }
        return;
    } else {
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x02c6f84c, &action_PlayerCutHorseJumpLand_calc__02c6f84c);

void action_PlayerGrabThrow_calc__02c91ab4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    botw::abi::call<void>(0x037945e8u, (val_1 + 0x1ae4u), detail::addOffset(stack_buf.ptr(), 0x8),
                          0.0299999993f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x37165dcu);
    u32 res_5 = botw::abi::call<u32>(0x0370f324u, val_4, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0xc), 0x1u);
    if (!(res_5 == 0x0u)) {
        botw::abi::call<void>(0x02c916e4u, self);
        u32 val_7 = detail::readField<u32>(self, 0x0);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x8dc);
        detail::writeField<u32>(detail::globalPtr(val_7), 0x8dc, (val_8 & 0xffffffdfu));
    }
    detail::vcallAt<void>(self, 0xc, 0x104);
    u32 val_10 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_10);
}
BOTW_EXPORT(0x02c91ab4, &action_PlayerGrabThrow_calc__02c91ab4);

void action_PlayerGuardJust_calc__02c93de8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d7a7d4u, val_1);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x37166a4u);
    u32 res_5 = botw::abi::call<u32>(0x0370f324u, val_4, 0xeu, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x44), 0x1u);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    if (res_5 == 0x0u) {
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x3716708u);
        u32 res_8 = botw::abi::call<u32>(0x0370f324u, val_7, 0xeu, 0x0u, 0x0u, 0x0u,
                                         detail::addOffset(stack_buf.ptr(), 0x4c), 0x1u);
        if (!(res_8 == 0x0u)) {
            u32 val_9 = detail::readField<u32>(self, 0x0);
            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x83c);
            detail::writeField<u32>(detail::globalPtr(val_9), 0x83c, (val_10 & 0xffffffdfu));
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x10263a00u);
    } else {
        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_6), 0x83c);
        detail::writeField<u32>(detail::globalPtr(val_6), 0x83c, (val_11 | 0x20u));
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x10263a00u);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10263910u);
    }
    u32 val_12 = detail::readField<u32>(self, 0x0);
    u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x37166a4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x54, 0xffffu);
    u32 res_14 =
        botw::abi::call<u32>(0x0370f324u, val_13, 0x3u, detail::addOffset(stack_buf.ptr(), 0x34),
                             0x0u, 0x0u, detail::addOffset(stack_buf.ptr(), 0x54), 0x1u);
    u32 val_15 = detail::readField<u32>(self, 0x0);
    if (res_14 == 0x0u) {
        u32 val_16 = detail::readField<u32>(detail::globalPtr(val_15), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x3716708u);
        u32 res_17 = botw::abi::call<u32>(0x0370f324u, val_16, 0x3u, 0x0u, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x5c), 0x1u);
        if (!(res_17 == 0x0u)) {
            u32 val_18 = detail::readField<u32>(self, 0x0);
            u32 res_19 = botw::abi::call<u32>(0x02d95b74u, val_18);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
            detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
            detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
            botw::abi::call<void>(0x0294cbccu, val_18, res_19,
                                  detail::addOffset(stack_buf.ptr(), 0x8));
        }
        detail::vcallAt<void>(self, 0xc, 0x104);
        u32 val_22 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d6b514u, val_22);
    } else {
        u32 res_23 = botw::abi::call<u32>(0x02d95b74u, val_15);
        botw::abi::call<void>(0x0294d2d4u, val_15, res_23, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x34), 0x0u, 0x1u, 1.0f, 1.0f);
        detail::vcallAt<void>(self, 0xc, 0x104);
        u32 val_26 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d6b514u, val_26);
    }
}
BOTW_EXPORT(0x02c93de8, &action_PlayerGuardJust_calc__02c93de8);

void action_PlayerHellNoFade_calc__02c97ecc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x030bb668u, (val_1 + 0x898u));
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x8d4);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x8d4, (val_3 | 0x8u));
    botw::abi::call<void>(0x030bb69cu, (val_1 + 0x898u));
    u32 val_5 = detail::readField<u32>(self, 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x12fc);
    if (static_cast<f64>(fval_6) > static_cast<f64>(1.1920929e-07f)) {
        botw::abi::call<void>(0x037924b4u, (val_5 + 0x12fcu));
        return;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101d0788u);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x3a0);
        u32 res_8 =
            botw::abi::call<u32>(0x034bcbbcu, val_7, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_8 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x101d0790u);
            u32 res_9 =
                botw::abi::call<u32>(0x034a9a10u, res_8, detail::addOffset(stack_buf.ptr(), 0x10));
            if (!(res_9 == 0x0u)) {
                botw::abi::call<void>(0x03485f68u, res_9);
            }
        }
        u32 gval_11 = detail::readGlobal<u32>(0x1047c318u);
        if (gval_11 == 0x0u) {
            detail::setFinished(self);
            return;
        } else {
            u32 val_12 = detail::readField<u32>(detail::globalPtr(gval_11), 0x120);
            if (static_cast<s32>(val_12) <= static_cast<s32>(0xau)) {
                return;
            } else {
                detail::setFinished(self);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x02c97ecc, &action_PlayerHellNoFade_calc__02c97ecc);

void action_PlayerHellStartWait_calc__02c986d4(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x030bb668u, (val_1 + 0x898u));
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x8d4);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x8d4, (val_3 | 0x8u));
    botw::abi::call<void>(0x030bb69cu, (val_1 + 0x898u));
    u32 val_5 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_5);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02ddfd30u, val_7);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x848);
    detail::writeField<u32>(detail::globalPtr(val_8), 0x848, (val_9 | 0x10u));
}
BOTW_EXPORT(0x02c986d4, &action_PlayerHellStartWait_calc__02c986d4);

void action_PlayerKokkoGlide_calc__02ca2b90(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02cb806cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x12fc);
    if (static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f)) {
        botw::abi::call<void>(0x037924b4u, (val_2 + 0x12fcu));
        u32 val_5 = detail::readField<u32>(self, 0x0);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x8e4);
        detail::writeField<u32>(detail::globalPtr(val_5), 0x8e4, (val_6 | 0x80u));
        u32 val_7 = detail::readField<u32>(self, 0x0);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x12fc);
        if (!(static_cast<f64>(fval_8) > static_cast<f64>(1.1920929e-07f))) {
            u32 res_9 = botw::abi::call<u32>(0x02d8f970u, val_7);
            if (!(res_9 == 0x0u)) {
                u32 val_10 = detail::readField<u32>(self, 0x0);
                detail::vcallAt<void>(detail::globalPtr(val_10), 0xe8, 0x724, 0x0u);
                detail::writeField<u8>(self, 0x54, static_cast<u8>(0x1u));
            }
        }
    } else {
        u32 val_11 = detail::readField<u32>(self, 0x4c);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
        botw::abi::call<void>(0x02d90a54u, val_2, 0x0u, fval_12);
        u32 val_14 = detail::readField<u32>(self, 0x0);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x8e4);
        detail::writeField<u32>(detail::globalPtr(val_14), 0x8e4, (val_15 & 0xffffff7fu));
        u32 val_16 = detail::readField<u32>(self, 0x0);
        f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x12fc);
        if (!(static_cast<f64>(fval_17) > static_cast<f64>(1.1920929e-07f))) {
            u32 res_18 = botw::abi::call<u32>(0x02d8f970u, val_16);
            if (!(res_18 == 0x0u)) {
                u32 val_19 = detail::readField<u32>(self, 0x0);
                detail::vcallAt<void>(detail::globalPtr(val_19), 0xe8, 0x724, 0x0u);
                detail::writeField<u8>(self, 0x54, static_cast<u8>(0x1u));
            }
        }
    }
}
BOTW_EXPORT(0x02ca2b90, &action_PlayerKokkoGlide_calc__02ca2b90);

void action_PlayerLargeDamage_calc__02cab1f8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02d8e888u, val_1);
    if (!(res_2 != 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02ddfcbcu, val_3);
    }
    u32 val_5 = detail::readField<u32>(self, 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x12fc);
    if (static_cast<f64>(fval_6) > static_cast<f64>(1.1920929e-07f)) {
        botw::abi::call<void>(0x037924b4u, (val_5 + 0x12fcu));
        u32 val_8 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d6b514u, val_8);
    } else {
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_5), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3716640u);
        u32 res_10 = botw::abi::call<u32>(0x0370f324u, val_9, 0x23u, 0x0u, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        if (res_10 == 0x0u) {
            u32 val_11 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02d6b514u, val_11);
        } else {
            detail::setFinished(self);
            u32 val_12 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02d6b514u, val_12);
        }
    }
}
BOTW_EXPORT(0x02cab1f8, &action_PlayerLargeDamage_calc__02cab1f8);

void action_PlayerLaunch_calc__02cadf20(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02d8e888u, val_1);
    if (!(res_2 != 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02ddfcbcu, val_3);
    }
    u32 val_5 = detail::readField<u32>(self, 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x12fc);
    if (static_cast<f64>(fval_6) > static_cast<f64>(1.1920929e-07f)) {
        botw::abi::call<void>(0x037924b4u, (val_5 + 0x12fcu));
        u32 val_8 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d6b514u, val_8);
    } else {
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_5), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3716640u);
        u32 res_10 = botw::abi::call<u32>(0x0370f324u, val_9, 0x23u, 0x0u, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        if (res_10 == 0x0u) {
            u32 val_11 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02d6b514u, val_11);
        } else {
            detail::setFinished(self);
            u32 val_12 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02d6b514u, val_12);
        }
    }
}
BOTW_EXPORT(0x02cadf20, &action_PlayerLaunch_calc__02cadf20);

void action_PlayerSkin_calc__02cd3f44(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1ae8, 0.0f);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02d6b514u, val_2);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x12a8);
    u32 mval_18 = 0u;
    u32 mval_19 = 0u;
    if (static_cast<u32>(flag_5) != 0x0u) {
        mval_18 = res_3;
        mval_19 = val_4;
    } else {
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x1308);
        u32 mval_16 = 0u;
        u32 mval_17 = 0u;
        if (static_cast<f64>(fval_6) > static_cast<f64>(1.1920929e-07f)) {
            u32 res_7 = botw::abi::call<u32>(0x037924b4u, (val_4 + 0x1308u));
            u32 val_8 = detail::readField<u32>(self, 0x0);
            mval_16 = res_7;
            mval_17 = val_8;
        } else {
            u32 gval_9 = detail::readGlobal<u32>(0x1046ce48u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x180000au);
            u32 res_10 =
                botw::abi::call<u32>(0x03172e00u, gval_9, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 mval_13 = 0u;
            if (res_10 == 0x0u) {
                mval_13 = res_10;
            } else {
                u32 gval_11 = detail::readGlobal<u32>(0x1046ce48u);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x180000au);
                u32 res_12 = botw::abi::call<u32>(0x03172a24u, gval_11,
                                                  detail::addOffset(stack_buf.ptr(), 0xc), 0x0u);
                mval_13 = res_12;
            }
            u32 val_14 = detail::readField<u32>(self, 0x0);
            detail::writeField<u8>(detail::globalPtr(val_14), 0x12a8, static_cast<u8>(0x1u));
            u32 val_15 = detail::readField<u32>(self, 0x0);
            mval_16 = mval_13;
            mval_17 = val_15;
        }
        mval_18 = mval_16;
        mval_19 = mval_17;
    }
    f32 fval_20 = detail::readField<f32>(detail::globalPtr(mval_19), 0x12fc);
    if (static_cast<f64>(fval_20) > static_cast<f64>(1.1920929e-07f)) {
        botw::abi::call<void>(0x037924b4u, (mval_19 + 0x12fcu));
        return;
    } else {
        detail::writeField<u8>(self, 0x10, static_cast<u8>(0x1u));
        u32 res_21 = botw::abi::call<u32>(0x02d6b8f4u, mval_18);
        if (res_21 == 0x180000au) {
            return;
        } else {
            detail::setFinished(self);
            return;
        }
    }
}
BOTW_EXPORT(0x02cd3f44, &action_PlayerSkin_calc__02cd3f44);

void action_PlayerSlideLand_calc__02cd5e40(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    botw::abi::call<void>(0x037945e8u, (val_1 + 0x1ae4u), detail::addOffset(stack_buf.ptr(), 0x8),
                          0.0399999991f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    u32 res_5 = botw::abi::call<u32>(0x0370e3bcu, val_4, 0x0u, 0x0u);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    if (res_5 == 0x0u) {
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x37166a4u);
        u32 res_8 = botw::abi::call<u32>(0x0370f324u, val_7, 0x2u, 0x0u, 0x0u, 0x0u,
                                         detail::addOffset(stack_buf.ptr(), 0x10), 0x1u);
        if (!(res_8 == 0x0u)) {
            detail::writeField<u8>(self, 0x10, static_cast<u8>(0x1u));
        }
        u32 val_9 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d6b514u, val_9);
    } else {
        botw::abi::call<void>(0x02d5a5d8u, val_6, detail::addOffset(stack_buf.ptr(), 0xc));
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(detail::globalPtr(val_6), 0x1694, val_11);
        detail::setFinished(self);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d6b514u, val_12);
    }
}
BOTW_EXPORT(0x02cd5e40, &action_PlayerSlideLand_calc__02cd5e40);

void action_PlayerSuperBlow_calc__02cdfb54(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x12fc);
    if (static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f)) {
        botw::abi::call<void>(0x037924b4u, (val_1 + 0x12fcu));
        u32 val_3 = detail::readField<u32>(self, 0x1c);
        u32 val_4 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        botw::abi::call<void>(0x037945e8u, (val_4 + 0x1ae4u),
                              detail::addOffset(stack_buf.ptr(), 0x8), fval_5);
        u32 val_7 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d6b514u, val_7);
    } else {
        detail::setFinished(self);
        u32 val_8 = detail::readField<u32>(self, 0x1c);
        u32 val_9 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
        botw::abi::call<void>(0x037945e8u, (val_9 + 0x1ae4u),
                              detail::addOffset(stack_buf.ptr(), 0x8), fval_10);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d6b514u, val_12);
    }
}
BOTW_EXPORT(0x02cdfb54, &action_PlayerSuperBlow_calc__02cdfb54);

void action_PlayerSuperJumpCharge_calc__02ce0e40(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1ae8, 0.0f);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_2);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr((val_4 + 0x12c8u)), 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr((val_4 + 0x12c8u)), 0x4);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr((val_4 + 0x1238u)), 0x0);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr((val_4 + 0x1238u)), 0x4);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_5 - fval_7));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_6 - fval_8));
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_4), 0x1240);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_4), 0x12d0);
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_10 - fval_9));
    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_12);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_11);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_15);
    f32 fmv_18 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(std::fma(
              static_cast<f64>(fval_14), static_cast<f64>(fval_14),
              static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))) > static_cast<f64>(0.0f))) {
        fmv_18 = 0.0f;
    } else {
        fmv_18 = static_cast<f32>(
            static_cast<f32>(-std::fma(
                static_cast<f64>(static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                   static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))) *
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                   static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))))),
                static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                             static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))),
                -static_cast<f64>(3.0f))) *
            static_cast<f32>(
                static_cast<f32>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                               static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))) *
                0.5f));
    }
    if (static_cast<f64>(static_cast<f32>(
            fmv_18 *
            static_cast<f32>(std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                      static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))) >
        static_cast<f64>(2.0f)) {
        detail::setFailed(self);
        return;
    } else {
        u32 val_19 = detail::readField<u32>(self, 0x0);
        f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x12cc);
        f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_19), 0x123c);
        if (!(static_cast<f64>(static_cast<f32>(fval_20 - fval_21)) >
              static_cast<f64>(1.10000002f))) {
            u8 flag_22 = detail::readField<u8>(detail::globalPtr(val_19), 0x16ea);
            if (!(static_cast<u32>(flag_22) == 0x1u)) {
                u32 val_23 = detail::readField<u32>(self, 0x14);
                f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_19), 0x12fc);
                f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
                u32 mval_63 = 0u;
                if (!(static_cast<f64>(fval_24) > static_cast<f64>(fval_25))) {
                    mval_63 = val_19;
                } else {
                    detail::writeField<u8>(detail::globalPtr(val_19), 0x16ea,
                                           static_cast<u8>(0x1u));
                    u32 val_26 = detail::readField<u32>(self, 0x0);
                    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                    u32 val_27 = detail::readField<u32>(detail::globalPtr(val_26), 0x238c);
                    u32 mval_61 = 0u;
                    if (val_27 == 0xffffffffu) {
                        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x0u);
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        u32 val_30 = detail::readField<u32>(self, 0x0);
                        mval_61 = val_30;
                    } else {
                        u32 val_31 =
                            detail::readField<u32>(detail::globalPtr((val_26 + 0x2388u)), 0x0);
                        u32 res_32 = botw::abi::call<u32>(0x0378d87cu, val_31);
                        (void)detail::readField<u8>(detail::globalPtr((val_26 + 0x2388u)), 0x8);
                        u32 val_34 =
                            detail::readField<u32>(detail::globalPtr((val_26 + 0x2388u)), 0x0);
                        u32 val_35 =
                            detail::readField<u32>(detail::globalPtr((val_26 + 0x2388u)), 0x4);
                        u32 res_36 = botw::abi::call<u32>(0x0378d8dcu, val_34, val_35,
                                                          static_cast<u32>(detail::readField<u8>(
                                                              detail::globalPtr(val_26), 0x2390)));
                        u32 mval_41 = 0u;
                        if (res_36 == 0x0u) {
                            mval_41 = 0x0u;
                        } else {
                            u32 gval_37 = detail::readGlobal<u32>(0x10485cd8u);
                            if (!(gval_37 != 0x0u)) {
                                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0,
                                                        0x101da118u);
                            }
                            u32 res_38 = detail::vcallAt<u32>(detail::globalPtr(res_36), 0xe8, 0xc,
                                                              0x10485cdcu);
                            u32 mval_39 = 0u;
                            if (res_38 != 0x0u) {
                                mval_39 = res_36;
                            } else {
                                mval_39 = 0x0u;
                            }
                            u32 res_40 = botw::abi::call<u32>(
                                0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), mval_39);
                            mval_41 = res_40;
                        }
                        if (res_32 == 0x0u) {
                            if (!(mval_41 == 0x0u)) {
                                u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                                if (!(val_42 == 0x0u)) {
                                    u32 res_43 = botw::abi::call<u32>(
                                        0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
                                    if (!(res_43 == 0x0u)) {
                                        u32 val_44 = detail::readField<u32>(self, 0x0);
                                        botw::abi::call<void>(
                                            0x030e0e24u, detail::addOffset(stack_buf.ptr(), 0x8),
                                            (val_44 + 0x1f8u), 0x0u, 0x0u, 0x0u, 0x0u, 0x0u,
                                            0xffffffffu);
                                        u32 val_46 = detail::readField<u32>(self, 0x0);
                                        botw::abi::call<void>(0x031abb78u, val_46, 0x101da180u);
                                        u32 val_48 = detail::readField<u32>(self, 0x0);
                                        botw::abi::call<void>(0x0359baa8u, val_48, 0x101da180u,
                                                              0x0u);
                                    }
                                }
                            }
                        } else {
                            botw::abi::call<void>(0x030bb69cu, res_32);
                            if (!(mval_41 == 0x0u)) {
                                u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                                if (!(val_51 == 0x0u)) {
                                    u32 res_52 = botw::abi::call<u32>(
                                        0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
                                    if (!(res_52 == 0x0u)) {
                                        u32 val_53 = detail::readField<u32>(self, 0x0);
                                        botw::abi::call<void>(
                                            0x030e0e24u, detail::addOffset(stack_buf.ptr(), 0x8),
                                            (val_53 + 0x1f8u), 0x0u, 0x0u, 0x0u, 0x0u, 0x0u,
                                            0xffffffffu);
                                        u32 val_55 = detail::readField<u32>(self, 0x0);
                                        botw::abi::call<void>(0x031abb78u, val_55, 0x101da180u);
                                        u32 val_57 = detail::readField<u32>(self, 0x0);
                                        botw::abi::call<void>(0x0359baa8u, val_57, 0x101da180u,
                                                              0x0u);
                                    }
                                }
                            }
                        }
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        u32 val_60 = detail::readField<u32>(self, 0x0);
                        mval_61 = val_60;
                    }
                    mval_63 = mval_61;
                }
                botw::abi::call<void>(0x037924b4u, (mval_63 + 0x12fcu));
            }
            return;
        } else {
            detail::setFailed(self);
            return;
        }
    }
}
BOTW_EXPORT(0x02ce0e40, &action_PlayerSuperJumpCharge_calc__02ce0e40);

void action_PlayerSwimDash_calc__02ce1cf0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d52ea0u, val_1);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
    if (!(res_4 == 0x0u)) {
        botw::abi::call<void>(0x0344a890u, res_4, detail::addOffset(stack_buf.ptr(), 0x2c));
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_6);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_9);
        if (!(static_cast<f64>(fval_7) > static_cast<f64>(0.0f))) {
        } else {
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            botw::abi::call<void>(0x0344ae90u, res_4, detail::addOffset(stack_buf.ptr(), 0x8));
        }
    }
    u32 val_12 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d7a7d4u, val_12);
    u32 val_14 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_14);
    u32 val_16 = detail::readField<u32>(self, 0x0);
    u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x394);
    u32 res_18 = botw::abi::call<u32>(0x0370e3bcu, val_17, 0x0u, 0x0u);
    if (res_18 == 0x0u) {
        u32 val_19 = detail::readField<u32>(self, 0x0);
        u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x3716640u);
        u32 res_21 = botw::abi::call<u32>(0x0370f324u, val_20, 0x0u, 0x0u, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x14), 0x1u);
        if (!(res_21 == 0x0u)) {
            u32 val_22 = detail::readField<u32>(self, 0x0);
            u32 val_23 = detail::readField<u32>(detail::globalPtr(val_22), 0x1298);
            u32 res_24 = botw::abi::call<u32>(0x02de42bcu, val_23, 0x2u);
            if (!(res_24 == 0x0u)) {
                u32 val_25 = detail::readField<u32>(self, 0x0);
                u32 res_26 = botw::abi::call<u32>(0x02d8f970u, val_25);
                if (!(res_26 != 0x0u)) {
                    u32 val_27 = detail::readField<u32>(self, 0x0);
                    detail::writeField<u8>(detail::globalPtr(val_27), 0x12a8,
                                           static_cast<u8>(0x1u));
                }
            }
        }
        u32 val_28 = detail::readField<u32>(self, 0x0);
        u32 val_29 = detail::readField<u32>(detail::globalPtr(val_28), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x3716640u);
        u32 res_30 = botw::abi::call<u32>(0x0370f324u, val_29, 0x0u, 0x0u, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x1c), 0x1u);
        if (!(res_30 == 0x0u)) {
            u32 val_31 = detail::readField<u32>(self, 0x0);
            u32 val_32 = detail::readField<u32>(detail::globalPtr(val_31), 0x1298);
            u32 res_33 = botw::abi::call<u32>(0x02de42bcu, val_32, 0x24u);
            if (!(res_33 == 0x0u)) {
                u32 val_34 = detail::readField<u32>(self, 0x0);
                u32 res_35 = botw::abi::call<u32>(0x02d8f970u, val_34);
                if (!(res_35 != 0x0u)) {
                    u32 val_36 = detail::readField<u32>(self, 0x0);
                    detail::writeField<u8>(detail::globalPtr(val_36), 0x12a9,
                                           static_cast<u8>(0x1u));
                }
            }
        }
        u32 val_37 = detail::readField<u32>(self, 0x0);
        u32 val_38 = detail::readField<u32>(detail::globalPtr(val_37), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x37166a4u);
        u32 res_39 = botw::abi::call<u32>(0x0370f324u, val_38, 0x2u, 0x0u, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x24), 0x1u);
        if (!(res_39 == 0x0u)) {
            detail::writeField<u8>(self, 0x10, static_cast<u8>(0x1u));
        }
        return;
    } else {
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x02ce1cf0, &action_PlayerSwimDash_calc__02ce1cf0);

void action_PlayerSwimLand_calc__02ce2e80(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        return;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0344c5c4u, res_2);
        botw::abi::call<void>(0x03489980u, detail::addOffset(stack_buf.ptr(), 0x38), res_3);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr((val_5 + 0x1598u)), 0x0);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr((val_5 + 0x1598u)), 0x4);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_6);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x15a0);
        f32 gfval_9 = detail::readGlobal<f32>(0x10549dd0u);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, gfval_9);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr((val_5 + 0x1598u)), 0xc);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr((val_5 + 0x1598u)), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_10);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_11);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_5), 0x15ac);
        f32 gfval_13 = detail::readGlobal<f32>(0x10549dd4u);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_12);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, gfval_13);
        f32 fval_14 = detail::readField<f32>(detail::globalPtr((val_5 + 0x1598u)), 0x18);
        f32 fval_15 = detail::readField<f32>(detail::globalPtr((val_5 + 0x1598u)), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_14);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_15);
        f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_5), 0x15b8);
        f32 gfval_17 = detail::readGlobal<f32>(0x10549dd8u);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_16);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, gfval_17);
        f32 fval_18 = detail::readField<f32>(detail::globalPtr((val_5 + 0x15bcu)), 0x0);
        f32 fval_19 = detail::readField<f32>(detail::globalPtr((val_5 + 0x15bcu)), 0x4);
        f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_5), 0x15c4);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_19),
                                        static_cast<f64>(static_cast<f32>(fval_6 * fval_18))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_11), static_cast<f64>(fval_19),
                                        static_cast<f64>(static_cast<f32>(fval_7 * fval_18))))))));
        f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_5), 0x15c4);
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_26), static_cast<f64>(fval_25),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_23), static_cast<f64>(fval_19),
                                        static_cast<f64>(static_cast<f32>(fval_21 * fval_18))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_27), static_cast<f64>(fval_25),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_24), static_cast<f64>(fval_19),
                                        static_cast<f64>(static_cast<f32>(fval_22 * fval_18))))))));
        f32 fval_28 = detail::readField<f32>(detail::globalPtr((val_5 + 0x15bcu)), 0xc);
        f32 fval_29 = detail::readField<f32>(detail::globalPtr((val_5 + 0x15bcu)), 0x10);
        f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_5), 0x15d0);
        detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_30),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_29),
                                        static_cast<f64>(static_cast<f32>(fval_6 * fval_28))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_30),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_11), static_cast<f64>(fval_29),
                                        static_cast<f64>(static_cast<f32>(fval_7 * fval_28))))))));
        f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_5), 0x15d0);
        detail::writeField<f32>(stack_buf.ptr(), 0x20,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_26), static_cast<f64>(fval_31),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_23), static_cast<f64>(fval_29),
                                        static_cast<f64>(static_cast<f32>(fval_21 * fval_28))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x24,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_27), static_cast<f64>(fval_31),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_24), static_cast<f64>(fval_29),
                                        static_cast<f64>(static_cast<f32>(fval_22 * fval_28))))))));
        f32 fval_32 = detail::readField<f32>(detail::globalPtr((val_5 + 0x15bcu)), 0x18);
        f32 fval_33 = detail::readField<f32>(detail::globalPtr((val_5 + 0x15bcu)), 0x1c);
        f32 fval_34 = detail::readField<f32>(detail::globalPtr(val_5), 0x15dc);
        detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_34),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_33),
                                        static_cast<f64>(static_cast<f32>(fval_6 * fval_32))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x2c,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_34),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_11), static_cast<f64>(fval_33),
                                        static_cast<f64>(static_cast<f32>(fval_7 * fval_32))))))));
        f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_5), 0x15dc);
        detail::writeField<f32>(stack_buf.ptr(), 0x30,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_26), static_cast<f64>(fval_35),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_23), static_cast<f64>(fval_33),
                                        static_cast<f64>(static_cast<f32>(fval_21 * fval_32))))))));
        detail::writeField<f32>(stack_buf.ptr(), 0x34,
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_27), static_cast<f64>(fval_35),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_24), static_cast<f64>(fval_33),
                                        static_cast<f64>(static_cast<f32>(fval_22 * fval_32))))))));
        botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(stack_buf.ptr(), 0x8),
                              (val_5 + 0x1568u));
        u32 val_37 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d6b514u, val_37);
        u32 val_39 = detail::readField<u32>(self, 0x0);
        f32 fval_40 = detail::readField<f32>(detail::globalPtr(val_39), 0x12fc);
        if (static_cast<f64>(fval_40) > static_cast<f64>(1.1920929e-07f)) {
            botw::abi::call<void>(0x037924b4u, (val_39 + 0x12fcu));
            return;
        } else {
            detail::setFinished(self);
            return;
        }
    }
}
BOTW_EXPORT(0x02ce2e80, &action_PlayerSwimLand_calc__02ce2e80);

void action_PlayerSwimSpinAttack_calc__02ce5134(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d52ea0u, val_1);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d7a7d4u, val_3);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_5);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x394);
    u32 res_9 = botw::abi::call<u32>(0x0370e3bcu, val_8, 0x0u, 0x0u);
    if (res_9 == 0x0u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x10263910u);
        u32 val_10 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x10263a00u);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_10), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x37166a4u);
        u32 res_12 = botw::abi::call<u32>(0x0370f324u, val_11, 0x3u,
                                          detail::addOffset(stack_buf.ptr(), 0x40), 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x18), 0x1u);
        u32 val_13 = detail::readField<u32>(self, 0x0);
        if (res_12 == 0x0u) {
            u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x394);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0xffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x3716708u);
            u32 res_15 = botw::abi::call<u32>(0x0370f324u, val_14, 0x3u, 0x0u, 0x0u, 0x0u,
                                              detail::addOffset(stack_buf.ptr(), 0x20), 0x1u);
            if (!(res_15 == 0x0u)) {
                u32 val_16 = detail::readField<u32>(self, 0x0);
                const u32 result = botw::abi::call<u32>(0x02c1960cu);
                u32 val_18 = detail::readField<u32>(detail::globalPtr(val_16), 0x3a0);
                u32 res_19 = botw::abi::call<u32>(0x034bcbbcu, val_18, result);
                if (!(res_19 == 0x0u)) {
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x101dabbcu);
                    u32 res_20 = botw::abi::call<u32>(0x034a9a10u, res_19,
                                                      detail::addOffset(stack_buf.ptr(), 0x10));
                    if (!(res_20 == 0x0u)) {
                        botw::abi::call<void>(0x03485f68u, res_20);
                    }
                }
            }
            u32 val_22 = detail::readField<u32>(self, 0x0);
            u32 val_23 = detail::readField<u32>(detail::globalPtr(val_22), 0x394);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, 0xffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x3716640u);
            u32 res_24 = botw::abi::call<u32>(0x0370f324u, val_23, 0x0u, 0x0u, 0x0u, 0x0u,
                                              detail::addOffset(stack_buf.ptr(), 0x28), 0x1u);
            if (!(res_24 == 0x0u)) {
                u32 val_25 = detail::readField<u32>(self, 0x0);
                u32 val_26 = detail::readField<u32>(detail::globalPtr(val_25), 0x1298);
                u32 res_27 = botw::abi::call<u32>(0x02de42bcu, val_26, 0x2u);
                if (!(res_27 == 0x0u)) {
                    u32 val_28 = detail::readField<u32>(self, 0x0);
                    u32 res_29 = botw::abi::call<u32>(0x02d8f970u, val_28);
                    if (!(res_29 != 0x0u)) {
                        u32 val_30 = detail::readField<u32>(self, 0x0);
                        detail::writeField<u8>(detail::globalPtr(val_30), 0x12a8,
                                               static_cast<u8>(0x1u));
                    }
                }
            }
        } else {
            const u32 result = botw::abi::call<u32>(0x02c1960cu);
            u32 val_32 = detail::readField<u32>(detail::globalPtr(val_13), 0x3a0);
            u32 res_33 = botw::abi::call<u32>(0x034bcbbcu, val_32, result);
            if (res_33 == 0x0u) {
                u32 val_34 = detail::readField<u32>(self, 0x0);
                u32 val_35 = detail::readField<u32>(detail::globalPtr(val_34), 0x394);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, 0xffffu);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x3716640u);
                u32 res_36 = botw::abi::call<u32>(0x0370f324u, val_35, 0x0u, 0x0u, 0x0u, 0x0u,
                                                  detail::addOffset(stack_buf.ptr(), 0x28), 0x1u);
                if (!(res_36 == 0x0u)) {
                    u32 val_37 = detail::readField<u32>(self, 0x0);
                    u32 val_38 = detail::readField<u32>(detail::globalPtr(val_37), 0x1298);
                    u32 res_39 = botw::abi::call<u32>(0x02de42bcu, val_38, 0x2u);
                    if (!(res_39 == 0x0u)) {
                        u32 val_40 = detail::readField<u32>(self, 0x0);
                        u32 res_41 = botw::abi::call<u32>(0x02d8f970u, val_40);
                        if (!(res_41 != 0x0u)) {
                            u32 val_42 = detail::readField<u32>(self, 0x0);
                            detail::writeField<u8>(detail::globalPtr(val_42), 0x12a8,
                                                   static_cast<u8>(0x1u));
                        }
                    }
                }
            } else {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101dabbcu);
                u32 res_43 = botw::abi::call<u32>(0x034a9a10u, res_33,
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                if (res_43 == 0x0u) {
                    u32 val_44 = detail::readField<u32>(self, 0x0);
                    u32 val_45 = detail::readField<u32>(detail::globalPtr(val_44), 0x394);
                    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0xffffu);
                    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x3716640u);
                    u32 res_46 =
                        botw::abi::call<u32>(0x0370f324u, val_45, 0x0u, 0x0u, 0x0u, 0x0u,
                                             detail::addOffset(stack_buf.ptr(), 0x28), 0x1u);
                    if (!(res_46 == 0x0u)) {
                        u32 val_47 = detail::readField<u32>(self, 0x0);
                        u32 val_48 = detail::readField<u32>(detail::globalPtr(val_47), 0x1298);
                        u32 res_49 = botw::abi::call<u32>(0x02de42bcu, val_48, 0x2u);
                        if (!(res_49 == 0x0u)) {
                            u32 val_50 = detail::readField<u32>(self, 0x0);
                            u32 res_51 = botw::abi::call<u32>(0x02d8f970u, val_50);
                            if (!(res_51 != 0x0u)) {
                                u32 val_52 = detail::readField<u32>(self, 0x0);
                                detail::writeField<u8>(detail::globalPtr(val_52), 0x12a8,
                                                       static_cast<u8>(0x1u));
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x03485e4cu, res_43);
                    u32 val_54 = detail::readField<u32>(self, 0x0);
                    u32 val_55 = detail::readField<u32>(detail::globalPtr(val_54), 0x394);
                    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0xffffu);
                    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x3716640u);
                    u32 res_56 =
                        botw::abi::call<u32>(0x0370f324u, val_55, 0x0u, 0x0u, 0x0u, 0x0u,
                                             detail::addOffset(stack_buf.ptr(), 0x28), 0x1u);
                    if (!(res_56 == 0x0u)) {
                        u32 val_57 = detail::readField<u32>(self, 0x0);
                        u32 val_58 = detail::readField<u32>(detail::globalPtr(val_57), 0x1298);
                        u32 res_59 = botw::abi::call<u32>(0x02de42bcu, val_58, 0x2u);
                        if (!(res_59 == 0x0u)) {
                            u32 val_60 = detail::readField<u32>(self, 0x0);
                            u32 res_61 = botw::abi::call<u32>(0x02d8f970u, val_60);
                            if (!(res_61 != 0x0u)) {
                                u32 val_62 = detail::readField<u32>(self, 0x0);
                                detail::writeField<u8>(detail::globalPtr(val_62), 0x12a8,
                                                       static_cast<u8>(0x1u));
                            }
                        }
                    }
                }
            }
        }
        u32 val_63 = detail::readField<u32>(self, 0x0);
        u32 val_64 = detail::readField<u32>(detail::globalPtr(val_63), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x3716640u);
        u32 res_65 = botw::abi::call<u32>(0x0370f324u, val_64, 0x0u, 0x0u, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x30), 0x1u);
        if (!(res_65 == 0x0u)) {
            u32 val_66 = detail::readField<u32>(self, 0x0);
            u32 val_67 = detail::readField<u32>(detail::globalPtr(val_66), 0x1298);
            u32 res_68 = botw::abi::call<u32>(0x02de42bcu, val_67, 0x24u);
            if (!(res_68 == 0x0u)) {
                u32 val_69 = detail::readField<u32>(self, 0x0);
                u32 res_70 = botw::abi::call<u32>(0x02d8f970u, val_69);
                if (!(res_70 != 0x0u)) {
                    u32 val_71 = detail::readField<u32>(self, 0x0);
                    detail::writeField<u8>(detail::globalPtr(val_71), 0x12a9,
                                           static_cast<u8>(0x1u));
                }
            }
        }
        u32 val_72 = detail::readField<u32>(self, 0x0);
        u32 val_73 = detail::readField<u32>(detail::globalPtr(val_72), 0x394);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x37166a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0xffffu);
        u32 res_74 = botw::abi::call<u32>(0x0370f324u, val_73, 0x2u, 0x0u, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x38), 0x1u);
        if (!(res_74 == 0x0u)) {
            detail::writeField<u8>(self, 0x10, static_cast<u8>(0x1u));
        }
        return;
    } else {
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x02ce5134, &action_PlayerSwimSpinAttack_calc__02ce5134);

void action_PlayerWakeBoardReady_calc__02cf5670(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x12a8);
    if (static_cast<u32>(flag_2) != 0x0u) {
        u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x12a9);
        if (static_cast<u32>(flag_3) != 0x0u) {
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8e0);
            detail::writeField<u32>(detail::globalPtr(val_1), 0x8e0, (val_4 | 0x800000u));
            u32 val_5 = detail::readField<u32>(self, 0x0);
            u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x8dc);
            detail::writeField<u32>(detail::globalPtr(val_5), 0x8dc, (val_6 | 0x20000u));
            u32 val_7 = detail::readField<u32>(self, 0x0);
            u32 res_8 = botw::abi::call<u32>(0x02d955e8u, val_7);
            if (!(res_8 == 0x0u)) {
                u32 val_9 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x02d98a3cu, val_9);
                u32 val_11 = detail::readField<u32>(self, 0x0);
                u32 val_12 = detail::readField<u32>(detail::globalPtr(val_11), 0x83c);
                detail::writeField<u32>(detail::globalPtr(val_11), 0x83c, (val_12 & 0xfffffff7u));
            }
            u32 val_13 = detail::readField<u32>(self, 0x0);
            u32 res_14 = detail::vcallAt<u32>(detail::globalPtr(val_13), 0xe8, 0x83c);
            u32 val_15 = detail::readField<u32>(detail::globalPtr(res_14), 0x70);
            if (!(val_15 == 0x0u)) {
                u16 hval_16 = detail::readField<u16>(detail::globalPtr(val_15), 0x44);
                if (!(((static_cast<u32>(hval_16) >> 2u) & 0x1u) != 0x0u)) {
                    detail::writeField<u16>(detail::globalPtr(val_15), 0x44,
                                            static_cast<u16>((static_cast<u32>(hval_16) | 0x8u)));
                }
                u32 val_17 = detail::readField<u32>(self, 0x0);
                u32 val_18 = detail::readField<u32>(detail::globalPtr(val_17), 0x394);
                botw::abi::call<void>(0x033637f8u, val_15, val_18, 0x0u);
            }
            u32 val_20 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02d6b514u, val_20);
            detail::setFinished(self);
        } else {
            u32 res_22 = botw::abi::call<u32>(0x0378af4cu, val_1);
            if (res_22 == 0x0u) {
                u32 val_23 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x02d6b514u, val_23);
                detail::setFinished(self);
            } else {
                u32 val_25 = detail::readField<u32>(self, 0x0);
                u32 res_26 = detail::vcallAt<u32>(detail::globalPtr(val_25), 0xe8, 0x83c);
                u32 val_27 = detail::readField<u32>(detail::globalPtr(res_26), 0x70);
                if (!(val_27 == 0x0u)) {
                    u16 hval_28 = detail::readField<u16>(detail::globalPtr(val_27), 0x44);
                    if (!((static_cast<u32>(hval_28) & 0x1u) != 0x0u)) {
                        botw::abi::call<void>(0x03363d20u, val_27);
                    }
                }
                u32 val_30 = detail::readField<u32>(self, 0x0);
                detail::writeField<u8>(detail::globalPtr(val_30), 0x12a9, static_cast<u8>(0x1u));
                u32 val_31 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x02d6b514u, val_31);
                detail::setFinished(self);
            }
        }
        return;
    } else {
        u32 val_33 = detail::readField<u32>(self, 0x0);
        u32 res_34 = botw::abi::call<u32>(0x02cf4c50u, self);
        detail::writeField<u8>(detail::globalPtr(val_33), 0x12a8, static_cast<u8>(res_34));
        return;
    }
}
BOTW_EXPORT(0x02cf5670, &action_PlayerWakeBoardReady_calc__02cf5670);

void action_PlayerWallDashUp_calc__02cf6508(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        return;
    } else {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x12a8);
        if (static_cast<u32>(flag_4) == 0x0u) {
            botw::abi::call<void>(0x02d82154u, val_3);
            u32 val_5 = detail::readField<u32>(self, 0x0);
            u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x16b0);
            detail::writeField<u32>(detail::globalPtr(val_5), 0x12ec,
                                    ((val_6 + 0x80000000u) & 0xffffffffu));
            u32 val_7 = detail::readField<u32>(self, 0x0);
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x12ec);
            detail::writeField<u32>(detail::globalPtr(val_7), 0x1694, val_8);
            u32 val_9 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02d686d8u, val_9, (val_9 + 0x12ecu), 0x10000000u, 0x4000000u,
                                  0.5f);
            u32 val_11 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02d6b514u, val_11);
            botw::abi::call<void>(0x0344a890u, res_2, detail::addOffset(stack_buf.ptr(), 0x10));
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            if (static_cast<f64>(static_cast<f32>(fval_14 / 30.0f)) < static_cast<f64>(0.0f)) {
                u32 val_15 = detail::readField<u32>(self, 0x0);
                u32 val_16 = detail::readField<u32>(detail::globalPtr(val_15), 0x840);
                detail::writeField<u32>(detail::globalPtr(val_15), 0x840, (val_16 | 0x80000u));
                detail::setFinished(self);
            } else {
                u32 val_17 = detail::readField<u32>(self, 0x0);
                u32 val_18 = detail::readField<u32>(detail::globalPtr(val_17), 0x394);
                u32 res_19 = botw::abi::call<u32>(0x0370e3bcu, val_18, 0x0u, 0x0u);
                if (!(res_19 == 0x0u)) {
                    u32 val_20 = detail::readField<u32>(self, 0x0);
                    u32 val_21 = detail::readField<u32>(detail::globalPtr(val_20), 0x840);
                    detail::writeField<u32>(detail::globalPtr(val_20), 0x840, (val_21 | 0x80000u));
                    detail::setFinished(self);
                }
            }
            return;
        } else {
            u32 val_22 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
            u32 res_23 = botw::abi::call<u32>(0x0370f324u, val_22, 0x44u, 0x0u, 0x0u, 0x0u,
                                              detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
            if (!(res_23 == 0x0u)) {
                u32 val_24 = detail::readField<u32>(self, 0x0);
                detail::writeField<u8>(detail::globalPtr(val_24), 0x12a8, static_cast<u8>(0x0u));
                botw::abi::call<void>(0x02cf6494u, self);
            }
            u32 val_26 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02d6b514u, val_26);
            return;
        }
    }
}
BOTW_EXPORT(0x02cf6508, &action_PlayerWallDashUp_calc__02cf6508);

void action_PlayerWaterDivingJump_calc__02cf8650(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    botw::abi::call<void>(0x0370e990u, val_2, (val_1 + 0x1440u));
    u32 val_4 = detail::readField<u32>(self, 0x0);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr((val_4 + 0x1598u)), 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr((val_4 + 0x1598u)), 0x4);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_5);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_6);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x15a0);
    f32 gfval_8 = detail::readGlobal<f32>(0x10549dd0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_7);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, gfval_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr((val_4 + 0x1598u)), 0xc);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr((val_4 + 0x1598u)), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_9);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_4), 0x15ac);
    f32 gfval_12 = detail::readGlobal<f32>(0x10549dd4u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_11);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, gfval_12);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr((val_4 + 0x1598u)), 0x18);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr((val_4 + 0x1598u)), 0x1c);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_13);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_14);
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_4), 0x15b8);
    f32 gfval_18 = detail::readGlobal<f32>(0x10549dd8u);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_17);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, gfval_18);
    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_4), 0x15c4);
    f32 fval_20 = detail::readField<f32>(detail::globalPtr((val_4 + 0x15bcu)), 0x0);
    f32 fval_21 = detail::readField<f32>(detail::globalPtr((val_4 + 0x15bcu)), 0x4);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x8,
        static_cast<f32>(std::fma(static_cast<f64>(fval_24), static_cast<f64>(fval_19),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_22), static_cast<f64>(fval_21),
                                      static_cast<f64>(static_cast<f32>(fval_15 * fval_20))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0xc,
        static_cast<f32>(std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_19),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_23), static_cast<f64>(fval_21),
                                      static_cast<f64>(static_cast<f32>(fval_16 * fval_20))))))));
    f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_4), 0x15c4);
    f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x10,
        static_cast<f32>(std::fma(static_cast<f64>(fval_31), static_cast<f64>(fval_30),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_26), static_cast<f64>(fval_21),
                                      static_cast<f64>(static_cast<f32>(fval_28 * fval_20))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x14,
        static_cast<f32>(std::fma(static_cast<f64>(fval_32), static_cast<f64>(fval_30),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_27), static_cast<f64>(fval_21),
                                      static_cast<f64>(static_cast<f32>(fval_29 * fval_20))))))));
    f32 fval_33 = detail::readField<f32>(detail::globalPtr((val_4 + 0x15bcu)), 0xc);
    f32 fval_34 = detail::readField<f32>(detail::globalPtr((val_4 + 0x15bcu)), 0x10);
    f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_4), 0x15d0);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x18,
        static_cast<f32>(std::fma(static_cast<f64>(fval_24), static_cast<f64>(fval_35),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_22), static_cast<f64>(fval_34),
                                      static_cast<f64>(static_cast<f32>(fval_15 * fval_33))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x1c,
        static_cast<f32>(std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_35),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_23), static_cast<f64>(fval_34),
                                      static_cast<f64>(static_cast<f32>(fval_16 * fval_33))))))));
    f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_4), 0x15d0);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x20,
        static_cast<f32>(std::fma(static_cast<f64>(fval_31), static_cast<f64>(fval_36),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_26), static_cast<f64>(fval_34),
                                      static_cast<f64>(static_cast<f32>(fval_28 * fval_33))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x24,
        static_cast<f32>(std::fma(static_cast<f64>(fval_32), static_cast<f64>(fval_36),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_27), static_cast<f64>(fval_34),
                                      static_cast<f64>(static_cast<f32>(fval_29 * fval_33))))))));
    f32 fval_37 = detail::readField<f32>(detail::globalPtr((val_4 + 0x15bcu)), 0x18);
    f32 fval_38 = detail::readField<f32>(detail::globalPtr((val_4 + 0x15bcu)), 0x1c);
    f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_4), 0x15dc);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x28,
        static_cast<f32>(std::fma(static_cast<f64>(fval_24), static_cast<f64>(fval_39),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_22), static_cast<f64>(fval_38),
                                      static_cast<f64>(static_cast<f32>(fval_15 * fval_37))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x2c,
        static_cast<f32>(std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_39),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_23), static_cast<f64>(fval_38),
                                      static_cast<f64>(static_cast<f32>(fval_16 * fval_37))))))));
    f32 fval_40 = detail::readField<f32>(detail::globalPtr(val_4), 0x15dc);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x30,
        static_cast<f32>(std::fma(static_cast<f64>(fval_31), static_cast<f64>(fval_40),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_26), static_cast<f64>(fval_38),
                                      static_cast<f64>(static_cast<f32>(fval_28 * fval_37))))))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x34,
        static_cast<f32>(std::fma(static_cast<f64>(fval_32), static_cast<f64>(fval_40),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_27), static_cast<f64>(fval_38),
                                      static_cast<f64>(static_cast<f32>(fval_29 * fval_37))))))));
    botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(stack_buf.ptr(), 0x8), (val_4 + 0x1568u),
                          0x10549dd0u);
    u32 val_42 = detail::readField<u32>(self, 0x0);
    f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_42), 0x260);
    u32 mval_48 = 0u;
    if (!(static_cast<f64>(fval_43) < static_cast<f64>(0.0f))) {
        mval_48 = val_42;
    } else {
        u32 val_44 = detail::readField<u32>(self, 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, 0.0f);
        f32 fval_45 = detail::readField<f32>(detail::globalPtr(val_44), 0x0);
        botw::abi::call<void>(0x037945e8u, (val_42 + 0x1ae4u),
                              detail::addOffset(stack_buf.ptr(), 0x38), fval_45);
        u32 val_47 = detail::readField<u32>(self, 0x0);
        mval_48 = val_47;
    }
    botw::abi::call<void>(0x02d6b514u, mval_48);
}
BOTW_EXPORT(0x02cf8650, &action_PlayerWaterDivingJump_calc__02cf8650);

void action_PlayerCaught_calc__02d016f0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x037b84ecu, self);
    if (res_1 != 0x0u) {
        return;
    } else {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0xd4);
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xc, 0x34);
        if (!(res_3 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101de9c4u);
            u32 res_4 =
                botw::abi::call<u32>(0x037b82e8u, self, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(res_4 == 0x0u)) {
                u32 val_5 = detail::readField<u32>(self, 0x0);
                u32 res_6 = botw::abi::call<u32>(0x0378af6cu, val_5);
                if (!(res_6 != 0x0u)) {
                    detail::setFailed(self);
                }
            }
        }
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xc, 0x2c);
        if (res_7 != 0x0u) {
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x101de9c4u);
            u32 res_8 =
                botw::abi::call<u32>(0x037b82e8u, self, detail::addOffset(stack_buf.ptr(), 0x10));
            if (res_8 == 0x0u) {
                detail::setFinished(self);
                return;
            } else {
                u32 val_9 = detail::readField<u32>(self, 0x0);
                u32 res_10 = botw::abi::call<u32>(0x0378af6cu, val_9);
                if (res_10 != 0x0u) {
                    detail::setFailed(self);
                    botw::abi::call<void>(0x0378b1f0u, val_9, 0x0u);
                    return;
                } else {
                    detail::setFailed(self);
                    return;
                }
            }
        } else {
            u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xc, 0x24);
            if (res_11 == 0x0u) {
                return;
            } else {
                detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x101de9c4u);
                u32 res_12 = botw::abi::call<u32>(0x037b82e8u, self,
                                                  detail::addOffset(stack_buf.ptr(), 0x10));
                if (res_12 == 0x0u) {
                    detail::setFinished(self);
                    return;
                } else {
                    u32 val_13 = detail::readField<u32>(self, 0x0);
                    u32 res_14 = botw::abi::call<u32>(0x0378af6cu, val_13);
                    if (res_14 != 0x0u) {
                        detail::setFailed(self);
                        botw::abi::call<void>(0x0378b1f0u, val_13, 0x0u);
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
BOTW_EXPORT(0x02d016f0, &action_PlayerCaught_calc__02d016f0);

void action_SendSignalAction_calc__0311727c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (res_1 != 0x0u) {
        return;
    } else {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (res_2 != 0x0u) {
            return;
        } else {
            f32 fval_3 = detail::readField<f32>(self, 0x18);
            if (static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f)) {
                u32 val_4 = detail::readField<u32>(self, 0x10);
                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                u32 res_6 =
                    botw::abi::call<u32>(0x03116f8cu, self, detail::addOffset(stack_buf.ptr(), 0x8),
                                         detail::readField<u32>(detail::globalPtr(val_4), 0x0));
                if (res_6 != 0x0u) {
                    u32 val_7 = detail::readField<u32>(self, 0x14);
                    u8 flag_8 = detail::readField<u8>(stack_buf.ptr(), 0x8);
                    u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_7), 0x0);
                    u32 val_10 = detail::readField<u32>(self, 0x10);
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
                    if (static_cast<u32>(flag_8) != static_cast<u32>(flag_9)) {
                        botw::abi::call<void>(0x03117260u, self, val_11, flag_9);
                        botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x18));
                    } else {
                        u32 val_13 = detail::readField<u32>(self, 0x0);
                        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x390);
                        u32 res_15 = botw::abi::call<u32>(0x0315c25cu, val_14);
                        u16 hval_16 = detail::readField<u16>(detail::globalPtr(res_15), 0x2a);
                        if ((static_cast<u32>(hval_16) &
                             ((((((val_11 << 1u) & 0xfffffffeu)) & 0x20u)
                                   ? 0u
                                   : ((0x1u) << ((((val_11 << 1u) & 0xfffffffeu)) & 0x1fu))) &
                              0xffffu)) != 0x0u) {
                            detail::setFinished(self);
                            u8 flag_17 = detail::readField<u8>(self, 0xb);
                            detail::writeField<u8>(
                                self, 0xb, static_cast<u8>((static_cast<u32>(flag_17) | 0x4u)));
                            botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x18));
                        } else {
                            u32 val_18 = detail::readField<u32>(self, 0x0);
                            u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x390);
                            u32 res_20 = botw::abi::call<u32>(0x0315c25cu, val_19);
                            u16 hval_21 = detail::readField<u16>(detail::globalPtr(res_20), 0x2a);
                            if ((static_cast<u32>(hval_21) &
                                 (((((((val_11 << 1u) & 0xfffffffeu) + 0x1u)) & 0x20u)
                                       ? 0u
                                       : ((0x1u)
                                          << (((((val_11 << 1u) & 0xfffffffeu) + 0x1u)) & 0x1fu))) &
                                  0xffffu)) == 0x0u) {
                                botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x18));
                            } else {
                                detail::setFinished(self);
                                u8 flag_22 = detail::readField<u8>(self, 0xb);
                                detail::writeField<u8>(
                                    self, 0xb, static_cast<u8>((static_cast<u32>(flag_22) | 0x4u)));
                                botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x18));
                            }
                        }
                    }
                    return;
                } else {
                    detail::setFailed(self);
                    u8 flag_23 = detail::readField<u8>(self, 0xb);
                    detail::writeField<u8>(self, 0xb,
                                           static_cast<u8>((static_cast<u32>(flag_23) | 0x4u)));
                    return;
                }
            } else {
                detail::writeField<u32>(
                    stack_buf.ptr(), 0xc,
                    detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x18)));
                detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263950u);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10u);
                botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0xc));
                u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                u8 gflag_26 = detail::readGlobal<u8>(0x10263a00u);
                detail::writeField<u8>(detail::globalPtr(val_25), 0x0,
                                       static_cast<u8>(static_cast<u32>(gflag_26)));
                u32 val_27 = detail::readField<u32>(self, 0x14);
                u32 val_28 = detail::readField<u32>(self, 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10282390u);
                u32 val_30 = detail::readField<u32>(detail::globalPtr(val_28), 0x0);
                botw::abi::call<void>(
                    0x031170b0u, self, detail::addOffset(stack_buf.ptr(), 0xc), val_30,
                    static_cast<u32>(detail::readField<u8>(detail::globalPtr(val_27), 0x0)));
                detail::setFailed(self);
                u8 flag_32 = detail::readField<u8>(self, 0xb);
                detail::writeField<u8>(self, 0xb,
                                       static_cast<u8>((static_cast<u32>(flag_32) | 0x4u)));
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0311727c, &action_SendSignalAction_calc__0311727c);

void action_SimpleOpenMessageDialogAction_calc__03119da4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x1047b054u);
    u32 mval_4 = 0u;
    if (gval_1 != 0x0u) {
        mval_4 = gval_1;
    } else {
        detail::setFailed(self);
        u8 flag_2 = detail::readField<u8>(self, 0xb);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_2) | 0x4u)));
        u32 gval_3 = detail::readGlobal<u32>(0x1047b054u);
        mval_4 = gval_3;
    }
    u8 flag_5 = detail::readField<u8>(self, 0x20);
    if (static_cast<u32>(flag_5) == 0x0u) {
        u32 res_6 = botw::abi::call<u32>(0x035fd78cu, mval_4);
        if (!(res_6 != 0x0u)) {
            detail::vcallWithThis<void>(self, 0x14, 0x1c, detail::addOffset(self, 0x10));
            u32 val_7 = detail::readField<u32>(self, 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_7);
            detail::vcallWithThis<void>(self, 0x1c, 0x1c, detail::addOffset(self, 0x18));
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
            u32 val_8 = detail::readField<u32>(self, 0x18);
            u32 gval_9 = detail::readGlobal<u32>(0x1047b054u);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_8);
            botw::abi::call<void>(0x035fdeacu, gval_9, detail::addOffset(stack_buf.ptr(), 0x8),
                                  detail::addOffset(stack_buf.ptr(), 0x10), 0x0u, 0x0u, 0x0u, 0x0u,
                                  0.0f);
            detail::writeField<u8>(self, 0x20, static_cast<u8>(0x1u));
        }
        return;
    } else {
        u32 res_10 = botw::abi::call<u32>(0x035fd78cu, mval_4);
        if (res_10 != 0x0u) {
            return;
        } else {
            detail::setFinished(self);
            u8 flag_11 = detail::readField<u8>(self, 0xb);
            detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_11) | 0x4u)));
            return;
        }
    }
}
BOTW_EXPORT(0x03119da4, &action_SimpleOpenMessageDialogAction_calc__03119da4);

void action_NavMeshConnectAction_calc__0326a948(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x44);
    if (!(static_cast<u32>(flag_1) == 0x0u)) {
        botw::abi::call<void>(0x0379241cu, detail::addOffset(self, 0x40), 1.0f);
        f32 fval_3 = detail::readField<f32>(self, 0x40);
        if (!(static_cast<f64>(fval_3) < static_cast<f64>(30.0f))) {
            u32 val_4 = detail::readField<u32>(self, 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029b13cu);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x3a0);
            u32 res_6 =
                botw::abi::call<u32>(0x034bcbbcu, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(res_6 == 0x0u)) {
                u32 val_7 = detail::readField<u32>(self, 0x0);
                u32 res_8 = botw::abi::call<u32>(0x0339a0d0u, val_7);
                u8 flag_9 = detail::readField<u8>(self, 0x45);
                if (res_8 == 0x0u) {
                    if (!(static_cast<u32>(flag_9) != 0x0u)) {
                        botw::abi::call<void>(0x034a9c4cu, res_6, detail::addOffset(self, 0x10));
                        botw::abi::call<void>(0x034a9ae0u, res_6);
                        detail::writeField<u8>(self, 0x45, static_cast<u8>(0x1u));
                        detail::writeField<f32>(self, 0x40, 0.0f);
                    }
                } else {
                    if (!(static_cast<u32>(flag_9) == 0x0u)) {
                        botw::abi::call<void>(0x034a9b38u, res_6);
                        detail::writeField<u8>(self, 0x45, static_cast<u8>(0x0u));
                        detail::writeField<f32>(self, 0x40, 0.0f);
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0326a948, &action_NavMeshConnectAction_calc__0326a948);

void action_BattleDungeonBGMAction_calc__034fd498(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0339a0d0u, val_1);
    u32 res_3 = botw::abi::call<u32>(0x035197b8u, res_2);
    if (res_2 == 0x0u) {
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x0351545cu, res_3, 0x0u);
        }
    } else {
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x0351545cu, res_3, 0x1u);
        }
    }
}
BOTW_EXPORT(0x034fd498, &action_BattleDungeonBGMAction_calc__034fd498);
} // namespace uking::action
