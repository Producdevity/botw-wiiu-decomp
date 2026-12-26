// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_MotorcycleDisappear_leave__020835f8(ksys::act::ai::ActionBase* self) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486d90u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486d90u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486d94u), 0x0, 0x1000f774u);
    }
    u32 mval_6 = 0u;
    if (val_2 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10486d94u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_6 = mval_4;
    }
    if (!(mval_6 == 0x0u)) {
        u32 val_7 = detail::readField<u32>(detail::globalPtr(mval_6), 0x364);
        detail::writeField<u32>(detail::globalPtr(mval_6), 0x364, (val_7 | 0x20u));
        botw::abi::call<void>(0x037b13c8u, mval_6, 1.0f);
    }
}
BOTW_EXPORT(0x020835f8, &action_MotorcycleDisappear_leave__020835f8);

void action_NotStopXLinkWithDemoVisibleOff_leave__02087dec(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_2 & 0xffffffdfu));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    u32 mval_7 = 0u;
    if (val_4 == 0x0u) {
        mval_7 = val_3;
    } else {
        botw::abi::call<void>(0x0370ebdcu, val_4);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        mval_7 = val_6;
    }
    botw::abi::call<void>(0x0379c1b4u, mval_7, 0x2bu, 0x0u);
}
BOTW_EXPORT(0x02087dec, &action_NotStopXLinkWithDemoVisibleOff_leave__02087dec);

void action_AlertNearbyEnemies_leave__020bf2f4(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294e104u, val_1, 0x1u, 0x0u, 0.0f);
    botw::abi::call<void>(0x02357394u, self);
}
BOTW_EXPORT(0x020bf2f4, &action_AlertNearbyEnemies_leave__020bf2f4);

void action_AnimalElectricParalysis_leave__020c3824(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02280b8cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02950904u, val_2);
}
BOTW_EXPORT(0x020c3824, &action_AnimalElectricParalysis_leave__020c3824);

void action_AnimalFreeze_leave__020c42d4(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02283f0cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02950904u, val_2);
}
BOTW_EXPORT(0x020c42d4, &action_AnimalFreeze_leave__020c42d4);

void action_AnimalPlayASAndKeepOnGround_leave__020c88a4(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x3c);
    detail::writeField<u8>(detail::globalPtr(val_1), 0x0, static_cast<u8>(0x1u));
    botw::abi::call<void>(0x02357394u, self);
}
BOTW_EXPORT(0x020c88a4, &action_AnimalPlayASAndKeepOnGround_leave__020c88a4);

void action_AnimalStop_leave__020c8f30(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x032d44a4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x424);
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x032e1448u, res_3);
    }
}
BOTW_EXPORT(0x020c8f30, &action_AnimalStop_leave__020c8f30);

void action_AnmDrivenMoveAttack_leave__020d0cf0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x2c);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    botw::abi::call<void>(0x0294cbccu, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x022fac4cu, self);
}
BOTW_EXPORT(0x020d0cf0, &action_AnmDrivenMoveAttack_leave__020d0cf0);

void action_ASPlaySimpleAnmDriven_leave__020ed58c(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x03489708u, val_2, 0x10549dd0u, 1.1920929e-07f);
        botw::abi::call<void>(0x03489868u, val_2, 0x10549dd0u, 1.1920929e-07f);
    }
    u32 val_4 = detail::readField<u32>(self, 0x18);
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
    if (!(static_cast<u32>(flag_5) == 0x0u)) {
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
        if (!(val_6 == 0x0u)) {
            botw::abi::call<void>(0x0370ea10u, val_6);
        }
    }
}
BOTW_EXPORT(0x020ed58c, &action_ASPlaySimpleAnmDriven_leave__020ed58c);

void action_AttackJumpToTarget_leave__020f33e0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x022c00b8u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294f828u, val_2, detail::addOffset(self, 0xa4));
    u32 val_4 = detail::readField<u32>(self, 0x88);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_5, val_6, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x020f33e0, &action_AttackJumpToTarget_leave__020f33e0);

void action_BackStepAttack_leave__020fb1b4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x020fcac4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294f828u, val_2, detail::addOffset(self, 0x94));
    u32 val_4 = detail::readField<u32>(self, 0xbc);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_5, val_6, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x020fb1b4, &action_BackStepAttack_leave__020fb1b4);

void action_BalloonBase_leave__02102d60(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02101a28u, self, 0x1u);
    u32 res_2 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(self, 0x10));
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        if (val_3 == 0xffffffffu) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        } else {
            u32 val_7 = detail::readField<u32>(self, 0x10);
            u32 res_8 = botw::abi::call<u32>(0x0378d87cu, val_7);
            u32 val_10 = detail::readField<u32>(self, 0x10);
            u32 val_11 = detail::readField<u32>(self, 0x14);
            u32 res_12 = botw::abi::call<u32>(0x0378d8dcu, val_10, val_11,
                                              static_cast<u32>(detail::readField<u8>(self, 0x18)));
            if (!(res_12 == 0x0u)) {
                u32 gval_13 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_13 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x100213f4u);
                }
                u32 res_14 =
                    detail::vcallAt<u32>(detail::globalPtr(res_12), 0xe8, 0xc, 0x10485cdcu);
                u32 mval_15 = 0u;
                if (res_14 != 0x0u) {
                    mval_15 = res_12;
                } else {
                    mval_15 = 0x0u;
                }
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                      mval_15);
            }
            if (res_8 == 0x0u) {
                botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_8);
                botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            }
        }
    }
    botw::abi::call<void>(0x02101dd4u, self, 0x0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x6c));
    botw::abi::call<void>(0x02101f7cu, self, 0x0u);
    botw::abi::call<void>(0x02101b3cu, self, 0x0u);
}
BOTW_EXPORT(0x02102d60, &action_BalloonBase_leave__02102d60);

void action_BindActionUseParentPickInfo_leave__021182b0(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    botw::abi::call<void>(0x037aaa70u, val_1, val_2);
    botw::abi::call<void>(0x02117800u, self);
}
BOTW_EXPORT(0x021182b0, &action_BindActionUseParentPickInfo_leave__021182b0);

void action_BindPlayerNodeBase_leave__02118ed8(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0379884cu, val_1, detail::addOffset(self, 0x1c));
}
BOTW_EXPORT(0x02118ed8, &action_BindPlayerNodeBase_leave__02118ed8);

void action_BombExplode_leave__0211db44(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0379c1b4u, val_1, 0x20u, 0x0u);
    u32 val_3 = detail::readField<u32>(self, 0x2c);
    if (!(val_3 == 0x0u)) {
        botw::abi::call<void>(0x02c19bfcu, val_3);
        detail::writeField<u32>(self, 0x2c, 0x0u);
    }
}
BOTW_EXPORT(0x0211db44, &action_BombExplode_leave__0211db44);

void action_BrightBowSlowFall_leave__0212f108(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0x48));
}
BOTW_EXPORT(0x0212f108, &action_BrightBowSlowFall_leave__0212f108);

void action_ChemicalElectricWaterBall_leave__0213fc48(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0379884cu, val_1);
    botw::abi::call<void>(0x0213ef70u, self);
}
BOTW_EXPORT(0x0213fc48, &action_ChemicalElectricWaterBall_leave__0213fc48);

void action_ChuchuCommonDownTimer_leave__021440e4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(self, 0x20);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    detail::writeGuest<u32>(0u + detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x8)),
                            static_cast<u32>(static_cast<s32>(static_cast<f64>(fval_1))));
    u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(detail::globalPtr(val_2), 0x0, val_3);
    botw::abi::call<void>(0x0221da18u, self);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
}
BOTW_EXPORT(0x021440e4, &action_ChuchuCommonDownTimer_leave__021440e4);

void action_CollaboShootingStarBrightTower_leave__02147544(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0x14));
}
BOTW_EXPORT(0x02147544, &action_CollaboShootingStarBrightTower_leave__02147544);

void action_DownSwingAttack_leave__02167a90(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294f828u, val_1, detail::addOffset(self, 0x40));
    u32 val_3 = detail::readField<u32>(self, 0x2c);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_4, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x02167a4cu, self);
}
BOTW_EXPORT(0x02167a90, &action_DownSwingAttack_leave__02167a90);

void action_EquipHornUseBase_leave__02195824(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x0242a694u, self);
    u32 val_2 = detail::readField<u32>(self, 0x34);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x02195824, &action_EquipHornUseBase_leave__02195824);

void action_FallAttack_leave__021cfe64(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294f828u, val_1, detail::addOffset(self, 0x30));
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_3 == 0x0u)) {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_3), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(res_3), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_5);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_3), 0x48);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_10 = detail::readField<f32>(self, 0x2c);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                           static_cast<f64>(static_cast<f32>(
                               std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                        static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_11 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))) *
                                fval_10) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_12 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))) *
                                fval_10) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_13 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))) *
                                fval_10) *
                            0.5f))));
        }
        botw::abi::call<void>(0x0344a2fcu, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_18 = detail::readField<u32>(self, 0x10);
        u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1u);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, 0xffffffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x28, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x3c, static_cast<u8>(0x0u));
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, 1.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1u);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x1u);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, 1.0f);
        botw::abi::call<void>(0x0294cbccu, val_1, val_19, detail::addOffset(stack_buf.ptr(), 0x14));
        botw::abi::call<void>(0x02c19c50u, val_1, detail::addOffset(self, 0x24));
        botw::abi::call<void>(0x0344bafcu, res_3);
    }
}
BOTW_EXPORT(0x021cfe64, &action_FallAttack_leave__021cfe64);

void action_FishOnGround_leave__021d20a0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023fec98u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        u32 val_4 = detail::readField<u32>(self, 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
        botw::abi::call<void>(0x0344a898u, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x021d20a0, &action_FishOnGround_leave__021d20a0);

void action_FlyingCharacterFreeze_leave__021d95c0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021d8494u, self);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = val_1;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3715ea8u);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
        botw::abi::call<void>(0x0370e720u, val_3, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x8), 1.0f);
        u32 val_4 = detail::readField<u32>(self, 0x0);
        mval_5 = val_4;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_5), 0x398);
    if (!(val_6 == 0x0u)) {
        u32 val_7 = detail::readField<u32>(detail::globalPtr(mval_5), 0x398);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x90);
        detail::writeField<u32>(detail::globalPtr(val_7), 0x90, (val_8 & 0xfffff7ffu));
    }
}
BOTW_EXPORT(0x021d95c0, &action_FlyingCharacterFreeze_leave__021d95c0);

