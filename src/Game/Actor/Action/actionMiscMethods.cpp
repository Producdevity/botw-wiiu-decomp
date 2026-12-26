// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_FollowIgniteToBonePos_loadParams__0207b2dc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x020ec0a8u, self);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000dd3cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x4c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000dd4cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x50),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000dd5cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x54),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000dd6cu);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x58),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000dd80u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x5c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::vcallWithThis<void>(self, 0x78, 0x5c, detail::addOffset(self, 0x70));
}
BOTW_EXPORT(0x0207b2dc, &action_FollowIgniteToBonePos_loadParams__0207b2dc);

void action_AssassinBossIronBallAtkWithRot_loadParams__020ef594(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x020f0540u, self);
    detail::vcallWithThis<void>(self, 0x50, 0x5c, detail::addOffset(self, 0x48));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1001df24u);
    botw::abi::call<void>(0x030e9c7cu, self, detail::addOffset(self, 0x44),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1001df10u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x020ef594, &action_AssassinBossIronBallAtkWithRot_loadParams__020ef594);

void action_BombExplode_loadParams__0211d4f8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
    if (!(val_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10026d14u);
        botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x1c),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10026d08u);
        botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10026d20u);
        botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x24),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10026d2cu);
        botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x28),
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x0211d4f8, &action_BombExplode_loadParams__0211d4f8);

void action_FireWood_loadParams__021d0cc8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021d06ecu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10046388u);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x390);
    botw::abi::call<void>(0x0315be34u, val_3, detail::addOffset(self, 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x021d0cc8, &action_FireWood_loadParams__021d0cc8);

void action_FollowAttack_loadParams__021dbba0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x020ec0a8u, self);
    detail::vcallWithThis<void>(self, 0x54, 0x5c, detail::addOffset(self, 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10048de8u);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x98),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10048df8u);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x9c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x021dbba0, &action_FollowAttack_loadParams__021dbba0);

void action_FollowIgniteToSelfPos_loadParams__021dc9c4(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x020ec0a8u, self);
    detail::vcallWithThis<void>(self, 0x54, 0x5c, detail::addOffset(self, 0x4c));
}
BOTW_EXPORT(0x021dc9c4, &action_FollowIgniteToSelfPos_loadParams__021dc9c4);

void action_ForkBombIgniteCarriedByPlayer_loadParams__021f7db4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004f67cu);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004f684u);
    botw::abi::call<void>(0x030ea23cu, self, detail::addOffset(self, 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x021f7db4, &action_ForkBombIgniteCarriedByPlayer_loadParams__021f7db4);

void action_ForkForceIgniteCarriedActor_loadParams__02206280(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0221da1cu, self);
    detail::vcallWithThis<void>(self, 0x24, 0x5c, detail::addOffset(self, 0x1c));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10052ae0u);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x18),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02206280, &action_ForkForceIgniteCarriedActor_loadParams__02206280);

void action_ForkIgniteCarriedActor_loadParams__0220ea4c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0221da1cu, self);
    detail::vcallWithThis<void>(self, 0x20, 0x5c, detail::addOffset(self, 0x18));
}
BOTW_EXPORT(0x0220ea4c, &action_ForkIgniteCarriedActor_loadParams__0220ea4c);

void action_ForkOctarockEnterReloadWig_loadParams__022191f4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0221da1cu, self);
    detail::vcallWithThis<void>(self, 0x28, 0x5c, detail::addOffset(self, 0x20));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100577a8u);
    botw::abi::call<void>(0x030b0cb8u, detail::addOffset(self, 0x38),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100577acu);
    botw::abi::call<void>(0x030ea284u, self, detail::addOffset(self, 0x18),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x022191f4, &action_ForkOctarockEnterReloadWig_loadParams__022191f4);

void action_ForkVacuumShootToTarget_loadParams__02227cec(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02b7e394u, detail::addOffset(self, 0x10), self);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1005b48cu);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x64),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02227cec, &action_ForkVacuumShootToTarget_loadParams__02227cec);

void action_GiantOneHandAttackWithLegTurn_loadParams__0225e83c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x023420a4u, self);
    botw::abi::call<void>(0x02b2d1d0u, detail::addOffset(self, 0x1b0), self);
}
BOTW_EXPORT(0x0225e83c, &action_GiantOneHandAttackWithLegTurn_loadParams__0225e83c);

void action_GiantOneHandPunchWithLegTurn_loadParams__0225ec24(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x023420a4u, self);
    botw::abi::call<void>(0x02b2ce14u, detail::addOffset(self, 0x1b0), self);
}
BOTW_EXPORT(0x0225ec24, &action_GiantOneHandPunchWithLegTurn_loadParams__0225ec24);

void action_HoldArrowTurn_loadParams__0227c818(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x0243800cu, self);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1006b374u);
        botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x60),
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x0227c818, &action_HoldArrowTurn_loadParams__0227c818);

void action_IgniteGrabAndShoot_loadParams__022a3a24(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallWithThis<void>(self, 0x1c, 0x5c, detail::addOffset(self, 0x14));
    detail::vcallWithThis<void>(self, 0x38, 0x5c, detail::addOffset(self, 0x30));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10070f48u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x10),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x022a3a24, &action_IgniteGrabAndShoot_loadParams__022a3a24);

void action_ItemAmiiboCreateFromDropTable_loadParams__022b4580(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100731b4u);
    botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x10),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100731c4u);
    botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100731d4u);
    botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x18),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100731e8u);
    botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100731fcu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073184u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073194u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x28),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100731a4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100730dcu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100730ecu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100730fcu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x38),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073208u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073218u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x40),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073228u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x44),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1007310cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x48),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1007311cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x4c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1007312cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x50),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1007313cu);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x54),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073148u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x5c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073154u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x64),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073160u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x6c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1007316cu);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x74),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073178u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x7c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073238u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x84),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073248u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x8c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10073258u);
    botw::abi::call<void>(0x030e9c7cu, self, detail::addOffset(self, 0x94),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x022b3718u, self, detail::addOffset(self, 0x114),
                          detail::addOffset(self, 0x54));
    botw::abi::call<void>(0x022b3718u, self, detail::addOffset(self, 0x1ac),
                          detail::addOffset(self, 0x5c));
    botw::abi::call<void>(0x022b3718u, self, detail::addOffset(self, 0x244),
                          detail::addOffset(self, 0x64));
    botw::abi::call<void>(0x022b3cdcu, self, detail::addOffset(self, 0x2dc),
                          detail::addOffset(self, 0x6c));
    botw::abi::call<void>(0x022b3cdcu, self, detail::addOffset(self, 0x3b4),
                          detail::addOffset(self, 0x74));
    botw::abi::call<void>(0x022b3cdcu, self, detail::addOffset(self, 0x48c),
                          detail::addOffset(self, 0x7c));
    botw::abi::call<void>(0x022b3cdcu, self, detail::addOffset(self, 0x564),
                          detail::addOffset(self, 0x84));
    botw::abi::call<void>(0x022b3cdcu, self, detail::addOffset(self, 0x63c),
                          detail::addOffset(self, 0x8c));
}
BOTW_EXPORT(0x022b4580, &action_ItemAmiiboCreateFromDropTable_loadParams__022b4580);

void action_LynelMove_loadParams__022ed758(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x020c5b08u, self);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1007b05cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x40),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x02b3b9f4u, detail::addOffset(self, 0x44), self);
}
BOTW_EXPORT(0x022ed758, &action_LynelMove_loadParams__022ed758);