void action_FlyingCharacterFreezeDie_leave__021d9e04(ksys::act::ai::ActionBase* self) {
    u32 gval_1 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x10048850u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x4fc);
                u32 gval_5 = detail::readGlobal<u32>(0x1048651cu);
                if (!(gval_5 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x1048651cu), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10486520u), 0x0, 0x10048860u);
                }
                if (!(res_4 == 0x0u)) {
                    u32 res_6 =
                        detail::vcallAt<u32>(detail::globalPtr(res_4), 0xc, 0xc, 0x10486520u);
                    if (!(res_6 == 0x0u)) {
                        if (!(res_4 == 0x0u)) {
                            detail::writeField<f32>(detail::globalPtr(res_4), 0x24, 1.0f);
                        }
                    }
                }
            }
        }
    }
    botw::abi::call<void>(0x021d95c0u, self);
}
BOTW_EXPORT(0x021d9e04, &action_FlyingCharacterFreezeDie_leave__021d9e04);

void action_ForestGiantWakeUp_leave__021e1ce8(ksys::act::ai::ActionBase* self) {
    u32 gval_1 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x1004a898u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x708);
                detail::writeField<u8>(detail::globalPtr(val_2), 0x708,
                                       static_cast<u8>((static_cast<u32>(flag_4) | 0x1u)));
            }
        }
    }
    botw::abi::call<void>(0x02357394u, self);
}
BOTW_EXPORT(0x021e1ce8, &action_ForestGiantWakeUp_leave__021e1ce8);

void action_ForkAlwaysForceGetUp_leave__021e4860(ksys::act::ai::ActionBase* self) {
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
        u32 mval_10 = 0u;
        if (val_5 == 0x0u) {
            mval_10 = 0x0u;
        } else {
            u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_5), 0x0, 0xc, 0x10488774u);
            u32 mval_8 = 0u;
            if (res_7 != 0x0u) {
                mval_8 = val_5;
            } else {
                mval_8 = 0x0u;
            }
            mval_10 = mval_8;
        }
        if (!(mval_10 == 0x0u)) {
            if (!((mval_10 + 0x4u) == 0x0u)) {
                u32 val_11 = detail::readField<u32>(detail::globalPtr((mval_10 + 0x4u)), 0x78);
                u32 val_12 = detail::readField<u32>(self, 0x0);
                detail::writeField<u32>(detail::globalPtr((mval_10 + 0x4u)), 0x78, (val_11 - 0x1u));
                if (!(static_cast<s32>((val_11 - 0x1u)) > static_cast<s32>(0x0u))) {
                    botw::abi::call<void>(0x037988acu, val_12, (mval_10 + 0x4u));
                }
            }
        }
    }
}
BOTW_EXPORT(0x021e4860, &action_ForkAlwaysForceGetUp_leave__021e4860);

void action_ForkASTrgChargeArrow_leave__021ec46c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x5u);
    botw::abi::call<void>(0x0294caa0u, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x021ec46c, &action_ForkASTrgChargeArrow_leave__021ec46c);

void action_ForkASTrgShootSkyArrow_leave__021f29e0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x5u);
    botw::abi::call<void>(0x0294caa0u, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x021f29e0, &action_ForkASTrgShootSkyArrow_leave__021f29e0);

void action_ForkASTrgTurnGround_leave__021f4e04(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0xe8);
        detail::writeField<u32>(detail::globalPtr(res_2), 0xe8, (val_3 & 0xfffffffdu));
        f32 fval_4 = detail::readField<f32>(self, 0x68);
        botw::abi::call<void>(0x0344a37cu, res_2, fval_4);
    }
    u32 val_6 = detail::readField<u32>(self, 0x2c);
    u32 gval_7 = detail::readGlobal<u32>(0x10487b54u);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
    if (!(gval_7 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10487b54u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488774u), 0x0, 0x1004ebe8u);
    }
    u32 mval_11 = 0u;
    if (val_8 == 0x0u) {
        mval_11 = 0x0u;
    } else {
        u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(val_8), 0x0, 0xc, 0x10488774u);
        u32 mval_10 = 0u;
        if (res_9 != 0x0u) {
            mval_10 = val_8;
        } else {
            mval_10 = 0x0u;
        }
        mval_11 = mval_10;
    }
    if (!(mval_11 == 0x0u)) {
        if (!((mval_11 + 0x4u) == 0x0u)) {
            u32 val_12 = detail::readField<u32>(detail::globalPtr((mval_11 + 0x4u)), 0x78);
            u32 val_13 = detail::readField<u32>(self, 0x0);
            detail::writeField<u32>(detail::globalPtr((mval_11 + 0x4u)), 0x78, (val_12 - 0x1u));
            if (!(static_cast<s32>((val_12 - 0x1u)) > static_cast<s32>(0x0u))) {
                botw::abi::call<void>(0x037988acu, val_13, (mval_11 + 0x4u));
            }
        }
    }
}
BOTW_EXPORT(0x021f4e04, &action_ForkASTrgTurnGround_leave__021f4e04);

void action_ForkIgniteCarriedActor_leave__0220ea08(ksys::act::ai::ActionBase* self) {
    detail::vcallWithThis<void>(self, 0x20, 0x54, detail::addOffset(self, 0x18));
    botw::abi::call<void>(0x0221da18u, self);
}
BOTW_EXPORT(0x0220ea08, &action_ForkIgniteCarriedActor_leave__0220ea08);

void action_ForkNeckRotateDynPosBasic_leave__02214ea8(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02950880u, val_1);
}
BOTW_EXPORT(0x02214ea8, &action_ForkNeckRotateDynPosBasic_leave__02214ea8);

void action_ForkNoWeaponAttackParamWeapon_leave__022188d0(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
    u32 val_6 = detail::readField<u32>(self, 0x20);
    u32 res_7 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, val_6);
    botw::abi::call<void>(0x02c19bfcu, res_7);
}
BOTW_EXPORT(0x022188d0, &action_ForkNoWeaponAttackParamWeapon_leave__022188d0);

void action_ForkOnLeaveChildDelete_leave__02219be8(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0378af4cu, val_1);
    u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10057bc8u);
    }
    if (!(res_2 == 0x0u)) {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc, 0x10485cdcu);
        if (!(res_4 == 0x0u)) {
            if (!(res_2 == 0x0u)) {
                botw::abi::call<void>(0x0378a374u, res_2, 0x0u);
            }
        }
    }
    u32 val_6 = detail::readField<u32>(self, 0x10);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0378b19cu, val_7,
                          static_cast<u32>(detail::readField<u8>(detail::globalPtr(val_6), 0x0)));
}
BOTW_EXPORT(0x02219be8, &action_ForkOnLeaveChildDelete_leave__02219be8);

void action_ForkStalEnemyGrabOwnPart_leave__02220efc(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x24);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(static_cast<u32>(flag_1) == 0x0u)) {
        u32 res_3 = botw::abi::call<u32>(0x0378af4cu, val_2);
        if (!(res_3 == 0x0u)) {
            u32 res_4 = botw::abi::call<u32>(0x0378af4cu, val_2);
            u32 gval_5 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_5 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10059aa8u);
            }
            if (!(res_4 == 0x0u)) {
                u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(res_4), 0xe8, 0xc, 0x10485cdcu);
                if (!(res_6 == 0x0u)) {
                    if (!(res_4 == 0x0u)) {
                        botw::abi::call<void>(0x02951a88u, res_4);
                    }
                }
            }
        }
    }
    u8 flag_8 = detail::readField<u8>(self, 0x25);
    if (!(static_cast<u32>(flag_8) == 0x0u)) {
        detail::writeField<u8>(self, 0x25, static_cast<u8>(0x0u));
        u32 res_9 = botw::abi::call<u32>(0x02b5bb34u, val_2);
        botw::abi::call<void>(0x02b5dab8u, res_9);
    }
}
BOTW_EXPORT(0x02220efc, &action_ForkStalEnemyGrabOwnPart_leave__02220efc);

void action_ForkStalEnemyHeadShot_leave__02221e44(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x30);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(static_cast<s32>(val_1) <= static_cast<s32>(0x0u))) {
        detail::writeField<u32>(self, 0x30, 0x0u);
        u32 res_3 = botw::abi::call<u32>(0x02b5bb34u, val_2);
        botw::abi::call<void>(0x02b5dab8u, res_3);
    }
    botw::abi::call<void>(0x02b74ac8u, val_2);
}
BOTW_EXPORT(0x02221e44, &action_ForkStalEnemyHeadShot_leave__02221e44);

void action_ForkStalPartBlownOff_leave__02223380(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x28);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(static_cast<s32>(val_1) <= static_cast<s32>(0x0u))) {
        detail::writeField<u32>(self, 0x28, 0x0u);
        u32 res_3 = botw::abi::call<u32>(0x02b5bb34u, val_2);
        botw::abi::call<void>(0x02b5dab8u, res_3);
    }
    botw::abi::call<void>(0x02b74ac8u, val_2);
}
BOTW_EXPORT(0x02223380, &action_ForkStalPartBlownOff_leave__02223380);

void action_FreeMove_leave__0222aa94(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x0222aa94, &action_FreeMove_leave__0222aa94);

void action_GanonAttackWithEmitChemical_leave__0223a218(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0224cf74u, self);
    u32 gval_2 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x1005e684u);
    }
    if (!(val_3 == 0x0u)) {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x104867b8u);
        if (!(res_4 == 0x0u)) {
            if (!(val_3 == 0x0u)) {
                u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0x564);
                if (res_5 != 0x0u) {
                    botw::abi::call<void>(0x02239500u, self);
                } else {
                    u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0x2bc);
                    if (res_6 == 0x0u) {
                        u32 res_7 = botw::abi::call<u32>(0x030ea31cu, self);
                        if (!(res_7 == 0x0u)) {
                            botw::abi::call<void>(0x02239500u, self);
                        }
                    } else {
                        u32 val_8 = detail::readField<u32>(detail::globalPtr(res_6), 0x0);
                        if (val_8 == 0x0u) {
                            botw::abi::call<void>(0x02239500u, self);
                        } else {
                            u32 res_9 = botw::abi::call<u32>(0x030ea31cu, self);
                            if (!(res_9 == 0x0u)) {
                                botw::abi::call<void>(0x02239500u, self);
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0223a218, &action_GanonAttackWithEmitChemical_leave__0223a218);

void action_GanonChangeState_leave__0223fb40(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        f32 fval_3 = detail::readField<f32>(self, 0x4c);
        f32 fval_4 = detail::readField<f32>(self, 0x50);
        f32 fval_5 = detail::readField<f32>(self, 0x54);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_3 * 29.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_4 * 29.0f));
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_5 * 29.0f));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_8);
        botw::abi::call<void>(0x0344a2fcu, res_2, detail::addOffset(stack_buf.ptr(), 0x18));
        botw::abi::call<void>(0x0344a37cu, res_2, 1.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0344afc8u, res_2, 0x10549dd0u);
        botw::abi::call<void>(0x0344ae90u, res_2, 0x10549dd0u);
    }
    u32 gval_12 = detail::readGlobal<u32>(0x10488f34u);
    u32 val_13 = detail::readField<u32>(self, 0x0);
    if (!(gval_12 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10488f34u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488f38u), 0x0, 0x1005f7e4u);
    }
    if (!(val_13 == 0x0u)) {
        u32 res_14 = detail::vcallAt<u32>(detail::globalPtr(val_13), 0xe8, 0xc, 0x10488f38u);
        if (!(res_14 == 0x0u)) {
            if (!(val_13 == 0x0u)) {
                u32 val_15 = detail::readField<u32>(detail::globalPtr(val_13), 0xea4);
                detail::writeField<u32>(detail::globalPtr(val_13), 0xea4, (val_15 & 0xfffffff7u));
            }
        }
    }
}
BOTW_EXPORT(0x0223fb40, &action_GanonChangeState_leave__0223fb40);

void action_GanonWeaponNearAttack_leave__0224cf74(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    botw::abi::call<void>(0x0294cbccu, val_1, 0x0u, detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x0294cbccu, val_3, 0x1u, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_5 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    botw::abi::call<void>(0x0294cbccu, val_5, 0x2u, detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    botw::abi::call<void>(0x0294cbccu, val_7, 0x3u, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_9 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02950904u, val_9);
    u32 val_11 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294c588u, val_11);
    u32 val_12 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02950aa0u, val_12, 0x0u, 0.0f);
    u32 val_13 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02950ad8u, val_13, 0x0u, 0.0f);
    u32 gval_14 = detail::readGlobal<u32>(0x10488f34u);
    u32 val_15 = detail::readField<u32>(self, 0x0);
    if (!(gval_14 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10488f34u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488f38u), 0x0, 0x10061090u);
    }
    if (!(val_15 == 0x0u)) {
        u32 res_16 = detail::vcallAt<u32>(detail::globalPtr(val_15), 0xe8, 0xc, 0x10488f38u);
        if (!(res_16 == 0x0u)) {
            if (!(val_15 == 0x0u)) {
                u32 val_17 = detail::readField<u32>(detail::globalPtr(val_15), 0xea4);
                detail::writeField<u32>(detail::globalPtr(val_15), 0xea4, (val_17 & 0xfffffdffu));
            }
        }
    }
}
BOTW_EXPORT(0x0224cf74, &action_GanonWeaponNearAttack_leave__0224cf74);

void action_GelEnemySystemHideChase_leave__0224fca0(ksys::act::ai::ActionBase* self) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486b28u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486b28u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486b24u), 0x0, 0x10061a48u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10486b24u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                botw::abi::call<void>(0x02033940u, val_2);
                u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_2), 0xfb8);
                detail::writeField<u8>(detail::globalPtr(val_2), 0xfb8,
                                       static_cast<u8>((static_cast<u32>(flag_5) & 0xfffffffdu)));
            }
        }
    }
    botw::abi::call<void>(0x0241a754u, self);
}
BOTW_EXPORT(0x0224fca0, &action_GelEnemySystemHideChase_leave__0224fca0);

void action_GetUpLinear_leave__022565ec(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    botw::abi::call<void>(0x02255df4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 res_5 = botw::abi::call<u32>(0x037a7f44u, val_4, 0x10062f34u, 0x10062f3cu);
    if (!(res_5 == 0x0u)) {
        if (!(res_3 == 0x0u)) {
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.5f);
            botw::abi::call<void>(0x0344ecd4u, res_3, detail::addOffset(stack_buf.ptr(), 0x8),
                                  0x0u);
            botw::abi::call<void>(0x0344e6a0u, res_3, detail::addOffset(stack_buf.ptr(), 0x24));
            f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 gfval_9 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_10 = detail::readGlobal<f32>(0x10549decu);
            f32 gfval_11 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(gfval_9 * fval_8));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(gfval_10 * fval_8));
            u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x54, val_12);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(gfval_11 * fval_8));
            u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<u32>(stack_buf.ptr(), 0x58, val_13);
            detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_14);
            botw::abi::call<void>(0x03c6fdb4u, detail::addOffset(stack_buf.ptr(), 0x24),
                                  detail::addOffset(stack_buf.ptr(), 0x54),
                                  detail::addOffset(stack_buf.ptr(), 0x18));
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_16);
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_17);
            detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_18);
            botw::abi::call<void>(0x03486cd4u, res_5, detail::addOffset(stack_buf.ptr(), 0x24),
                                  0x1u);
        }
    }
}
BOTW_EXPORT(0x022565ec, &action_GetUpLinear_leave__022565ec);

void action_GiantDoubleGroundPunch_leave__0225bf6c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0225ae6cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02950880u, val_2);
    botw::abi::call<void>(0x0221c7b4u, self);
}
BOTW_EXPORT(0x0225bf6c, &action_GiantDoubleGroundPunch_leave__0225bf6c);

void action_GraveAttack_leave__0226a928(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1006749cu);
    botw::abi::call<void>(0x02c1a178u, val_1, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1006749cu);
    botw::abi::call<void>(0x02c19c50u, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x0226a928, &action_GraveAttack_leave__0226a928);

void action_GuardianAimBeam_leave__0226d074(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02b12dbcu, detail::addOffset(self, 0x34));
}
BOTW_EXPORT(0x0226d074, &action_GuardianAimBeam_leave__0226d074);

void action_GuardianMiniFinalBeamMove_leave__0226ff30(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0226fb44u, self);
    botw::abi::call<void>(0x0226dd28u, self);
}
BOTW_EXPORT(0x0226ff30, &action_GuardianMiniFinalBeamMove_leave__0226ff30);

void action_HideHover_leave__0227afe8(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0x28));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x3b0);
    if (!(val_3 == 0x0u)) {
        u16 hval_4 = detail::readField<u16>(detail::globalPtr(val_3), 0x26);
        detail::writeField<u16>(detail::globalPtr(val_3), 0x26,
                                static_cast<u16>((static_cast<u32>(hval_4) & 0xfffffffeu)));
    }
    u32 val_5 = detail::readField<u32>(self, 0x14);
    u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
    botw::abi::call<void>(0x02b63234u, val_2, detail::addOffset(self, 0x38),
                          static_cast<u32>(flag_6));
}
BOTW_EXPORT(0x0227afe8, &action_HideHover_leave__0227afe8);

void action_HoldArrow_leave__0227be64(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x023fec98u, self);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x5u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227be64, &action_HoldArrow_leave__0227be64);

void action_HoldArrowBackWalk_leave__0227c3d0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x0230b264u, self);
    u32 val_2 = detail::readField<u32>(self, 0x88);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x5u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227c3d0, &action_HoldArrowBackWalk_leave__0227c3d0);

void action_HoldArrowTurn_leave__0227ca2c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x60);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x5u);
    botw::abi::call<void>(0x0294caa0u, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227ca2c, &action_HoldArrowTurn_leave__0227ca2c);

void action_HoldArrowWalk_leave__0227d060(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x022fa2f8u, self);
    u32 val_2 = detail::readField<u32>(self, 0x90);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x5u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227d060, &action_HoldArrowWalk_leave__0227d060);

void action_HornUse_leave__0227e5ac(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02195824u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x388);
    if (!(val_3 == 0x0u)) {
        botw::abi::call<void>(0x03177734u, val_3, detail::addOffset(self, 0x98));
    }
}
BOTW_EXPORT(0x0227e5ac, &action_HornUse_leave__0227e5ac);

void action_HorseRideArrowReload_leave__02295a98(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02296adcu, self);
    botw::abi::call<void>(0x0229685cu, self);
    u32 val_3 = detail::readField<u32>(self, 0x18);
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
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x5u);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    botw::abi::call<void>(0x0294caa0u, val_4, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x02295a98, &action_HorseRideArrowReload_leave__02295a98);

void action_HorseRideAttack_leave__0229641c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x28);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    botw::abi::call<void>(0x0294cbccu, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x02298a80u, self);
}
BOTW_EXPORT(0x0229641c, &action_HorseRideAttack_leave__0229641c);

void action_HorseRideLookWait_leave__02298a80(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0229685cu, self);
    botw::abi::call<void>(0x02296adcu, self);
}
BOTW_EXPORT(0x02298a80, &action_HorseRideLookWait_leave__02298a80);

void action_HorseRideLoopAttack_leave__022995b8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x1c);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    botw::abi::call<void>(0x0294cbccu, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x02296adcu, self);
}
BOTW_EXPORT(0x022995b8, &action_HorseRideLoopAttack_leave__022995b8);

void action_HoverNoticeTurn_leave__022a06cc(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02b61b3cu, detail::addOffset(self, 0x50),
                          detail::readField<u32>(self, 0x0));
    botw::abi::call<void>(0x0230bac4u, self);
}
BOTW_EXPORT(0x022a06cc, &action_HoverNoticeTurn_leave__022a06cc);

void action_IgniteGrabAndShoot_leave__022a39f0(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x50);
    if (val_1 != 0x1u) {
        detail::vcallWithThis<void>(self, 0x38, 0x54, detail::addOffset(self, 0x30));
        return;
    } else {
        detail::vcallWithThis<void>(self, 0x1c, 0x54, detail::addOffset(self, 0x14));
        return;
    }
}
BOTW_EXPORT(0x022a39f0, &action_IgniteGrabAndShoot_leave__022a39f0);

void action_JumpAttack_leave__022bbcf0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u32 val_2 = detail::readField<u32>(self, 0x0);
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
    u32 val_5 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294f828u, val_5, detail::addOffset(self, 0x30));
}
BOTW_EXPORT(0x022bbcf0, &action_JumpAttack_leave__022bbcf0);

void action_LandOnCeil_leave__022cb8e8(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344a2fcu, res_2, detail::addOffset(self, 0x64));
        f32 fval_3 = detail::readField<f32>(self, 0x74);
        botw::abi::call<void>(0x0344a37cu, res_2, fval_3);
        botw::abi::call<void>(0x03448a5cu, res_2, 0x1u);
        botw::abi::call<void>(0x0344a2d0u, res_2, 0x10549de8u);
    }
}
BOTW_EXPORT(0x022cb8e8, &action_LandOnCeil_leave__022cb8e8);

void action_LargeAttack_leave__022cd5b8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x24, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x38, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x10));
    u32 val_5 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10076b98u);
    botw::abi::call<void>(0x0339bd38u, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_7 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294f828u, val_7, detail::addOffset(self, 0x2c));
}
BOTW_EXPORT(0x022cd5b8, &action_LargeAttack_leave__022cd5b8);