void action_OctarockReloadWig_loadParams__0233fd10(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x022a2018u, self);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10089338u);
    botw::abi::call<void>(0x030b0cb8u, detail::addOffset(self, 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1008933cu);
    botw::abi::call<void>(0x030ea284u, self, detail::addOffset(self, 0x44),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x0233fd10, &action_OctarockReloadWig_loadParams__0233fd10);

void action_PredictVacuumShoot_loadParams__02362030(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1008f6e4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x10),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1008f6f4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1008f6c4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x18),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1008f6ccu);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1008f6d4u);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x02b7e394u, detail::addOffset(self, 0x4c), self);
    botw::abi::call<void>(0x02b7e668u, detail::addOffset(self, 0x4c), self);
}
BOTW_EXPORT(0x02362030, &action_PredictVacuumShoot_loadParams__02362030);

void action_StopASPlay_loadParams__023fe630(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100a9decu);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100a9df4u);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x18),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x023fea2cu, self);
}
BOTW_EXPORT(0x023fe630, &action_StopASPlay_loadParams__023fe630);

void action_Tumble_loadParams__02430674(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
    if (!(val_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100b3c70u);
        botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100b3c54u);
        botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0xbc),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100b3c60u);
        botw::abi::call<void>(0x030e9db4u, self, detail::addOffset(self, 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100b3c3cu);
        botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0xc4),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100b3c48u);
        botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x02430674, &action_Tumble_loadParams__02430674);

void action_VacuumedItemShootToTarget_loadParams__02444f54(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02344994u, self);
    botw::abi::call<void>(0x02b7e394u, detail::addOffset(self, 0x24), self);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100b6984u);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x78),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02444f54, &action_VacuumedItemShootToTarget_loadParams__02444f54);

void action_AssassinBossIronBallAttack_loadParams__024f1e94(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100ce79cu);
    botw::abi::call<void>(0x030e9b44u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100ce7a8u);
    botw::abi::call<void>(0x030e9aa8u, self, detail::addOffset(self, 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x024f1e94, &action_AssassinBossIronBallAttack_loadParams__024f1e94);

void action_StalEnemyBlownOff_loadParams__028eb7f0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1015c994u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
}
BOTW_EXPORT(0x028eb7f0, &action_StalEnemyBlownOff_loadParams__028eb7f0);

void action_CameraAction_loadParams__02b90084(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b27e0u);
    botw::abi::call<void>(0x030e9d18u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::vcallAt<void>(self, 0xc, 0x124);
}
BOTW_EXPORT(0x02b90084, &action_CameraAction_loadParams__02b90084);

void action_PlayerLargeDamage_loadParams__02cab2f4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xa0u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3534u);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x101d3534u);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x101d3548u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3548u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x18),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d364cu);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x101d364cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x101d3660u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3660u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3674u);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x101d3674u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x101d3684u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3684u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x28),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x101d3584u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3584u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x101d3594u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3594u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x101d3694u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3694u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x101d36a4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d36a4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x38),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x101d35a4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d35a4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d35b4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x101d35b4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x40),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x101d36b4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d36b4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x44),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x101d36c8u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d36c8u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x48),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x101d34f4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d34f4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x4c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x101d3504u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3504u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x50),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101d35c4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d35c4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x54),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d36dcu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x58),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d35d4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x5c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d35e4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x60),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d36ecu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x64),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d36fcu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x68),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3710u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x6c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3720u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x70),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3514u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x74),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d35f4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x78),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3730u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x7c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3524u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x80),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d360cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x84),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d355cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x88),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3624u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x8c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3740u);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x90),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3754u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x94),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x48);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_34);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x44);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_36);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x18),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0x40);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_38);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_40);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0x38);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_42);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_44 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_44);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x28),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_46);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_48 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_48);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_50 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_50);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_52);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x38),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_54 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_54);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_56 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_56);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x40),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    u32 val_58 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_58);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x44),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_60 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_60);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x48),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_62 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_62);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x4c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_64 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_64);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x50),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    u32 val_66 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_66);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x54),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d36dcu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x58),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d35d4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x5c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d35e4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x60),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d36ecu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x64),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d36fcu);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x68),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3710u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x6c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3720u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x70),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3514u);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x74),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d35f4u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x78),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3730u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x7c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3524u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x80),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d360cu);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x84),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d355cu);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x88),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3624u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x8c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3740u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x90),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3754u);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x94),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3638u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x98),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3770u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0x9c),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3784u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0xa0),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d3570u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0xa4),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d37a0u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0xa8),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x101d37b8u);
    botw::abi::call<void>(0x030e9be0u, self, detail::addOffset(self, 0xac),
                          detail::addOffset(stack_buf.ptr(), 0x4c));
}
BOTW_EXPORT(0x02cab2f4, &action_PlayerLargeDamage_loadParams__02cab2f4);