void action_LastBossDemoWarp_leave__022d0884(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344ae90u, res_2, 0x10549dd0u);
        botw::abi::call<void>(0x0344afc8u, res_2, 0x10549dd0u);
        u32 res_5 = botw::abi::call<u32>(0x0344c5c4u, res_2);
        if (!(res_5 == 0x0u)) {
            u32 val_6 = detail::readField<u32>(self, 0x0);
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x3a0);
            if (!(val_7 == 0x0u)) {
                u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0xd8);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10u);
                botw::abi::call<void>(0x034875c8u, res_5, detail::addOffset(stack_buf.ptr(), 0x8),
                                      val_8);
            }
        }
    }
}
BOTW_EXPORT(0x022d0884, &action_LastBossDemoWarp_leave__022d0884);

void action_LastBossNormalWarp_leave__022d7898(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x022d5754u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x0344f0b8u, res_3, 0x1u);
        botw::abi::call<void>(0x03448a68u, res_3, 0x1u);
        botw::abi::call<void>(0x0344e9e0u, res_3, 0x1u);
    }
}
BOTW_EXPORT(0x022d7898, &action_LastBossNormalWarp_leave__022d7898);

void action_LastBossPostNormalWarp_leave__022d9208(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344ae90u, res_2, 0x10549dd0u);
        botw::abi::call<void>(0x0344afc8u, res_2, 0x10549dd0u);
    }
    u32 val_5 = detail::readField<u32>(self, 0x28);
    u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x0);
    if (!(static_cast<u32>(flag_6) != 0x0u)) {
        u32 val_7 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10077e74u);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x3d0);
        u32 res_9 =
            botw::abi::call<u32>(0x03171cd8u, val_8, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_9 == 0x0u)) {
            botw::abi::call<void>(0x031707ccu, res_9);
        }
        u32 val_11 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10077e6cu);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_11), 0x3d0);
        u32 res_13 =
            botw::abi::call<u32>(0x03171cd8u, val_12, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_13 == 0x0u)) {
            botw::abi::call<void>(0x031707ccu, res_13);
        }
        detail::vcallAt<void>(self, 0xc, 0x104);
        u32 val_16 = detail::readField<u32>(self, 0x0);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x364);
        detail::writeField<u32>(detail::globalPtr(val_16), 0x364, (val_17 & 0xfffeffffu));
    }
    u32 val_18 = detail::readField<u32>(self, 0x18);
    u8 flag_19 = detail::readField<u8>(detail::globalPtr(val_18), 0x0);
    if (!(static_cast<u32>(flag_19) != 0x0u)) {
        u32 val_20 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02950904u, val_20);
    }
}
BOTW_EXPORT(0x022d9208, &action_LastBossPostNormalWarp_leave__022d9208);

void action_LastBossRailWarpAction_leave__022dca1c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344bafcu, res_2);
        botw::abi::call<void>(0x03448a68u, res_2, 0x1u);
        botw::abi::call<void>(0x0344e9e0u, res_2, 0x1u);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x3a0);
        if (val_7 == 0x0u) {
        } else {
            botw::abi::call<void>(0x034c0e98u, val_7);
        }
        u32 res_10 = botw::abi::call<u32>(0x0344c5c4u, res_2);
        if (!(res_10 == 0x0u)) {
            u32 val_11 = detail::readField<u32>(self, 0x0);
            u32 val_12 = detail::readField<u32>(detail::globalPtr(val_11), 0x3a0);
            if (!(val_12 == 0x0u)) {
                u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0xd8);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10u);
                botw::abi::call<void>(0x034875c8u, res_10, detail::addOffset(stack_buf.ptr(), 0x8),
                                      val_13);
            }
        }
    }
}
BOTW_EXPORT(0x022dca1c, &action_LastBossRailWarpAction_leave__022dca1c);

void action_LastBossRandomHighWarp_leave__022ddabc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x022d7898u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        u32 res_4 = botw::abi::call<u32>(0x0344c5c4u, res_3);
        if (!(res_4 == 0x0u)) {
            u32 val_5 = detail::readField<u32>(self, 0x0);
            u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x3a0);
            if (!(val_6 == 0x0u)) {
                u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0xd8);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10u);
                botw::abi::call<void>(0x034875c8u, res_4, detail::addOffset(stack_buf.ptr(), 0x8),
                                      val_7);
            }
        }
    }
}
BOTW_EXPORT(0x022ddabc, &action_LastBossRandomHighWarp_leave__022ddabc);

void action_LyzalfosFlame_leave__022f18c4(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x022f181cu, self);
    botw::abi::call<void>(0x0213ef70u, self);
}
BOTW_EXPORT(0x022f18c4, &action_LyzalfosFlame_leave__022f18c4);

void action_NoticeTurn_leave__0230bac4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x020ec0a4u, self);
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x10081760u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(self, 0x4c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_5 ^ 0x80000000u));
                f64 dval_6 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(detail::globalPtr(val_2), 0xa00,
                                        static_cast<f32>((dval_6 - 4503601774854144.0)));
            }
        }
    }
}
BOTW_EXPORT(0x0230bac4, &action_NoticeTurn_leave__0230bac4);

void action_NPCEscape_leave__02313684(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02312eb8u, self, 0x0u);
    botw::abi::call<void>(0x03116c10u, self);
}
BOTW_EXPORT(0x02313684, &action_NPCEscape_leave__02313684);

void action_NpcSwimNavMove_leave__02327608(ksys::act::ai::ActionBase* self) {
    u32 gval_1 = detail::readGlobal<u32>(0x104868f4u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x100863d8u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104868f8u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0xb34);
                detail::writeField<u32>(detail::globalPtr(val_2), 0xb34, (val_4 & 0xefffffffu));
            }
        }
    }
    u32 res_5 = botw::abi::call<u32>(0x02b61950u, detail::addOffset(self, 0xb8), val_2);
    botw::abi::call<void>(0x02b616bcu, detail::addOffset(self, 0xb8), res_5);
    botw::abi::call<void>(0x03116c10u, self);
}
BOTW_EXPORT(0x02327608, &action_NpcSwimNavMove_leave__02327608);

void action_NPCTargetMove_leave__0232f538(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x03116c10u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x0344ae90u, res_3, 0x10549dd0u);
        botw::abi::call<void>(0x0344afc8u, res_3, 0x10549dd0u);
    }
    u32 val_6 = detail::readField<u32>(self, 0x50);
    if (!(val_6 == 0x0u)) {
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0xb34);
        if (!(((val_7 >> 27u) & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0232d5ecu, self, 0x0u);
        }
    }
}
BOTW_EXPORT(0x0232f538, &action_NPCTargetMove_leave__0232f538);

void action_NPCTebaApproachPlayer_leave__023316bc(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xfc);
    if (val_2 != 0x0u) {
        detail::writeField<u8>(self, 0x90, static_cast<u8>(0x0u));
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x74));
        detail::vcallWithThis<void>(self, 0x94, 0x1c, detail::addOffset(self, 0x74));
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4fc);
        if (!(val_3 == 0x0u)) {
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
            if (!(((val_4 >> 17u) & 0x1u) == 0x0u)) {
                detail::writeField<u8>(self, 0x90, static_cast<u8>(0x0u));
                botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x74));
                detail::vcallWithThis<void>(self, 0x94, 0x1c, detail::addOffset(self, 0x74));
            }
        }
    }
}
BOTW_EXPORT(0x023316bc, &action_NPCTebaApproachPlayer_leave__023316bc);

void action_OnCliffTurn_leave__02341108(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02438dfcu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        u32 val_4 = detail::readField<u32>(self, 0x68);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
        botw::abi::call<void>(0x0344a898u, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x02341108, &action_OnCliffTurn_leave__02341108);

void action_OnCliffWait_leave__0234174c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x0234174c, &action_OnCliffWait_leave__0234174c);

void action_OnEnterSwapActorBase_leave__02342d9c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0221da18u, self);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
}
BOTW_EXPORT(0x02342d9c, &action_OnEnterSwapActorBase_leave__02342d9c);

void action_OnLeaveAttackInterval_leave__02345e24(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    if (val_1 == 0x0u) {
    } else {
        u32 res_2 = botw::abi::call<u32>(0x02001e54u, (val_1 + 0xa84u), 1.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (res_2 ^ 0x80000000u));
        f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(detail::globalPtr(val_1), 0x9f4,
                                static_cast<f32>((dval_3 - 4503601774854144.0)));
        detail::writeField<f32>(detail::globalPtr(val_1), 0x9f8,
                                static_cast<f32>((dval_3 - 4503601774854144.0)));
        detail::writeField<f32>(detail::globalPtr(val_1), 0x9fc, -1.0f);
    }
}
BOTW_EXPORT(0x02345e24, &action_OnLeaveAttackInterval_leave__02345e24);

void action_PullOut_leave__02367080(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02366f60u, self);
    botw::abi::call<void>(0x023fec98u, self);
}
BOTW_EXPORT(0x02367080, &action_PullOut_leave__02367080);

void action_ReloadArrow_leave__02372644(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x5u);
    botw::abi::call<void>(0x0294caa0u, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x02372644, &action_ReloadArrow_leave__02372644);

void action_RemainsWaterExplodeBulletMove_leave__02381fe4(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0237b0e4u, self);
    u32 res_2 = botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0x70));
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0x70));
    }
}
BOTW_EXPORT(0x02381fe4, &action_RemainsWaterExplodeBulletMove_leave__02381fe4);

void action_SandwormJumpTackle_leave__02395090(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u16>(self, 0xa2, static_cast<u16>(0xffffffffu));
    detail::writeField<u16>(self, 0xa0, static_cast<u16>(0xffffffffu));
    botw::abi::call<void>(0x022bf694u, self);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x3b0);
    if (!(val_3 == 0x0u)) {
        u16 hval_4 = detail::readField<u16>(detail::globalPtr(val_3), 0x26);
        detail::writeField<u16>(detail::globalPtr(val_3), 0x26,
                                static_cast<u16>((static_cast<u32>(hval_4) | 0x1u)));
    }
    botw::abi::call<void>(0x02b53da0u, detail::addOffset(self, 0x70));
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_6 == 0x0u)) {
        botw::abi::call<void>(0x0344a2fcu, res_6, detail::addOffset(self, 0x88));
        botw::abi::call<void>(0x0344a890u, res_6, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        if (!(static_cast<f64>(fval_9) > static_cast<f64>(0.0f))) {
        } else {
            botw::abi::call<void>(0x02b73a54u, res_6, 0.100000001f);
        }
    }
    botw::abi::call<void>(0x02c1a924u, val_1);
    botw::abi::call<void>(0x02c1b4fcu, val_1, 0x0u);
    botw::abi::call<void>(0x02b54b50u, val_1);
    u32 res_15 = botw::abi::call<u32>(0x0383f634u, detail::addOffset(self, 0xc0));
    if (!(res_15 == 0x0u)) {
        botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0xc0));
    }
}
BOTW_EXPORT(0x02395090, &action_SandwormJumpTackle_leave__02395090);