void action_AreaActorObserve_loadParams__032801a8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029ee44u);
    botw::abi::call<void>(0x030e9ff4u, self, detail::addOffset(self, 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029ee4cu);
    botw::abi::call<void>(0x030ea0ccu, self, detail::addOffset(self, 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029ee5cu);
    botw::abi::call<void>(0x030ea0ccu, self, detail::addOffset(self, 0x28),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::vcallAt<void>(self, 0xc, 0x104);
}
BOTW_EXPORT(0x032801a8, &action_AreaActorObserve_loadParams__032801a8);

bool action_BattleCloseExplosivesAvoidRun_checkDerivedRuntimeTypeInfo_0210952c(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x104878bcu);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x78bc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104878c0u), 0x0, 0x10022828u);
    }
    if (detail::guestAddrOf(type) != 0x104878c0u) {
        u32 gval_2 = detail::readGlobal<u32>(0x104878b0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x78b0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104878acu), 0x0, 0x10022818u);
        }
        u32 mval_12 = 0u;
        if (detail::guestAddrOf(type) != 0x104878acu) {
            u32 gval_3 = detail::readGlobal<u32>(0x104878a8u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x78a8, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x104878a4u), 0x0, 0x10022808u);
            }
            u32 mval_11 = 0u;
            if (detail::guestAddrOf(type) != 0x104878a4u) {
                u32 gval_4 = detail::readGlobal<u32>(0x104877a8u);
                if (!(gval_4 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x77a8, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x104877a4u), 0x0, 0x100227f8u);
                }
                u32 mval_10 = 0u;
                if (detail::guestAddrOf(type) != 0x104877a4u) {
                    u32 gval_5 = detail::readGlobal<u32>(0x104877a0u);
                    if (!(gval_5 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x77a0, 0x1u);
                        detail::writeField<u32>(detail::globalPtr(0x1048779cu), 0x0, 0x100227e8u);
                    }
                    u32 mval_9 = 0u;
                    if (detail::guestAddrOf(type) != 0x1048779cu) {
                        u32 gval_6 = detail::readGlobal<u32>(0x10485ed4u);
                        if (!(gval_6 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(0x10485ed4u), 0x0, 0x1u);
                            detail::writeField<u32>(detail::globalPtr(0x10486d3cu), 0x0,
                                                    0x100227d8u);
                        }
                        u32 mval_8 = 0u;
                        if (detail::guestAddrOf(type) != 0x10486d3cu) {
                            u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                            if (!(gval_7 != 0x0u)) {
                                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0,
                                                        0x100227c8u);
                            }
                            mval_8 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                                            ? 32u
                                            : static_cast<u32>(__builtin_clz(
                                                  (detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                                       5u) &
                                      0xffu);
                        } else {
                            mval_8 = 0x1u;
                        }
                        mval_9 = mval_8;
                    } else {
                        mval_9 = 0x1u;
                    }
                    mval_10 = (mval_9 & 0xffu);
                } else {
                    mval_10 = 0x1u;
                }
                mval_11 = mval_10;
            } else {
                mval_11 = 0x1u;
            }
            mval_12 = (mval_11 & 0xffu);
        } else {
            mval_12 = 0x1u;
        }
        return (((mval_12 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x0210952c, &action_BattleCloseExplosivesAvoidRun_checkDerivedRuntimeTypeInfo_0210952c);

bool action_AssassinBossIronBallAttack_checkDerivedRuntimeTypeInfo_024f2394(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x1048b448u);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x4bb8, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x1048b44cu), 0x0, 0x100ce6a4u);
    }
    if (detail::guestAddrOf(type) != 0x1048b44cu) {
        u32 gval_2 = detail::readGlobal<u32>(0x10485ed8u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ed8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486e88u), 0x0, 0x100ce694u);
        }
        u32 mval_4 = 0u;
        if (detail::guestAddrOf(type) != 0x10486e88u) {
            u32 gval_3 = detail::readGlobal<u32>(0x10485ed0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0, 0x100ce684u);
            }
            mval_4 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                            ? 32u
                            : static_cast<u32>(
                                  __builtin_clz((detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                       5u) &
                      0xffu);
        } else {
            mval_4 = 0x1u;
        }
        return (((mval_4 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x024f2394, &action_AssassinBossIronBallAttack_checkDerivedRuntimeTypeInfo_024f2394);

bool action_JumpAttack_checkDerivedRuntimeTypeInfo_026dd5f0(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x1048c748u);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x38b8, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x1048c74cu), 0x0, 0x101157e4u);
    }
    if (detail::guestAddrOf(type) != 0x1048c74cu) {
        u32 gval_2 = detail::readGlobal<u32>(0x10485ed8u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ed8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486e88u), 0x0, 0x101157d4u);
        }
        u32 mval_4 = 0u;
        if (detail::guestAddrOf(type) != 0x10486e88u) {
            u32 gval_3 = detail::readGlobal<u32>(0x10485ed0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0, 0x101157c4u);
            }
            mval_4 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                            ? 32u
                            : static_cast<u32>(
                                  __builtin_clz((detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                       5u) &
                      0xffu);
        } else {
            mval_4 = 0x1u;
        }
        return (((mval_4 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x026dd5f0, &action_JumpAttack_checkDerivedRuntimeTypeInfo_026dd5f0);

bool action_StalEnemyBlownOff_checkDerivedRuntimeTypeInfo_028eb900(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x1048dc08u);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x23f8, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x1048dc0cu), 0x0, 0x1015c95cu);
    }
    if (detail::guestAddrOf(type) != 0x1048dc0cu) {
        u32 gval_2 = detail::readGlobal<u32>(0x10485ed8u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ed8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486e88u), 0x0, 0x1015c94cu);
        }
        u32 mval_4 = 0u;
        if (detail::guestAddrOf(type) != 0x10486e88u) {
            u32 gval_3 = detail::readGlobal<u32>(0x10485ed0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0, 0x1015c93cu);
            }
            mval_4 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                            ? 32u
                            : static_cast<u32>(
                                  __builtin_clz((detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                       5u) &
                      0xffu);
        } else {
            mval_4 = 0x1u;
        }
        return (((mval_4 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x028eb900, &action_StalEnemyBlownOff_checkDerivedRuntimeTypeInfo_028eb900);

bool action_StalPartCatch_checkDerivedRuntimeTypeInfo_028fc6d0(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x1048dc7cu);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x2384, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x1048dc80u), 0x0, 0x1015ea30u);
    }
    if (detail::guestAddrOf(type) != 0x1048dc80u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10485ed8u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ed8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486e88u), 0x0, 0x1015ea20u);
        }
        u32 mval_4 = 0u;
        if (detail::guestAddrOf(type) != 0x10486e88u) {
            u32 gval_3 = detail::readGlobal<u32>(0x10485ed0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0, 0x1015ea10u);
            }
            mval_4 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                            ? 32u
                            : static_cast<u32>(
                                  __builtin_clz((detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                       5u) &
                      0xffu);
        } else {
            mval_4 = 0x1u;
        }
        return (((mval_4 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x028fc6d0, &action_StalPartCatch_checkDerivedRuntimeTypeInfo_028fc6d0);

bool action_PlayerCaught_checkDerivedRuntimeTypeInfo_02d01b7c(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x104901f0u);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10490000u), 0x1f0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10491198u), 0x0, 0x101de994u);
    }
    if (detail::guestAddrOf(type) != 0x10491198u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10485ed8u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ed8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486e88u), 0x0, 0x101de984u);
        }
        u32 mval_4 = 0u;
        if (detail::guestAddrOf(type) != 0x10486e88u) {
            u32 gval_3 = detail::readGlobal<u32>(0x10485ed0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0, 0x101de974u);
            }
            mval_4 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                            ? 32u
                            : static_cast<u32>(
                                  __builtin_clz((detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                       5u) &
                      0xffu);
        } else {
            mval_4 = 0x1u;
        }
        return (((mval_4 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x02d01b7c, &action_PlayerCaught_checkDerivedRuntimeTypeInfo_02d01b7c);

bool action_PlayerCutJump_checkDerivedRuntimeTypeInfo_02d03598(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x104901f8u);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10490000u), 0x1f8, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104911a0u), 0x0, 0x101ded20u);
    }
    if (detail::guestAddrOf(type) != 0x104911a0u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10485ed8u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ed8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486e88u), 0x0, 0x101ded10u);
        }
        u32 mval_4 = 0u;
        if (detail::guestAddrOf(type) != 0x10486e88u) {
            u32 gval_3 = detail::readGlobal<u32>(0x10485ed0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0, 0x101ded00u);
            }
            mval_4 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                            ? 32u
                            : static_cast<u32>(
                                  __builtin_clz((detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                       5u) &
                      0xffu);
        } else {
            mval_4 = 0x1u;
        }
        return (((mval_4 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x02d03598, &action_PlayerCutJump_checkDerivedRuntimeTypeInfo_02d03598);

bool action_SetQuestStepAction_checkDerivedRuntimeTypeInfo_032bba18(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x10490110u);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10490000u), 0x110, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10492cb8u), 0x0, 0x102a691cu);
    }
    if (detail::guestAddrOf(type) != 0x10492cb8u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10485ed4u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ed4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486d3cu), 0x0, 0x102a690cu);
        }
        u32 mval_4 = 0u;
        if (detail::guestAddrOf(type) != 0x10486d3cu) {
            u32 gval_3 = detail::readGlobal<u32>(0x10485ed0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0, 0x102a68fcu);
            }
            mval_4 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                            ? 32u
                            : static_cast<u32>(
                                  __builtin_clz((detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                       5u) &
                      0xffu);
        } else {
            mval_4 = 0x1u;
        }
        return (((mval_4 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x032bba18, &action_SetQuestStepAction_checkDerivedRuntimeTypeInfo_032bba18);

bool action_NPCLerpAction_checkDerivedRuntimeTypeInfo_03325b8c(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x10489d50u);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x62b0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10489d54u), 0x0, 0x102b0b48u);
    }
    if (detail::guestAddrOf(type) != 0x10489d54u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10485ed4u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ed4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486d3cu), 0x0, 0x102b0b38u);
        }
        u32 mval_4 = 0u;
        if (detail::guestAddrOf(type) != 0x10486d3cu) {
            u32 gval_3 = detail::readGlobal<u32>(0x10485ed0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0, 0x102b0b28u);
            }
            mval_4 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                            ? 32u
                            : static_cast<u32>(
                                  __builtin_clz((detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                       5u) &
                      0xffu);
        } else {
            mval_4 = 0x1u;
        }
        return (((mval_4 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x03325b8c, &action_NPCLerpAction_checkDerivedRuntimeTypeInfo_03325b8c);

bool action_NPCTalkASyncAction_checkDerivedRuntimeTypeInfo_03326d4c(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x1048fe20u);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x1e0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10492e34u), 0x0, 0x102b0ce8u);
    }
    if (detail::guestAddrOf(type) != 0x10492e34u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10485ed4u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ed4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486d3cu), 0x0, 0x102b0cd8u);
        }
        u32 mval_4 = 0u;
        if (detail::guestAddrOf(type) != 0x10486d3cu) {
            u32 gval_3 = detail::readGlobal<u32>(0x10485ed0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0, 0x102b0cc8u);
            }
            mval_4 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                            ? 32u
                            : static_cast<u32>(
                                  __builtin_clz((detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                       5u) &
                      0xffu);
        } else {
            mval_4 = 0x1u;
        }
        return (((mval_4 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x03326d4c, &action_NPCTalkASyncAction_checkDerivedRuntimeTypeInfo_03326d4c);

bool action_NPCTurnAction_checkDerivedRuntimeTypeInfo_03328d08(
    const ksys::act::ai::ActionBase* self, const sead::RuntimeTypeInfo::Interface* type) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x1048fe2cu);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x1d4, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10492e40u), 0x0, 0x102b11e0u);
    }
    if (detail::guestAddrOf(type) != 0x10492e40u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10485ed4u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ed4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486d3cu), 0x0, 0x102b11d0u);
        }
        u32 mval_4 = 0u;
        if (detail::guestAddrOf(type) != 0x10486d3cu) {
            u32 gval_3 = detail::readGlobal<u32>(0x10485ed0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485ed0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486d38u), 0x0, 0x102b11c0u);
            }
            mval_4 = (((((detail::guestAddrOf(type) ^ 0x10486d38u)) == 0u
                            ? 32u
                            : static_cast<u32>(
                                  __builtin_clz((detail::guestAddrOf(type) ^ 0x10486d38u)))) >>
                       5u) &
                      0xffu);
        } else {
            mval_4 = 0x1u;
        }
        return (((mval_4 & 0xffu)) & 0xffu) != 0u;
    } else {
        return true;
    }
}
BOTW_EXPORT(0x03328d08, &action_NPCTurnAction_checkDerivedRuntimeTypeInfo_03328d08);