void action_SandwormTackleMove_leave__0239857c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0241b778u, self);
    botw::abi::call<void>(0x02b53da0u, detail::addOffset(self, 0xbc));
}
BOTW_EXPORT(0x0239857c, &action_SandwormTackleMove_leave__0239857c);

void action_SetWorldRotOffsetFromTransBone_leave__023ac02c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037a4ed8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x0318f2f4u, res_2, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
}
BOTW_EXPORT(0x023ac02c, &action_SetWorldRotOffsetFromTransBone_leave__023ac02c);

void action_ShockDynamicWeapon_leave__023ae3f0(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x48);
    if (!(static_cast<u32>(flag_1) != 0x0u)) {
        botw::abi::call<void>(0x023ae1acu, self);
    }
    botw::abi::call<void>(0x023adffcu, self);
}
BOTW_EXPORT(0x023ae3f0, &action_ShockDynamicWeapon_leave__023ae3f0);

void action_ShootingStarBrightTower_leave__023b17f4(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0x18));
}
BOTW_EXPORT(0x023b17f4, &action_ShootingStarBrightTower_leave__023b17f4);

void action_SimpleLineBeam_leave__023ba638(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x1048797cu);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x1048797cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488f7cu), 0x0, 0x1009fa5cu);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10488f7cu);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                botw::abi::call<void>(0x02002f24u, val_2);
            }
        }
    }
    u32 val_5 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1009fa8cu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    botw::abi::call<void>(0x02c19c50u, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x023ba638, &action_SimpleLineBeam_leave__023ba638);

void action_SiteBossCreateChildDevice_leave__023c0e68(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x023c0df8u, self);
    u8 flag_2 = detail::readField<u8>(self, 0x21);
    if (!(static_cast<u32>(flag_2) != 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x0294e3b8u, val_3);
        if (!(res_4 == 0x0u)) {
            u32 res_5 = botw::abi::call<u32>(0x0378db34u, res_4);
            if (!(res_5 == 0x0u)) {
                u32 gval_6 = detail::readGlobal<u32>(0x10487aa4u);
                u32 val_7 = detail::readField<u32>(self, 0x0);
                if (!(gval_6 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a0c6cu);
                }
                if (!(val_7 == 0x0u)) {
                    u32 res_8 =
                        detail::vcallAt<u32>(detail::globalPtr(val_7), 0xe8, 0xc, 0x10487aa0u);
                    if (!(res_8 == 0x0u)) {
                        if (!(val_7 == 0x0u)) {
                            if (!((val_7 + 0xf04u) == 0x0u)) {
                                botw::abi::call<void>(0x02a1e140u, (val_7 + 0xf04u), res_4, 0x14u);
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x023c0e68, &action_SiteBossCreateChildDevice_leave__023c0e68);

void action_SiteBossLswordAttack_leave__023c72d8(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x023c6e14u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294c588u, val_2);
}
BOTW_EXPORT(0x023c72d8, &action_SiteBossLswordAttack_leave__023c72d8);

void action_StalEnemyBlownOff_leave__023f1dfc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0xc0);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(static_cast<s32>(val_1) <= static_cast<s32>(0x0u))) {
        detail::writeField<u32>(self, 0xc0, 0x0u);
        u32 res_3 = botw::abi::call<u32>(0x02b5bb34u, val_2);
        botw::abi::call<void>(0x02b5dab8u, res_3);
    }
    botw::abi::call<void>(0x02b5c81cu, val_2, 0x1u);
    botw::abi::call<void>(0x02b74ac8u, val_2);
    botw::abi::call<void>(0x023f00e8u, self, 0x1u, 0x0u);
    botw::abi::call<void>(0x023f11c4u, self, 1.0f);
    botw::abi::call<void>(0x023f0690u, self, 0x1u);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_2), 0x3a0);
    if (val_9 == 0x0u) {
    } else {
        u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x58);
        if (val_10 == 0x0u) {
        } else {
            botw::abi::call<void>(0x0380f834u, val_10, 0xffffffffu, 0.0f);
        }
    }
    u32 gval_14 = detail::readGlobal<u32>(0x10485ce0u);
    if (!(gval_14 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x100a80a0u);
    }
    u32 res_15 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u);
    if (!(res_15 == 0x0u)) {
        if (!(val_2 == 0x0u)) {
            u32 val_16 = detail::readField<u32>(detail::globalPtr(val_2), 0x550);
            if (!(val_16 == 0x0u)) {
                botw::abi::call<void>(0x02b0bc7cu, val_16);
            }
        }
    }
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100a8170u);
    botw::abi::call<void>(0x0339bd18u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100a8178u);
    botw::abi::call<void>(0x0339bd18u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x023f062cu, self, 0x0u);
    u32 res_21 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_21 == 0x0u)) {
        botw::abi::call<void>(0x02b616bcu, detail::addOffset(self, 0x13c), res_21);
        botw::abi::call<void>(0x02b6181cu, detail::addOffset(self, 0x13c), res_21);
        botw::abi::call<void>(0x0344c45cu, res_21);
        u8 flag_25 = detail::readField<u8>(self, 0xd6);
        if (static_cast<u32>(flag_25) != 0x0u) {
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3u);
            botw::abi::call<void>(0x0344baccu, res_21, detail::addOffset(stack_buf.ptr(), 0x14));
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x0u);
            botw::abi::call<void>(0x0344baccu, res_21, detail::addOffset(stack_buf.ptr(), 0x18));
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1u);
            botw::abi::call<void>(0x0344baccu, res_21, detail::addOffset(stack_buf.ptr(), 0x1c));
        }
        u32 val_30 = detail::readField<u32>(self, 0x0);
        u32 res_31 = botw::abi::call<u32>(0x037a7f44u, val_30, 0x100a8168u, 0x100a8180u);
        if (!(res_31 == 0x0u)) {
            detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.5f);
            botw::abi::call<void>(0x0344ecd4u, res_21, detail::addOffset(stack_buf.ptr(), 0x10),
                                  0x0u);
            botw::abi::call<void>(0x0344e6a0u, res_21, detail::addOffset(stack_buf.ptr(), 0x38));
            f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 gfval_35 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_36 = detail::readGlobal<f32>(0x10549decu);
            f32 gfval_37 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(gfval_35 * fval_34));
            detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(gfval_36 * fval_34));
            u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            detail::writeField<u32>(stack_buf.ptr(), 0x68, val_38);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(gfval_37 * fval_34));
            u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_39);
            detail::writeField<u32>(stack_buf.ptr(), 0x70, val_40);
            botw::abi::call<void>(0x03c6fdb4u, detail::addOffset(stack_buf.ptr(), 0x38),
                                  detail::addOffset(stack_buf.ptr(), 0x68),
                                  detail::addOffset(stack_buf.ptr(), 0x2c));
            f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            detail::writeField<f32>(stack_buf.ptr(), 0x44, fval_43);
            detail::writeField<f32>(stack_buf.ptr(), 0x64, fval_44);
            detail::writeField<f32>(stack_buf.ptr(), 0x54, fval_42);
            botw::abi::call<void>(0x03486cd4u, res_31, detail::addOffset(stack_buf.ptr(), 0x38),
                                  0x1u);
        }
    }
    botw::abi::call<void>(0x02c1a75cu, val_2);
    botw::abi::call<void>(0x023f0688u, self);
}
BOTW_EXPORT(0x023f1dfc, &action_StalEnemyBlownOff_leave__023f1dfc);

void action_StalEnemyHeadShotReaction_leave__023f4484(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x023fec98u, self);
    u32 val_2 = detail::readField<u32>(self, 0x48);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    if (static_cast<s32>(val_2) <= static_cast<s32>(0x0u)) {
    } else {
        detail::writeField<u32>(self, 0x48, 0x0u);
        u32 res_4 = botw::abi::call<u32>(0x02b5bb34u, val_3);
        botw::abi::call<void>(0x02b5dab8u, res_4);
    }
    u32 val_7 = detail::readField<u32>(self, 0x24);
    u8 flag_8 = detail::readField<u8>(detail::globalPtr(val_7), 0x0);
    if (static_cast<u32>(flag_8) == 0x0u) {
    } else {
        botw::abi::call<void>(0x02c1a75cu, val_3);
    }
    botw::abi::call<void>(0x02b74ac8u, val_3);
}
BOTW_EXPORT(0x023f4484, &action_StalEnemyHeadShotReaction_leave__023f4484);

void action_StalPartCatch_leave__023f74c0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x9c);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(static_cast<s32>(val_1) <= static_cast<s32>(0x0u))) {
        detail::writeField<u32>(self, 0x9c, 0x0u);
        u32 res_3 = botw::abi::call<u32>(0x02b5bb34u, val_2);
        botw::abi::call<void>(0x02b5dab8u, res_3);
    }
    botw::abi::call<void>(0x02b5da80u, val_2);
    botw::abi::call<void>(0x023f56d4u, self, 0x0u, 0x1u, 0x1u);
    u32 gval_6 = detail::readGlobal<u32>(0x104867bcu);
    if (!(gval_6 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x100a8bd4u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (!(res_7 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_8 = detail::readField<u32>(self, 0x6c);
                detail::writeField<u32>(detail::globalPtr(val_2), 0xa18, val_8);
            }
        }
    }
    botw::abi::call<void>(0x023f6340u, self, 1.0f);
    botw::abi::call<void>(0x023f7430u, self, 0x1u);
    botw::abi::call<void>(0x023f5db4u, self, 1.0f);
    botw::abi::call<void>(0x023f55f0u, self, 0x1u);
    u32 gval_12 = detail::readGlobal<u32>(0x10485ce0u);
    if (!(gval_12 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x100a8bb4u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_13 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u);
        if (!(res_13 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                botw::abi::call<void>(0x02af4174u, val_2, 0x0u);
                u8 flag_15 = detail::readField<u8>(detail::globalPtr(val_2), 0x708);
                detail::writeField<u8>(detail::globalPtr(val_2), 0x708,
                                       static_cast<u8>((static_cast<u32>(flag_15) | 0x1u)));
            }
        }
    }
    u32 val_16 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339bd58u, val_16);
    u32 val_18 = detail::readField<u32>(self, 0x0);
    u32 res_19 = botw::abi::call<u32>(0x037966a8u, val_18);
    if (!(res_19 == 0x0u)) {
        botw::abi::call<void>(0x0344c45cu, res_19);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        botw::abi::call<void>(0x0344a898u, res_19, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0344e9e0u, res_19, 0x1u);
        botw::abi::call<void>(0x0344bafcu, res_19);
    }
    u32 val_24 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294f828u, val_24, detail::addOffset(self, 0x84));
}
BOTW_EXPORT(0x023f74c0, &action_StalPartCatch_leave__023f74c0);

void action_StrangeBeacon_leave__02403348(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0x28));
}
BOTW_EXPORT(0x02403348, &action_StrangeBeacon_leave__02403348);

void action_SystemHide_leave__0241a10c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0241a088u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_2), 0x364, (val_3 & 0xfffffffeu));
    u32 val_4 = detail::readField<u32>(self, 0x10);
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
    if (!(static_cast<u32>(flag_5) == 0x0u)) {
        u32 val_6 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100aeec8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        botw::abi::call<void>(0x0339bd18u, val_6, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        u32 val_8 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100aeec0u);
        botw::abi::call<void>(0x0339bd18u, val_8, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 gval_9 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_10 = detail::readField<u32>(self, 0x0);
    if (!(gval_9 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x100aee9cu);
    }
    if (!(val_10 == 0x0u)) {
        u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(val_10), 0xe8, 0xc, 0x104867b8u);
        if (!(res_11 == 0x0u)) {
            if (!(val_10 == 0x0u)) {
                u32 val_12 = detail::readField<u32>(self, 0x1c);
                detail::writeField<u32>(detail::globalPtr(val_10), 0xa18, val_12);
            }
        }
    }
    u32 val_13 = detail::readField<u32>(self, 0x0);
    u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x388);
    if (!(val_14 == 0x0u)) {
        detail::writeField<u8>(detail::globalPtr(val_14), 0x54, static_cast<u8>(0x0u));
    }
}
BOTW_EXPORT(0x0241a10c, &action_SystemHide_leave__0241a10c);

void action_WeaponTrueFormEftCtrl_leave__024638a4(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0x20));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0383ec68u, val_2, 0x1cu, 0x0u, 0x0u);
}
BOTW_EXPORT(0x024638a4, &action_WeaponTrueFormEftCtrl_leave__024638a4);

void action_ArrowChargeAndShoot_leave__024e5334(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x2c);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 res_4 = botw::abi::call<u32>(0x0294d88cu, val_2, val_3);
    if (!(res_4 == 0x0u)) {
        u32 val_5 = detail::readField<u32>(self, 0x2c);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
        botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
        detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x5u);
        botw::abi::call<void>(0x0294caa0u, val_6, val_7, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
    }
}
BOTW_EXPORT(0x024e5334, &action_ArrowChargeAndShoot_leave__024e5334);

void action_PlayerBackJump_leave__02c630cc(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x83c);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x83c, (val_2 & 0xfffeffffu));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x848);
    detail::writeField<u32>(detail::globalPtr(val_3), 0x848, (val_4 & 0xfffffeffu));
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x840);
    detail::writeField<u32>(detail::globalPtr(val_5), 0x840, (val_6 & 0xfeffffffu));
    u32 val_7 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x179c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x17a0, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x17a4, -1.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(val_8), 0xe8, 0x3fc);
    u32 gval_10 = detail::readGlobal<u32>(0x10486254u);
    if (!(gval_10 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486254u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486510u), 0x0, 0x101c8858u);
    }
    if (!(res_9 == 0x0u)) {
        u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_9), 0x1c, 0xc, 0x10486510u);
        if (!(res_11 == 0x0u)) {
            if (!(res_9 == 0x0u)) {
                u16 hval_12 = detail::readField<u16>(detail::globalPtr(res_9), 0x188);
                detail::writeField<u16>(detail::globalPtr(res_9), 0x188,
                                        static_cast<u16>((static_cast<u32>(hval_12) & 0xfdb3u)));
            }
        }
    }
    u32 val_13 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d69b1cu, val_13);
}
BOTW_EXPORT(0x02c630cc, &action_PlayerBackJump_leave__02c630cc);

void action_PlayerCaught_leave__02c67bac(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0378b1f0u, val_1, 0x0u);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0379884cu, val_3);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x3a0);
    u32 mval_8 = 0u;
    if (val_6 == 0x0u) {
        mval_8 = val_5;
    } else {
        botw::abi::call<void>(0x034c4060u, val_6, 0x0u);
        u32 val_7 = detail::readField<u32>(self, 0x0);
        mval_8 = val_7;
    }
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 1.0f);
    botw::abi::call<void>(0x02d68cecu, mval_8, detail::addOffset(stack_buf.ptr(), 0x8), 2.0f);
}
BOTW_EXPORT(0x02c67bac, &action_PlayerCaught_leave__02c67bac);

void action_PlayerCleaningAround_leave__02c68400(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344a37cu, res_2, 1.0f);
        botw::abi::call<void>(0x0344f3d8u, res_2, 0x0u, 0xffffffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x02c68400, &action_PlayerCleaningAround_leave__02c68400);

void action_PlayerCutAfterJump_leave__02c6a950(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_1), 0xfc4, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02da588cu, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_2, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02c6a950, &action_PlayerCutAfterJump_leave__02c6a950);

void action_PlayerCutAfterJust_leave__02c6c2b8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_1), 0xfc4, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x0344a890u, res_3, detail::addOffset(stack_buf.ptr(), 0x40));
        u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x44);
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x48);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_5);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_8);
        if (!(static_cast<f64>(fval_7) > static_cast<f64>(0.0f))) {
        } else {
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            botw::abi::call<void>(0x0344ae90u, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
        }
    }
    u32 val_11 = detail::readField<u32>(self, 0x0);
    u32 res_12 = botw::abi::call<u32>(0x02da588cu, val_11);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x3c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x28, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x0294cbccu, val_11, res_12, detail::addOffset(stack_buf.ptr(), 0x14));
    u32 val_13 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_13), 0x179c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_13), 0x17a4, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_13), 0x17a0, 0.0f);
}
BOTW_EXPORT(0x02c6c2b8, &action_PlayerCutAfterJust_leave__02c6c2b8);

void action_PlayerCutDash_leave__02c6cfb4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_1), 0xfc4, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02da588cu, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_2, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02c6cfb4, &action_PlayerCutDash_leave__02c6cfb4);

void action_PlayerCutHorseJump_leave__02c6f04c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_1), 0xfc4, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02da588cu, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_2, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02c6f04c, &action_PlayerCutHorseJump_leave__02c6f04c);

void action_PlayerCutHorseJumpLand_leave__02c6f904(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02da588cu, val_1);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_1, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02c6f904, &action_PlayerCutHorseJumpLand_leave__02c6f904);

void action_PlayerCutJump_leave__02c71630(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_1), 0xfc4, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02da588cu, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_2, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02c71630, &action_PlayerCutJump_leave__02c71630);

void action_PlayerCutNormal_leave__02c734a0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_1), 0xfc4, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02da588cu, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_2, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02c734a0, &action_PlayerCutNormal_leave__02c734a0);

void action_PlayerCutTurn_leave__02c75274(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_1), 0xfc4, static_cast<u8>(0x0u));
    u32 res_2 = botw::abi::call<u32>(0x0383f578u, detail::addOffset(self, 0x38), 0x0u);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0383f67cu, detail::addOffset(self, 0x38));
    }
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 res_5 = botw::abi::call<u32>(0x02da588cu, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    botw::abi::call<void>(0x0294cbccu, val_4, res_5, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02c75274, &action_PlayerCutTurn_leave__02c75274);

void action_PlayerCutTurnLSword_leave__02c768bc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x848);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x848, (val_2 & 0xffffffdfu));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_3), 0xfc4, static_cast<u8>(0x0u));
    u32 val_4 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x1814, 5.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x1818, 5.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x181c, -1.0f);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x02da588cu, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x0294cbccu, val_5, res_6, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02c768bc, &action_PlayerCutTurnLSword_leave__02c768bc);

void action_PlayerDemoAirWait_leave__02c7d934(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
}
BOTW_EXPORT(0x02c7d934, &action_PlayerDemoAirWait_leave__02c7d934);

void action_PlayerGuardJust_leave__02c94060(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02d95b74u, val_1);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x0294cbccu, val_1, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x83c);
    detail::writeField<u32>(detail::globalPtr(val_3), 0x83c, (val_4 & 0xffffffdfu));
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x83c);
    detail::writeField<u32>(detail::globalPtr(val_5), 0x83c, (val_6 & 0xfffeffffu));
    u32 val_7 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x1ae8, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x179c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x17a0, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x17a4, -1.0f);
}
BOTW_EXPORT(0x02c94060, &action_PlayerGuardJust_leave__02c94060);

void action_PlayerHangWallCatch_leave__02c960e0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
}
BOTW_EXPORT(0x02c960e0, &action_PlayerHangWallCatch_leave__02c960e0);