bool action_BeamMove_isFinished_02110944(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c19940u, val_1);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x30);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x64);
        if (val_4 == 0x0u) {
            u8 flag_5 = detail::readField<u8>(self, 0xb);
            if ((static_cast<u32>(flag_5) & 0x1u) == 0x0u) {
                return false;
            } else {
                u8 flag_6 = detail::readField<u8>(self, 0x3f);
                if (!(static_cast<u32>(flag_6) != 0x0u)) {
                    u32 val_7 = detail::readField<u32>(self, 0x38);
                    if (!(val_7 == 0x0u)) {
                        u32 val_8 = detail::readField<u32>(self, 0x30);
                        botw::abi::call<void>(0x03488a30u, val_8,
                                              detail::addOffset(stack_buf.ptr(), 0x1c));
                        u32 val_10 = detail::readField<u32>(self, 0x38);
                        botw::abi::call<void>(0x03486cd4u, val_10,
                                              detail::addOffset(stack_buf.ptr(), 0x1c), 0x1u);
                        u32 val_11 = detail::readField<u32>(self, 0x38);
                        botw::abi::call<void>(0x03489708u, val_11, 0x10549dd0u, 1.1920929e-07f);
                    }
                    detail::writeField<u8>(self, 0x3f, static_cast<u8>(0x1u));
                }
                return true;
            }
        } else {
            u32 val_12 = detail::readField<u32>(detail::globalPtr(val_3), 0x64);
            u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x8);
            if (val_13 == 0x0u) {
                u8 flag_14 = detail::readField<u8>(self, 0xb);
                if ((static_cast<u32>(flag_14) & 0x1u) == 0x0u) {
                    return false;
                } else {
                    u8 flag_15 = detail::readField<u8>(self, 0x3f);
                    if (!(static_cast<u32>(flag_15) != 0x0u)) {
                        u32 val_16 = detail::readField<u32>(self, 0x38);
                        if (!(val_16 == 0x0u)) {
                            u32 val_17 = detail::readField<u32>(self, 0x30);
                            botw::abi::call<void>(0x03488a30u, val_17,
                                                  detail::addOffset(stack_buf.ptr(), 0x1c));
                            u32 val_19 = detail::readField<u32>(self, 0x38);
                            botw::abi::call<void>(0x03486cd4u, val_19,
                                                  detail::addOffset(stack_buf.ptr(), 0x1c), 0x1u);
                            u32 val_20 = detail::readField<u32>(self, 0x38);
                            botw::abi::call<void>(0x03489708u, val_20, 0x10549dd0u, 1.1920929e-07f);
                        }
                        detail::writeField<u8>(self, 0x3f, static_cast<u8>(0x1u));
                    }
                    return true;
                }
            } else {
                u32 val_21 = detail::readField<u32>(detail::globalPtr(val_12), 0x8);
                botw::abi::call<void>(0x034cefacu, detail::addOffset(stack_buf.ptr(), 0x8),
                                      (val_12 + 0x34u), val_21);
                u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                if (((((val_24 ^ val_23)) == 0u
                          ? 32u
                          : static_cast<u32>(__builtin_clz((val_24 ^ val_23)))) >>
                     5u) == 0x0u) {
                    u8 flag_25 = detail::readField<u8>(self, 0x3f);
                    if (!(static_cast<u32>(flag_25) != 0x0u)) {
                        u32 val_26 = detail::readField<u32>(self, 0x38);
                        if (!(val_26 == 0x0u)) {
                            u32 val_27 = detail::readField<u32>(self, 0x30);
                            botw::abi::call<void>(0x03488a30u, val_27,
                                                  detail::addOffset(stack_buf.ptr(), 0x1c));
                            u32 val_29 = detail::readField<u32>(self, 0x38);
                            botw::abi::call<void>(0x03486cd4u, val_29,
                                                  detail::addOffset(stack_buf.ptr(), 0x1c), 0x1u);
                            u32 val_30 = detail::readField<u32>(self, 0x38);
                            botw::abi::call<void>(0x03489708u, val_30, 0x10549dd0u, 1.1920929e-07f);
                        }
                        detail::writeField<u8>(self, 0x3f, static_cast<u8>(0x1u));
                    }
                    return true;
                } else {
                    u8 flag_31 = detail::readField<u8>(self, 0xb);
                    if ((static_cast<u32>(flag_31) & 0x1u) == 0x0u) {
                        return false;
                    } else {
                        u8 flag_32 = detail::readField<u8>(self, 0x3f);
                        if (!(static_cast<u32>(flag_32) != 0x0u)) {
                            u32 val_33 = detail::readField<u32>(self, 0x38);
                            if (!(val_33 == 0x0u)) {
                                u32 val_34 = detail::readField<u32>(self, 0x30);
                                botw::abi::call<void>(0x03488a30u, val_34,
                                                      detail::addOffset(stack_buf.ptr(), 0x1c));
                                u32 val_36 = detail::readField<u32>(self, 0x38);
                                botw::abi::call<void>(0x03486cd4u, val_36,
                                                      detail::addOffset(stack_buf.ptr(), 0x1c),
                                                      0x1u);
                                u32 val_37 = detail::readField<u32>(self, 0x38);
                                botw::abi::call<void>(0x03489708u, val_37, 0x10549dd0u,
                                                      1.1920929e-07f);
                            }
                            detail::writeField<u8>(self, 0x3f, static_cast<u8>(0x1u));
                        }
                        return true;
                    }
                }
            }
        }
    } else {
        u32 val_38 = detail::readField<u32>(self, 0x0);
        u32 res_39 = botw::abi::call<u32>(0x02c19904u, val_38, 0x0u);
        u32 val_40 = detail::readField<u32>(detail::globalPtr(res_39), 0x18);
        if (((val_40 >> 1u) & 0x1u) != 0x0u) {
            u8 flag_41 = detail::readField<u8>(self, 0xb);
            return (((static_cast<u32>(flag_41) & 0x1u)) & 0xffu) != 0u;
        } else {
            if (((val_40 >> 3u) & 0x1u) != 0x0u) {
                u8 flag_42 = detail::readField<u8>(self, 0xb);
                return (((static_cast<u32>(flag_42) & 0x1u)) & 0xffu) != 0u;
            } else {
                if ((val_40 & 0x1u) == 0x0u) {
                    u32 val_43 = detail::readField<u32>(self, 0x30);
                    u32 val_44 = detail::readField<u32>(detail::globalPtr(val_43), 0x64);
                    if (val_44 == 0x0u) {
                        u8 flag_45 = detail::readField<u8>(self, 0xb);
                        if ((static_cast<u32>(flag_45) & 0x1u) == 0x0u) {
                            return false;
                        } else {
                            u8 flag_46 = detail::readField<u8>(self, 0x3f);
                            if (!(static_cast<u32>(flag_46) != 0x0u)) {
                                u32 val_47 = detail::readField<u32>(self, 0x38);
                                if (!(val_47 == 0x0u)) {
                                    u32 val_48 = detail::readField<u32>(self, 0x30);
                                    botw::abi::call<void>(0x03488a30u, val_48,
                                                          detail::addOffset(stack_buf.ptr(), 0x1c));
                                    u32 val_50 = detail::readField<u32>(self, 0x38);
                                    botw::abi::call<void>(0x03486cd4u, val_50,
                                                          detail::addOffset(stack_buf.ptr(), 0x1c),
                                                          0x1u);
                                    u32 val_51 = detail::readField<u32>(self, 0x38);
                                    botw::abi::call<void>(0x03489708u, val_51, 0x10549dd0u,
                                                          1.1920929e-07f);
                                }
                                detail::writeField<u8>(self, 0x3f, static_cast<u8>(0x1u));
                            }
                            return true;
                        }
                    } else {
                        u32 val_52 = detail::readField<u32>(detail::globalPtr(val_43), 0x64);
                        u32 val_53 = detail::readField<u32>(detail::globalPtr(val_52), 0x8);
                        if (val_53 == 0x0u) {
                            u8 flag_54 = detail::readField<u8>(self, 0xb);
                            if ((static_cast<u32>(flag_54) & 0x1u) == 0x0u) {
                                return false;
                            } else {
                                u8 flag_55 = detail::readField<u8>(self, 0x3f);
                                if (!(static_cast<u32>(flag_55) != 0x0u)) {
                                    u32 val_56 = detail::readField<u32>(self, 0x38);
                                    if (!(val_56 == 0x0u)) {
                                        u32 val_57 = detail::readField<u32>(self, 0x30);
                                        botw::abi::call<void>(
                                            0x03488a30u, val_57,
                                            detail::addOffset(stack_buf.ptr(), 0x1c));
                                        u32 val_59 = detail::readField<u32>(self, 0x38);
                                        botw::abi::call<void>(
                                            0x03486cd4u, val_59,
                                            detail::addOffset(stack_buf.ptr(), 0x1c), 0x1u);
                                        u32 val_60 = detail::readField<u32>(self, 0x38);
                                        botw::abi::call<void>(0x03489708u, val_60, 0x10549dd0u,
                                                              1.1920929e-07f);
                                    }
                                    detail::writeField<u8>(self, 0x3f, static_cast<u8>(0x1u));
                                }
                                return true;
                            }
                        } else {
                            u32 val_61 = detail::readField<u32>(detail::globalPtr(val_52), 0x8);
                            botw::abi::call<void>(0x034cefacu,
                                                  detail::addOffset(stack_buf.ptr(), 0x8),
                                                  (val_52 + 0x34u), val_61);
                            u32 val_63 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                            u32 val_64 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                            if (((((val_64 ^ val_63)) == 0u
                                      ? 32u
                                      : static_cast<u32>(__builtin_clz((val_64 ^ val_63)))) >>
                                 5u) == 0x0u) {
                                u8 flag_65 = detail::readField<u8>(self, 0x3f);
                                if (!(static_cast<u32>(flag_65) != 0x0u)) {
                                    u32 val_66 = detail::readField<u32>(self, 0x38);
                                    if (!(val_66 == 0x0u)) {
                                        u32 val_67 = detail::readField<u32>(self, 0x30);
                                        botw::abi::call<void>(
                                            0x03488a30u, val_67,
                                            detail::addOffset(stack_buf.ptr(), 0x1c));
                                        u32 val_69 = detail::readField<u32>(self, 0x38);
                                        botw::abi::call<void>(
                                            0x03486cd4u, val_69,
                                            detail::addOffset(stack_buf.ptr(), 0x1c), 0x1u);
                                        u32 val_70 = detail::readField<u32>(self, 0x38);
                                        botw::abi::call<void>(0x03489708u, val_70, 0x10549dd0u,
                                                              1.1920929e-07f);
                                    }
                                    detail::writeField<u8>(self, 0x3f, static_cast<u8>(0x1u));
                                }
                                return true;
                            } else {
                                u8 flag_71 = detail::readField<u8>(self, 0xb);
                                if ((static_cast<u32>(flag_71) & 0x1u) == 0x0u) {
                                    return false;
                                } else {
                                    u8 flag_72 = detail::readField<u8>(self, 0x3f);
                                    if (!(static_cast<u32>(flag_72) != 0x0u)) {
                                        u32 val_73 = detail::readField<u32>(self, 0x38);
                                        if (!(val_73 == 0x0u)) {
                                            u32 val_74 = detail::readField<u32>(self, 0x30);
                                            botw::abi::call<void>(
                                                0x03488a30u, val_74,
                                                detail::addOffset(stack_buf.ptr(), 0x1c));
                                            u32 val_76 = detail::readField<u32>(self, 0x38);
                                            botw::abi::call<void>(
                                                0x03486cd4u, val_76,
                                                detail::addOffset(stack_buf.ptr(), 0x1c), 0x1u);
                                            u32 val_77 = detail::readField<u32>(self, 0x38);
                                            botw::abi::call<void>(0x03489708u, val_77, 0x10549dd0u,
                                                                  1.1920929e-07f);
                                        }
                                        detail::writeField<u8>(self, 0x3f, static_cast<u8>(0x1u));
                                    }
                                    return true;
                                }
                            }
                        }
                    }
                } else {
                    u8 flag_78 = detail::readField<u8>(self, 0xb);
                    return (((static_cast<u32>(flag_78) & 0x1u)) & 0xffu) != 0u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02110944, &action_BeamMove_isFinished_02110944);

bool action_FlyingCharacterFreeFall_isFinished_021d7ecc(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_5 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_5 = 0x1u;
    } else {
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u32 res_3 = botw::abi::call<u32>(0x02c1b6c0u, val_2, 0x0u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = 0x1u;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    return (((mval_5 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x021d7ecc, &action_FlyingCharacterFreeFall_isFinished_021d7ecc);

bool action_GanonThrowFireBall_isFinished_02249780(ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(0x03794838u, self, 0x0u, 0x0u);
}
BOTW_EXPORT(0x02249780, &action_GanonThrowFireBall_isFinished_02249780);

bool action_GanonThrowTornado_isFinished_0224b824(ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(0x03794838u, self, 0x0u, 0x0u);
}
BOTW_EXPORT(0x0224b824, &action_GanonThrowTornado_isFinished_0224b824);

bool action_GanonWeaponNearAttack_isFinished_0224dbd4(ksys::act::ai::ActionBase* self) {
    u32 res_1 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    u32 mval_4 = 0u;
    if (res_1 != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u8 flag_2 = detail::readField<u8>(self, 0xb);
        u32 mval_3 = 0u;
        if ((static_cast<u32>(flag_2) & 0x1u) != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x0224dbd4, &action_GanonWeaponNearAttack_isFinished_0224dbd4);

bool action_GetUpMoveAnmDriven_isFinished_022573d8(ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(0x03794838u, self, 0x0u, 0x0u);
}
BOTW_EXPORT(0x022573d8, &action_GetUpMoveAnmDriven_isFinished_022573d8);

bool action_ActionWithAS_isFinished_0225df2c(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x0225df2c, &action_ActionWithAS_isFinished_0225df2c);

bool action_GiantPunchWithAddEntitySensor_isFinished_0225f6e8(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x0225f6e8, &action_GiantPunchWithAddEntitySensor_isFinished_0225f6e8);

bool action_ActionWithAS_isFinished_02344660(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x02344660, &action_ActionWithAS_isFinished_02344660);

bool action_ActionWithAS_isFinished_023453ac(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x023453ac, &action_ActionWithAS_isFinished_023453ac);

bool action_ActionWithAS_isFinished_02367818(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x02367818, &action_ActionWithAS_isFinished_02367818);

bool action_ActionWithAS_isFinished_02399150(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x02399150, &action_ActionWithAS_isFinished_02399150);

bool action_ActionWithAS_isFinished_023995bc(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x023995bc, &action_ActionWithAS_isFinished_023995bc);

bool action_Shock_isFinished_023ae000(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_6 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_6 = 0x1u;
    } else {
        u32 val_2 = detail::readField<u32>(self, 0x28);
        const u32 slot = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
        u32 res_4 = botw::abi::call<u32>(0x03794838u, self, slot, 0u);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = 0x1u;
        } else {
            mval_5 = 0x0u;
        }
        mval_6 = mval_5;
    }
    return (((mval_6 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x023ae000, &action_Shock_isFinished_023ae000);

bool action_ShockDynamicWeapon_isFinished_023aed18(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_6 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_6 = 0x1u;
    } else {
        u32 val_2 = detail::readField<u32>(self, 0x28);
        const u32 slot = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
        u32 res_4 = botw::abi::call<u32>(0x03794838u, self, slot, 0u);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = 0x1u;
        } else {
            mval_5 = 0x0u;
        }
        mval_6 = mval_5;
    }
    return (((mval_6 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x023aed18, &action_ShockDynamicWeapon_isFinished_023aed18);

bool action_SiteBossCreateIceSplinter_isFinished_023c1abc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 res_3 = botw::abi::call<u32>(0x0370f324u, val_2, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    u32 mval_8 = 0u;
    if (res_3 != 0x0u) {
        mval_8 = 0x1u;
    } else {
        u8 flag_4 = detail::readField<u8>(self, 0xb);
        u32 mval_7 = 0u;
        if ((static_cast<u32>(flag_4) & 0x1u) != 0x0u) {
            mval_7 = 0x1u;
        } else {
            u32 res_5 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
            u32 mval_6 = 0u;
            if (res_5 != 0x0u) {
                mval_6 = 0x1u;
            } else {
                mval_6 = 0x0u;
            }
            mval_7 = mval_6;
        }
        mval_8 = mval_7;
    }
    return (((mval_8 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x023c1abc, &action_SiteBossCreateIceSplinter_isFinished_023c1abc);

bool action_GetUpBase_isFinished_023c43c8(ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(0x03794838u, self, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023c43c8, &action_GetUpBase_isFinished_023c43c8);

bool action_SiteBossLswordAttack_isFinished_023c67fc(ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(0x03794838u, self, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023c67fc, &action_SiteBossLswordAttack_isFinished_023c67fc);

bool action_SiteBossLswordAttack_isFinished_023c8568(ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(0x03794838u, self, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023c8568, &action_SiteBossLswordAttack_isFinished_023c8568);

bool action_SiteBossLswordAttack_isFinished_023cf014(ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(0x03794838u, self, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023cf014, &action_SiteBossLswordAttack_isFinished_023cf014);

bool action_SiteBossShootNormalArrow_isFinished_023d69d0(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x023d69d0, &action_SiteBossShootNormalArrow_isFinished_023d69d0);

bool action_SiteBossSpearAttackBase_isFinished_023d8994(ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(0x03794838u, self, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023d8994, &action_SiteBossSpearAttackBase_isFinished_023d8994);

bool action_SiteBossSwordShieldRepair_isFinished_023e2c5c(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x023e2c5c, &action_SiteBossSwordShieldRepair_isFinished_023e2c5c);

bool action_SiteBossThrowParts_isFinished_023e7ac0(ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(0x03794838u, self, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023e7ac0, &action_SiteBossThrowParts_isFinished_023e7ac0);

bool action_ActionWithAS_isFinished_023fe2a0(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x023fe2a0, &action_ActionWithAS_isFinished_023fe2a0);

bool action_GetUpBase_isFinished_0240f858(ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(0x03794838u, self, 0x0u, 0x0u);
}
BOTW_EXPORT(0x0240f858, &action_GetUpBase_isFinished_0240f858);

bool action_ActionWithAS_isFinished_0246be50(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_4 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (((mval_4 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x0246be50, &action_ActionWithAS_isFinished_0246be50);

bool action_JumpAttack_isFinished_026dcb7c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_7 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_7 = 0x1u;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101157f4u);
        u32 res_2 =
            botw::abi::call<u32>(0x037b82e8u, self, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 mval_6 = 0u;
        if (res_2 == 0x0u) {
            mval_6 = 0x0u;
        } else {
            u32 res_3 = detail::vcallAt<u32>(self, 0xc, 0xd4);
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xc, 0x2c);
            u32 mval_5 = 0u;
            if (res_4 != 0x0u) {
                mval_5 = 0x1u;
            } else {
                mval_5 = 0x0u;
            }
            mval_6 = mval_5;
        }
        mval_7 = mval_6;
    }
    return (((mval_7 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x026dcb7c, &action_JumpAttack_isFinished_026dcb7c);

bool action_StalEnemyBlownOff_isFinished_028eb9bc(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 mval_5 = 0u;
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        mval_5 = 0x1u;
    } else {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0xd4);
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xc, 0x2c);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = 0x1u;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    return (((mval_5 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x028eb9bc, &action_StalEnemyBlownOff_isFinished_028eb9bc);

bool action_PlayerFall_isFinished_02c8ccf4(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02d82148u, val_1);
    u32 mval_5 = 0u;
    if (res_2 != 0x0u) {
        mval_5 = 0x1u;
    } else {
        u8 flag_3 = detail::readField<u8>(self, 0xb);
        u32 mval_4 = 0u;
        if ((static_cast<u32>(flag_3) & 0x1u) != 0x0u) {
            mval_4 = 0x1u;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    return (((mval_5 & 0xffu)) & 0xffu) != 0u;
}
BOTW_EXPORT(0x02c8ccf4, &action_PlayerFall_isFinished_02c8ccf4);

bool action_CameraVibrate_handleMessage__0206d1d4(ksys::act::ai::ActionBase* self,
                                                  const void* msg) {
    u32 res_1 = detail::vcallAt<u32>(msg, 0x0, 0x24);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    if (!(val_2 != 0x2000001u)) {
        u32 res_3 = detail::vcallAt<u32>(msg, 0x0, 0x2c);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_3), 0x0);
        detail::writeField<u32>(self, 0x34, val_4);
    }
    return true;
}
BOTW_EXPORT(0x0206d1d4, &action_CameraVibrate_handleMessage__0206d1d4);

bool action_BeamNeckSpin_handleMessage__02112794(ksys::act::ai::ActionBase* self, const void* msg) {
    u32 res_1 = detail::vcallAt<u32>(msg, 0x0, 0x24);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    if (val_2 != 0x3000003u) {
        u32 res_3 = detail::vcallAt<u32>(msg, 0x0, 0x24);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_3), 0x0);
        if (!(val_4 != 0x3000004u)) {
            botw::abi::call<void>(0x02b140d4u, detail::addOffset(self, 0x64), 0x1u);
        }
    } else {
        botw::abi::call<void>(0x02b14274u, detail::addOffset(self, 0x64), 0x1u);
    }
    return false;
}
BOTW_EXPORT(0x02112794, &action_BeamNeckSpin_handleMessage__02112794);

bool action_BeamosStaticBeam_handleMessage__02112f48(ksys::act::ai::ActionBase* self,
                                                     const void* msg) {
    u32 res_1 = detail::vcallAt<u32>(msg, 0x0, 0x24);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    if (val_2 != 0x3000003u) {
        u32 res_3 = detail::vcallAt<u32>(msg, 0x0, 0x24);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_3), 0x0);
        if (!(val_4 != 0x3000004u)) {
            botw::abi::call<void>(0x02b140d4u, detail::addOffset(self, 0x54), 0x1u);
        }
    } else {
        botw::abi::call<void>(0x02b14274u, detail::addOffset(self, 0x54), 0x1u);
    }
    return false;
}
BOTW_EXPORT(0x02112f48, &action_BeamosStaticBeam_handleMessage__02112f48);

bool action_DragonFollow_handleMessage__0216aac4(ksys::act::ai::ActionBase* self, const void* msg) {
    u32 res_1 = botw::abi::call<u32>(0x02b3484cu, detail::addOffset(self, 0x7dc), msg);
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(self, 0x800);
        if (val_2 < 0x1u) {
            u32 res_3 = botw::abi::call<u32>(0x0216a684u, self);
            if (!(res_3 == 0x0u)) {
                botw::abi::call<void>(0x0216a9b0u, self);
            }
        } else {
            if (val_2 == 0x1u) {
                botw::abi::call<void>(0x0216a9bcu, self, detail::addOffset(self, 0x804));
            } else {
                if (val_2 < 0x3u) {
                    u8 flag_4 = detail::readField<u8>(detail::addOffset(self, 0x800), 0x84);
                    botw::abi::call<void>(0x02068608u, self, static_cast<u32>(flag_4));
                } else {
                    if (val_2 == 0x3u) {
                        botw::abi::call<void>(0x02068608u, self, 0x0u);
                        u32 val_6 = detail::readField<u32>(self, 0x0);
                        botw::abi::call<void>(0x0378a374u, val_6, 0x0u);
                    }
                }
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x0216aac4, &action_DragonFollow_handleMessage__0216aac4);

bool action_ForkGanonAscendingCreateManage_handleMessage__02207480(ksys::act::ai::ActionBase* self,
                                                                   const void* msg) {
    u32 res_1 = botw::abi::call<u32>(0x02b375fcu, detail::addOffset(self, 0x24), msg);
    if (res_1 == 0x0u) {
        return false;
    } else {
        u32 val_2 = detail::readField<u32>(self, 0x78);
        botw::abi::call<void>(0x02b86148u, detail::addOffset(self, 0x1c),
                              detail::addOffset(self, 0x48), val_2);
        detail::writeField<u8>(self, 0x40, static_cast<u8>(0x0u));
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x24));
        detail::vcallWithThis<void>(self, 0x44, 0x1c, detail::addOffset(self, 0x24));
        return true;
    }
}
BOTW_EXPORT(0x02207480, &action_ForkGanonAscendingCreateManage_handleMessage__02207480);

bool action_GearRotate_handleMessage__0224e5fc(ksys::act::ai::ActionBase* self, const void* msg) {
    u32 res_1 = detail::vcallAt<u32>(msg, 0x0, 0x24);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    if (!(val_2 != 0x3000003u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0339a0c4u, val_3);
    }
    return false;
}
BOTW_EXPORT(0x0224e5fc, &action_GearRotate_handleMessage__0224e5fc);

bool action_Move2HomePos_handleMessage__022f867c(ksys::act::ai::ActionBase* self, const void* msg) {
    u32 res_1 = detail::vcallAt<u32>(msg, 0x0, 0x24);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    if (!(val_2 != 0x2000001u)) {
        u32 res_3 = detail::vcallAt<u32>(msg, 0x0, 0x2c);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_3), 0x0);
        detail::writeField<u32>(self, 0x48, val_4);
    }
    return true;
}
BOTW_EXPORT(0x022f867c, &action_Move2HomePos_handleMessage__022f867c);

bool action_PullOut_handleMessage__02367240(ksys::act::ai::ActionBase* self, const void* msg) {
    u32 res_1 = botw::abi::call<u32>(0x02b3409cu, detail::addOffset(self, 0x40), msg);
    if (!(res_1 == 0x0u)) {
        u32 res_2 = botw::abi::call<u32>(0x0378de50u, detail::addOffset(self, 0x64), 0x0u, 0x0u);
        u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
        if (!(gval_3 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x100904d0u);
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
        u32 gval_7 = detail::readGlobal<u32>(0x10486440u);
        if (!(gval_7 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x10090500u);
        }
        if (!(mval_6 == 0x0u)) {
            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(mval_6), 0xe8, 0xc, 0x104864a4u);
            if (!(res_8 == 0x0u)) {
                if (!(mval_6 == 0x0u)) {
                    u32 val_9 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x0294dd98u, val_9, mval_6, 0x0u);
                    u32 val_11 = detail::readField<u32>(self, 0x0);
                    u32 val_12 = detail::readField<u32>(detail::globalPtr(val_11), 0x394);
                    if (val_12 == 0x0u) {
                    } else {
                        u32 res_13 = botw::abi::call<u32>(0x03798bf0u, mval_6);
                        botw::abi::call<void>(0x0370ee34u, val_12, 0x2cu, res_13, 0x0u);
                    }
                    botw::abi::call<void>(0x02366f60u, self);
                }
            }
        }
    }
    return false;
}
BOTW_EXPORT(0x02367240, &action_PullOut_handleMessage__02367240);

bool action_RegistedActorSetActionBase_handleMessage__02371aa8(ksys::act::ai::ActionBase* self,
                                                               const void* msg) {
    return botw::abi::call<bool>(0x02b0f8b8u, detail::addOffset(self, 0x10), msg);
}
BOTW_EXPORT(0x02371aa8, &action_RegistedActorSetActionBase_handleMessage__02371aa8);

bool action_RideHorse_handleMessage__0238d0b4(ksys::act::ai::ActionBase* self, const void* msg) {
    u32 res_1 = detail::vcallAt<u32>(msg, 0x0, 0x24);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    if (!(val_2 != 0x3000003u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0379884cu, val_3);
        botw::abi::call<void>(0x0238cc60u, self);
    }
    return false;
}
BOTW_EXPORT(0x0238d0b4, &action_RideHorse_handleMessage__0238d0b4);

bool action_SwitchWindmill_handleMessage__02419354(ksys::act::ai::ActionBase* self,
                                                   const void* msg) {
    u32 res_1 = detail::vcallAt<u32>(msg, 0x0, 0x24);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    if (!(val_2 != 0x3000003u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0339a0c4u, val_3);
    }
    return false;
}
BOTW_EXPORT(0x02419354, &action_SwitchWindmill_handleMessage__02419354);

bool action_PlayerWakeBoard_handleMessage__02cf2d88(ksys::act::ai::ActionBase* self,
                                                    const void* msg) {
    u32 res_1 = detail::vcallAt<u32>(msg, 0x0, 0x24);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    if (val_2 < 0x8000025u) {
        return false;
    } else {
        if (val_2 > 0x8000026u) {
            return false;
        } else {
            detail::writeField<u8>(self, 0x14, static_cast<u8>(0x1u));
            return true;
        }
    }
}
BOTW_EXPORT(0x02cf2d88, &action_PlayerWakeBoard_handleMessage__02cf2d88);

bool action_AreaActionBase_handleMessage__0327eedc(ksys::act::ai::ActionBase* self,
                                                   const void* msg) {
    (void)msg;
    return botw::abi::call<bool>(0x03287730u, detail::addOffset(self, 0x10), msg);
}
BOTW_EXPORT(0x0327eedc, &action_AreaActionBase_handleMessage__0327eedc);

bool action_EnemyFortressChatTalk_handleAck__02186e1c(ksys::act::ai::ActionBase* self,
                                                      const void* ack) {
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x10c);
    if (res_1 == 0x0u) {
        return false;
    } else {
        detail::writeField<u8>(self, 0x91, static_cast<u8>(0x1u));
        u32 res_2 = detail::vcallAt<u32>(ack, 0x0, 0x1c);
        u32 mval_5 = 0u;
        if (res_2 == 0x0u) {
            mval_5 = 0x0u;
        } else {
            u32 res_3 = detail::vcallAt<u32>(ack, 0x0, 0x14);
            u32 mval_4 = 0u;
            if (res_3 == 0x0u) {
                mval_4 = 0x0u;
            } else {
                mval_4 = 0x1u;
            }
            mval_5 = mval_4;
        }
        detail::writeField<u8>(self, 0x90, static_cast<u8>(mval_5));
        return true;
    }
}
BOTW_EXPORT(0x02186e1c, &action_EnemyFortressChatTalk_handleAck__02186e1c);

bool action_MultiVacuumBase_handleAck__02303534(ksys::act::ai::ActionBase* self, const void* ack) {
    (void)ack;
    return botw::abi::call<bool>(0x02b7d3f0u, detail::addOffset(self, 0x5c), ack);
}
BOTW_EXPORT(0x02303534, &action_MultiVacuumBase_handleAck__02303534);

bool action_RegistedActorSetActionBase_handleAck__02371ab0(ksys::act::ai::ActionBase* self,
                                                           const void* ack) {
    (void)ack;
    return botw::abi::call<bool>(0x02b0faf8u, detail::addOffset(self, 0x10), ack);
}
BOTW_EXPORT(0x02371ab0, &action_RegistedActorSetActionBase_handleAck__02371ab0);

bool action_SandwormTackleMove_handleAck__0239868c(ksys::act::ai::ActionBase* self,
                                                   const void* ack) {
    (void)ack;
    return botw::abi::call<bool>(0x02b53e2cu, detail::addOffset(self, 0xbc), ack);
}
BOTW_EXPORT(0x0239868c, &action_SandwormTackleMove_handleAck__0239868c);

bool action_MoveByAnimeDrivenToTarget_reenter__022fbbc0(ksys::act::ai::ActionBase* self,
                                                        ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = botw::abi::call<u32>(0x022fa6d8u, self, params);
    if (res_1 == 0x0u) {
        return false;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10489b00u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10489b00u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10489afcu), 0x0, 0x1007d3f0u);
        }
        if (params == nullptr) {
            return false;
        } else {
            u32 res_3 = detail::vcallAt<u32>(params, 0xc, 0xc, 0x10489afcu);
            if (res_3 == 0x0u) {
                return false;
            } else {
                if (params == nullptr) {
                    return false;
                } else {
                    botw::abi::call<void>(0x02000da8u, detail::addOffset(self, 0x34),
                                          detail::addOffset(params, 0x34));
                    return true;
                }
            }
        }
    }
}
BOTW_EXPORT(0x022fbbc0, &action_MoveByAnimeDrivenToTarget_reenter__022fbbc0);

bool action_StopForLimitedTime_reenter__024001a8(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = botw::abi::call<u32>(0x030ea334u, self, params, 0x1u);
    if (res_1 == 0x0u) {
        return false;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x1048a9a0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x1048a9a0u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x1048a9a4u), 0x0, 0x100aa348u);
        }
        if (params == nullptr) {
            return false;
        } else {
            u32 res_3 = detail::vcallAt<u32>(params, 0xc, 0xc, 0x1048a9a4u);
            if (res_3 == 0x0u) {
                return false;
            } else {
                if (params == nullptr) {
                    return false;
                } else {
                    f32 fval_4 = detail::readField<f32>(params, 0x2c);
                    detail::writeField<f32>(self, 0x2c, fval_4);
                    return true;
                }
            }
        }
    }
}
BOTW_EXPORT(0x024001a8, &action_StopForLimitedTime_reenter__024001a8);

bool action_WaitTimer_reenter__0244ad40(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = botw::abi::call<u32>(0x030ea334u, self, params, 0x1u);
    if (res_1 == 0x0u) {
        return false;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x1048ae54u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x1048ae54u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x1048ae58u), 0x0, 0x100b8138u);
        }
        if (params == nullptr) {
            return false;
        } else {
            u32 res_3 = detail::vcallAt<u32>(params, 0xc, 0xc, 0x1048ae58u);
            if (res_3 == 0x0u) {
                return false;
            } else {
                if (params == nullptr) {
                    return false;
                } else {
                    f32 fval_4 = detail::readField<f32>(params, 0x14);
                    detail::writeField<f32>(self, 0x14, fval_4);
                    return true;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0244ad40, &action_WaitTimer_reenter__0244ad40);
} // namespace uking::action