void action_PlayerHellNoFade_leave__02c97fd8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x3715ea8u);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    botw::abi::call<void>(0x0370e720u, val_2, 0x0u, 0x0u, detail::addOffset(stack_buf.ptr(), 0xc),
                          1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x3715ea8u);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    botw::abi::call<void>(0x0370e720u, val_3, 0x1u, 0x0u, detail::addOffset(stack_buf.ptr(), 0x14),
                          1.0f);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x844);
    detail::writeField<u32>(detail::globalPtr(val_5), 0x844, (val_6 & 0xfff7ffffu));
    u32 val_7 = detail::readField<u32>(self, 0x0);
    u32 res_8 = botw::abi::call<u32>(0x037966a8u, val_7);
    if (!(res_8 == 0x0u)) {
        botw::abi::call<void>(0x0344a37cu, res_8, 1.0f);
        botw::abi::call<void>(0x0344f3d8u, res_8, 0x0u, 0xffffffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        botw::abi::call<void>(0x0344a898u, res_8, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x02c97fd8, &action_PlayerHellNoFade_leave__02c97fd8);

void action_PlayerHorseGetOff_leave__02c9c420(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
}
BOTW_EXPORT(0x02c9c420, &action_PlayerHorseGetOff_leave__02c9c420);

void action_PlayerIce_leave__02c9f0a8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02d8e888u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d53584u, val_3, 0.0f);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x3a0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_6), 0x10, (val_7 & 0xfffdffffu));
        u32 val_8 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d8e920u, val_8);
        u32 val_9 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3715ea8u);
        u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x394);
        botw::abi::call<void>(0x0370e720u, val_10, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x8), 1.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3715ea8u);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_9), 0x394);
        botw::abi::call<void>(0x0370e720u, val_11, 0x1u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x10), 1.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x3715ea8u);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_9), 0x394);
        botw::abi::call<void>(0x0370e720u, val_12, 0x0u, 0x1u,
                              detail::addOffset(stack_buf.ptr(), 0x18), 1.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x3715ea8u);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_9), 0x394);
        botw::abi::call<void>(0x0370e720u, val_13, 0x1u, 0x1u,
                              detail::addOffset(stack_buf.ptr(), 0x20), 1.0f);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x3715ea8u);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_9), 0x394);
        botw::abi::call<void>(0x0370e720u, val_14, 0x2u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x28), 1.0f);
    }
    u32 val_16 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x2c9fdfcu);
    u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x394);
    u32 res_18 = botw::abi::call<u32>(0x03712d8cu, val_17, 0x1u, 0x1u,
                                      detail::addOffset(stack_buf.ptr(), 0x30));
    if (!(((res_18 ^ 0x1u) & 0xffu) != 0x0u)) {
        u32 val_19 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02d4b3d4u, val_19, 0x1u);
    }
    u32 val_21 = detail::readField<u32>(self, 0x0);
    u32 res_22 = botw::abi::call<u32>(0x037966a8u, val_21);
    if (!(res_22 == 0x0u)) {
        u32 val_23 = detail::readField<u32>(self, 0x0);
        u32 val_24 = detail::readField<u32>(detail::globalPtr(val_23), 0x1700);
        botw::abi::call<void>(0x0344a830u, res_22, val_24);
    }
    u32 val_25 = detail::readField<u32>(self, 0x0);
    u32 val_26 = detail::readField<u32>(detail::globalPtr(val_25), 0x388);
    u32 res_27 = detail::vcallAt<u32>(detail::globalPtr(val_26), 0x4, 0x44);
    detail::vcallAt<void>(detail::globalPtr(res_27), 0x0, 0x54, 0x0u, 0x0u);
}
BOTW_EXPORT(0x02c9f0a8, &action_PlayerIce_leave__02c9f0a8);

void action_PlayerKokkoGlide_leave__02ca2c74(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02cb89ecu, self);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d4b63cu, val_1, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0x83c);
    botw::abi::call<void>(0x0335d74cu, res_4);
}
BOTW_EXPORT(0x02ca2c74, &action_PlayerKokkoGlide_leave__02ca2c74);

void action_PlayerLadderDownEnd_leave__02ca3478(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0344ae90u, res_2, 0x10549dd0u);
    }
}
BOTW_EXPORT(0x02ca3478, &action_PlayerLadderDownEnd_leave__02ca3478);

void action_PlayerLadderDownStart_leave__02ca3ddc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x8u);
        botw::abi::call<void>(0x0344baccu, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 val_3 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(detail::globalPtr(val_3), 0x169c, 0x80000000u);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_4), 0x90c, static_cast<u8>(0x1u));
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x16b0);
    detail::writeField<u32>(detail::globalPtr(val_5), 0x16b0,
                            ((val_6 + 0x80000000u) & 0xffffffffu));
    u32 val_7 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x037ce3bcu, (val_7 + 0x1cfcu), (val_7 + 0x16b0u), 0.200000003f);
}
BOTW_EXPORT(0x02ca3ddc, &action_PlayerLadderDownStart_leave__02ca3ddc);

void action_PlayerParashawlGlideBase_leave__02cb89ec(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x30c);
    detail::writeField<f32>(detail::globalPtr(res_2), 0x114, 1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
    if (!(res_4 == 0x0u)) {
        botw::abi::call<void>(0x0344b84cu, res_4);
    }
}
BOTW_EXPORT(0x02cb89ec, &action_PlayerParashawlGlideBase_leave__02cb89ec);

void action_PlayerAction_leave__02ccb9a8(ksys::act::ai::ActionBase* self) { (void)self; }
BOTW_EXPORT(0x02ccb9a8, &action_PlayerAction_leave__02ccb9a8);

void action_PlayerSideStep_leave__02cd155c(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x83c);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x83c, (val_2 & 0xfffeffffu));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x848);
    detail::writeField<u32>(detail::globalPtr(val_3), 0x848, (val_4 & 0xfffffeffu));
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x840);
    detail::writeField<u32>(detail::globalPtr(val_5), 0x840, (val_6 & 0xfeffffffu));
    u32 val_7 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x179c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x17a0, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x17a4, -1.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(val_8), 0xe8, 0x3fc);
    u32 gval_10 = detail::readGlobal<u32>(0x10486254u);
    if (!(gval_10 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486254u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486510u), 0x0, 0x101d7b08u);
    }
    if (res_9 == 0x0u) {
    } else {
        u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_9), 0x1c, 0xc, 0x10486510u);
        if (!(res_11 == 0x0u)) {
            if (!(res_9 == 0x0u)) {
                u16 hval_12 = detail::readField<u16>(detail::globalPtr(res_9), 0x188);
                detail::writeField<u16>(detail::globalPtr(res_9), 0x188,
                                        static_cast<u16>((static_cast<u32>(hval_12) & 0xfd6cu)));
            }
        }
    }
}
BOTW_EXPORT(0x02cd155c, &action_PlayerSideStep_leave__02cd155c);

void action_PlayerSitWait_leave__02cd38c4(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344a37cu, res_2, 1.0f);
    }
    u32 val_3 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x1ac0, 1.0f);
}
BOTW_EXPORT(0x02cd38c4, &action_PlayerSitWait_leave__02cd38c4);

void action_PlayerSlideLand_leave__02cd5f28(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d5a5d8u, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(detail::globalPtr((val_1 + 0x1694u)), 0x0, val_2);
}
BOTW_EXPORT(0x02cd5f28, &action_PlayerSlideLand_leave__02cd5f28);

void action_PlayerStepAttack_leave__02cdc500(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02da588cu, val_1);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0294cbccu, val_1, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02cdc500, &action_PlayerStepAttack_leave__02cdc500);

void action_PlayerStepMove_leave__02cdd78c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0344f174u, res_2, 0x1u);
    }
}
BOTW_EXPORT(0x02cdd78c, &action_PlayerStepMove_leave__02cdd78c);

void action_PlayerStopInAir_leave__02cde1bc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344a37cu, res_2, 1.0f);
        u32 val_4 = detail::readField<u32>(self, 0x14);
        u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        if (static_cast<u32>(flag_5) != 0x0u) {
        } else {
            botw::abi::call<void>(0x0344f3d8u, res_2, 0x0u, 0xffffffffu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_9 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0344ae90u, res_2, (val_9 + 0x12c8u));
    }
    u32 val_11 = detail::readField<u32>(self, 0x0);
    u8 flag_12 = detail::readField<u8>(detail::globalPtr(val_11), 0x12a8);
    u32 mval_18 = 0u;
    if (static_cast<u32>(flag_12) == 0x0u) {
        mval_18 = val_11;
    } else {
        u32 res_13 = botw::abi::call<u32>(0x0378de50u, (val_11 + 0x234cu), 0x0u, 0x0u);
        u32 gval_14 = detail::readGlobal<u32>(0x10485cd8u);
        if (!(gval_14 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101d9a70u);
        }
        if (!(res_13 == 0x0u)) {
            u32 res_15 = detail::vcallAt<u32>(detail::globalPtr(res_13), 0xe8, 0xc, 0x10485cdcu);
            if (!(res_15 == 0x0u)) {
                if (!(res_13 == 0x0u)) {
                    botw::abi::call<void>(0x0378a24cu, res_13, 0x0u);
                }
            }
        }
        u32 val_17 = detail::readField<u32>(self, 0x0);
        mval_18 = val_17;
    }
    u32 val_19 = detail::readField<u32>(detail::globalPtr(mval_18), 0x8e0);
    u32 mval_24 = 0u;
    if (((val_19 >> 23u) & 0x1u) == 0x0u) {
        mval_24 = mval_18;
    } else {
        u32 val_20 = detail::readField<u32>(detail::globalPtr(mval_18), 0x83c);
        u32 mval_23 = 0u;
        if (((val_20 >> 3u) & 0x1u) == 0x0u) {
            mval_23 = mval_18;
        } else {
            botw::abi::call<void>(0x02d976ecu, mval_18);
            u32 val_22 = detail::readField<u32>(self, 0x0);
            mval_23 = val_22;
        }
        mval_24 = mval_23;
    }
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x2cdeaa0u);
    u32 val_25 = detail::readField<u32>(detail::globalPtr(mval_24), 0x394);
    u32 res_26 = botw::abi::call<u32>(0x03712d8cu, val_25, 0x2u, 0x0u,
                                      detail::addOffset(stack_buf.ptr(), 0xc));
    if (!(((res_26 ^ 0x1u) & 0xffu) != 0x0u)) {
        u32 val_27 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x3715ea8u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xffffu);
        u32 val_28 = detail::readField<u32>(detail::globalPtr(val_27), 0x394);
        botw::abi::call<void>(0x0370e720u, val_28, 0x2u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x14), 1.0f);
    }
    u32 val_30 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x2cdeaa0u);
    u32 val_31 = detail::readField<u32>(detail::globalPtr(val_30), 0x394);
    u32 res_32 = botw::abi::call<u32>(0x03712d8cu, val_31, 0x1u, 0x1u,
                                      detail::addOffset(stack_buf.ptr(), 0x1c));
    if (!(((res_32 ^ 0x1u) & 0xffu) != 0x0u)) {
        u32 val_33 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x3715ea8u);
        u32 val_34 = detail::readField<u32>(detail::globalPtr(val_33), 0x394);
        botw::abi::call<void>(0x0370e720u, val_34, 0x1u, 0x1u,
                              detail::addOffset(stack_buf.ptr(), 0x24), 1.0f);
    }
    u32 val_36 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x2cdeaa0u);
    u32 val_37 = detail::readField<u32>(detail::globalPtr(val_36), 0x394);
    u32 res_38 = botw::abi::call<u32>(0x03712d8cu, val_37, 0x0u, 0x1u,
                                      detail::addOffset(stack_buf.ptr(), 0x2c));
    if (!(((res_38 ^ 0x1u) & 0xffu) != 0x0u)) {
        u32 val_39 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x3715ea8u);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0xffffu);
        u32 val_40 = detail::readField<u32>(detail::globalPtr(val_39), 0x394);
        botw::abi::call<void>(0x0370e720u, val_40, 0x0u, 0x1u,
                              detail::addOffset(stack_buf.ptr(), 0x34), 1.0f);
    }
    u32 val_41 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x3715ea8u);
    u32 val_42 = detail::readField<u32>(detail::globalPtr(val_41), 0x394);
    botw::abi::call<void>(0x0370e720u, val_42, 0x0u, 0x0u, detail::addOffset(stack_buf.ptr(), 0x3c),
                          1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x3715ea8u);
    u32 val_43 = detail::readField<u32>(detail::globalPtr(val_41), 0x394);
    botw::abi::call<void>(0x0370e720u, val_43, 0x1u, 0x0u, detail::addOffset(stack_buf.ptr(), 0x44),
                          1.0f);
}
BOTW_EXPORT(0x02cde1bc, &action_PlayerStopInAir_leave__02cde1bc);

void action_PlayerSubjectWait_leave__02cdf1c8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x840);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x840, (val_2 & 0xffff7fffu));
    u32 val_3 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d5a5d8u, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(detail::globalPtr((val_3 + 0x1694u)), 0x0, val_5);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_6), 0x901);
    if (!(static_cast<u32>(flag_7) != 0x0u)) {
        botw::abi::call<void>(0x02d4b3d4u, val_6, 0x1u);
    }
}
BOTW_EXPORT(0x02cdf1c8, &action_PlayerSubjectWait_leave__02cdf1c8);

void action_PlayerSuperJump_leave__02ce0560(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0378de50u, (val_1 + 0x234cu), 0x0u, 0x0u);
    u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101d9f50u);
    }
    if (!(res_2 == 0x0u)) {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc, 0x10485cdcu);
        if (!(res_4 == 0x0u)) {
            if (!(res_2 == 0x0u)) {
                botw::abi::call<void>(0x0378a24cu, res_2, 0x0u);
            }
        }
    }
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_5), 0xe8, 0x30c);
    detail::writeField<f32>(detail::globalPtr(res_6), 0x114, 1.0f);
}
BOTW_EXPORT(0x02ce0560, &action_PlayerSuperJump_leave__02ce0560);

void action_PlayerSwimDash_leave__02ce1efc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_1), 0xfc4, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x0344a890u, res_3, detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_5);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_8);
        if (!(!(static_cast<f64>(fval_6) > static_cast<f64>(0.0f)))) {
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            botw::abi::call<void>(0x0344ae90u, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
        }
    }
}
BOTW_EXPORT(0x02ce1efc, &action_PlayerSwimDash_leave__02ce1efc);

void action_PlayerSwimSpinAttack_leave__02ce5428(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_1), 0xfc4, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    const u32 result = botw::abi::call<u32>(0x02c1960cu);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x3a0);
    u32 res_5 = botw::abi::call<u32>(0x034bcbbcu, val_4, result);
    if (!(res_5 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101dabccu);
        u32 res_6 =
            botw::abi::call<u32>(0x034a9a10u, res_5, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_6 == 0x0u)) {
            botw::abi::call<void>(0x03485f68u, res_6);
        }
    }
}
BOTW_EXPORT(0x02ce5428, &action_PlayerSwimSpinAttack_leave__02ce5428);

void action_PlayerTreeClimb_leave__02cea3cc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x83c);
    botw::abi::call<void>(0x0335d690u, res_2);
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x02cea3cc, &action_PlayerTreeClimb_leave__02cea3cc);

void action_PlayerWaterFall_leave__02cf92bc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0xe8);
        detail::writeField<u32>(detail::globalPtr(res_2), 0xe8, (val_3 & 0xfffdffffu));
    }
}
BOTW_EXPORT(0x02cf92bc, &action_PlayerWaterFall_leave__02cf92bc);

void action_PlayerZoraRide_leave__02cfe314(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(detail::globalPtr(val_1), 0xfc4, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x844);
    detail::writeField<u32>(detail::globalPtr(val_2), 0x844, (val_3 & 0xfffffeffu));
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 res_5 = botw::abi::call<u32>(0x02da588cu, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x0294cbccu, val_4, res_5, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02cfe314, &action_PlayerZoraRide_leave__02cfe314);

void action_PlayerCaught_leave__02d01878(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b74ac8u, val_1);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
    if (!(res_4 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0344a898u, res_4, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x02d01878, &action_PlayerCaught_leave__02d01878);

void action_DemoVisibleOff_leave__03113718(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_2 & 0xffffffdfu));
    u32 gval_3 = detail::readGlobal<u32>(0x1046d3acu);
    u32 res_4 = botw::abi::call<u32>(0x031cb284u, gval_3);
    if (!(res_4 != 0x0u)) {
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x398);
        if (!(val_5 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
            botw::abi::call<void>(0x03828af8u, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x90);
            detail::writeField<u32>(detail::globalPtr(val_5), 0x90, (val_7 | 0x4u));
        }
    }
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x3a0);
    u32 mval_13 = 0u;
    if (val_9 == 0x0u) {
        mval_13 = val_8;
    } else {
        botw::abi::call<void>(0x034bfb30u, val_9);
        botw::abi::call<void>(0x034bfb5cu, val_9, 0x1u);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        mval_13 = val_12;
    }
    u32 val_14 = detail::readField<u32>(detail::globalPtr(mval_13), 0x394);
    u32 mval_17 = 0u;
    if (val_14 == 0x0u) {
        mval_17 = mval_13;
    } else {
        botw::abi::call<void>(0x0370ebdcu, val_14);
        u32 val_16 = detail::readField<u32>(self, 0x0);
        mval_17 = val_16;
    }
    botw::abi::call<void>(0x0379c1b4u, mval_17, 0x2bu, 0x0u);
}
BOTW_EXPORT(0x03113718, &action_DemoVisibleOff_leave__03113718);

void action_ArmorBindNodeAction_leave__032602d4(ksys::act::ai::ActionBase* self) {
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x104);
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0379884cu, val_2);
    }
}
BOTW_EXPORT(0x032602d4, &action_ArmorBindNodeAction_leave__032602d4);

void action_EventPlayUiScreenAction_leave__032b707c(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x1c);
    u32 res_2 = botw::abi::call<u32>(0x032b6d30u, self, val_1);
    u32 val_3 = detail::readField<u32>(self, 0x20);
    if (res_2 == val_3) {
        if (!(val_3 == 0x0u)) {
            detail::vcallAt<void>(detail::globalPtr(val_3), 0xc, 0x264);
        }
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x032b707c, &action_EventPlayUiScreenAction_leave__032b707c);

void action_DefEscapeFreeMoveAction_leave__032becf8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x74);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x032becf8, &action_DefEscapeFreeMoveAction_leave__032becf8);

void action_HorseReinsBindAction_leave__032cc980(ksys::act::ai::ActionBase* self) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486894u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486890u), 0x0, 0x102a87c4u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6894, 0x1u);
    }
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10486890u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    if (!(mval_5 == 0x0u)) {
        botw::abi::call<void>(0x0378dce8u, (mval_5 + 0x548u), 0x0u, 0x0u);
        u32 res_7 = botw::abi::call<u32>(0x033047ccu, mval_5);
        u32 gval_8 = detail::readGlobal<u32>(0x1048688cu);
        if (!(gval_8 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104868f0u), 0x0, 0x102a87c4u);
            detail::writeField<u32>(detail::globalPtr(0x1048688cu), 0x0, 0x1u);
        }
        u32 mval_11 = 0u;
        if (res_7 == 0x0u) {
            mval_11 = 0x0u;
        } else {
            u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(res_7), 0xe8, 0xc, 0x104868f0u);
            u32 mval_10 = 0u;
            if (res_9 != 0x0u) {
                mval_10 = res_7;
            } else {
                mval_10 = 0x0u;
            }
            mval_11 = mval_10;
        }
        if (mval_11 == 0x0u) {
            botw::abi::call<void>(0x033047c0u, mval_5, 0x0u);
        } else {
            u32 res_13 = botw::abi::call<u32>(0x032e45ccu, mval_11, mval_5);
            if (!(res_13 != 0x0u)) {
                botw::abi::call<void>(0x033047c0u, mval_5, 0x0u);
            }
        }
    }
    botw::abi::call<void>(0x032ce008u, self);
}
BOTW_EXPORT(0x032cc980, &action_HorseReinsBindAction_leave__032cc980);

void action_HorseSaddleBindAction_leave__032ced78(ksys::act::ai::ActionBase* self) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486894u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486890u), 0x0, 0x102a8c3cu);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6894, 0x1u);
    }
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10486890u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    if (!(mval_5 == 0x0u)) {
        botw::abi::call<void>(0x0378dce8u, (mval_5 + 0x548u), 0x0u, 0x0u);
        u32 res_7 = botw::abi::call<u32>(0x033047ccu, mval_5);
        u32 gval_8 = detail::readGlobal<u32>(0x1048688cu);
        if (!(gval_8 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104868f0u), 0x0, 0x102a8c3cu);
            detail::writeField<u32>(detail::globalPtr(0x1048688cu), 0x0, 0x1u);
        }
        u32 mval_11 = 0u;
        if (res_7 == 0x0u) {
            mval_11 = 0x0u;
        } else {
            u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(res_7), 0xe8, 0xc, 0x104868f0u);
            u32 mval_10 = 0u;
            if (res_9 != 0x0u) {
                mval_10 = res_7;
            } else {
                mval_10 = 0x0u;
            }
            mval_11 = mval_10;
        }
        if (mval_11 == 0x0u) {
            botw::abi::call<void>(0x033047c0u, mval_5, 0x0u);
        } else {
            u32 res_13 = botw::abi::call<u32>(0x032e50e0u, mval_11, mval_5);
            if (!(res_13 != 0x0u)) {
                botw::abi::call<void>(0x033047c0u, mval_5, 0x0u);
            }
        }
    }
    botw::abi::call<void>(0x032d0210u, self);
}
BOTW_EXPORT(0x032ced78, &action_HorseSaddleBindAction_leave__032ced78);

void action_HorseSwimAction_leave__032d11e0(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x032d2480u, self);
    u8 flag_2 = detail::readField<u8>(self, 0x30);
    if (!(static_cast<u32>(flag_2) == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0x16c);
        if (!(res_4 == 0x0u)) {
            botw::abi::call<void>(0x034666c4u, res_4);
        }
        detail::writeField<u8>(self, 0x30, static_cast<u8>(0x0u));
    }
    u32 val_6 = detail::readField<u32>(self, 0x2c);
    if (!(val_6 == 0x0u)) {
        u32 gval_7 = detail::readGlobal<u32>(0x1046fe50u);
        botw::abi::call<void>(0x03479bc8u, gval_7, val_6);
        detail::writeField<u32>(self, 0x2c, 0x0u);
    }
}
BOTW_EXPORT(0x032d11e0, &action_HorseSwimAction_leave__032d11e0);

} // namespace uking::action
