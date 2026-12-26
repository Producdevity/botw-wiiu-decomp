// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"
namespace uking::action {

ksys::act::ai::ActionBase*
action_GiantOneHandAttackWithLegTurn_GiantOneHandAttackWithLegTurn__0225e75c(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02341d00u, self, param_u1);
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u32 val_3 = (0x10060000u + 0x4e2cu);
        detail::writeField<u32>(self, 0xc, val_3);
        botw::abi::call<void>(0x02b2d170u, detail::addOffset(self, 0x1b0), val_2);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x1b8u);
        if (!((static_cast<s32>(res_4) == 0))) {
            botw::abi::call<void>(0x02341d00u, res_4, param_u1);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
            u32 val_6 = (0x10060000u + 0x4e2cu);
            u32 val_7 = (res_4 + 0x1b0u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, val_6);
            botw::abi::call<void>(0x02b2d170u, val_7, val_5);
        }
        mval_1 = res_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0225e75c,

            &action_GiantOneHandAttackWithLegTurn_GiantOneHandAttackWithLegTurn__0225e75c);

ksys::act::ai::ActionBase*
action_GiantOneHandPunchWithLegTurn_GiantOneHandPunchWithLegTurn__0225eae4(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02341d00u, self, param_u1);
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u32 val_3 = (0x10060000u + 0x4fa4u);
        detail::writeField<u32>(self, 0xc, val_3);
        botw::abi::call<void>(0x02b2c74cu, detail::addOffset(self, 0x1b0), val_2);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x1d0u);
        if (!((static_cast<s32>(res_4) == 0))) {
            botw::abi::call<void>(0x02341d00u, res_4, param_u1);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
            u32 val_6 = (0x10060000u + 0x4fa4u);
            u32 val_7 = (res_4 + 0x1b0u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, val_6);
            botw::abi::call<void>(0x02b2c74cu, val_7, val_5);
        }
        mval_1 = res_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0225eae4,

            &action_GiantOneHandPunchWithLegTurn_GiantOneHandPunchWithLegTurn__0225eae4);

void action_GolemRepairParts_GolemRepairParts__02262e6c(ksys::act::ai::ActionBase* self,
                                                        u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x94u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_4 = detail::readField<u32>(self, 0x9c);
            u32 val_5 = (0x10060000u + 0x5b14u);
            detail::writeField<u32>(self, 0xa4, val_5);
            if (!((static_cast<s32>(val_4) == 0))) {
                u32 val_8 = detail::readField<u32>(detail::globalPtr(val_4), 0x1c);
                u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x64);
                botw::abi::call<void>(val_9, val_4, detail::addOffset(self, 0x94));
            }
        }
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x84));
        u32 val_12 = (detail::guestAddrOf(self) + 0x18u);
        if (!((static_cast<s32>(val_12) == 0))) {
            botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x30), 0x2u, 0x20u,
                                  0x2263c8cu, 0x0u);
        }
        f32 fres_17 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_18 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_18) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_17);
        }
    }
    return;
}
BOTW_EXPORT(0x02262e6c, &action_GolemRepairParts_GolemRepairParts__02262e6c);

void action_Carried_updateForPreDelete__0227ab7c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02b1b9f0u, detail::addOffset(self, 0xa8));
    return;
}
BOTW_EXPORT(0x0227ab7c, &action_Carried_updateForPreDelete__0227ab7c);

u32 action_Carried_hasUpdateForPreDeleteCb__0227ab84() { return 0x1u; }
BOTW_EXPORT(0x0227ab84, &action_Carried_hasUpdateForPreDeleteCb__0227ab84);

u32 action_EquipHornUseBase_hasPreDeleteCb__0227ea68() { return 0x1u; }
BOTW_EXPORT(0x0227ea68, &action_EquipHornUseBase_hasPreDeleteCb__0227ea68);

ksys::act::ai::ActionBase*
action_HorseRiddenByPlayer_HorseRiddenByPlayer__02286098(ksys::act::ai::ActionBase* self,
                                                         u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x80u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        detail::writeField<u32>(self, 0xc, 0x1006d350u);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x28, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x38, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x18, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x68, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x78, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x48, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x58, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x54, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x44, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x74, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x64, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x34, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x24, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x2c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x3c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x1c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x6c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x7c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x5c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x50, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x40, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x70, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x60, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x30, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x20, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x80, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x84, 0x0u);
        } else {
            u32 res_26 = botw::abi::call<u32>(0x0308e578u, 0x88u);
            if (!((static_cast<s32>(res_26) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_26), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x38, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x68, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x78, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x48, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x58, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x54, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x44, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x74, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x64, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x34, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x3c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x6c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x7c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x4c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x5c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x50, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x40, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x70, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x60, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x30, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x80, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x84, 0x0u);
            }
        }
        botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x98), 0x50u);
        botw::abi::call<void>(0x033a7030u, detail::addOffset(self, 0x98));
        detail::writeField<u32>(self, 0xdc, 0x1006d450u);
        botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0xe8), 0x50u);
        botw::abi::call<void>(0x033a7030u, detail::addOffset(self, 0xe8));
        detail::writeField<u32>(self, 0x12c, 0x1006d450u);
        u32 val_28 = (detail::guestAddrOf(self) + 0x138u);
        if (!((static_cast<s32>(val_28) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_28), 0x4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_28), 0x10, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_28), 0xc, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_28), 0x0, 4.0f);
            detail::writeField<f32>(detail::globalPtr(val_28), 0x8, 0.6f);
            detail::writeField<f32>(detail::globalPtr(val_28), 0x20, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_28), 0x14, 1.0f);
            detail::writeField<f32>(detail::globalPtr(val_28), 0x18, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_28), 0x1c, 0.0f);
        } else {
            u32 res_51 = botw::abi::call<u32>(0x0308e578u, 0x24u);
            if (!((static_cast<s32>(res_51) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_51), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_51), 0x10, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_51), 0xc, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_51), 0x0, 4.0f);
                detail::writeField<f32>(detail::globalPtr(res_51), 0x8, 0.6f);
                detail::writeField<f32>(detail::globalPtr(res_51), 0x20, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_51), 0x14, 1.0f);
                detail::writeField<f32>(detail::globalPtr(res_51), 0x18, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_51), 0x1c, 0.0f);
            }
        }
        detail::writeField<f32>(self, 0x160, 0.0f);
        u32 val_52 = (detail::guestAddrOf(self) + 0x164u);
        detail::writeField<f32>(self, 0x15c, 1.0f);
        if (!((static_cast<s32>(val_52) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_52), 0x4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_52), 0xc, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_52), 0x10, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_52), 0x0, 3.0f);
            detail::writeField<f32>(detail::globalPtr(val_52), 0x8, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_52), 0x20, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_52), 0x14, 1.0f);
            detail::writeField<f32>(detail::globalPtr(val_52), 0x18, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_52), 0x1c, 0.0f);
        } else {
            u32 res_75 = botw::abi::call<u32>(0x0308e578u, 0x24u);
            if (!((static_cast<s32>(res_75) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_75), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_75), 0xc, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_75), 0x10, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_75), 0x0, 3.0f);
                detail::writeField<f32>(detail::globalPtr(res_75), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_75), 0x20, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_75), 0x14, 1.0f);
                detail::writeField<f32>(detail::globalPtr(res_75), 0x18, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_75), 0x1c, 0.0f);
            }
        }
        detail::writeField<f32>(self, 0x18c, 0.0f);
        detail::writeField<f32>(self, 0x188, 1.0f);
        u32 val_76 = (detail::guestAddrOf(self) + 0x190u);
        if (!((static_cast<s32>(val_76) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_76), 0x8, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_76), 0xc, 1.1920929e-07f);
            detail::writeField<f32>(detail::globalPtr(val_76), 0x0, 0.06f);
            detail::writeField<f32>(detail::globalPtr(val_76), 0x4, 0.1f);
        } else {
            u32 res_100 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_100) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_100), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_100), 0xc, 1.1920929e-07f);
                detail::writeField<f32>(detail::globalPtr(res_100), 0x0, 0.06f);
                detail::writeField<f32>(detail::globalPtr(res_100), 0x4, 0.1f);
            }
        }
        u32 val_101 = (detail::guestAddrOf(self) + 0x1a0u);
        if (!((static_cast<s32>(val_101) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_101), 0x8, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_101), 0xc, 1.1920929e-07f);
            detail::writeField<u32>(detail::globalPtr(val_101), 0x4,
                                    detail::guestAddrOf(detail::addOffset(self, 0x1d8)));
            detail::writeField<u32>(detail::globalPtr(val_101), 0x0, 0x1006cc04u);
        } else {
            u32 res_125 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_125) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_125), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_125), 0xc, 1.1920929e-07f);
                detail::writeField<u32>(detail::globalPtr(res_125), 0x4,
                                        detail::guestAddrOf(detail::addOffset(self, 0x1d8)));
                detail::writeField<u32>(detail::globalPtr(res_125), 0x0, 0x1006cc04u);
            }
        }
        u32 val_126 = (detail::guestAddrOf(self) + 0x1b8u);
        detail::writeField<f32>(self, 0x1b4, 0.0f);
        detail::writeField<f32>(self, 0x1b0, 0.05f);
        if (!((static_cast<s32>(val_126) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_126), 0x4, 1.0f);
            detail::writeField<f32>(detail::globalPtr(val_126), 0x0, 0.05f);
            detail::writeField<f32>(detail::globalPtr(val_126), 0x8, 0.0f);
        } else {
            u32 res_150 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_150) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_150), 0x4, 1.0f);
                detail::writeField<f32>(detail::globalPtr(res_150), 0x0, 0.05f);
                detail::writeField<f32>(detail::globalPtr(res_150), 0x8, 0.0f);
            }
        }
        u32 val_151 = (detail::guestAddrOf(self) + 0x1c4u);
        if (!((static_cast<s32>(val_151) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_151), 0x4, 0.05f);
            detail::writeField<f32>(detail::globalPtr(val_151), 0x0, 1.0f);
            detail::writeField<f32>(detail::globalPtr(val_151), 0x8, 0.0f);
        } else {
            u32 res_173 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_173) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_173), 0x4, 0.05f);
                detail::writeField<f32>(detail::globalPtr(res_173), 0x0, 1.0f);
                detail::writeField<f32>(detail::globalPtr(res_173), 0x8, 0.0f);
            }
        }
        detail::writeField<f32>(self, 0x204, 0.0f);
        detail::writeField<f32>(self, 0x220, 0.0f);
        detail::writeField<f32>(self, 0x1e8, 0.0f);
        detail::writeField<f32>(self, 0x1d0, 0.3f);
        detail::writeField<f32>(self, 0x1fc, 0.0f);
        detail::writeField<f32>(self, 0x1f0, 0.0f);
        detail::writeField<f32>(self, 0x208, 0.0f);
        detail::writeField<f32>(self, 0x1dc, 0.0f);
        detail::writeField<f32>(self, 0x210, 0.0f);
        detail::writeField<f32>(self, 0x1d8, 1.0f);
        detail::writeField<f32>(self, 0x200, 0.0f);
        detail::writeField<f32>(self, 0x1d4, 0.0f);
        detail::writeField<f32>(self, 0x214, 0.0f);
        detail::writeField<f32>(self, 0x228, 1.0f);
        detail::writeField<f32>(self, 0x224, 0.0f);
        u32 val_174 = (detail::guestAddrOf(self) + 0x24cu);
        detail::writeField<f32>(self, 0x1e0, 0.0f);
        detail::writeField<f32>(self, 0x1f8, 0.0f);
        detail::writeField<f32>(self, 0x218, 0.0f);
        detail::writeField<f32>(self, 0x1ec, 0.0f);
        detail::writeField<f32>(self, 0x238, 0.0f);
        detail::writeField<f32>(self, 0x1e4, 0.0f);
        detail::writeField<u32>(self, 0x22c, 0x0u);
        detail::writeField<u32>(self, 0x244, 0xffffffffu);
        detail::writeField<f32>(self, 0x21c, 0.0f);
        detail::writeField<f32>(self, 0x234, 1.0f);
        detail::writeField<u32>(self, 0x248, 0xffffffffu);
        detail::writeField<f32>(self, 0x1f4, 0.0f);
        detail::writeField<f32>(self, 0x230, 0.0f);
        detail::writeField<u32>(self, 0x23c, 0xffffffffu);
        detail::writeField<u32>(self, 0x240, 0xffffffffu);
        detail::writeField<f32>(self, 0x20c, 0.0f);
        if (!((static_cast<s32>(val_174) == 0))) {
            botw::abi::call<void>(0x030a594cu, val_174);
            u32 val_199 = (0x10070000u + 0xffffcd64u);
            u32 val_200 = (val_174 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(val_174), 0xc, val_199);
            if (!((static_cast<s32>(val_200) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_200), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_200), 0x8, val_174);
                detail::writeField<u32>(detail::globalPtr(val_200), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_200), 0xc, 0x0u);
            } else {
                u32 res_224 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_224) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_224), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_224), 0x8, val_174);
                    detail::writeField<u32>(detail::globalPtr(res_224), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_224), 0xc, 0x0u);
                }
            }
            detail::writeField<u32>(detail::globalPtr(val_174), 0x20, 0x0u);
            u32 val_225 = (val_174 + 0x24u);
            detail::writeField<u8>(detail::globalPtr(val_174), 0x38, static_cast<u8>(0x0u));
            if (!((static_cast<s32>(val_225) == 0))) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x2295364u);
                detail::writeField<u16>(stack_buf.ptr(), 0x8, static_cast<u16>(0x0u));
                detail::writeField<u16>(stack_buf.ptr(), 0xa, static_cast<u16>(0xffffffffu));
                if (!((static_cast<s32>(val_225) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_225), 0x4,
                                            detail::guestAddrOf(self));
                    u32 val_271 = (0x10070000u + 0xffffcd74u);
                    detail::writeField<u32>(detail::globalPtr(val_225), 0x0, val_271);
                    u32 val_272 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                    detail::writeField<u32>(detail::globalPtr(val_225), 0x8, val_272);
                    u32 val_273 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                    detail::writeField<u32>(detail::globalPtr(val_225), 0xc, val_273);
                } else {
                    u32 res_274 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_274) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_274), 0x4,
                                                detail::guestAddrOf(self));
                        u32 val_275 = (0x10070000u + 0xffffcd74u);
                        detail::writeField<u32>(detail::globalPtr(res_274), 0x0, val_275);
                        u32 val_276 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                        detail::writeField<u32>(detail::globalPtr(res_274), 0x8, val_276);
                        u32 val_277 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                        detail::writeField<u32>(detail::globalPtr(res_274), 0xc, val_277);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_225), 0x0, 0x1006cd8cu);
            }
            detail::writeField<u32>(detail::globalPtr(val_174), 0x20, val_225);
        } else {
            u32 res_278 = botw::abi::call<u32>(0x0308e578u, 0x3cu);
            if (!((static_cast<s32>(res_278) == 0))) {
                botw::abi::call<void>(0x030a594cu, res_278);
                u32 val_280 = (0x10070000u + 0xffffcd64u);
                u32 val_281 = (res_278 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(res_278), 0xc, val_280);
                if (!((static_cast<s32>(val_281) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_281), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_281), 0x8, res_278);
                    detail::writeField<u32>(detail::globalPtr(val_281), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_281), 0xc, 0x0u);
                } else {
                    u32 res_305 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_305) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_305), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_305), 0x8, res_278);
                        detail::writeField<u32>(detail::globalPtr(res_305), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_305), 0xc, 0x0u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_278), 0x20, 0x0u);
                u32 val_306 = (res_278 + 0x24u);
                detail::writeField<u8>(detail::globalPtr(res_278), 0x38, static_cast<u8>(0x0u));
                if (!((static_cast<s32>(val_306) == 0))) {
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x2295364u);
                    detail::writeField<u16>(stack_buf.ptr(), 0x8, static_cast<u16>(0x0u));
                    detail::writeField<u16>(stack_buf.ptr(), 0xa, static_cast<u16>(0xffffffffu));
                    if (!((static_cast<s32>(val_306) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_306), 0x4,
                                                detail::guestAddrOf(self));
                        u32 val_352 = (0x10070000u + 0xffffcd74u);
                        detail::writeField<u32>(detail::globalPtr(val_306), 0x0, val_352);
                        u32 val_353 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                        detail::writeField<u32>(detail::globalPtr(val_306), 0x8, val_353);
                        u32 val_354 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                        detail::writeField<u32>(detail::globalPtr(val_306), 0xc, val_354);
                    } else {
                        u32 res_355 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_355) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_355), 0x4,
                                                    detail::guestAddrOf(self));
                            u32 val_356 = (0x10070000u + 0xffffcd74u);
                            detail::writeField<u32>(detail::globalPtr(res_355), 0x0, val_356);
                            u32 val_357 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                            detail::writeField<u32>(detail::globalPtr(res_355), 0x8, val_357);
                            u32 val_358 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                            detail::writeField<u32>(detail::globalPtr(res_355), 0xc, val_358);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(val_306), 0x0, 0x1006cd8cu);
                }
                detail::writeField<u32>(detail::globalPtr(res_278), 0x20, val_306);
            }
        }
        detail::writeField<u16>(self, 0x288, static_cast<u16>(0x0u));
        u32 val_359 = (detail::guestAddrOf(self) + 0x28bu);
        detail::writeField<u8>(self, 0x28a, static_cast<u8>(0xffffffffu));
        if (!((static_cast<s32>(val_359) == 0))) {
            if (!((static_cast<s32>(val_359) == 0))) {
                detail::writeField<u8>(detail::globalPtr(val_359), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_406 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!((static_cast<s32>(res_406) == 0))) {
                    detail::writeField<u8>(detail::globalPtr(res_406), 0x0, static_cast<u8>(0x0u));
                }
            }
        } else {
            u32 res_407 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!((static_cast<s32>(res_407) == 0))) {
                if (!((static_cast<s32>(res_407) == 0))) {
                    detail::writeField<u8>(detail::globalPtr(res_407), 0x0, static_cast<u8>(0x0u));
                } else {
                    u32 res_431 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                    if (!((static_cast<s32>(res_431) == 0))) {
                        detail::writeField<u8>(detail::globalPtr(res_431), 0x0,
                                               static_cast<u8>(0x0u));
                    }
                }
            }
        }
        u32 val_432 = (detail::guestAddrOf(self) + 0x28cu);
        if (!((static_cast<s32>(val_432) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_432), 0x0, 0x0u);
        } else {
            u32 res_456 = botw::abi::call<u32>(0x0308e578u, 0x4u);
            if (!((static_cast<s32>(res_456) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_456), 0x0, 0x0u);
            }
        }
        botw::abi::call<void>(0x02285f40u, self);
        u32 gval_458 = detail::readGlobal<u32>(0x1046d5b0u);
        botw::abi::call<void>(0x03205fb8u, gval_458, detail::addOffset(self, 0x24c));
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_459 = botw::abi::call<u32>(0x0308e578u, 0x294u);
        if (!((static_cast<s32>(res_459) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_459, param_u1);
            u32 val_461 = (res_459 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_459), 0xc, 0x1006d350u);
            if (!((static_cast<s32>(val_461) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_461), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x38, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x68, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x78, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x48, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x58, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x54, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x44, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x74, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x64, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x34, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x3c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x6c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x7c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x4c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x5c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x50, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x40, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x70, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x60, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x30, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x80, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_461), 0x84, 0x0u);
            } else {
                u32 res_484 = botw::abi::call<u32>(0x0308e578u, 0x88u);
                if (!((static_cast<s32>(res_484) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x28, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x38, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x68, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x78, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x48, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x58, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x54, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x44, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x74, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x64, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x34, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x24, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x2c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x3c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x6c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x7c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x4c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x5c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x50, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x40, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x70, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x60, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x30, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x80, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_484), 0x84, 0x0u);
                }
            }
            u32 val_485 = (res_459 + 0x98u);
            botw::abi::call<void>(0x04211384u, val_485, 0x50u);
            u32 val_486 = (res_459 + 0x98u);
            botw::abi::call<void>(0x033a7030u, val_486);
            u32 val_487 = (res_459 + 0xe8u);
            detail::writeField<u32>(detail::globalPtr(res_459), 0xdc, 0x1006d450u);
            botw::abi::call<void>(0x04211384u, val_487, 0x50u);
            u32 val_488 = (res_459 + 0xe8u);
            botw::abi::call<void>(0x033a7030u, val_488);
            detail::writeField<u32>(detail::globalPtr(res_459), 0x12c, 0x1006d450u);
            u32 val_490 = (res_459 + 0x138u);
            if (!((static_cast<s32>(val_490) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_490), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_490), 0x10, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_490), 0xc, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_490), 0x0, 4.0f);
                detail::writeField<f32>(detail::globalPtr(val_490), 0x8, 0.6f);
                detail::writeField<f32>(detail::globalPtr(val_490), 0x20, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_490), 0x14, 1.0f);
                detail::writeField<f32>(detail::globalPtr(val_490), 0x18, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_490), 0x1c, 0.0f);
            } else {
                u32 res_513 = botw::abi::call<u32>(0x0308e578u, 0x24u);
                if (!((static_cast<s32>(res_513) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_513), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_513), 0x10, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_513), 0xc, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_513), 0x0, 4.0f);
                    detail::writeField<f32>(detail::globalPtr(res_513), 0x8, 0.6f);
                    detail::writeField<f32>(detail::globalPtr(res_513), 0x20, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_513), 0x14, 1.0f);
                    detail::writeField<f32>(detail::globalPtr(res_513), 0x18, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_513), 0x1c, 0.0f);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_459), 0x160, 0.0f);
            u32 val_514 = (res_459 + 0x164u);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x15c, 1.0f);
            if (!((static_cast<s32>(val_514) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_514), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_514), 0xc, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_514), 0x10, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_514), 0x0, 3.0f);
                detail::writeField<f32>(detail::globalPtr(val_514), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_514), 0x20, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_514), 0x14, 1.0f);
                detail::writeField<f32>(detail::globalPtr(val_514), 0x18, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_514), 0x1c, 0.0f);
            } else {
                u32 res_537 = botw::abi::call<u32>(0x0308e578u, 0x24u);
                if (!((static_cast<s32>(res_537) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_537), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_537), 0xc, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_537), 0x10, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_537), 0x0, 3.0f);
                    detail::writeField<f32>(detail::globalPtr(res_537), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_537), 0x20, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_537), 0x14, 1.0f);
                    detail::writeField<f32>(detail::globalPtr(res_537), 0x18, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_537), 0x1c, 0.0f);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_459), 0x18c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x188, 1.0f);
            u32 val_538 = (res_459 + 0x190u);
            if (!((static_cast<s32>(val_538) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_538), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_538), 0xc, 1.1920929e-07f);
                detail::writeField<f32>(detail::globalPtr(val_538), 0x0, 0.06f);
                detail::writeField<f32>(detail::globalPtr(val_538), 0x4, 0.1f);
            } else {
                u32 res_562 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_562) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_562), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_562), 0xc, 1.1920929e-07f);
                    detail::writeField<f32>(detail::globalPtr(res_562), 0x0, 0.06f);
                    detail::writeField<f32>(detail::globalPtr(res_562), 0x4, 0.1f);
                }
            }
            u32 val_563 = (res_459 + 0x1a0u);
            if (!((static_cast<s32>(val_563) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_563), 0x8, 0.0f);
                u32 val_587 = (res_459 + 0x1d8u);
                detail::writeField<f32>(detail::globalPtr(val_563), 0xc, 1.1920929e-07f);
                detail::writeField<u32>(detail::globalPtr(val_563), 0x4, val_587);
                detail::writeField<u32>(detail::globalPtr(val_563), 0x0, 0x1006cc04u);
            } else {
                u32 res_588 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_588) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_588), 0x8, 0.0f);
                    u32 val_589 = (res_459 + 0x1d8u);
                    detail::writeField<f32>(detail::globalPtr(res_588), 0xc, 1.1920929e-07f);
                    detail::writeField<u32>(detail::globalPtr(res_588), 0x4, val_589);
                    detail::writeField<u32>(detail::globalPtr(res_588), 0x0, 0x1006cc04u);
                }
            }
            u32 val_590 = (res_459 + 0x1b8u);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1b4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1b0, 0.05f);
            if (!((static_cast<s32>(val_590) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_590), 0x4, 1.0f);
                detail::writeField<f32>(detail::globalPtr(val_590), 0x0, 0.05f);
                detail::writeField<f32>(detail::globalPtr(val_590), 0x8, 0.0f);
            } else {
                u32 res_614 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_614) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_614), 0x4, 1.0f);
                    detail::writeField<f32>(detail::globalPtr(res_614), 0x0, 0.05f);
                    detail::writeField<f32>(detail::globalPtr(res_614), 0x8, 0.0f);
                }
            }
            u32 val_615 = (res_459 + 0x1c4u);
            if (!((static_cast<s32>(val_615) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_615), 0x4, 0.05f);
                detail::writeField<f32>(detail::globalPtr(val_615), 0x0, 1.0f);
                detail::writeField<f32>(detail::globalPtr(val_615), 0x8, 0.0f);
            } else {
                u32 res_637 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_637) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_637), 0x4, 0.05f);
                    detail::writeField<f32>(detail::globalPtr(res_637), 0x0, 1.0f);
                    detail::writeField<f32>(detail::globalPtr(res_637), 0x8, 0.0f);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_459), 0x204, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x220, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1e8, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1d0, 0.3f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1fc, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1f0, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x208, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1dc, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x210, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1d8, 1.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x200, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1d4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x214, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x228, 1.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x224, 0.0f);
            u32 val_638 = (res_459 + 0x24cu);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1e0, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1f8, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x218, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1ec, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x238, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1e4, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_459), 0x22c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_459), 0x244, 0xffffffffu);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x21c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x234, 1.0f);
            detail::writeField<u32>(detail::globalPtr(res_459), 0x248, 0xffffffffu);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x1f4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x230, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_459), 0x23c, 0xffffffffu);
            detail::writeField<u32>(detail::globalPtr(res_459), 0x240, 0xffffffffu);
            detail::writeField<f32>(detail::globalPtr(res_459), 0x20c, 0.0f);
            if (!((static_cast<s32>(val_638) == 0))) {
                botw::abi::call<void>(0x030a594cu, val_638);
                u32 val_663 = (0x10070000u + 0xffffcd64u);
                u32 val_664 = (val_638 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(val_638), 0xc, val_663);
                if (!((static_cast<s32>(val_664) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_664), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_664), 0x8, val_638);
                    detail::writeField<u32>(detail::globalPtr(val_664), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_664), 0xc, 0x0u);
                } else {
                    u32 res_688 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_688) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_688), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_688), 0x8, val_638);
                        detail::writeField<u32>(detail::globalPtr(res_688), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_688), 0xc, 0x0u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_638), 0x20, 0x0u);
                u32 val_689 = (val_638 + 0x24u);
                detail::writeField<u8>(detail::globalPtr(val_638), 0x38, static_cast<u8>(0x0u));
                if (!((static_cast<s32>(val_689) == 0))) {
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x2295364u);
                    detail::writeField<u16>(stack_buf.ptr(), 0x8, static_cast<u16>(0x0u));
                    detail::writeField<u16>(stack_buf.ptr(), 0xa, static_cast<u16>(0xffffffffu));
                    if (!((static_cast<s32>(val_689) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_689), 0x4, res_459);
                        u32 val_735 = (0x10070000u + 0xffffcd74u);
                        detail::writeField<u32>(detail::globalPtr(val_689), 0x0, val_735);
                        u32 val_736 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                        detail::writeField<u32>(detail::globalPtr(val_689), 0x8, val_736);
                        u32 val_737 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                        detail::writeField<u32>(detail::globalPtr(val_689), 0xc, val_737);
                    } else {
                        u32 res_738 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_738) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_738), 0x4, res_459);
                            u32 val_739 = (0x10070000u + 0xffffcd74u);
                            detail::writeField<u32>(detail::globalPtr(res_738), 0x0, val_739);
                            u32 val_740 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                            detail::writeField<u32>(detail::globalPtr(res_738), 0x8, val_740);
                            u32 val_741 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                            detail::writeField<u32>(detail::globalPtr(res_738), 0xc, val_741);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(val_689), 0x0, 0x1006cd8cu);
                }
                detail::writeField<u32>(detail::globalPtr(val_638), 0x20, val_689);
            } else {
                u32 res_742 = botw::abi::call<u32>(0x0308e578u, 0x3cu);
                if (!((static_cast<s32>(res_742) == 0))) {
                    botw::abi::call<void>(0x030a594cu, res_742);
                    u32 val_744 = (0x10070000u + 0xffffcd64u);
                    u32 val_745 = (res_742 + 0x10u);
                    detail::writeField<u32>(detail::globalPtr(res_742), 0xc, val_744);
                    if (!((static_cast<s32>(val_745) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_745), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(val_745), 0x8, res_742);
                        detail::writeField<u32>(detail::globalPtr(val_745), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(val_745), 0xc, 0x0u);
                    } else {
                        u32 res_769 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_769) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_769), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_769), 0x8, res_742);
                            detail::writeField<u32>(detail::globalPtr(res_769), 0x0, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_769), 0xc, 0x0u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_742), 0x20, 0x0u);
                    u32 val_770 = (res_742 + 0x24u);
                    detail::writeField<u8>(detail::globalPtr(res_742), 0x38, static_cast<u8>(0x0u));
                    if (!((static_cast<s32>(val_770) == 0))) {
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x2295364u);
                        detail::writeField<u16>(stack_buf.ptr(), 0x8, static_cast<u16>(0x0u));
                        detail::writeField<u16>(stack_buf.ptr(), 0xa,
                                                static_cast<u16>(0xffffffffu));
                        if (!((static_cast<s32>(val_770) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(val_770), 0x4, res_459);
                            u32 val_816 = (0x10070000u + 0xffffcd74u);
                            detail::writeField<u32>(detail::globalPtr(val_770), 0x0, val_816);
                            u32 val_817 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                            detail::writeField<u32>(detail::globalPtr(val_770), 0x8, val_817);
                            u32 val_818 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                            detail::writeField<u32>(detail::globalPtr(val_770), 0xc, val_818);
                        } else {
                            u32 res_819 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!((static_cast<s32>(res_819) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_819), 0x4, res_459);
                                u32 val_820 = (0x10070000u + 0xffffcd74u);
                                detail::writeField<u32>(detail::globalPtr(res_819), 0x0, val_820);
                                u32 val_821 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                                detail::writeField<u32>(detail::globalPtr(res_819), 0x8, val_821);
                                u32 val_822 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                                detail::writeField<u32>(detail::globalPtr(res_819), 0xc, val_822);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(val_770), 0x0, 0x1006cd8cu);
                    }
                    detail::writeField<u32>(detail::globalPtr(res_742), 0x20, val_770);
                }
            }
            detail::writeField<u16>(detail::globalPtr(res_459), 0x288, static_cast<u16>(0x0u));
            u32 val_823 = (res_459 + 0x28bu);
            detail::writeField<u8>(detail::globalPtr(res_459), 0x28a, static_cast<u8>(0xffffffffu));
            if (!((static_cast<s32>(val_823) == 0))) {
                if (!((static_cast<s32>(val_823) == 0))) {
                    detail::writeField<u8>(detail::globalPtr(val_823), 0x0, static_cast<u8>(0x0u));
                } else {
                    u32 res_870 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                    if (!((static_cast<s32>(res_870) == 0))) {
                        detail::writeField<u8>(detail::globalPtr(res_870), 0x0,
                                               static_cast<u8>(0x0u));
                    }
                }
            } else {
                u32 res_871 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!((static_cast<s32>(res_871) == 0))) {
                    if (!((static_cast<s32>(res_871) == 0))) {
                        detail::writeField<u8>(detail::globalPtr(res_871), 0x0,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_895 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                        if (!((static_cast<s32>(res_895) == 0))) {
                            detail::writeField<u8>(detail::globalPtr(res_895), 0x0,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                }
            }
            u32 val_896 = (res_459 + 0x28cu);
            if (!((static_cast<s32>(val_896) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_896), 0x0, 0x0u);
            } else {
                u32 res_920 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                if (!((static_cast<s32>(res_920) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_920), 0x0, 0x0u);
                }
            }
            botw::abi::call<void>(0x02285f40u, res_459);
            u32 gval_922 = detail::readGlobal<u32>(0x1046d5b0u);
            u32 val_923 = (res_459 + 0x24cu);
            botw::abi::call<void>(0x03205fb8u, gval_922, val_923);
        }
        mval_1 = res_459;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02286098, &action_HorseRiddenByPlayer_HorseRiddenByPlayer__02286098);

void action_HorseRiddenByPlayer_HorseRiddenByPlayer__0228659c(ksys::act::ai::ActionBase* self,
                                                              u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        detail::writeField<u32>(self, 0xc, 0x1006d350u);
        u32 gval_1 = detail::readGlobal<u32>(0x1046d5b0u);
        botw::abi::call<void>(0x03205fbcu, gval_1, detail::addOffset(self, 0x24c));
        if (!((static_cast<s32>(detail::guestAddrOf(detail::addOffset(self, 0x24c))) == 0))) {
            u8 flag_5 = detail::readField<u8>(detail::addOffset(self, 0x24c), 0x38);
            detail::writeField<u32>(detail::addOffset(self, 0x24c), 0xc, 0x1006cd64u);
            if (!((static_cast<s32>(static_cast<u32>(flag_5)) == 0))) {
                u32 val_9 = detail::readField<u32>(detail::addOffset(self, 0x24c), 0x1c);
                if (!((static_cast<s32>(val_9) == 0))) {
                    detail::writeField<u32>(detail::addOffset(self, 0x24c), 0x1c, 0x0u);
                    botw::abi::call<void>(0x0308e808u,
                                          detail::addOffset(detail::addOffset(self, 0x24c), 0x10));
                    u32 val_14 = detail::readField<u32>(detail::globalPtr(val_9), 0x8);
                    u32 val_15 = (val_14 - 0x1u);
                    detail::writeField<u32>(detail::globalPtr(val_9), 0x8, val_15);
                }
                detail::writeField<u8>(detail::addOffset(self, 0x24c), 0x38, static_cast<u8>(0x0u));
            }
            botw::abi::call<void>(0x030a5ab4u, detail::addOffset(self, 0x24c), 0x0u);
        }
        f32 fres_17 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_18 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_18) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_17);
        }
    }
    return;
}
BOTW_EXPORT(0x0228659c, &action_HorseRiddenByPlayer_HorseRiddenByPlayer__0228659c);

ksys::act::ai::ActionBase* action_HorseRideAngryGear1Coomand_HorseRideAngryGear1Coomand__0229537c(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02297c08u, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 val_4 = (detail::guestAddrOf(self) + 0x2cu);
        u32 val_5 = (0x10070000u + 0xffffd548u);
        detail::writeField<u32>(self, 0xc, val_5);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                u32 val_6 = (val_3 + 0x3d4u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x1006d500u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_6);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x380000du);
                detail::writeField<u8>(detail::globalPtr(val_4), 0x8, static_cast<u8>(0x0u));
            } else {
                u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_7) == 0))) {
                    u32 val_8 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x1006d500u);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0x0, val_8);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0x4, 0x380000du);
                    detail::writeField<u8>(detail::globalPtr(res_7), 0x8, static_cast<u8>(0x0u));
                }
            }
            u32 val_9 = (0x10070000u + 0xffffd528u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_9);
        } else {
            u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_10) == 0))) {
                if (!((static_cast<s32>(res_10) == 0))) {
                    u32 val_11 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x1006d500u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x0, val_11);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x380000du);
                    detail::writeField<u8>(detail::globalPtr(res_10), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_12) == 0))) {
                        u32 val_13 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0xc, 0x1006d500u);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x0, val_13);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x380000du);
                        detail::writeField<u8>(detail::globalPtr(res_12), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_14 = (0x10070000u + 0xffffd528u);
                detail::writeField<u32>(detail::globalPtr(res_10), 0xc, val_14);
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0x3cu);
        if (!((static_cast<s32>(res_15) == 0))) {
            botw::abi::call<void>(0x02297c08u, res_15, param_u1);
            u32 val_17 = detail::readField<u32>(detail::globalPtr(res_15), 0x0);
            u32 val_18 = (res_15 + 0x2cu);
            u32 val_19 = (0x10070000u + 0xffffd548u);
            detail::writeField<u32>(detail::globalPtr(res_15), 0xc, val_19);
            if (!((static_cast<s32>(val_18) == 0))) {
                if (!((static_cast<s32>(val_18) == 0))) {
                    u32 val_20 = (val_17 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_18), 0xc, 0x1006d500u);
                    detail::writeField<u32>(detail::globalPtr(val_18), 0x0, val_20);
                    detail::writeField<u32>(detail::globalPtr(val_18), 0x4, 0x380000du);
                    detail::writeField<u8>(detail::globalPtr(val_18), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_21) == 0))) {
                        u32 val_22 = (val_17 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_21), 0xc, 0x1006d500u);
                        detail::writeField<u32>(detail::globalPtr(res_21), 0x0, val_22);
                        detail::writeField<u32>(detail::globalPtr(res_21), 0x4, 0x380000du);
                        detail::writeField<u8>(detail::globalPtr(res_21), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_23 = (0x10070000u + 0xffffd528u);
                detail::writeField<u32>(detail::globalPtr(val_18), 0xc, val_23);
            } else {
                u32 res_24 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_24) == 0))) {
                    if (!((static_cast<s32>(res_24) == 0))) {
                        u32 val_25 = (val_17 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_24), 0xc, 0x1006d500u);
                        detail::writeField<u32>(detail::globalPtr(res_24), 0x0, val_25);
                        detail::writeField<u32>(detail::globalPtr(res_24), 0x4, 0x380000du);
                        detail::writeField<u8>(detail::globalPtr(res_24), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_26 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_26) == 0))) {
                            u32 val_27 = (val_17 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_26), 0xc, 0x1006d500u);
                            detail::writeField<u32>(detail::globalPtr(res_26), 0x0, val_27);
                            detail::writeField<u32>(detail::globalPtr(res_26), 0x4, 0x380000du);
                            detail::writeField<u8>(detail::globalPtr(res_26), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    u32 val_28 = (0x10070000u + 0xffffd528u);
                    detail::writeField<u32>(detail::globalPtr(res_24), 0xc, val_28);
                }
            }
        }
        mval_1 = res_15;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0229537c, &action_HorseRideAngryGear1Coomand_HorseRideAngryGear1Coomand__0229537c);

ksys::act::ai::ActionBase*
action_HorseRideCancelCommand_HorseRideCancelCommand__02296d04(ksys::act::ai::ActionBase* self,
                                                               u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02297c08u, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 val_4 = (detail::guestAddrOf(self) + 0x2cu);
        u32 val_5 = (0x10070000u + 0xffffdbb8u);
        detail::writeField<u32>(self, 0xc, val_5);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                u32 val_6 = (val_3 + 0x3d4u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x1006db70u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_6);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x380000au);
                detail::writeField<u8>(detail::globalPtr(val_4), 0x8, static_cast<u8>(0x0u));
            } else {
                u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_7) == 0))) {
                    u32 val_8 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x1006db70u);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0x0, val_8);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0x4, 0x380000au);
                    detail::writeField<u8>(detail::globalPtr(res_7), 0x8, static_cast<u8>(0x0u));
                }
            }
            u32 val_9 = (0x10070000u + 0xffffdb98u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_9);
        } else {
            u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_10) == 0))) {
                if (!((static_cast<s32>(res_10) == 0))) {
                    u32 val_11 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x1006db70u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x0, val_11);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x380000au);
                    detail::writeField<u8>(detail::globalPtr(res_10), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_12) == 0))) {
                        u32 val_13 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0xc, 0x1006db70u);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x0, val_13);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x380000au);
                        detail::writeField<u8>(detail::globalPtr(res_12), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_14 = (0x10070000u + 0xffffdb98u);
                detail::writeField<u32>(detail::globalPtr(res_10), 0xc, val_14);
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0x3cu);
        if (!((static_cast<s32>(res_15) == 0))) {
            botw::abi::call<void>(0x02297c08u, res_15, param_u1);
            u32 val_17 = detail::readField<u32>(detail::globalPtr(res_15), 0x0);
            u32 val_18 = (res_15 + 0x2cu);
            u32 val_19 = (0x10070000u + 0xffffdbb8u);
            detail::writeField<u32>(detail::globalPtr(res_15), 0xc, val_19);
            if (!((static_cast<s32>(val_18) == 0))) {
                if (!((static_cast<s32>(val_18) == 0))) {
                    u32 val_20 = (val_17 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_18), 0xc, 0x1006db70u);
                    detail::writeField<u32>(detail::globalPtr(val_18), 0x0, val_20);
                    detail::writeField<u32>(detail::globalPtr(val_18), 0x4, 0x380000au);
                    detail::writeField<u8>(detail::globalPtr(val_18), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_21) == 0))) {
                        u32 val_22 = (val_17 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_21), 0xc, 0x1006db70u);
                        detail::writeField<u32>(detail::globalPtr(res_21), 0x0, val_22);
                        detail::writeField<u32>(detail::globalPtr(res_21), 0x4, 0x380000au);
                        detail::writeField<u8>(detail::globalPtr(res_21), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_23 = (0x10070000u + 0xffffdb98u);
                detail::writeField<u32>(detail::globalPtr(val_18), 0xc, val_23);
            } else {
                u32 res_24 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_24) == 0))) {
                    if (!((static_cast<s32>(res_24) == 0))) {
                        u32 val_25 = (val_17 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_24), 0xc, 0x1006db70u);
                        detail::writeField<u32>(detail::globalPtr(res_24), 0x0, val_25);
                        detail::writeField<u32>(detail::globalPtr(res_24), 0x4, 0x380000au);
                        detail::writeField<u8>(detail::globalPtr(res_24), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_26 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_26) == 0))) {
                            u32 val_27 = (val_17 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_26), 0xc, 0x1006db70u);
                            detail::writeField<u32>(detail::globalPtr(res_26), 0x0, val_27);
                            detail::writeField<u32>(detail::globalPtr(res_26), 0x4, 0x380000au);
                            detail::writeField<u8>(detail::globalPtr(res_26), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    u32 val_28 = (0x10070000u + 0xffffdb98u);
                    detail::writeField<u32>(detail::globalPtr(res_24), 0xc, val_28);
                }
            }
        }
        mval_1 = res_15;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02296d04, &action_HorseRideCancelCommand_HorseRideCancelCommand__02296d04);

ksys::act::ai::ActionBase*
action_HorseRideChargeCommand_HorseRideChargeCommand__022970f8(ksys::act::ai::ActionBase* self,
                                                               u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0229ac98u, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 val_4 = (detail::guestAddrOf(self) + 0x54u);
        u32 val_5 = (0x10070000u + 0xffffdd7cu);
        detail::writeField<u32>(self, 0xc, val_5);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                u32 val_29 = (val_3 + 0x3d4u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x1006dd20u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_29);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x3800006u);
                detail::writeField<u8>(detail::globalPtr(val_4), 0x8, static_cast<u8>(0x0u));
            } else {
                u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_30) == 0))) {
                    u32 val_31 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_30), 0xc, 0x1006dd20u);
                    detail::writeField<u32>(detail::globalPtr(res_30), 0x0, val_31);
                    detail::writeField<u32>(detail::globalPtr(res_30), 0x4, 0x3800006u);
                    detail::writeField<u8>(detail::globalPtr(res_30), 0x8, static_cast<u8>(0x0u));
                }
            }
            u32 val_32 = (0x10070000u + 0xffffdd58u);
            u32 val_33 = (val_4 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_32);
            if (!((static_cast<s32>(val_33) == 0))) {
                botw::abi::call<void>(0x030bb49cu, val_33);
                u32 val_35 = (val_33 + 0x3cu);
                if (!((static_cast<s32>(val_35) == 0))) {
                    botw::abi::call<void>(0x0378dca0u, val_35);
                } else {
                    u32 res_36 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_36) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, res_36);
                    }
                }
                detail::writeField<f32>(detail::globalPtr(val_33), 0x48, 0.0f);
            } else {
                u32 res_37 = botw::abi::call<u32>(0x0308e578u, 0x4cu);
                if (!((static_cast<s32>(res_37) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, res_37);
                    u32 val_39 = (res_37 + 0x3cu);
                    if (!((static_cast<s32>(val_39) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, val_39);
                    } else {
                        u32 res_40 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_40) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, res_40);
                        }
                    }
                    detail::writeField<f32>(detail::globalPtr(res_37), 0x48, 0.0f);
                }
            }
        } else {
            u32 res_41 = botw::abi::call<u32>(0x0308e578u, 0x5cu);
            if (!((static_cast<s32>(res_41) == 0))) {
                if (!((static_cast<s32>(res_41) == 0))) {
                    u32 val_65 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_41), 0xc, 0x1006dd20u);
                    detail::writeField<u32>(detail::globalPtr(res_41), 0x0, val_65);
                    detail::writeField<u32>(detail::globalPtr(res_41), 0x4, 0x3800006u);
                    detail::writeField<u8>(detail::globalPtr(res_41), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_66 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_66) == 0))) {
                        u32 val_67 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_66), 0xc, 0x1006dd20u);
                        detail::writeField<u32>(detail::globalPtr(res_66), 0x0, val_67);
                        detail::writeField<u32>(detail::globalPtr(res_66), 0x4, 0x3800006u);
                        detail::writeField<u8>(detail::globalPtr(res_66), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_68 = (0x10070000u + 0xffffdd58u);
                u32 val_69 = (res_41 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(res_41), 0xc, val_68);
                if (!((static_cast<s32>(val_69) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, val_69);
                    u32 val_71 = (val_69 + 0x3cu);
                    if (!((static_cast<s32>(val_71) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, val_71);
                    } else {
                        u32 res_72 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_72) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, res_72);
                        }
                    }
                    detail::writeField<f32>(detail::globalPtr(val_69), 0x48, 0.0f);
                } else {
                    u32 res_73 = botw::abi::call<u32>(0x0308e578u, 0x4cu);
                    if (!((static_cast<s32>(res_73) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, res_73);
                        u32 val_75 = (res_73 + 0x3cu);
                        if (!((static_cast<s32>(val_75) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, val_75);
                        } else {
                            u32 res_76 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_76) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, res_76);
                            }
                        }
                        detail::writeField<f32>(detail::globalPtr(res_73), 0x48, 0.0f);
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_77 = botw::abi::call<u32>(0x0308e578u, 0xb0u);
        if (!((static_cast<s32>(res_77) == 0))) {
            botw::abi::call<void>(0x0229ac98u, res_77, param_u1);
            u32 val_79 = detail::readField<u32>(detail::globalPtr(res_77), 0x0);
            u32 val_80 = (res_77 + 0x54u);
            u32 val_81 = (0x10070000u + 0xffffdd7cu);
            detail::writeField<u32>(detail::globalPtr(res_77), 0xc, val_81);
            if (!((static_cast<s32>(val_80) == 0))) {
                if (!((static_cast<s32>(val_80) == 0))) {
                    u32 val_105 = (val_79 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_80), 0xc, 0x1006dd20u);
                    detail::writeField<u32>(detail::globalPtr(val_80), 0x0, val_105);
                    detail::writeField<u32>(detail::globalPtr(val_80), 0x4, 0x3800006u);
                    detail::writeField<u8>(detail::globalPtr(val_80), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_106 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_106) == 0))) {
                        u32 val_107 = (val_79 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_106), 0xc, 0x1006dd20u);
                        detail::writeField<u32>(detail::globalPtr(res_106), 0x0, val_107);
                        detail::writeField<u32>(detail::globalPtr(res_106), 0x4, 0x3800006u);
                        detail::writeField<u8>(detail::globalPtr(res_106), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_108 = (0x10070000u + 0xffffdd58u);
                u32 val_109 = (val_80 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0xc, val_108);
                if (!((static_cast<s32>(val_109) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, val_109);
                    u32 val_111 = (val_109 + 0x3cu);
                    if (!((static_cast<s32>(val_111) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, val_111);
                    } else {
                        u32 res_112 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_112) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, res_112);
                        }
                    }
                    detail::writeField<f32>(detail::globalPtr(val_109), 0x48, 0.0f);
                } else {
                    u32 res_113 = botw::abi::call<u32>(0x0308e578u, 0x4cu);
                    if (!((static_cast<s32>(res_113) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, res_113);
                        u32 val_115 = (res_113 + 0x3cu);
                        if (!((static_cast<s32>(val_115) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, val_115);
                        } else {
                            u32 res_116 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_116) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, res_116);
                            }
                        }
                        detail::writeField<f32>(detail::globalPtr(res_113), 0x48, 0.0f);
                    }
                }
            } else {
                u32 res_117 = botw::abi::call<u32>(0x0308e578u, 0x5cu);
                if (!((static_cast<s32>(res_117) == 0))) {
                    if (!((static_cast<s32>(res_117) == 0))) {
                        u32 val_141 = (val_79 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_117), 0xc, 0x1006dd20u);
                        detail::writeField<u32>(detail::globalPtr(res_117), 0x0, val_141);
                        detail::writeField<u32>(detail::globalPtr(res_117), 0x4, 0x3800006u);
                        detail::writeField<u8>(detail::globalPtr(res_117), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_142 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_142) == 0))) {
                            u32 val_143 = (val_79 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_142), 0xc, 0x1006dd20u);
                            detail::writeField<u32>(detail::globalPtr(res_142), 0x0, val_143);
                            detail::writeField<u32>(detail::globalPtr(res_142), 0x4, 0x3800006u);
                            detail::writeField<u8>(detail::globalPtr(res_142), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    u32 val_144 = (0x10070000u + 0xffffdd58u);
                    u32 val_145 = (res_117 + 0x10u);
                    detail::writeField<u32>(detail::globalPtr(res_117), 0xc, val_144);
                    if (!((static_cast<s32>(val_145) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, val_145);
                        u32 val_147 = (val_145 + 0x3cu);
                        if (!((static_cast<s32>(val_147) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, val_147);
                        } else {
                            u32 res_148 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_148) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, res_148);
                            }
                        }
                        detail::writeField<f32>(detail::globalPtr(val_145), 0x48, 0.0f);
                    } else {
                        u32 res_149 = botw::abi::call<u32>(0x0308e578u, 0x4cu);
                        if (!((static_cast<s32>(res_149) == 0))) {
                            botw::abi::call<void>(0x030bb49cu, res_149);
                            u32 val_151 = (res_149 + 0x3cu);
                            if (!((static_cast<s32>(val_151) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, val_151);
                            } else {
                                u32 res_152 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                                if (!((static_cast<s32>(res_152) == 0))) {
                                    botw::abi::call<void>(0x0378dca0u, res_152);
                                }
                            }
                            detail::writeField<f32>(detail::globalPtr(res_149), 0x48, 0.0f);
                        }
                    }
                }
            }
        }
        mval_1 = res_77;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x022970f8, &action_HorseRideChargeCommand_HorseRideChargeCommand__022970f8);

ksys::act::ai::ActionBase*
action_HorseRideChaseCommand_HorseRideChaseCommand__02297640(ksys::act::ai::ActionBase* self,
                                                             u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0229ac98u, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(self, 0xc, 0x1006df50u);
        u32 val_4 = (detail::guestAddrOf(self) + 0x58u);
        detail::writeField<u32>(self, 0x54, 0x0u);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                u32 val_28 = (val_3 + 0x3d4u);
                detail::writeField<u8>(detail::globalPtr(val_4), 0x8, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_28);
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x1006dee4u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x3800008u);
            } else {
                u32 res_29 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_29) == 0))) {
                    u32 val_30 = (val_3 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(res_29), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_29), 0x0, val_30);
                    detail::writeField<u32>(detail::globalPtr(res_29), 0xc, 0x1006dee4u);
                    detail::writeField<u32>(detail::globalPtr(res_29), 0x4, 0x3800008u);
                }
            }
            u32 val_31 = (0x10070000u + 0xffffdf1cu);
            u32 val_32 = (val_4 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_31);
            if (!((static_cast<s32>(val_32) == 0))) {
                botw::abi::call<void>(0x030bb49cu, val_32);
                u32 val_34 = (val_32 + 0x3cu);
                if (!((static_cast<s32>(val_34) == 0))) {
                    botw::abi::call<void>(0x0378dca0u, val_34);
                } else {
                    u32 res_35 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_35) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, res_35);
                    }
                }
                detail::writeField<f32>(detail::globalPtr(val_32), 0x48, 0.0f);
            } else {
                u32 res_36 = botw::abi::call<u32>(0x0308e578u, 0x4cu);
                if (!((static_cast<s32>(res_36) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, res_36);
                    u32 val_38 = (res_36 + 0x3cu);
                    if (!((static_cast<s32>(val_38) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, val_38);
                    } else {
                        u32 res_39 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_39) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, res_39);
                        }
                    }
                    detail::writeField<f32>(detail::globalPtr(res_36), 0x48, 0.0f);
                }
            }
        } else {
            u32 res_40 = botw::abi::call<u32>(0x0308e578u, 0x5cu);
            if (!((static_cast<s32>(res_40) == 0))) {
                if (!((static_cast<s32>(res_40) == 0))) {
                    u32 val_64 = (val_3 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(res_40), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_40), 0x0, val_64);
                    detail::writeField<u32>(detail::globalPtr(res_40), 0xc, 0x1006dee4u);
                    detail::writeField<u32>(detail::globalPtr(res_40), 0x4, 0x3800008u);
                } else {
                    u32 res_65 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_65) == 0))) {
                        u32 val_66 = (val_3 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_65), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_65), 0x0, val_66);
                        detail::writeField<u32>(detail::globalPtr(res_65), 0xc, 0x1006dee4u);
                        detail::writeField<u32>(detail::globalPtr(res_65), 0x4, 0x3800008u);
                    }
                }
                u32 val_67 = (0x10070000u + 0xffffdf1cu);
                u32 val_68 = (res_40 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(res_40), 0xc, val_67);
                if (!((static_cast<s32>(val_68) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, val_68);
                    u32 val_70 = (val_68 + 0x3cu);
                    if (!((static_cast<s32>(val_70) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, val_70);
                    } else {
                        u32 res_71 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_71) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, res_71);
                        }
                    }
                    detail::writeField<f32>(detail::globalPtr(val_68), 0x48, 0.0f);
                } else {
                    u32 res_72 = botw::abi::call<u32>(0x0308e578u, 0x4cu);
                    if (!((static_cast<s32>(res_72) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, res_72);
                        u32 val_74 = (res_72 + 0x3cu);
                        if (!((static_cast<s32>(val_74) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, val_74);
                        } else {
                            u32 res_75 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_75) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, res_75);
                            }
                        }
                        detail::writeField<f32>(detail::globalPtr(res_72), 0x48, 0.0f);
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_76 = botw::abi::call<u32>(0x0308e578u, 0xb4u);
        if (!((static_cast<s32>(res_76) == 0))) {
            botw::abi::call<void>(0x0229ac98u, res_76, param_u1);
            u32 val_78 = detail::readField<u32>(detail::globalPtr(res_76), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_76), 0xc, 0x1006df50u);
            u32 val_79 = (res_76 + 0x58u);
            detail::writeField<u32>(detail::globalPtr(res_76), 0x54, 0x0u);
            if (!((static_cast<s32>(val_79) == 0))) {
                if (!((static_cast<s32>(val_79) == 0))) {
                    u32 val_103 = (val_78 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(val_79), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(val_79), 0x0, val_103);
                    detail::writeField<u32>(detail::globalPtr(val_79), 0xc, 0x1006dee4u);
                    detail::writeField<u32>(detail::globalPtr(val_79), 0x4, 0x3800008u);
                } else {
                    u32 res_104 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_104) == 0))) {
                        u32 val_105 = (val_78 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_104), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_104), 0x0, val_105);
                        detail::writeField<u32>(detail::globalPtr(res_104), 0xc, 0x1006dee4u);
                        detail::writeField<u32>(detail::globalPtr(res_104), 0x4, 0x3800008u);
                    }
                }
                u32 val_106 = (0x10070000u + 0xffffdf1cu);
                u32 val_107 = (val_79 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(val_79), 0xc, val_106);
                if (!((static_cast<s32>(val_107) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, val_107);
                    u32 val_109 = (val_107 + 0x3cu);
                    if (!((static_cast<s32>(val_109) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, val_109);
                    } else {
                        u32 res_110 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_110) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, res_110);
                        }
                    }
                    detail::writeField<f32>(detail::globalPtr(val_107), 0x48, 0.0f);
                } else {
                    u32 res_111 = botw::abi::call<u32>(0x0308e578u, 0x4cu);
                    if (!((static_cast<s32>(res_111) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, res_111);
                        u32 val_113 = (res_111 + 0x3cu);
                        if (!((static_cast<s32>(val_113) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, val_113);
                        } else {
                            u32 res_114 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_114) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, res_114);
                            }
                        }
                        detail::writeField<f32>(detail::globalPtr(res_111), 0x48, 0.0f);
                    }
                }
            } else {
                u32 res_115 = botw::abi::call<u32>(0x0308e578u, 0x5cu);
                if (!((static_cast<s32>(res_115) == 0))) {
                    if (!((static_cast<s32>(res_115) == 0))) {
                        u32 val_139 = (val_78 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_115), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_115), 0x0, val_139);
                        detail::writeField<u32>(detail::globalPtr(res_115), 0xc, 0x1006dee4u);
                        detail::writeField<u32>(detail::globalPtr(res_115), 0x4, 0x3800008u);
                    } else {
                        u32 res_140 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_140) == 0))) {
                            u32 val_141 = (val_78 + 0x3d4u);
                            detail::writeField<u8>(detail::globalPtr(res_140), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_140), 0x0, val_141);
                            detail::writeField<u32>(detail::globalPtr(res_140), 0xc, 0x1006dee4u);
                            detail::writeField<u32>(detail::globalPtr(res_140), 0x4, 0x3800008u);
                        }
                    }
                    u32 val_142 = (0x10070000u + 0xffffdf1cu);
                    u32 val_143 = (res_115 + 0x10u);
                    detail::writeField<u32>(detail::globalPtr(res_115), 0xc, val_142);
                    if (!((static_cast<s32>(val_143) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, val_143);
                        u32 val_145 = (val_143 + 0x3cu);
                        if (!((static_cast<s32>(val_145) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, val_145);
                        } else {
                            u32 res_146 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_146) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, res_146);
                            }
                        }
                        detail::writeField<f32>(detail::globalPtr(val_143), 0x48, 0.0f);
                    } else {
                        u32 res_147 = botw::abi::call<u32>(0x0308e578u, 0x4cu);
                        if (!((static_cast<s32>(res_147) == 0))) {
                            botw::abi::call<void>(0x030bb49cu, res_147);
                            u32 val_149 = (res_147 + 0x3cu);
                            if (!((static_cast<s32>(val_149) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, val_149);
                            } else {
                                u32 res_150 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                                if (!((static_cast<s32>(res_150) == 0))) {
                                    botw::abi::call<void>(0x0378dca0u, res_150);
                                }
                            }
                            detail::writeField<f32>(detail::globalPtr(res_147), 0x48, 0.0f);
                        }
                    }
                }
            }
        }
        mval_1 = res_76;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02297640, &action_HorseRideChaseCommand_HorseRideChaseCommand__02297640);

ksys::act::ai::ActionBase* action_HorseRideDynSetGearCommand_HorseRideDynSetGearCommand__022980d4(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02297c08u, self, param_u1);
        detail::writeField<u32>(self, 0xc, 0x1006e2b8u);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 val_4 = (detail::guestAddrOf(self) + 0x30u);
        detail::writeField<u32>(self, 0x2c, 0x0u);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                if (!((static_cast<s32>(val_4) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x1006e238u);
                    detail::writeField<u8>(detail::globalPtr(val_4), 0x8, static_cast<u8>(0x0u));
                    u32 val_74 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x380000bu);
                    detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_74);
                } else {
                    u32 res_75 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_75) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_75), 0xc, 0x1006e238u);
                        detail::writeField<u8>(detail::globalPtr(res_75), 0x8,
                                               static_cast<u8>(0x0u));
                        u32 val_76 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_75), 0x4, 0x380000bu);
                        detail::writeField<u32>(detail::globalPtr(res_75), 0x0, val_76);
                    }
                }
                u32 val_77 = (0x10070000u + 0xffffe250u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_77);
            } else {
                u32 res_78 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_78) == 0))) {
                    if (!((static_cast<s32>(res_78) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_78), 0xc, 0x1006e238u);
                        detail::writeField<u8>(detail::globalPtr(res_78), 0x8,
                                               static_cast<u8>(0x0u));
                        u32 val_102 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x4, 0x380000bu);
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x0, val_102);
                    } else {
                        u32 res_103 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_103) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_103), 0xc, 0x1006e238u);
                            detail::writeField<u8>(detail::globalPtr(res_103), 0x8,
                                                   static_cast<u8>(0x0u));
                            u32 val_104 = (val_3 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_103), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_103), 0x0, val_104);
                        }
                    }
                    u32 val_105 = (0x10070000u + 0xffffe250u);
                    detail::writeField<u32>(detail::globalPtr(res_78), 0xc, val_105);
                }
            }
            detail::writeField<u32>(detail::globalPtr(val_4), 0x10, 0x0u);
            u32 val_106 = (0x10070000u + 0xffffe268u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_106);
        } else {
            u32 res_107 = botw::abi::call<u32>(0x0308e578u, 0x14u);
            if (!((static_cast<s32>(res_107) == 0))) {
                if (!((static_cast<s32>(res_107) == 0))) {
                    if (!((static_cast<s32>(res_107) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_107), 0xc, 0x1006e238u);
                        detail::writeField<u8>(detail::globalPtr(res_107), 0x8,
                                               static_cast<u8>(0x0u));
                        u32 val_154 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_107), 0x4, 0x380000bu);
                        detail::writeField<u32>(detail::globalPtr(res_107), 0x0, val_154);
                    } else {
                        u32 res_155 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_155) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_155), 0xc, 0x1006e238u);
                            detail::writeField<u8>(detail::globalPtr(res_155), 0x8,
                                                   static_cast<u8>(0x0u));
                            u32 val_156 = (val_3 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_155), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_155), 0x0, val_156);
                        }
                    }
                    u32 val_157 = (0x10070000u + 0xffffe250u);
                    detail::writeField<u32>(detail::globalPtr(res_107), 0xc, val_157);
                } else {
                    u32 res_158 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_158) == 0))) {
                        if (!((static_cast<s32>(res_158) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_158), 0xc, 0x1006e238u);
                            detail::writeField<u8>(detail::globalPtr(res_158), 0x8,
                                                   static_cast<u8>(0x0u));
                            u32 val_182 = (val_3 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_158), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_158), 0x0, val_182);
                        } else {
                            u32 res_183 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!((static_cast<s32>(res_183) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_183), 0xc,
                                                        0x1006e238u);
                                detail::writeField<u8>(detail::globalPtr(res_183), 0x8,
                                                       static_cast<u8>(0x0u));
                                u32 val_184 = (val_3 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_183), 0x4,
                                                        0x380000bu);
                                detail::writeField<u32>(detail::globalPtr(res_183), 0x0, val_184);
                            }
                        }
                        u32 val_185 = (0x10070000u + 0xffffe250u);
                        detail::writeField<u32>(detail::globalPtr(res_158), 0xc, val_185);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_107), 0x10, 0x0u);
                u32 val_186 = (0x10070000u + 0xffffe268u);
                detail::writeField<u32>(detail::globalPtr(res_107), 0xc, val_186);
            }
        }
        u32 val_187 = (detail::guestAddrOf(self) + 0x44u);
        u32 val_188 = detail::readField<u32>(self, 0x0);
        if (!((static_cast<s32>(val_187) == 0))) {
            if (!((static_cast<s32>(val_187) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_187), 0xc, 0x1006e238u);
                detail::writeField<u8>(detail::globalPtr(val_187), 0x8, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(val_187), 0x4, 0x380000cu);
                u32 val_189 = (val_188 + 0x3d4u);
                detail::writeField<u32>(detail::globalPtr(val_187), 0x0, val_189);
            } else {
                u32 res_190 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_190) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_190), 0xc, 0x1006e238u);
                    detail::writeField<u8>(detail::globalPtr(res_190), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_190), 0x4, 0x380000cu);
                    u32 val_191 = (val_188 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_190), 0x0, val_191);
                }
            }
            u32 val_192 = (0x10070000u + 0xffffe290u);
            detail::writeField<u32>(detail::globalPtr(val_187), 0xc, val_192);
        } else {
            u32 res_193 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_193) == 0))) {
                if (!((static_cast<s32>(res_193) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_193), 0xc, 0x1006e238u);
                    detail::writeField<u8>(detail::globalPtr(res_193), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_193), 0x4, 0x380000cu);
                    u32 val_194 = (val_188 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_193), 0x0, val_194);
                } else {
                    u32 res_195 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_195) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_195), 0xc, 0x1006e238u);
                        detail::writeField<u8>(detail::globalPtr(res_195), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_195), 0x4, 0x380000cu);
                        u32 val_196 = (val_188 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_195), 0x0, val_196);
                    }
                }
                u32 val_197 = (0x10070000u + 0xffffe290u);
                detail::writeField<u32>(detail::globalPtr(res_193), 0xc, val_197);
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_198 = botw::abi::call<u32>(0x0308e578u, 0x54u);
        if (!((static_cast<s32>(res_198) == 0))) {
            botw::abi::call<void>(0x02297c08u, res_198, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_198), 0xc, 0x1006e2b8u);
            u32 val_200 = detail::readField<u32>(detail::globalPtr(res_198), 0x0);
            u32 val_201 = (res_198 + 0x30u);
            detail::writeField<u32>(detail::globalPtr(res_198), 0x2c, 0x0u);
            if (!((static_cast<s32>(val_201) == 0))) {
                if (!((static_cast<s32>(val_201) == 0))) {
                    if (!((static_cast<s32>(val_201) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_201), 0xc, 0x1006e238u);
                        detail::writeField<u8>(detail::globalPtr(val_201), 0x8,
                                               static_cast<u8>(0x0u));
                        u32 val_271 = (val_200 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(val_201), 0x4, 0x380000bu);
                        detail::writeField<u32>(detail::globalPtr(val_201), 0x0, val_271);
                    } else {
                        u32 res_272 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_272) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_272), 0xc, 0x1006e238u);
                            detail::writeField<u8>(detail::globalPtr(res_272), 0x8,
                                                   static_cast<u8>(0x0u));
                            u32 val_273 = (val_200 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_272), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_272), 0x0, val_273);
                        }
                    }
                    u32 val_274 = (0x10070000u + 0xffffe250u);
                    detail::writeField<u32>(detail::globalPtr(val_201), 0xc, val_274);
                } else {
                    u32 res_275 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_275) == 0))) {
                        if (!((static_cast<s32>(res_275) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_275), 0xc, 0x1006e238u);
                            detail::writeField<u8>(detail::globalPtr(res_275), 0x8,
                                                   static_cast<u8>(0x0u));
                            u32 val_299 = (val_200 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_275), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_275), 0x0, val_299);
                        } else {
                            u32 res_300 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!((static_cast<s32>(res_300) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_300), 0xc,
                                                        0x1006e238u);
                                detail::writeField<u8>(detail::globalPtr(res_300), 0x8,
                                                       static_cast<u8>(0x0u));
                                u32 val_301 = (val_200 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_300), 0x4,
                                                        0x380000bu);
                                detail::writeField<u32>(detail::globalPtr(res_300), 0x0, val_301);
                            }
                        }
                        u32 val_302 = (0x10070000u + 0xffffe250u);
                        detail::writeField<u32>(detail::globalPtr(res_275), 0xc, val_302);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_201), 0x10, 0x0u);
                u32 val_303 = (0x10070000u + 0xffffe268u);
                detail::writeField<u32>(detail::globalPtr(val_201), 0xc, val_303);
            } else {
                u32 res_304 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!((static_cast<s32>(res_304) == 0))) {
                    if (!((static_cast<s32>(res_304) == 0))) {
                        if (!((static_cast<s32>(res_304) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_304), 0xc, 0x1006e238u);
                            detail::writeField<u8>(detail::globalPtr(res_304), 0x8,
                                                   static_cast<u8>(0x0u));
                            u32 val_351 = (val_200 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_304), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_304), 0x0, val_351);
                        } else {
                            u32 res_352 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!((static_cast<s32>(res_352) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_352), 0xc,
                                                        0x1006e238u);
                                detail::writeField<u8>(detail::globalPtr(res_352), 0x8,
                                                       static_cast<u8>(0x0u));
                                u32 val_353 = (val_200 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_352), 0x4,
                                                        0x380000bu);
                                detail::writeField<u32>(detail::globalPtr(res_352), 0x0, val_353);
                            }
                        }
                        u32 val_354 = (0x10070000u + 0xffffe250u);
                        detail::writeField<u32>(detail::globalPtr(res_304), 0xc, val_354);
                    } else {
                        u32 res_355 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_355) == 0))) {
                            if (!((static_cast<s32>(res_355) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_355), 0xc,
                                                        0x1006e238u);
                                detail::writeField<u8>(detail::globalPtr(res_355), 0x8,
                                                       static_cast<u8>(0x0u));
                                u32 val_379 = (val_200 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_355), 0x4,
                                                        0x380000bu);
                                detail::writeField<u32>(detail::globalPtr(res_355), 0x0, val_379);
                            } else {
                                u32 res_380 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                                if (!((static_cast<s32>(res_380) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_380), 0xc,
                                                            0x1006e238u);
                                    detail::writeField<u8>(detail::globalPtr(res_380), 0x8,
                                                           static_cast<u8>(0x0u));
                                    u32 val_381 = (val_200 + 0x3d4u);
                                    detail::writeField<u32>(detail::globalPtr(res_380), 0x4,
                                                            0x380000bu);
                                    detail::writeField<u32>(detail::globalPtr(res_380), 0x0,
                                                            val_381);
                                }
                            }
                            u32 val_382 = (0x10070000u + 0xffffe250u);
                            detail::writeField<u32>(detail::globalPtr(res_355), 0xc, val_382);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_304), 0x10, 0x0u);
                    u32 val_383 = (0x10070000u + 0xffffe268u);
                    detail::writeField<u32>(detail::globalPtr(res_304), 0xc, val_383);
                }
            }
            u32 val_384 = (res_198 + 0x44u);
            u32 val_385 = detail::readField<u32>(detail::globalPtr(res_198), 0x0);
            if (!((static_cast<s32>(val_384) == 0))) {
                if (!((static_cast<s32>(val_384) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_384), 0xc, 0x1006e238u);
                    detail::writeField<u8>(detail::globalPtr(val_384), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(val_384), 0x4, 0x380000cu);
                    u32 val_386 = (val_385 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_384), 0x0, val_386);
                } else {
                    u32 res_387 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_387) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_387), 0xc, 0x1006e238u);
                        detail::writeField<u8>(detail::globalPtr(res_387), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_387), 0x4, 0x380000cu);
                        u32 val_388 = (val_385 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_387), 0x0, val_388);
                    }
                }
                u32 val_389 = (0x10070000u + 0xffffe290u);
                detail::writeField<u32>(detail::globalPtr(val_384), 0xc, val_389);
            } else {
                u32 res_390 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_390) == 0))) {
                    if (!((static_cast<s32>(res_390) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_390), 0xc, 0x1006e238u);
                        detail::writeField<u8>(detail::globalPtr(res_390), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_390), 0x4, 0x380000cu);
                        u32 val_391 = (val_385 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_390), 0x0, val_391);
                    } else {
                        u32 res_392 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_392) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_392), 0xc, 0x1006e238u);
                            detail::writeField<u8>(detail::globalPtr(res_392), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_392), 0x4, 0x380000cu);
                            u32 val_393 = (val_385 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_392), 0x0, val_393);
                        }
                    }
                    u32 val_394 = (0x10070000u + 0xffffe290u);
                    detail::writeField<u32>(detail::globalPtr(res_390), 0xc, val_394);
                }
            }
        }
        mval_1 = res_198;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x022980d4, &action_HorseRideDynSetGearCommand_HorseRideDynSetGearCommand__022980d4);

ksys::act::ai::ActionBase*
action_HorseRideMoveToCommand_HorseRideMoveToCommand__02299928(ksys::act::ai::ActionBase* self,
                                                               u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0229ac98u, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 val_4 = (detail::guestAddrOf(self) + 0x54u);
        detail::writeField<u32>(self, 0xc, 0x1006e7b0u);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                if (!((static_cast<s32>(val_4) == 0))) {
                    u32 val_51 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x1006e740u);
                    detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_51);
                    detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x3800003u);
                    detail::writeField<u8>(detail::globalPtr(val_4), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_52 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_52) == 0))) {
                        u32 val_53 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_52), 0xc, 0x1006e740u);
                        detail::writeField<u32>(detail::globalPtr(res_52), 0x0, val_53);
                        detail::writeField<u32>(detail::globalPtr(res_52), 0x4, 0x3800003u);
                        detail::writeField<u8>(detail::globalPtr(res_52), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x1006e768u);
            } else {
                u32 res_54 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_54) == 0))) {
                    if (!((static_cast<s32>(res_54) == 0))) {
                        u32 val_78 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_54), 0xc, 0x1006e740u);
                        detail::writeField<u32>(detail::globalPtr(res_54), 0x0, val_78);
                        detail::writeField<u32>(detail::globalPtr(res_54), 0x4, 0x3800003u);
                        detail::writeField<u8>(detail::globalPtr(res_54), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_79 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_79) == 0))) {
                            u32 val_80 = (val_3 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_79), 0xc, 0x1006e740u);
                            detail::writeField<u32>(detail::globalPtr(res_79), 0x0, val_80);
                            detail::writeField<u32>(detail::globalPtr(res_79), 0x4, 0x3800003u);
                            detail::writeField<u8>(detail::globalPtr(res_79), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_54), 0xc, 0x1006e768u);
                }
            }
            u32 val_81 = (0x10070000u + 0xffffe780u);
            u32 val_82 = (val_4 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_81);
            if (!((static_cast<s32>(val_82) == 0))) {
                botw::abi::call<void>(0x030bb49cu, val_82);
            } else {
                u32 res_83 = botw::abi::call<u32>(0x0308e578u, 0x48u);
                if (!((static_cast<s32>(res_83) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, res_83);
                }
            }
        } else {
            u32 res_84 = botw::abi::call<u32>(0x0308e578u, 0x58u);
            if (!((static_cast<s32>(res_84) == 0))) {
                if (!((static_cast<s32>(res_84) == 0))) {
                    if (!((static_cast<s32>(res_84) == 0))) {
                        u32 val_131 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_84), 0xc, 0x1006e740u);
                        detail::writeField<u32>(detail::globalPtr(res_84), 0x0, val_131);
                        detail::writeField<u32>(detail::globalPtr(res_84), 0x4, 0x3800003u);
                        detail::writeField<u8>(detail::globalPtr(res_84), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_132 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_132) == 0))) {
                            u32 val_133 = (val_3 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_132), 0xc, 0x1006e740u);
                            detail::writeField<u32>(detail::globalPtr(res_132), 0x0, val_133);
                            detail::writeField<u32>(detail::globalPtr(res_132), 0x4, 0x3800003u);
                            detail::writeField<u8>(detail::globalPtr(res_132), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_84), 0xc, 0x1006e768u);
                } else {
                    u32 res_134 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_134) == 0))) {
                        if (!((static_cast<s32>(res_134) == 0))) {
                            u32 val_158 = (val_3 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_134), 0xc, 0x1006e740u);
                            detail::writeField<u32>(detail::globalPtr(res_134), 0x0, val_158);
                            detail::writeField<u32>(detail::globalPtr(res_134), 0x4, 0x3800003u);
                            detail::writeField<u8>(detail::globalPtr(res_134), 0x8,
                                                   static_cast<u8>(0x0u));
                        } else {
                            u32 res_159 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!((static_cast<s32>(res_159) == 0))) {
                                u32 val_160 = (val_3 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_159), 0xc,
                                                        0x1006e740u);
                                detail::writeField<u32>(detail::globalPtr(res_159), 0x0, val_160);
                                detail::writeField<u32>(detail::globalPtr(res_159), 0x4,
                                                        0x3800003u);
                                detail::writeField<u8>(detail::globalPtr(res_159), 0x8,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_134), 0xc, 0x1006e768u);
                    }
                }
                u32 val_161 = (0x10070000u + 0xffffe780u);
                u32 val_162 = (res_84 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(res_84), 0xc, val_161);
                if (!((static_cast<s32>(val_162) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, val_162);
                } else {
                    u32 res_163 = botw::abi::call<u32>(0x0308e578u, 0x48u);
                    if (!((static_cast<s32>(res_163) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, res_163);
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_164 = botw::abi::call<u32>(0x0308e578u, 0xacu);
        if (!((static_cast<s32>(res_164) == 0))) {
            botw::abi::call<void>(0x0229ac98u, res_164, param_u1);
            u32 val_166 = detail::readField<u32>(detail::globalPtr(res_164), 0x0);
            u32 val_167 = (res_164 + 0x54u);
            detail::writeField<u32>(detail::globalPtr(res_164), 0xc, 0x1006e7b0u);
            if (!((static_cast<s32>(val_167) == 0))) {
                if (!((static_cast<s32>(val_167) == 0))) {
                    if (!((static_cast<s32>(val_167) == 0))) {
                        u32 val_214 = (val_166 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(val_167), 0xc, 0x1006e740u);
                        detail::writeField<u32>(detail::globalPtr(val_167), 0x0, val_214);
                        detail::writeField<u32>(detail::globalPtr(val_167), 0x4, 0x3800003u);
                        detail::writeField<u8>(detail::globalPtr(val_167), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_215 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_215) == 0))) {
                            u32 val_216 = (val_166 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_215), 0xc, 0x1006e740u);
                            detail::writeField<u32>(detail::globalPtr(res_215), 0x0, val_216);
                            detail::writeField<u32>(detail::globalPtr(res_215), 0x4, 0x3800003u);
                            detail::writeField<u8>(detail::globalPtr(res_215), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(val_167), 0xc, 0x1006e768u);
                } else {
                    u32 res_217 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_217) == 0))) {
                        if (!((static_cast<s32>(res_217) == 0))) {
                            u32 val_241 = (val_166 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_217), 0xc, 0x1006e740u);
                            detail::writeField<u32>(detail::globalPtr(res_217), 0x0, val_241);
                            detail::writeField<u32>(detail::globalPtr(res_217), 0x4, 0x3800003u);
                            detail::writeField<u8>(detail::globalPtr(res_217), 0x8,
                                                   static_cast<u8>(0x0u));
                        } else {
                            u32 res_242 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!((static_cast<s32>(res_242) == 0))) {
                                u32 val_243 = (val_166 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_242), 0xc,
                                                        0x1006e740u);
                                detail::writeField<u32>(detail::globalPtr(res_242), 0x0, val_243);
                                detail::writeField<u32>(detail::globalPtr(res_242), 0x4,
                                                        0x3800003u);
                                detail::writeField<u8>(detail::globalPtr(res_242), 0x8,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_217), 0xc, 0x1006e768u);
                    }
                }
                u32 val_244 = (0x10070000u + 0xffffe780u);
                u32 val_245 = (val_167 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(val_167), 0xc, val_244);
                if (!((static_cast<s32>(val_245) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, val_245);
                } else {
                    u32 res_246 = botw::abi::call<u32>(0x0308e578u, 0x48u);
                    if (!((static_cast<s32>(res_246) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, res_246);
                    }
                }
            } else {
                u32 res_247 = botw::abi::call<u32>(0x0308e578u, 0x58u);
                if (!((static_cast<s32>(res_247) == 0))) {
                    if (!((static_cast<s32>(res_247) == 0))) {
                        if (!((static_cast<s32>(res_247) == 0))) {
                            u32 val_294 = (val_166 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_247), 0xc, 0x1006e740u);
                            detail::writeField<u32>(detail::globalPtr(res_247), 0x0, val_294);
                            detail::writeField<u32>(detail::globalPtr(res_247), 0x4, 0x3800003u);
                            detail::writeField<u8>(detail::globalPtr(res_247), 0x8,
                                                   static_cast<u8>(0x0u));
                        } else {
                            u32 res_295 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!((static_cast<s32>(res_295) == 0))) {
                                u32 val_296 = (val_166 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_295), 0xc,
                                                        0x1006e740u);
                                detail::writeField<u32>(detail::globalPtr(res_295), 0x0, val_296);
                                detail::writeField<u32>(detail::globalPtr(res_295), 0x4,
                                                        0x3800003u);
                                detail::writeField<u8>(detail::globalPtr(res_295), 0x8,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_247), 0xc, 0x1006e768u);
                    } else {
                        u32 res_297 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_297) == 0))) {
                            if (!((static_cast<s32>(res_297) == 0))) {
                                u32 val_321 = (val_166 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_297), 0xc,
                                                        0x1006e740u);
                                detail::writeField<u32>(detail::globalPtr(res_297), 0x0, val_321);
                                detail::writeField<u32>(detail::globalPtr(res_297), 0x4,
                                                        0x3800003u);
                                detail::writeField<u8>(detail::globalPtr(res_297), 0x8,
                                                       static_cast<u8>(0x0u));
                            } else {
                                u32 res_322 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                                if (!((static_cast<s32>(res_322) == 0))) {
                                    u32 val_323 = (val_166 + 0x3d4u);
                                    detail::writeField<u32>(detail::globalPtr(res_322), 0xc,
                                                            0x1006e740u);
                                    detail::writeField<u32>(detail::globalPtr(res_322), 0x0,
                                                            val_323);
                                    detail::writeField<u32>(detail::globalPtr(res_322), 0x4,
                                                            0x3800003u);
                                    detail::writeField<u8>(detail::globalPtr(res_322), 0x8,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_297), 0xc, 0x1006e768u);
                        }
                    }
                    u32 val_324 = (0x10070000u + 0xffffe780u);
                    u32 val_325 = (res_247 + 0x10u);
                    detail::writeField<u32>(detail::globalPtr(res_247), 0xc, val_324);
                    if (!((static_cast<s32>(val_325) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, val_325);
                    } else {
                        u32 res_326 = botw::abi::call<u32>(0x0308e578u, 0x48u);
                        if (!((static_cast<s32>(res_326) == 0))) {
                            botw::abi::call<void>(0x030bb49cu, res_326);
                        }
                    }
                }
            }
        }
        mval_1 = res_164;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02299928, &action_HorseRideMoveToCommand_HorseRideMoveToCommand__02299928);

ksys::act::ai::ActionBase*
action_HorseRideSearch_HorseRideSearch__0229a828(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02296790u, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x18u);
        detail::writeField<u32>(self, 0xc, 0x1006ed44u);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_3), 0x0, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
        } else {
            u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_27) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_27), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_27), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_27), 0x4, 0.0f);
            }
        }
        u32 val_28 = (detail::guestAddrOf(self) + 0x24u);
        u32 val_29 = detail::readField<u32>(self, 0x0);
        if (!((static_cast<s32>(val_28) == 0))) {
            if (!((static_cast<s32>(val_28) == 0))) {
                u32 val_30 = (val_29 + 0x3d4u);
                detail::writeField<u32>(detail::globalPtr(val_28), 0xc, 0x1006ece0u);
                detail::writeField<u32>(detail::globalPtr(val_28), 0x0, val_30);
                detail::writeField<u32>(detail::globalPtr(val_28), 0x4, 0x3800007u);
                detail::writeField<u8>(detail::globalPtr(val_28), 0x8, static_cast<u8>(0x0u));
            } else {
                u32 res_31 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_31) == 0))) {
                    u32 val_32 = (val_29 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_31), 0xc, 0x1006ece0u);
                    detail::writeField<u32>(detail::globalPtr(res_31), 0x0, val_32);
                    detail::writeField<u32>(detail::globalPtr(res_31), 0x4, 0x3800007u);
                    detail::writeField<u8>(detail::globalPtr(res_31), 0x8, static_cast<u8>(0x0u));
                }
            }
            u32 val_33 = (0x10070000u + 0xffffed08u);
            detail::writeField<u32>(detail::globalPtr(val_28), 0xc, val_33);
        } else {
            u32 res_34 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_34) == 0))) {
                if (!((static_cast<s32>(res_34) == 0))) {
                    u32 val_35 = (val_29 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_34), 0xc, 0x1006ece0u);
                    detail::writeField<u32>(detail::globalPtr(res_34), 0x0, val_35);
                    detail::writeField<u32>(detail::globalPtr(res_34), 0x4, 0x3800007u);
                    detail::writeField<u8>(detail::globalPtr(res_34), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_36 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_36) == 0))) {
                        u32 val_37 = (val_29 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_36), 0xc, 0x1006ece0u);
                        detail::writeField<u32>(detail::globalPtr(res_36), 0x0, val_37);
                        detail::writeField<u32>(detail::globalPtr(res_36), 0x4, 0x3800007u);
                        detail::writeField<u8>(detail::globalPtr(res_36), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_38 = (0x10070000u + 0xffffed08u);
                detail::writeField<u32>(detail::globalPtr(res_34), 0xc, val_38);
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_39 = botw::abi::call<u32>(0x0308e578u, 0x34u);
        if (!((static_cast<s32>(res_39) == 0))) {
            botw::abi::call<void>(0x02296790u, res_39, param_u1);
            u32 val_41 = (res_39 + 0x18u);
            detail::writeField<u32>(detail::globalPtr(res_39), 0xc, 0x1006ed44u);
            if (!((static_cast<s32>(val_41) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_41), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_41), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_41), 0x4, 0.0f);
            } else {
                u32 res_65 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_65) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_65), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_65), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_65), 0x4, 0.0f);
                }
            }
            u32 val_66 = (res_39 + 0x24u);
            u32 val_67 = detail::readField<u32>(detail::globalPtr(res_39), 0x0);
            if (!((static_cast<s32>(val_66) == 0))) {
                if (!((static_cast<s32>(val_66) == 0))) {
                    u32 val_68 = (val_67 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_66), 0xc, 0x1006ece0u);
                    detail::writeField<u32>(detail::globalPtr(val_66), 0x0, val_68);
                    detail::writeField<u32>(detail::globalPtr(val_66), 0x4, 0x3800007u);
                    detail::writeField<u8>(detail::globalPtr(val_66), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_69 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_69) == 0))) {
                        u32 val_70 = (val_67 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_69), 0xc, 0x1006ece0u);
                        detail::writeField<u32>(detail::globalPtr(res_69), 0x0, val_70);
                        detail::writeField<u32>(detail::globalPtr(res_69), 0x4, 0x3800007u);
                        detail::writeField<u8>(detail::globalPtr(res_69), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_71 = (0x10070000u + 0xffffed08u);
                detail::writeField<u32>(detail::globalPtr(val_66), 0xc, val_71);
            } else {
                u32 res_72 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_72) == 0))) {
                    if (!((static_cast<s32>(res_72) == 0))) {
                        u32 val_73 = (val_67 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_72), 0xc, 0x1006ece0u);
                        detail::writeField<u32>(detail::globalPtr(res_72), 0x0, val_73);
                        detail::writeField<u32>(detail::globalPtr(res_72), 0x4, 0x3800007u);
                        detail::writeField<u8>(detail::globalPtr(res_72), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_74 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_74) == 0))) {
                            u32 val_75 = (val_67 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_74), 0xc, 0x1006ece0u);
                            detail::writeField<u32>(detail::globalPtr(res_74), 0x0, val_75);
                            detail::writeField<u32>(detail::globalPtr(res_74), 0x4, 0x3800007u);
                            detail::writeField<u8>(detail::globalPtr(res_74), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    u32 val_76 = (0x10070000u + 0xffffed08u);
                    detail::writeField<u32>(detail::globalPtr(res_72), 0xc, val_76);
                }
            }
        }
        mval_1 = res_39;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0229a828, &action_HorseRideSearch_HorseRideSearch__0229a828);

ksys::act::ai::ActionBase*
action_HorseRideStopCommand_HorseRideStopCommand__0229c14c(ksys::act::ai::ActionBase* self,
                                                           u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02297c08u, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 val_4 = (detail::guestAddrOf(self) + 0x2cu);
        u32 val_5 = (0x10070000u + 0xfffff304u);
        detail::writeField<u32>(self, 0xc, val_5);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                u32 val_6 = (val_3 + 0x3d4u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x1006f2bcu);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_6);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x3800007u);
                detail::writeField<u8>(detail::globalPtr(val_4), 0x8, static_cast<u8>(0x0u));
            } else {
                u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_7) == 0))) {
                    u32 val_8 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x1006f2bcu);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0x0, val_8);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0x4, 0x3800007u);
                    detail::writeField<u8>(detail::globalPtr(res_7), 0x8, static_cast<u8>(0x0u));
                }
            }
            u32 val_9 = (0x10070000u + 0xfffff2e4u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_9);
        } else {
            u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_10) == 0))) {
                if (!((static_cast<s32>(res_10) == 0))) {
                    u32 val_11 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x1006f2bcu);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x0, val_11);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x3800007u);
                    detail::writeField<u8>(detail::globalPtr(res_10), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_12) == 0))) {
                        u32 val_13 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0xc, 0x1006f2bcu);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x0, val_13);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x3800007u);
                        detail::writeField<u8>(detail::globalPtr(res_12), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_14 = (0x10070000u + 0xfffff2e4u);
                detail::writeField<u32>(detail::globalPtr(res_10), 0xc, val_14);
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0x3cu);
        if (!((static_cast<s32>(res_15) == 0))) {
            botw::abi::call<void>(0x02297c08u, res_15, param_u1);
            u32 val_17 = detail::readField<u32>(detail::globalPtr(res_15), 0x0);
            u32 val_18 = (res_15 + 0x2cu);
            u32 val_19 = (0x10070000u + 0xfffff304u);
            detail::writeField<u32>(detail::globalPtr(res_15), 0xc, val_19);
            if (!((static_cast<s32>(val_18) == 0))) {
                if (!((static_cast<s32>(val_18) == 0))) {
                    u32 val_20 = (val_17 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_18), 0xc, 0x1006f2bcu);
                    detail::writeField<u32>(detail::globalPtr(val_18), 0x0, val_20);
                    detail::writeField<u32>(detail::globalPtr(val_18), 0x4, 0x3800007u);
                    detail::writeField<u8>(detail::globalPtr(val_18), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_21) == 0))) {
                        u32 val_22 = (val_17 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_21), 0xc, 0x1006f2bcu);
                        detail::writeField<u32>(detail::globalPtr(res_21), 0x0, val_22);
                        detail::writeField<u32>(detail::globalPtr(res_21), 0x4, 0x3800007u);
                        detail::writeField<u8>(detail::globalPtr(res_21), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_23 = (0x10070000u + 0xfffff2e4u);
                detail::writeField<u32>(detail::globalPtr(val_18), 0xc, val_23);
            } else {
                u32 res_24 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_24) == 0))) {
                    if (!((static_cast<s32>(res_24) == 0))) {
                        u32 val_25 = (val_17 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_24), 0xc, 0x1006f2bcu);
                        detail::writeField<u32>(detail::globalPtr(res_24), 0x0, val_25);
                        detail::writeField<u32>(detail::globalPtr(res_24), 0x4, 0x3800007u);
                        detail::writeField<u8>(detail::globalPtr(res_24), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_26 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_26) == 0))) {
                            u32 val_27 = (val_17 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_26), 0xc, 0x1006f2bcu);
                            detail::writeField<u32>(detail::globalPtr(res_26), 0x0, val_27);
                            detail::writeField<u32>(detail::globalPtr(res_26), 0x4, 0x3800007u);
                            detail::writeField<u8>(detail::globalPtr(res_26), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    u32 val_28 = (0x10070000u + 0xfffff2e4u);
                    detail::writeField<u32>(detail::globalPtr(res_24), 0xc, val_28);
                }
            }
        }
        mval_1 = res_15;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0229c14c, &action_HorseRideStopCommand_HorseRideStopCommand__0229c14c);

ksys::act::ai::ActionBase*
action_HorseRideTurnCommand_HorseRideTurnCommand__0229c540(ksys::act::ai::ActionBase* self,
                                                           u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02297c08u, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 val_4 = (detail::guestAddrOf(self) + 0x2cu);
        detail::writeField<u32>(self, 0xc, 0x1006f4d8u);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                if (!((static_cast<s32>(val_4) == 0))) {
                    u32 val_51 = (val_3 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x1006f46cu);
                    detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_51);
                    detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x3800005u);
                    detail::writeField<u8>(detail::globalPtr(val_4), 0x8, static_cast<u8>(0x0u));
                } else {
                    u32 res_52 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_52) == 0))) {
                        u32 val_53 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_52), 0xc, 0x1006f46cu);
                        detail::writeField<u32>(detail::globalPtr(res_52), 0x0, val_53);
                        detail::writeField<u32>(detail::globalPtr(res_52), 0x4, 0x3800005u);
                        detail::writeField<u8>(detail::globalPtr(res_52), 0x8,
                                               static_cast<u8>(0x0u));
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x1006f484u);
            } else {
                u32 res_54 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_54) == 0))) {
                    if (!((static_cast<s32>(res_54) == 0))) {
                        u32 val_78 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_54), 0xc, 0x1006f46cu);
                        detail::writeField<u32>(detail::globalPtr(res_54), 0x0, val_78);
                        detail::writeField<u32>(detail::globalPtr(res_54), 0x4, 0x3800005u);
                        detail::writeField<u8>(detail::globalPtr(res_54), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_79 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_79) == 0))) {
                            u32 val_80 = (val_3 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_79), 0xc, 0x1006f46cu);
                            detail::writeField<u32>(detail::globalPtr(res_79), 0x0, val_80);
                            detail::writeField<u32>(detail::globalPtr(res_79), 0x4, 0x3800005u);
                            detail::writeField<u8>(detail::globalPtr(res_79), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_54), 0xc, 0x1006f484u);
                }
            }
            u32 val_81 = (0x10070000u + 0xfffff49cu);
            u32 val_82 = (val_4 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_81);
            if (!((static_cast<s32>(val_82) == 0))) {
                botw::abi::call<void>(0x030bb49cu, val_82);
            } else {
                u32 res_83 = botw::abi::call<u32>(0x0308e578u, 0x48u);
                if (!((static_cast<s32>(res_83) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, res_83);
                }
            }
        } else {
            u32 res_84 = botw::abi::call<u32>(0x0308e578u, 0x58u);
            if (!((static_cast<s32>(res_84) == 0))) {
                if (!((static_cast<s32>(res_84) == 0))) {
                    if (!((static_cast<s32>(res_84) == 0))) {
                        u32 val_131 = (val_3 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_84), 0xc, 0x1006f46cu);
                        detail::writeField<u32>(detail::globalPtr(res_84), 0x0, val_131);
                        detail::writeField<u32>(detail::globalPtr(res_84), 0x4, 0x3800005u);
                        detail::writeField<u8>(detail::globalPtr(res_84), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_132 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_132) == 0))) {
                            u32 val_133 = (val_3 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_132), 0xc, 0x1006f46cu);
                            detail::writeField<u32>(detail::globalPtr(res_132), 0x0, val_133);
                            detail::writeField<u32>(detail::globalPtr(res_132), 0x4, 0x3800005u);
                            detail::writeField<u8>(detail::globalPtr(res_132), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_84), 0xc, 0x1006f484u);
                } else {
                    u32 res_134 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_134) == 0))) {
                        if (!((static_cast<s32>(res_134) == 0))) {
                            u32 val_158 = (val_3 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_134), 0xc, 0x1006f46cu);
                            detail::writeField<u32>(detail::globalPtr(res_134), 0x0, val_158);
                            detail::writeField<u32>(detail::globalPtr(res_134), 0x4, 0x3800005u);
                            detail::writeField<u8>(detail::globalPtr(res_134), 0x8,
                                                   static_cast<u8>(0x0u));
                        } else {
                            u32 res_159 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!((static_cast<s32>(res_159) == 0))) {
                                u32 val_160 = (val_3 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_159), 0xc,
                                                        0x1006f46cu);
                                detail::writeField<u32>(detail::globalPtr(res_159), 0x0, val_160);
                                detail::writeField<u32>(detail::globalPtr(res_159), 0x4,
                                                        0x3800005u);
                                detail::writeField<u8>(detail::globalPtr(res_159), 0x8,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_134), 0xc, 0x1006f484u);
                    }
                }
                u32 val_161 = (0x10070000u + 0xfffff49cu);
                u32 val_162 = (res_84 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(res_84), 0xc, val_161);
                if (!((static_cast<s32>(val_162) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, val_162);
                } else {
                    u32 res_163 = botw::abi::call<u32>(0x0308e578u, 0x48u);
                    if (!((static_cast<s32>(res_163) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, res_163);
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_164 = botw::abi::call<u32>(0x0308e578u, 0x84u);
        if (!((static_cast<s32>(res_164) == 0))) {
            botw::abi::call<void>(0x02297c08u, res_164, param_u1);
            u32 val_166 = detail::readField<u32>(detail::globalPtr(res_164), 0x0);
            u32 val_167 = (res_164 + 0x2cu);
            detail::writeField<u32>(detail::globalPtr(res_164), 0xc, 0x1006f4d8u);
            if (!((static_cast<s32>(val_167) == 0))) {
                if (!((static_cast<s32>(val_167) == 0))) {
                    if (!((static_cast<s32>(val_167) == 0))) {
                        u32 val_214 = (val_166 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(val_167), 0xc, 0x1006f46cu);
                        detail::writeField<u32>(detail::globalPtr(val_167), 0x0, val_214);
                        detail::writeField<u32>(detail::globalPtr(val_167), 0x4, 0x3800005u);
                        detail::writeField<u8>(detail::globalPtr(val_167), 0x8,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_215 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_215) == 0))) {
                            u32 val_216 = (val_166 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_215), 0xc, 0x1006f46cu);
                            detail::writeField<u32>(detail::globalPtr(res_215), 0x0, val_216);
                            detail::writeField<u32>(detail::globalPtr(res_215), 0x4, 0x3800005u);
                            detail::writeField<u8>(detail::globalPtr(res_215), 0x8,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(val_167), 0xc, 0x1006f484u);
                } else {
                    u32 res_217 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_217) == 0))) {
                        if (!((static_cast<s32>(res_217) == 0))) {
                            u32 val_241 = (val_166 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_217), 0xc, 0x1006f46cu);
                            detail::writeField<u32>(detail::globalPtr(res_217), 0x0, val_241);
                            detail::writeField<u32>(detail::globalPtr(res_217), 0x4, 0x3800005u);
                            detail::writeField<u8>(detail::globalPtr(res_217), 0x8,
                                                   static_cast<u8>(0x0u));
                        } else {
                            u32 res_242 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!((static_cast<s32>(res_242) == 0))) {
                                u32 val_243 = (val_166 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_242), 0xc,
                                                        0x1006f46cu);
                                detail::writeField<u32>(detail::globalPtr(res_242), 0x0, val_243);
                                detail::writeField<u32>(detail::globalPtr(res_242), 0x4,
                                                        0x3800005u);
                                detail::writeField<u8>(detail::globalPtr(res_242), 0x8,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_217), 0xc, 0x1006f484u);
                    }
                }
                u32 val_244 = (0x10070000u + 0xfffff49cu);
                u32 val_245 = (val_167 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(val_167), 0xc, val_244);
                if (!((static_cast<s32>(val_245) == 0))) {
                    botw::abi::call<void>(0x030bb49cu, val_245);
                } else {
                    u32 res_246 = botw::abi::call<u32>(0x0308e578u, 0x48u);
                    if (!((static_cast<s32>(res_246) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, res_246);
                    }
                }
            } else {
                u32 res_247 = botw::abi::call<u32>(0x0308e578u, 0x58u);
                if (!((static_cast<s32>(res_247) == 0))) {
                    if (!((static_cast<s32>(res_247) == 0))) {
                        if (!((static_cast<s32>(res_247) == 0))) {
                            u32 val_294 = (val_166 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_247), 0xc, 0x1006f46cu);
                            detail::writeField<u32>(detail::globalPtr(res_247), 0x0, val_294);
                            detail::writeField<u32>(detail::globalPtr(res_247), 0x4, 0x3800005u);
                            detail::writeField<u8>(detail::globalPtr(res_247), 0x8,
                                                   static_cast<u8>(0x0u));
                        } else {
                            u32 res_295 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!((static_cast<s32>(res_295) == 0))) {
                                u32 val_296 = (val_166 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_295), 0xc,
                                                        0x1006f46cu);
                                detail::writeField<u32>(detail::globalPtr(res_295), 0x0, val_296);
                                detail::writeField<u32>(detail::globalPtr(res_295), 0x4,
                                                        0x3800005u);
                                detail::writeField<u8>(detail::globalPtr(res_295), 0x8,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_247), 0xc, 0x1006f484u);
                    } else {
                        u32 res_297 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_297) == 0))) {
                            if (!((static_cast<s32>(res_297) == 0))) {
                                u32 val_321 = (val_166 + 0x3d4u);
                                detail::writeField<u32>(detail::globalPtr(res_297), 0xc,
                                                        0x1006f46cu);
                                detail::writeField<u32>(detail::globalPtr(res_297), 0x0, val_321);
                                detail::writeField<u32>(detail::globalPtr(res_297), 0x4,
                                                        0x3800005u);
                                detail::writeField<u8>(detail::globalPtr(res_297), 0x8,
                                                       static_cast<u8>(0x0u));
                            } else {
                                u32 res_322 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                                if (!((static_cast<s32>(res_322) == 0))) {
                                    u32 val_323 = (val_166 + 0x3d4u);
                                    detail::writeField<u32>(detail::globalPtr(res_322), 0xc,
                                                            0x1006f46cu);
                                    detail::writeField<u32>(detail::globalPtr(res_322), 0x0,
                                                            val_323);
                                    detail::writeField<u32>(detail::globalPtr(res_322), 0x4,
                                                            0x3800005u);
                                    detail::writeField<u8>(detail::globalPtr(res_322), 0x8,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_297), 0xc, 0x1006f484u);
                        }
                    }
                    u32 val_324 = (0x10070000u + 0xfffff49cu);
                    u32 val_325 = (res_247 + 0x10u);
                    detail::writeField<u32>(detail::globalPtr(res_247), 0xc, val_324);
                    if (!((static_cast<s32>(val_325) == 0))) {
                        botw::abi::call<void>(0x030bb49cu, val_325);
                    } else {
                        u32 res_326 = botw::abi::call<u32>(0x0308e578u, 0x48u);
                        if (!((static_cast<s32>(res_326) == 0))) {
                            botw::abi::call<void>(0x030bb49cu, res_326);
                        }
                    }
                }
            }
        }
        mval_1 = res_164;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0229c540, &action_HorseRideTurnCommand_HorseRideTurnCommand__0229c540);

void action_JumpAttack_JumpAttack__022bc3dc(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x30u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x38);
            u32 val_3 = (0x10070000u + 0x3c9cu);
            detail::writeField<u32>(self, 0x40, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x30));
            }
        }
        f32 fres_7 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_7);
        }
    }
    return;
}
BOTW_EXPORT(0x022bc3dc, &action_JumpAttack_JumpAttack__022bc3dc);

void action_JumpTackle_JumpTackle__022bfed4(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x28u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x30);
            u32 val_3 = (0x10070000u + 0x434cu);
            detail::writeField<u32>(self, 0x38, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x28));
            }
        }
        f32 fres_7 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_7);
        }
    }
    return;
}
BOTW_EXPORT(0x022bfed4, &action_JumpTackle_JumpTackle__022bfed4);

ksys::act::ai::ActionBase*
action_LandTeleport_LandTeleport__022cc034(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0242106cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x48u);
        detail::writeField<u32>(self, 0xc, 0x100769b0u);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
        } else {
            u32 res_25 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_25) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_25), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_25), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_25), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_25), 0x4, 0x0u);
            }
        }
        u32 gval_26 = detail::readGlobal<u32>(0x10549dd0u);
        u32 val_27 = (0x10550000u + 0xffff9dd0u);
        detail::writeField<u32>(self, 0x58, gval_26);
        u32 val_28 = detail::readField<u32>(detail::globalPtr(val_27), 0x4);
        detail::writeField<u32>(self, 0x5c, val_28);
        u32 val_29 = detail::readField<u32>(detail::globalPtr(val_27), 0x8);
        detail::writeField<u32>(self, 0x60, val_29);
        u32 val_30 = detail::readField<u32>(detail::globalPtr(val_27), 0x0);
        detail::writeField<u32>(self, 0x64, val_30);
        u32 val_31 = detail::readField<u32>(detail::globalPtr(val_27), 0x4);
        detail::writeField<u32>(self, 0x68, val_31);
        u32 val_32 = detail::readField<u32>(detail::globalPtr(val_27), 0x8);
        detail::writeField<u32>(self, 0x6c, val_32);
        u32 gval_33 = detail::readGlobal<u32>(0x10485d38u);
        u32 val_34 = (0x10480000u + 0x5d38u);
        if (!(!((static_cast<s32>(gval_33) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_34), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486b1cu, 0x7fc00000u);
        }
        u32 val_35 = (detail::guestAddrOf(self) + 0x70u);
        f32 gfval_36 = detail::readGlobal<f32>(0x10486b1cu);
        if (!((static_cast<s32>(val_35) == 0))) {
            if (!((static_cast<s32>(val_35) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_35), 0x4, gfval_36);
                detail::writeField<f32>(detail::globalPtr(val_35), 0x0, gfval_36);
                detail::writeField<f32>(detail::globalPtr(val_35), 0x8, gfval_36);
            } else {
                u32 res_37 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_37) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_37), 0x4, gfval_36);
                    detail::writeField<f32>(detail::globalPtr(res_37), 0x0, gfval_36);
                    detail::writeField<f32>(detail::globalPtr(res_37), 0x8, gfval_36);
                }
            }
        } else {
            u32 res_38 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_38) == 0))) {
                if (!((static_cast<s32>(res_38) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_38), 0x4, gfval_36);
                    detail::writeField<f32>(detail::globalPtr(res_38), 0x0, gfval_36);
                    detail::writeField<f32>(detail::globalPtr(res_38), 0x8, gfval_36);
                } else {
                    u32 res_39 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_39) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_39), 0x4, gfval_36);
                        detail::writeField<f32>(detail::globalPtr(res_39), 0x0, gfval_36);
                        detail::writeField<f32>(detail::globalPtr(res_39), 0x8, gfval_36);
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_40 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
        if (!((static_cast<s32>(res_40) == 0))) {
            botw::abi::call<void>(0x0242106cu, res_40, param_u1);
            u32 val_42 = (res_40 + 0x48u);
            detail::writeField<u32>(detail::globalPtr(res_40), 0xc, 0x100769b0u);
            if (!((static_cast<s32>(val_42) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_42), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_42), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_42), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_42), 0x4, 0x0u);
            } else {
                u32 res_64 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_64) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_64), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_64), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_64), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_64), 0x4, 0x0u);
                }
            }
            u32 gval_65 = detail::readGlobal<u32>(0x10549dd0u);
            u32 val_66 = (0x10550000u + 0xffff9dd0u);
            detail::writeField<u32>(detail::globalPtr(res_40), 0x58, gval_65);
            u32 val_67 = detail::readField<u32>(detail::globalPtr(val_66), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_40), 0x5c, val_67);
            u32 val_68 = detail::readField<u32>(detail::globalPtr(val_66), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_40), 0x60, val_68);
            u32 val_69 = detail::readField<u32>(detail::globalPtr(val_66), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_40), 0x64, val_69);
            u32 val_70 = detail::readField<u32>(detail::globalPtr(val_66), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_40), 0x68, val_70);
            u32 val_71 = detail::readField<u32>(detail::globalPtr(val_66), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_40), 0x6c, val_71);
            u32 gval_72 = detail::readGlobal<u32>(0x10485d38u);
            u32 val_73 = (0x10480000u + 0x5d38u);
            if (!(!((static_cast<s32>(gval_72) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_73), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486b1cu, 0x7fc00000u);
            }
            u32 val_74 = (res_40 + 0x70u);
            f32 gfval_75 = detail::readGlobal<f32>(0x10486b1cu);
            if (!((static_cast<s32>(val_74) == 0))) {
                if (!((static_cast<s32>(val_74) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_74), 0x4, gfval_75);
                    detail::writeField<f32>(detail::globalPtr(val_74), 0x0, gfval_75);
                    detail::writeField<f32>(detail::globalPtr(val_74), 0x8, gfval_75);
                } else {
                    u32 res_76 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_76) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_76), 0x4, gfval_75);
                        detail::writeField<f32>(detail::globalPtr(res_76), 0x0, gfval_75);
                        detail::writeField<f32>(detail::globalPtr(res_76), 0x8, gfval_75);
                    }
                }
            } else {
                u32 res_77 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_77) == 0))) {
                    if (!((static_cast<s32>(res_77) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_77), 0x4, gfval_75);
                        detail::writeField<f32>(detail::globalPtr(res_77), 0x0, gfval_75);
                        detail::writeField<f32>(detail::globalPtr(res_77), 0x8, gfval_75);
                    } else {
                        u32 res_78 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_78) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_78), 0x4, gfval_75);
                            detail::writeField<f32>(detail::globalPtr(res_78), 0x0, gfval_75);
                            detail::writeField<f32>(detail::globalPtr(res_78), 0x8, gfval_75);
                        }
                    }
                }
            }
        }
        mval_1 = res_40;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x022cc034, &action_LandTeleport_LandTeleport__022cc034);

void action_LargeAttack_LargeAttack__022cdc38(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x2cu);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x34);
            u32 val_3 = (0x10070000u + 0x6b30u);
            detail::writeField<u32>(self, 0x3c, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x2c));
            }
        }
        f32 fres_7 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_7);
        }
    }
    return;
}
BOTW_EXPORT(0x022cdc38, &action_LargeAttack_LargeAttack__022cdc38);

u32 action_LastBossFlyWait_isChangeable__022d27c8() { return 0x1u; }
BOTW_EXPORT(0x022d27c8, &action_LastBossFlyWait_isChangeable__022d27c8);

void action_LastBossNormalWarp_LastBossNormalWarp__022d2f54(ksys::act::ai::ActionBase* self,
                                                            u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(self, 0xc, 0x10077cacu);
        u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
        if (!((static_cast<s32>(val_2) == 0))) {
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0xd0);
            botw::abi::call<void>(0x034c44a4u, val_2, val_4);
        }
        f32 fres_6 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_7 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_7) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_6);
        }
    }
    return;
}
BOTW_EXPORT(0x022d2f54, &action_LastBossNormalWarp_LastBossNormalWarp__022d2f54);

bool action_LastBossPostNormalWarp_isFinished__022d8984(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x38);
    if (!((static_cast<s32>(static_cast<u32>(flag_1)) == 0))) {
        f32 fval_2 = detail::readField<f32>(self, 0x40);
        if (static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f)) {
            return (0x0u & 0xffu) != 0u;
        } else {
            u32 val_3 = detail::readField<u32>(self, 0x1c);
            u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
            if (static_cast<s32>(static_cast<u32>(flag_4)) == 0) {
                return (0x1u & 0xffu) != 0u;
            } else {
                u32 val_5 = detail::readField<u32>(self, 0x0);
                f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x204);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_6);
                f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x214);
                u32 val_8 = detail::readField<u32>(self, 0x34);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_7);
                f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_5), 0x224);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_9);
                f32 fres_10 = botw::abi::call<f32>(0x03c6fd44u,
                                                   detail::addOffset(stack_buf.ptr(), 0x8), val_8);
                if (!((static_cast<f64>(fres_10) < static_cast<f64>(140.0f)))) {
                    return (0x0u & 0xffu) != 0u;
                } else {
                    return (0x1u & 0xffu) != 0u;
                }
            }
        }
    } else {
        u32 res_11 = botw::abi::call<u32>(0x03794838u, self);
        if (static_cast<s32>(res_11) == 0) {
            u8 flag_12 = detail::readField<u8>(self, 0x38);
            if (static_cast<s32>(static_cast<u32>(flag_12)) == 0) {
                return (0x0u & 0xffu) != 0u;
            } else {
                f32 fval_13 = detail::readField<f32>(self, 0x40);
                if (static_cast<f64>(fval_13) > static_cast<f64>(1.1920929e-07f)) {
                    return (0x0u & 0xffu) != 0u;
                } else {
                    u32 val_14 = detail::readField<u32>(self, 0x1c);
                    u8 flag_15 = detail::readField<u8>(detail::globalPtr(val_14), 0x0);
                    if (static_cast<s32>(static_cast<u32>(flag_15)) == 0) {
                        return (0x1u & 0xffu) != 0u;
                    } else {
                        u32 val_16 = detail::readField<u32>(self, 0x0);
                        f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x204);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_17);
                        f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_16), 0x214);
                        u32 val_19 = detail::readField<u32>(self, 0x34);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_18);
                        f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_16), 0x224);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_20);
                        f32 fres_21 = botw::abi::call<f32>(
                            0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x8), val_19);
                        if (!((static_cast<f64>(fres_21) < static_cast<f64>(140.0f)))) {
                            return (0x0u & 0xffu) != 0u;
                        } else {
                            return (0x1u & 0xffu) != 0u;
                        }
                    }
                }
            }
        } else {
            u32 val_22 = detail::readField<u32>(self, 0x10);
            f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_22), 0x0);
            if (!((static_cast<f64>(fval_23) > static_cast<f64>(0.0f)))) {
                u32 val_24 = detail::readField<u32>(self, 0x1c);
                u8 flag_25 = detail::readField<u8>(detail::globalPtr(val_24), 0x0);
                if (static_cast<s32>(static_cast<u32>(flag_25)) == 0) {
                    return (0x1u & 0xffu) != 0u;
                } else {
                    u32 val_26 = detail::readField<u32>(self, 0x0);
                    f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_26), 0x204);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_27);
                    f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_26), 0x214);
                    u32 val_29 = detail::readField<u32>(self, 0x34);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_28);
                    f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_26), 0x224);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_30);
                    f32 fres_31 = botw::abi::call<f32>(
                        0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x8), val_29);
                    if (!((static_cast<f64>(fres_31) < static_cast<f64>(140.0f)))) {
                        return (0x0u & 0xffu) != 0u;
                    } else {
                        return (0x1u & 0xffu) != 0u;
                    }
                }
            } else {
                u8 flag_32 = detail::readField<u8>(self, 0x38);
                if (static_cast<s32>(static_cast<u32>(flag_32)) == 0) {
                    return (0x0u & 0xffu) != 0u;
                } else {
                    f32 fval_33 = detail::readField<f32>(self, 0x40);
                    if (static_cast<f64>(fval_33) > static_cast<f64>(1.1920929e-07f)) {
                        return (0x0u & 0xffu) != 0u;
                    } else {
                        u32 val_34 = detail::readField<u32>(self, 0x1c);
                        u8 flag_35 = detail::readField<u8>(detail::globalPtr(val_34), 0x0);
                        if (static_cast<s32>(static_cast<u32>(flag_35)) == 0) {
                            return (0x1u & 0xffu) != 0u;
                        } else {
                            u32 val_36 = detail::readField<u32>(self, 0x0);
                            f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_36), 0x204);
                            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_37);
                            f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_36), 0x214);
                            u32 val_39 = detail::readField<u32>(self, 0x34);
                            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_38);
                            f32 fval_40 = detail::readField<f32>(detail::globalPtr(val_36), 0x224);
                            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_40);
                            f32 fres_41 = botw::abi::call<f32>(
                                0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x8), val_39);
                            if (!((static_cast<f64>(fres_41) < static_cast<f64>(140.0f)))) {
                                return (0x0u & 0xffu) != 0u;
                            } else {
                                return (0x1u & 0xffu) != 0u;
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x022d8984, &action_LastBossPostNormalWarp_isFinished__022d8984);

u32 action_LastBossPostNormalWarp_isFailed__022d8a6c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x38);
    if (!((static_cast<s32>(static_cast<u32>(flag_1)) == 0))) {
        f32 fval_2 = detail::readField<f32>(self, 0x40);
        if (static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f)) {
            return 0x0u;
        } else {
            u32 val_3 = detail::readField<u32>(self, 0x1c);
            u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
            if (static_cast<s32>(static_cast<u32>(flag_4)) == 0) {
                return 0x0u;
            } else {
                u32 val_5 = detail::readField<u32>(self, 0x0);
                f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x204);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_6);
                f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x214);
                u32 val_8 = detail::readField<u32>(self, 0x34);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_7);
                f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_5), 0x224);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_9);
                f32 fres_10 = botw::abi::call<f32>(0x03c6fd44u,
                                                   detail::addOffset(stack_buf.ptr(), 0x8), val_8);
                if (static_cast<f64>(fres_10) < static_cast<f64>(140.0f)) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    } else {
        u32 res_11 = botw::abi::call<u32>(0x03794838u, self);
        if (static_cast<s32>(res_11) == 0) {
            f32 fval_12 = detail::readField<f32>(self, 0x40);
            if (static_cast<f64>(fval_12) > static_cast<f64>(1.1920929e-07f)) {
                return 0x0u;
            } else {
                u32 val_13 = detail::readField<u32>(self, 0x1c);
                u8 flag_14 = detail::readField<u8>(detail::globalPtr(val_13), 0x0);
                if (static_cast<s32>(static_cast<u32>(flag_14)) == 0) {
                    return 0x0u;
                } else {
                    u32 val_15 = detail::readField<u32>(self, 0x0);
                    f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_15), 0x204);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_16);
                    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_15), 0x214);
                    u32 val_18 = detail::readField<u32>(self, 0x34);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_17);
                    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_15), 0x224);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_19);
                    f32 fres_20 = botw::abi::call<f32>(
                        0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x8), val_18);
                    if (static_cast<f64>(fres_20) < static_cast<f64>(140.0f)) {
                        return 0x0u;
                    } else {
                        return 0x1u;
                    }
                }
            }
        } else {
            u32 val_21 = detail::readField<u32>(self, 0x10);
            f32 fval_22 = detail::readField<f32>(detail::globalPtr(val_21), 0x0);
            if (!((static_cast<f64>(fval_22) > static_cast<f64>(0.0f)))) {
                u32 val_23 = detail::readField<u32>(self, 0x1c);
                u8 flag_24 = detail::readField<u8>(detail::globalPtr(val_23), 0x0);
                if (static_cast<s32>(static_cast<u32>(flag_24)) == 0) {
                    return 0x0u;
                } else {
                    u32 val_25 = detail::readField<u32>(self, 0x0);
                    f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_25), 0x204);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_26);
                    f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_25), 0x214);
                    u32 val_28 = detail::readField<u32>(self, 0x34);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_27);
                    f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_25), 0x224);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_29);
                    f32 fres_30 = botw::abi::call<f32>(
                        0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x8), val_28);
                    if (static_cast<f64>(fres_30) < static_cast<f64>(140.0f)) {
                        return 0x0u;
                    } else {
                        return 0x1u;
                    }
                }
            } else {
                f32 fval_31 = detail::readField<f32>(self, 0x40);
                if (static_cast<f64>(fval_31) > static_cast<f64>(1.1920929e-07f)) {
                    return 0x0u;
                } else {
                    u32 val_32 = detail::readField<u32>(self, 0x1c);
                    u8 flag_33 = detail::readField<u8>(detail::globalPtr(val_32), 0x0);
                    if (static_cast<s32>(static_cast<u32>(flag_33)) == 0) {
                        return 0x0u;
                    } else {
                        u32 val_34 = detail::readField<u32>(self, 0x0);
                        f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_34), 0x204);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_35);
                        f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_34), 0x214);
                        u32 val_37 = detail::readField<u32>(self, 0x34);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_36);
                        f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_34), 0x224);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_38);
                        f32 fres_39 = botw::abi::call<f32>(
                            0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x8), val_37);
                        if (static_cast<f64>(fres_39) < static_cast<f64>(140.0f)) {
                            return 0x0u;
                        } else {
                            return 0x1u;
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x022d8a6c, &action_LastBossPostNormalWarp_isFailed__022d8a6c);

void action_LinearFlyAttackBase_LinearFlyAttackBase__022e6184(ksys::act::ai::ActionBase* self,
                                                              u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x28u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x30);
            u32 val_3 = (0x10080000u + 0xffff9eb8u);
            detail::writeField<u32>(self, 0x38, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x28));
            }
        }
        f32 fres_7 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_7);
        }
    }
    return;
}
BOTW_EXPORT(0x022e6184, &action_LinearFlyAttackBase_LinearFlyAttackBase__022e6184);

bool action_MagneGearGrabbed_isFinished__022f36d0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 val_2 = (static_cast<u32>(flag_1) & 0x1u);
    if (!((static_cast<s32>(val_2) == 0))) {
        return (0x1u & 0xffu) != 0u;
    } else {
        f32 fval_3 = detail::readField<f32>(self, 0x18);
        if (static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f)) {
            return (0x0u & 0xffu) != 0u;
        } else {
            u8 flag_4 = detail::readField<u8>(self, 0x24);
            if (static_cast<s32>(static_cast<u32>(flag_4)) == 0) {
                return (0x0u & 0xffu) != 0u;
            } else {
                f32 fval_5 = detail::readField<f32>(self, 0x34);
                u32 val_6 = detail::readField<u32>(self, 0x0);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_5);
                f32 fval_7 = detail::readField<f32>(self, 0x44);
                f32 fval_8 = detail::readField<f32>(self, 0x54);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_7);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_8);
                f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_6), 0x204);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
                f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_6), 0x214);
                u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_10);
                f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_6), 0x224);
                u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_12);
                u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, val_13);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, val_11);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_14);
                f32 fres_15 =
                    botw::abi::call<f32>(0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x18),
                                         detail::addOffset(stack_buf.ptr(), 0x24));
                u32 val_16 = detail::readField<u32>(self, 0x14);
                f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x0);
                f32 fval_18 = static_cast<f32>(static_cast<f64>(fval_17) * static_cast<f64>(0.1f));
                if (!((static_cast<f64>(fres_15) < static_cast<f64>(fval_18)))) {
                    return (0x0u & 0xffu) != 0u;
                } else {
                    u32 val_19 = detail::readField<u32>(self, 0x0);
                    u32 val_20 = (val_19 + 0x1f8u);
                    u32 gval_21 = detail::readGlobal<u32>(0x10549de8u);
                    u32 val_22 = (0x10550000u + 0xffff9de8u);
                    u32 val_23 = detail::readField<u32>(detail::globalPtr(val_22), 0x8);
                    u32 val_24 = detail::readField<u32>(detail::globalPtr(val_22), 0x4);
                    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_23);
                    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_24);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
                    detail::writeField<u32>(stack_buf.ptr(), 0x30, gval_21);
                    botw::abi::call<void>(0x037cee90u, detail::addOffset(stack_buf.ptr(), 0x30),
                                          detail::addOffset(stack_buf.ptr(), 0x8), val_20,
                                          detail::addOffset(self, 0x28), val_22);
                    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_26 = static_cast<f32>(std::fabs(static_cast<f64>(fval_25)));
                    if (static_cast<f64>(fval_26) > static_cast<f64>(0.08726646f)) {
                        return (0x0u & 0xffu) != 0u;
                    } else {
                        return (0x1u & 0xffu) != 0u;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x022f36d0, &action_MagneGearGrabbed_isFinished__022f36d0);

void action_MoveMainRidigBody_MoveMainRidigBody__022fdbe8(ksys::act::ai::ActionBase* self,
                                                          u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x34);
        detail::writeField<u32>(self, 0xc, 0x1007d9a0u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 gval_3 = detail::readGlobal<u32>(0x104877e8u);
            u32 val_4 = (0x10480000u + 0x77e8u);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
            if (!(!((static_cast<s32>(gval_3) == 0)))) {
                u32 val_6 = (0x10080000u + 0xffffd8d4u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
                detail::writeGuest<u32>(0x104877e4u, val_6);
            }
            f32 mfv_7 = 0.0f;
            f32 mfv_8 = 0.0f;
            f32 mfv_9 = 0.0f;
            f32 mfv_10 = 0.0f;
            f32 mfv_11 = 0.0f;
            f32 mfv_12 = 0.0f;
            f32 mfv_13 = 0.0f;
            f32 mfv_14 = 0.0f;
            u32 mval_15 = 0u;
            u32 mval_16 = 0u;
            u32 mval_17 = 0u;
            u32 mval_19 = 0u;
            u32 mval_21 = 0u;
            if (static_cast<s32>(val_5) == 0) {
                mval_16 = 0x1007d9a0u;
                mval_17 = gval_3;
                mval_19 = val_4;
                mval_21 = 0x0u;
            } else {
                u32 val_30 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
                (void)detail::readField<u32>(detail::globalPtr(val_30), 0xc);
                u32 res_32 = detail::vcallWithThis<u32>(detail::globalPtr(val_5), 0x0, 0xc, val_5,
                                                        0x104877e4u);
                u32 mval_33 = val_5;
                if (!(!((static_cast<s32>(res_32) == 0)))) {
                    mval_33 = 0x0u;
                }
                mval_21 = mval_33;
            }
            if (!((static_cast<s32>(mval_21) == 0))) {
                u32 val_56 = detail::readField<u32>(detail::globalPtr(mval_21), 0xac);
                if (!(!((static_cast<s32>(val_56) > 0)))) {
                    u32 val_79 = (val_56 + 0xffffffffu);
                    detail::writeField<u32>(detail::globalPtr(mval_21), 0xac, val_79);
                    if (!((static_cast<s32>(val_79) > 0))) {
                        u32 val_102 = detail::readField<u32>(self, 0x34);
                        detail::writeField<u32>(detail::globalPtr(val_102), 0x0, 0x0u);
                        u32 val_103 = detail::readField<u32>(detail::globalPtr(mval_21), 0x0);
                        (void)detail::readField<u32>(detail::globalPtr(val_103), 0x1c);
                        detail::vcallWithThis<void>(detail::globalPtr(mval_21), 0x0, 0x1c, mval_21,
                                                    0x3u, mval_15, mval_16, mval_17, val_102,
                                                    mval_19, val_103, mfv_7, mfv_8, mfv_9, mfv_10,
                                                    mfv_11, mfv_12, mfv_13, mfv_14);
                    }
                }
            }
            detail::writeField<u32>(self, 0x34, 0x0u);
        }
        f32 fres_106 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_107 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_107) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_106);
        }
    }
    return;
}
BOTW_EXPORT(0x022fdbe8, &action_MoveMainRidigBody_MoveMainRidigBody__022fdbe8);

ksys::act::ai::ActionBase*
action_NPCEventWait_NPCEventWait__02313e9c(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        detail::writeField<u32>(self, 0xc, 0x10083330u);
        u32 val_3 = (detail::guestAddrOf(self) + 0x14u);
        detail::writeField<f32>(self, 0x10, 0.0f);
        if (!((static_cast<s32>(val_3) == 0))) {
            if (!((static_cast<s32>(val_3) == 0))) {
                if (!((static_cast<s32>(val_3) == 0))) {
                    if (!((static_cast<s32>(val_3) == 0))) {
                        u32 val_27 = (val_3 + 0xcu);
                        detail::writeField<u32>(detail::globalPtr(val_3), 0x0, val_27);
                        detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x10263910u);
                    } else {
                        u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_28) == 0))) {
                            u32 val_29 = (val_3 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_28), 0x0, val_29);
                            detail::writeField<u32>(detail::globalPtr(res_28), 0x4, 0x10263910u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x20u);
                    detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x10263950u);
                    botw::abi::call<void>(0x030b0fbcu, val_3);
                } else {
                    u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_30) == 0))) {
                        if (!((static_cast<s32>(res_30) == 0))) {
                            u32 val_54 = (val_3 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_30), 0x0, val_54);
                            detail::writeField<u32>(detail::globalPtr(res_30), 0x4, 0x10263910u);
                        } else {
                            u32 res_55 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_55) == 0))) {
                                u32 val_56 = (val_3 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_55), 0x0, val_56);
                                detail::writeField<u32>(detail::globalPtr(res_55), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_30), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(res_30), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_30);
                    }
                }
                u32 val_57 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
                u32 val_58 = (0x10080000u + 0x3050u);
                detail::writeField<u32>(detail::globalPtr(val_3), 0x4, val_58);
                u8 gflag_59 = detail::readGlobal<u8>(0x10263a00u);
                detail::writeField<u8>(detail::globalPtr(val_57), 0x0,
                                       static_cast<u8>(static_cast<u32>(gflag_59)));
            } else {
                u32 res_60 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                if (!((static_cast<s32>(res_60) == 0))) {
                    if (!((static_cast<s32>(res_60) == 0))) {
                        if (!((static_cast<s32>(res_60) == 0))) {
                            u32 val_84 = (res_60 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_60), 0x0, val_84);
                            detail::writeField<u32>(detail::globalPtr(res_60), 0x4, 0x10263910u);
                        } else {
                            u32 res_85 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_85) == 0))) {
                                u32 val_86 = (res_60 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_85), 0x0, val_86);
                                detail::writeField<u32>(detail::globalPtr(res_85), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_60), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(res_60), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_60);
                    } else {
                        u32 res_87 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_87) == 0))) {
                            if (!((static_cast<s32>(res_87) == 0))) {
                                u32 val_111 = (res_60 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_87), 0x0, val_111);
                                detail::writeField<u32>(detail::globalPtr(res_87), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_112 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_112) == 0))) {
                                    u32 val_113 = (res_60 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_112), 0x0,
                                                            val_113);
                                    detail::writeField<u32>(detail::globalPtr(res_112), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_87), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_87), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_87);
                        }
                    }
                    u32 val_114 = detail::readField<u32>(detail::globalPtr(res_60), 0x0);
                    u32 val_115 = (0x10080000u + 0x3050u);
                    detail::writeField<u32>(detail::globalPtr(res_60), 0x4, val_115);
                    u8 gflag_116 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_114), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_116)));
                }
            }
            u32 val_117 = (0x10080000u + 0x3080u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, val_117);
        } else {
            u32 res_118 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
            if (!((static_cast<s32>(res_118) == 0))) {
                if (!((static_cast<s32>(res_118) == 0))) {
                    if (!((static_cast<s32>(res_118) == 0))) {
                        if (!((static_cast<s32>(res_118) == 0))) {
                            u32 val_142 = (res_118 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_118), 0x0, val_142);
                            detail::writeField<u32>(detail::globalPtr(res_118), 0x4, 0x10263910u);
                        } else {
                            u32 res_143 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_143) == 0))) {
                                u32 val_144 = (res_118 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_143), 0x0, val_144);
                                detail::writeField<u32>(detail::globalPtr(res_143), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_118), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(res_118), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_118);
                    } else {
                        u32 res_145 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_145) == 0))) {
                            if (!((static_cast<s32>(res_145) == 0))) {
                                u32 val_169 = (res_118 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_145), 0x0, val_169);
                                detail::writeField<u32>(detail::globalPtr(res_145), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_170 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_170) == 0))) {
                                    u32 val_171 = (res_118 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_170), 0x0,
                                                            val_171);
                                    detail::writeField<u32>(detail::globalPtr(res_170), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_145), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_145), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_145);
                        }
                    }
                    u32 val_172 = detail::readField<u32>(detail::globalPtr(res_118), 0x0);
                    u32 val_173 = (0x10080000u + 0x3050u);
                    detail::writeField<u32>(detail::globalPtr(res_118), 0x4, val_173);
                    u8 gflag_174 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_172), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_174)));
                } else {
                    u32 res_175 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                    if (!((static_cast<s32>(res_175) == 0))) {
                        if (!((static_cast<s32>(res_175) == 0))) {
                            if (!((static_cast<s32>(res_175) == 0))) {
                                u32 val_199 = (res_175 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_175), 0x0, val_199);
                                detail::writeField<u32>(detail::globalPtr(res_175), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_200 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_200) == 0))) {
                                    u32 val_201 = (res_175 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_200), 0x0,
                                                            val_201);
                                    detail::writeField<u32>(detail::globalPtr(res_200), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_175), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_175), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_175);
                        } else {
                            u32 res_202 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_202) == 0))) {
                                if (!((static_cast<s32>(res_202) == 0))) {
                                    u32 val_226 = (res_175 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_202), 0x0,
                                                            val_226);
                                    detail::writeField<u32>(detail::globalPtr(res_202), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_227 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_227) == 0))) {
                                        u32 val_228 = (res_175 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_227), 0x0,
                                                                val_228);
                                        detail::writeField<u32>(detail::globalPtr(res_227), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_202), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_202), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_202);
                            }
                        }
                        u32 val_229 = detail::readField<u32>(detail::globalPtr(res_175), 0x0);
                        u32 val_230 = (0x10080000u + 0x3050u);
                        detail::writeField<u32>(detail::globalPtr(res_175), 0x4, val_230);
                        u8 gflag_231 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_229), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_231)));
                    }
                }
                u32 val_232 = (0x10080000u + 0x3080u);
                detail::writeField<u32>(detail::globalPtr(res_118), 0x4, val_232);
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_233 = botw::abi::call<u32>(0x0308e578u, 0x40u);
        if (!((static_cast<s32>(res_233) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_233, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_233), 0xc, 0x10083330u);
            u32 val_235 = (res_233 + 0x14u);
            detail::writeField<f32>(detail::globalPtr(res_233), 0x10, 0.0f);
            if (!((static_cast<s32>(val_235) == 0))) {
                if (!((static_cast<s32>(val_235) == 0))) {
                    if (!((static_cast<s32>(val_235) == 0))) {
                        if (!((static_cast<s32>(val_235) == 0))) {
                            u32 val_259 = (val_235 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(val_235), 0x0, val_259);
                            detail::writeField<u32>(detail::globalPtr(val_235), 0x4, 0x10263910u);
                        } else {
                            u32 res_260 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_260) == 0))) {
                                u32 val_261 = (val_235 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_260), 0x0, val_261);
                                detail::writeField<u32>(detail::globalPtr(res_260), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(val_235), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(val_235), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, val_235);
                    } else {
                        u32 res_262 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_262) == 0))) {
                            if (!((static_cast<s32>(res_262) == 0))) {
                                u32 val_286 = (val_235 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_262), 0x0, val_286);
                                detail::writeField<u32>(detail::globalPtr(res_262), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_287 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_287) == 0))) {
                                    u32 val_288 = (val_235 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_287), 0x0,
                                                            val_288);
                                    detail::writeField<u32>(detail::globalPtr(res_287), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_262), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_262), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_262);
                        }
                    }
                    u32 val_289 = detail::readField<u32>(detail::globalPtr(val_235), 0x0);
                    u32 val_290 = (0x10080000u + 0x3050u);
                    detail::writeField<u32>(detail::globalPtr(val_235), 0x4, val_290);
                    u8 gflag_291 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_289), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_291)));
                } else {
                    u32 res_292 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                    if (!((static_cast<s32>(res_292) == 0))) {
                        if (!((static_cast<s32>(res_292) == 0))) {
                            if (!((static_cast<s32>(res_292) == 0))) {
                                u32 val_316 = (res_292 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_292), 0x0, val_316);
                                detail::writeField<u32>(detail::globalPtr(res_292), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_317 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_317) == 0))) {
                                    u32 val_318 = (res_292 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_317), 0x0,
                                                            val_318);
                                    detail::writeField<u32>(detail::globalPtr(res_317), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_292), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_292), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_292);
                        } else {
                            u32 res_319 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_319) == 0))) {
                                if (!((static_cast<s32>(res_319) == 0))) {
                                    u32 val_343 = (res_292 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_319), 0x0,
                                                            val_343);
                                    detail::writeField<u32>(detail::globalPtr(res_319), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_344 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_344) == 0))) {
                                        u32 val_345 = (res_292 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_344), 0x0,
                                                                val_345);
                                        detail::writeField<u32>(detail::globalPtr(res_344), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_319), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_319), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_319);
                            }
                        }
                        u32 val_346 = detail::readField<u32>(detail::globalPtr(res_292), 0x0);
                        u32 val_347 = (0x10080000u + 0x3050u);
                        detail::writeField<u32>(detail::globalPtr(res_292), 0x4, val_347);
                        u8 gflag_348 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_346), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_348)));
                    }
                }
                u32 val_349 = (0x10080000u + 0x3080u);
                detail::writeField<u32>(detail::globalPtr(val_235), 0x4, val_349);
            } else {
                u32 res_350 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                if (!((static_cast<s32>(res_350) == 0))) {
                    if (!((static_cast<s32>(res_350) == 0))) {
                        if (!((static_cast<s32>(res_350) == 0))) {
                            if (!((static_cast<s32>(res_350) == 0))) {
                                u32 val_374 = (res_350 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_350), 0x0, val_374);
                                detail::writeField<u32>(detail::globalPtr(res_350), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_375 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_375) == 0))) {
                                    u32 val_376 = (res_350 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_375), 0x0,
                                                            val_376);
                                    detail::writeField<u32>(detail::globalPtr(res_375), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_350), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_350), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_350);
                        } else {
                            u32 res_377 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_377) == 0))) {
                                if (!((static_cast<s32>(res_377) == 0))) {
                                    u32 val_401 = (res_350 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_377), 0x0,
                                                            val_401);
                                    detail::writeField<u32>(detail::globalPtr(res_377), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_402 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_402) == 0))) {
                                        u32 val_403 = (res_350 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_402), 0x0,
                                                                val_403);
                                        detail::writeField<u32>(detail::globalPtr(res_402), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_377), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_377), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_377);
                            }
                        }
                        u32 val_404 = detail::readField<u32>(detail::globalPtr(res_350), 0x0);
                        u32 val_405 = (0x10080000u + 0x3050u);
                        detail::writeField<u32>(detail::globalPtr(res_350), 0x4, val_405);
                        u8 gflag_406 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_404), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_406)));
                    } else {
                        u32 res_407 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                        if (!((static_cast<s32>(res_407) == 0))) {
                            if (!((static_cast<s32>(res_407) == 0))) {
                                if (!((static_cast<s32>(res_407) == 0))) {
                                    u32 val_431 = (res_407 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_407), 0x0,
                                                            val_431);
                                    detail::writeField<u32>(detail::globalPtr(res_407), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_432 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_432) == 0))) {
                                        u32 val_433 = (res_407 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_432), 0x0,
                                                                val_433);
                                        detail::writeField<u32>(detail::globalPtr(res_432), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_407), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_407), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_407);
                            } else {
                                u32 res_434 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                                if (!((static_cast<s32>(res_434) == 0))) {
                                    if (!((static_cast<s32>(res_434) == 0))) {
                                        u32 val_458 = (res_407 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_434), 0x0,
                                                                val_458);
                                        detail::writeField<u32>(detail::globalPtr(res_434), 0x4,
                                                                0x10263910u);
                                    } else {
                                        u32 res_459 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                        if (!((static_cast<s32>(res_459) == 0))) {
                                            u32 val_460 = (res_407 + 0xcu);
                                            detail::writeField<u32>(detail::globalPtr(res_459), 0x0,
                                                                    val_460);
                                            detail::writeField<u32>(detail::globalPtr(res_459), 0x4,
                                                                    0x10263910u);
                                        }
                                    }
                                    detail::writeField<u32>(detail::globalPtr(res_434), 0x8, 0x20u);
                                    detail::writeField<u32>(detail::globalPtr(res_434), 0x4,
                                                            0x10263950u);
                                    botw::abi::call<void>(0x030b0fbcu, res_434);
                                }
                            }
                            u32 val_461 = detail::readField<u32>(detail::globalPtr(res_407), 0x0);
                            u32 val_462 = (0x10080000u + 0x3050u);
                            detail::writeField<u32>(detail::globalPtr(res_407), 0x4, val_462);
                            u8 gflag_463 = detail::readGlobal<u8>(0x10263a00u);
                            detail::writeField<u8>(detail::globalPtr(val_461), 0x0,
                                                   static_cast<u8>(static_cast<u32>(gflag_463)));
                        }
                    }
                    u32 val_464 = (0x10080000u + 0x3080u);
                    detail::writeField<u32>(detail::globalPtr(res_350), 0x4, val_464);
                }
            }
        }
        mval_1 = res_233;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02313e9c, &action_NPCEventWait_NPCEventWait__02313e9c);

void action_ObjBoardWoodTriangle01_ObjBoardWoodTriangle01__0233d1e4(ksys::act::ai::ActionBase* self,
                                                                    u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x0);
        u32 val_2 = (0x10090000u + 0xffff8e3cu);
        detail::writeField<u32>(self, 0xc, val_2);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
        if (!((static_cast<s32>(val_3) == 0))) {
            u32 val_4 = (val_1 + 0x374u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x60, val_4);
        }
        botw::abi::call<void>(0x02b52bd8u, detail::addOffset(self, 0x29c), 0x2u);
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c8));
        f32 fres_5 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_6 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_6) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_5);
        }
    }
    return;
}
BOTW_EXPORT(0x0233d1e4, &action_ObjBoardWoodTriangle01_ObjBoardWoodTriangle01__0233d1e4);

void action_OnEnterSwapActorBase_OnEnterSwapActorBase__023424f4(ksys::act::ai::ActionBase* self,
                                                                u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        detail::writeField<u32>(self, 0xc, 0x1008a0b8u);
        u32 res_1 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(self, 0x1c));
        if (!((static_cast<s32>(res_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x20);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
            detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
            detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
            if (static_cast<s32>(val_2) == -1) {
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            } else {
                u32 val_28 = detail::readField<u32>(self, 0x1c);
                u32 res_29 = botw::abi::call<u32>(0x0378d87cu, val_28);
                u32 val_31 = detail::readField<u32>(self, 0x1c);
                u32 val_32 = detail::readField<u32>(self, 0x20);
                u32 res_33 =
                    botw::abi::call<u32>(0x0378d8dcu, val_31, val_32,
                                         static_cast<u32>(detail::readField<u8>(self, 0x24)));
                if (!((static_cast<s32>(res_33) == 0))) {
                    u32 gval_34 = detail::readGlobal<u32>(0x10485cd8u);
                    u32 val_35 = (0x10480000u + 0x5cd8u);
                    if (!(!((static_cast<s32>(gval_34) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_35), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10485cdcu, 0x1008a078u);
                    }
                    u32 val_36 = detail::readField<u32>(detail::globalPtr(res_33), 0xe8);
                    (void)detail::readField<u32>(detail::globalPtr(val_36), 0xc);
                    u32 res_38 = detail::vcallWithThis<u32>(detail::globalPtr(res_33), 0xe8, 0xc,
                                                            res_33, 0x10485cdcu);
                    u32 mval_39 = res_33;
                    if (!(!((static_cast<s32>(res_38) == 0)))) {
                        mval_39 = 0x0u;
                    }
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          mval_39);
                }
                if (static_cast<s32>(res_29) == 0) {
                    botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_29);
                    botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                }
            }
        }
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
        botw::abi::call<void>(0x0221d998u, self, 0x0u);
        u32 val_67 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_67) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x023424f4, &action_OnEnterSwapActorBase_OnEnterSwapActorBase__023424f4);

ksys::act::ai::ActionBase*
action_OnetimeMoveASPlay_OnetimeMoveASPlay__023441cc(ksys::act::ai::ActionBase* self,
                                                     u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02344874u, self, param_u1);
        detail::writeField<u32>(self, 0x24, 0x0u);
        detail::writeField<u32>(self, 0xc, 0x1008a814u);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x28),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_3 = (detail::guestAddrOf(self) + 0x34u);
        if (!((static_cast<s32>(val_3) == 0))) {
            if (!((static_cast<s32>(val_3) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_3), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
            } else {
                u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_4) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_4), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_4), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_4), 0x8, 0.0f);
                }
            }
        } else {
            u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_5) == 0))) {
                if (!((static_cast<s32>(res_5) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_5), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_5), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_5), 0x8, 0.0f);
                } else {
                    u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_6) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_6), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_6), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_6), 0x8, 0.0f);
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x40u);
        if (!((static_cast<s32>(res_7) == 0))) {
            botw::abi::call<void>(0x02344874u, res_7, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_7), 0x24, 0x0u);
            u32 val_8 = (res_7 + 0x28u);
            detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x1008a814u);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_8, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_10 = (res_7 + 0x34u);
            if (!((static_cast<s32>(val_10) == 0))) {
                if (!((static_cast<s32>(val_10) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_10), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_10), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_10), 0x8, 0.0f);
                } else {
                    u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_11) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_11), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_11), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_11), 0x8, 0.0f);
                    }
                }
            } else {
                u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_12) == 0))) {
                    if (!((static_cast<s32>(res_12) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_12), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_12), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_12), 0x8, 0.0f);
                    } else {
                        u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_13) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_13), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_13), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_13), 0x8, 0.0f);
                        }
                    }
                }
            }
        }
        mval_1 = res_7;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x023441cc, &action_OnetimeMoveASPlay_OnetimeMoveASPlay__023441cc);

ksys::act::ai::ActionBase* action_PlayerAreaInOutSendMessage_PlayerAreaInOutSendMessage__0235c7a4(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x020dea04u, self, param_u1);
        detail::writeField<u32>(self, 0xc, 0x1008e5f4u);
        detail::writeField<u32>(self, 0x38, 0x0u);
        detail::writeField<u32>(self, 0x18, 0x1008e724u);
        u32 val_3 = (detail::guestAddrOf(self) + 0x3cu);
        u32 val_4 = detail::readField<u32>(self, 0x0);
        if (!((static_cast<s32>(val_3) == 0))) {
            if (!((static_cast<s32>(val_3) == 0))) {
                u32 val_28 = (val_4 + 0x3d4u);
                detail::writeField<u8>(detail::globalPtr(val_3), 0x8, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(val_3), 0x0, val_28);
                detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x1008e598u);
                detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x8000083u);
            } else {
                u32 res_29 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_29) == 0))) {
                    u32 val_30 = (val_4 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(res_29), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_29), 0x0, val_30);
                    detail::writeField<u32>(detail::globalPtr(res_29), 0xc, 0x1008e598u);
                    detail::writeField<u32>(detail::globalPtr(res_29), 0x4, 0x8000083u);
                }
            }
            u32 val_31 = (0x10090000u + 0xffffe5b0u);
            u32 val_32 = (val_3 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, val_31);
            if (!((static_cast<s32>(val_32) == 0))) {
                u32 val_33 = (val_32 + 0x4u);
                detail::writeField<u8>(detail::globalPtr(val_32), 0x0, static_cast<u8>(0x1u));
                u32 val_34 = (val_33 + 0x4u);
                detail::writeField<u32>(detail::globalPtr(val_32), 0x4, 0xffffffffu);
                if (!((static_cast<s32>(val_34) == 0))) {
                    botw::abi::call<void>(0x0378dca0u, val_34);
                } else {
                    u32 res_59 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_59) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, res_59);
                    }
                }
                u32 val_61 = (val_32 + 0x14u);
                if (!((static_cast<s32>(val_61) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_61), 0x0, 0x0u);
                } else {
                    u32 res_62 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                    if (!((static_cast<s32>(res_62) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_62), 0x0, 0x0u);
                    }
                }
            } else {
                u32 res_63 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_63) == 0))) {
                    u32 val_64 = (res_63 + 0x4u);
                    detail::writeField<u8>(detail::globalPtr(res_63), 0x0, static_cast<u8>(0x1u));
                    u32 val_65 = (val_64 + 0x4u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x4, 0xffffffffu);
                    if (!((static_cast<s32>(val_65) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, val_65);
                    } else {
                        u32 res_90 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_90) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, res_90);
                        }
                    }
                    u32 val_92 = (res_63 + 0x14u);
                    if (!((static_cast<s32>(val_92) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_92), 0x0, 0x0u);
                    } else {
                        u32 res_93 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                        if (!((static_cast<s32>(res_93) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_93), 0x0, 0x0u);
                        }
                    }
                }
            }
        } else {
            u32 res_94 = botw::abi::call<u32>(0x0308e578u, 0x28u);
            if (!((static_cast<s32>(res_94) == 0))) {
                if (!((static_cast<s32>(res_94) == 0))) {
                    u32 val_118 = (val_4 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(res_94), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_94), 0x0, val_118);
                    detail::writeField<u32>(detail::globalPtr(res_94), 0xc, 0x1008e598u);
                    detail::writeField<u32>(detail::globalPtr(res_94), 0x4, 0x8000083u);
                } else {
                    u32 res_119 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_119) == 0))) {
                        u32 val_120 = (val_4 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_119), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_119), 0x0, val_120);
                        detail::writeField<u32>(detail::globalPtr(res_119), 0xc, 0x1008e598u);
                        detail::writeField<u32>(detail::globalPtr(res_119), 0x4, 0x8000083u);
                    }
                }
                u32 val_121 = (0x10090000u + 0xffffe5b0u);
                u32 val_122 = (res_94 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(res_94), 0xc, val_121);
                if (!((static_cast<s32>(val_122) == 0))) {
                    u32 val_123 = (val_122 + 0x4u);
                    detail::writeField<u8>(detail::globalPtr(val_122), 0x0, static_cast<u8>(0x1u));
                    u32 val_124 = (val_123 + 0x4u);
                    detail::writeField<u32>(detail::globalPtr(val_122), 0x4, 0xffffffffu);
                    if (!((static_cast<s32>(val_124) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, val_124);
                    } else {
                        u32 res_149 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_149) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, res_149);
                        }
                    }
                    u32 val_151 = (val_122 + 0x14u);
                    if (!((static_cast<s32>(val_151) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_151), 0x0, 0x0u);
                    } else {
                        u32 res_152 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                        if (!((static_cast<s32>(res_152) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_152), 0x0, 0x0u);
                        }
                    }
                } else {
                    u32 res_153 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                    if (!((static_cast<s32>(res_153) == 0))) {
                        u32 val_154 = (res_153 + 0x4u);
                        detail::writeField<u8>(detail::globalPtr(res_153), 0x0,
                                               static_cast<u8>(0x1u));
                        u32 val_155 = (val_154 + 0x4u);
                        detail::writeField<u32>(detail::globalPtr(res_153), 0x4, 0xffffffffu);
                        if (!((static_cast<s32>(val_155) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, val_155);
                        } else {
                            u32 res_180 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_180) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, res_180);
                            }
                        }
                        u32 val_182 = (res_153 + 0x14u);
                        if (!((static_cast<s32>(val_182) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(val_182), 0x0, 0x0u);
                        } else {
                            u32 res_183 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                            if (!((static_cast<s32>(res_183) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_183), 0x0, 0x0u);
                            }
                        }
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_184 = botw::abi::call<u32>(0x0308e578u, 0x64u);
        if (!((static_cast<s32>(res_184) == 0))) {
            botw::abi::call<void>(0x020dea04u, res_184, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_184), 0xc, 0x1008e5f4u);
            detail::writeField<u32>(detail::globalPtr(res_184), 0x38, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_184), 0x18, 0x1008e724u);
            u32 val_186 = (res_184 + 0x3cu);
            u32 val_187 = detail::readField<u32>(detail::globalPtr(res_184), 0x0);
            if (!((static_cast<s32>(val_186) == 0))) {
                if (!((static_cast<s32>(val_186) == 0))) {
                    u32 val_211 = (val_187 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(val_186), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(val_186), 0x0, val_211);
                    detail::writeField<u32>(detail::globalPtr(val_186), 0xc, 0x1008e598u);
                    detail::writeField<u32>(detail::globalPtr(val_186), 0x4, 0x8000083u);
                } else {
                    u32 res_212 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_212) == 0))) {
                        u32 val_213 = (val_187 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_212), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_212), 0x0, val_213);
                        detail::writeField<u32>(detail::globalPtr(res_212), 0xc, 0x1008e598u);
                        detail::writeField<u32>(detail::globalPtr(res_212), 0x4, 0x8000083u);
                    }
                }
                u32 val_214 = (0x10090000u + 0xffffe5b0u);
                u32 val_215 = (val_186 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(val_186), 0xc, val_214);
                if (!((static_cast<s32>(val_215) == 0))) {
                    u32 val_216 = (val_215 + 0x4u);
                    detail::writeField<u8>(detail::globalPtr(val_215), 0x0, static_cast<u8>(0x1u));
                    u32 val_217 = (val_216 + 0x4u);
                    detail::writeField<u32>(detail::globalPtr(val_215), 0x4, 0xffffffffu);
                    if (!((static_cast<s32>(val_217) == 0))) {
                        botw::abi::call<void>(0x0378dca0u, val_217);
                    } else {
                        u32 res_242 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_242) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, res_242);
                        }
                    }
                    u32 val_244 = (val_215 + 0x14u);
                    if (!((static_cast<s32>(val_244) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_244), 0x0, 0x0u);
                    } else {
                        u32 res_245 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                        if (!((static_cast<s32>(res_245) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_245), 0x0, 0x0u);
                        }
                    }
                } else {
                    u32 res_246 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                    if (!((static_cast<s32>(res_246) == 0))) {
                        u32 val_247 = (res_246 + 0x4u);
                        detail::writeField<u8>(detail::globalPtr(res_246), 0x0,
                                               static_cast<u8>(0x1u));
                        u32 val_248 = (val_247 + 0x4u);
                        detail::writeField<u32>(detail::globalPtr(res_246), 0x4, 0xffffffffu);
                        if (!((static_cast<s32>(val_248) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, val_248);
                        } else {
                            u32 res_273 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_273) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, res_273);
                            }
                        }
                        u32 val_275 = (res_246 + 0x14u);
                        if (!((static_cast<s32>(val_275) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(val_275), 0x0, 0x0u);
                        } else {
                            u32 res_276 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                            if (!((static_cast<s32>(res_276) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_276), 0x0, 0x0u);
                            }
                        }
                    }
                }
            } else {
                u32 res_277 = botw::abi::call<u32>(0x0308e578u, 0x28u);
                if (!((static_cast<s32>(res_277) == 0))) {
                    if (!((static_cast<s32>(res_277) == 0))) {
                        u32 val_301 = (val_187 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_277), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_277), 0x0, val_301);
                        detail::writeField<u32>(detail::globalPtr(res_277), 0xc, 0x1008e598u);
                        detail::writeField<u32>(detail::globalPtr(res_277), 0x4, 0x8000083u);
                    } else {
                        u32 res_302 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_302) == 0))) {
                            u32 val_303 = (val_187 + 0x3d4u);
                            detail::writeField<u8>(detail::globalPtr(res_302), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_302), 0x0, val_303);
                            detail::writeField<u32>(detail::globalPtr(res_302), 0xc, 0x1008e598u);
                            detail::writeField<u32>(detail::globalPtr(res_302), 0x4, 0x8000083u);
                        }
                    }
                    u32 val_304 = (0x10090000u + 0xffffe5b0u);
                    u32 val_305 = (res_277 + 0x10u);
                    detail::writeField<u32>(detail::globalPtr(res_277), 0xc, val_304);
                    if (!((static_cast<s32>(val_305) == 0))) {
                        u32 val_306 = (val_305 + 0x4u);
                        detail::writeField<u8>(detail::globalPtr(val_305), 0x0,
                                               static_cast<u8>(0x1u));
                        u32 val_307 = (val_306 + 0x4u);
                        detail::writeField<u32>(detail::globalPtr(val_305), 0x4, 0xffffffffu);
                        if (!((static_cast<s32>(val_307) == 0))) {
                            botw::abi::call<void>(0x0378dca0u, val_307);
                        } else {
                            u32 res_332 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_332) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, res_332);
                            }
                        }
                        u32 val_334 = (val_305 + 0x14u);
                        if (!((static_cast<s32>(val_334) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(val_334), 0x0, 0x0u);
                        } else {
                            u32 res_335 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                            if (!((static_cast<s32>(res_335) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_335), 0x0, 0x0u);
                            }
                        }
                    } else {
                        u32 res_336 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                        if (!((static_cast<s32>(res_336) == 0))) {
                            u32 val_337 = (res_336 + 0x4u);
                            detail::writeField<u8>(detail::globalPtr(res_336), 0x0,
                                                   static_cast<u8>(0x1u));
                            u32 val_338 = (val_337 + 0x4u);
                            detail::writeField<u32>(detail::globalPtr(res_336), 0x4, 0xffffffffu);
                            if (!((static_cast<s32>(val_338) == 0))) {
                                botw::abi::call<void>(0x0378dca0u, val_338);
                            } else {
                                u32 res_363 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                                if (!((static_cast<s32>(res_363) == 0))) {
                                    botw::abi::call<void>(0x0378dca0u, res_363);
                                }
                            }
                            u32 val_365 = (res_336 + 0x14u);
                            if (!((static_cast<s32>(val_365) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(val_365), 0x0, 0x0u);
                            } else {
                                u32 res_366 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                                if (!((static_cast<s32>(res_366) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_366), 0x0, 0x0u);
                                }
                            }
                        }
                    }
                }
            }
        }
        mval_1 = res_184;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0235c7a4, &action_PlayerAreaInOutSendMessage_PlayerAreaInOutSendMessage__0235c7a4);

void action_PreAttack_PreAttack__0236114c(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x24u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x2c);
            u32 val_3 = (0x10090000u + 0xfffff4b4u);
            detail::writeField<u32>(self, 0x34, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x24));
            }
        }
        f32 fres_7 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_7);
        }
    }
    return;
}
BOTW_EXPORT(0x0236114c, &action_PreAttack_PreAttack__0236114c);

ksys::act::ai::ActionBase*
action_PredictVacuumShoot_PredictVacuumShoot__02361b1c(ksys::act::ai::ActionBase* self,
                                                       u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        u32 val_4 = (0x10090000u + 0xfffff70cu);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            u32 val_28 = (val_3 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            if (!((static_cast<s32>(val_28) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_28), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(val_28), 0x0, 0x10263a00u);
            } else {
                u32 res_52 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_52) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_52), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_52), 0x0, 0x10263a00u);
                }
            }
        } else {
            u32 res_53 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_53) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_53), 0xc, 0x0u);
                u32 val_54 = (res_53 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0x0, 0x0u);
                if (!((static_cast<s32>(val_54) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_54), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(val_54), 0x0, 0x10263a00u);
                } else {
                    u32 res_78 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_78) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x0, 0x10263a00u);
                    }
                }
            }
        }
        u32 val_79 = (detail::guestAddrOf(self) + 0x28u);
        if (!(!((static_cast<s32>(val_79) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        u32 val_103 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b7dfe0u, detail::addOffset(self, 0x4c), val_103);
        detail::writeField<u8>(self, 0xa0, static_cast<u8>(0x0u));
        u32 val_105 = (detail::guestAddrOf(self) + 0xa4u);
        detail::writeField<u8>(self, 0xa1, static_cast<u8>(0x0u));
        if (!(!((static_cast<s32>(val_105) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_106 = botw::abi::call<u32>(0x0308e578u, 0xb0u);
        if (!((static_cast<s32>(res_106) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_106, param_u1);
            u32 val_108 = (res_106 + 0x10u);
            u32 val_109 = (0x10090000u + 0xfffff70cu);
            detail::writeField<u32>(detail::globalPtr(res_106), 0xc, val_109);
            if (!((static_cast<s32>(val_108) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_108), 0xc, 0x0u);
                u32 val_133 = (val_108 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x0, 0x0u);
                if (!((static_cast<s32>(val_133) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_133), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(val_133), 0x0, 0x10263a00u);
                } else {
                    u32 res_157 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_157) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_157), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_157), 0x0, 0x10263a00u);
                    }
                }
            } else {
                u32 res_158 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_158) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_158), 0xc, 0x0u);
                    u32 val_159 = (res_158 + 0x10u);
                    detail::writeField<u32>(detail::globalPtr(res_158), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_158), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_158), 0x0, 0x0u);
                    if (!((static_cast<s32>(val_159) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_159), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(val_159), 0x0, 0x10263a00u);
                    } else {
                        u32 res_183 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_183) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_183), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_183), 0x0, 0x10263a00u);
                        }
                    }
                }
            }
            u32 val_184 = (res_106 + 0x28u);
            if (!(!((static_cast<s32>(val_184) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            u32 val_208 = detail::readField<u32>(detail::globalPtr(res_106), 0x0);
            u32 val_209 = (res_106 + 0x4cu);
            botw::abi::call<void>(0x02b7dfe0u, val_209, val_208);
            detail::writeField<u8>(detail::globalPtr(res_106), 0xa0, static_cast<u8>(0x0u));
            u32 val_211 = (res_106 + 0xa4u);
            detail::writeField<u8>(detail::globalPtr(res_106), 0xa1, static_cast<u8>(0x0u));
            if (!(!((static_cast<s32>(val_211) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
        }
        mval_1 = res_106;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02361b1c, &action_PredictVacuumShoot_PredictVacuumShoot__02361b1c);

ksys::act::ai::ActionBase* action_PullOut_PullOut__02366a94(ksys::act::ai::ActionBase* self,
                                                            u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x023455c0u, self, param_u1);
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u32 val_3 = (0x10090000u + 0x588u);
        detail::writeField<u32>(self, 0x18, 0x0u);
        detail::writeField<u32>(self, 0x1c, 0x0u);
        detail::writeField<u32>(self, 0xc, val_3);
        botw::abi::call<void>(0x02b39580u, detail::addOffset(self, 0x20), val_2);
        botw::abi::call<void>(0x02b33fc4u, detail::addOffset(self, 0x40));
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x74u);
        if (!((static_cast<s32>(res_4) == 0))) {
            botw::abi::call<void>(0x023455c0u, res_4, param_u1);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
            u32 val_6 = (0x10090000u + 0x588u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0x18, 0x0u);
            u32 val_7 = (res_4 + 0x20u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0x1c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, val_6);
            botw::abi::call<void>(0x02b39580u, val_7, val_5);
            u32 val_8 = (res_4 + 0x40u);
            botw::abi::call<void>(0x02b33fc4u, val_8);
        }
        mval_1 = res_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02366a94, &action_PullOut_PullOut__02366a94);

void action_PunchAttack_PunchAttack__02367b30(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x54u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_3 = detail::readField<u32>(self, 0x5c);
            u32 val_4 = (0x10090000u + 0x6d8u);
            detail::writeField<u32>(self, 0x64, val_4);
            if (!((static_cast<s32>(val_3) == 0))) {
                u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x1c);
                u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x64);
                botw::abi::call<void>(val_7, val_3, detail::addOffset(self, 0x54));
            }
        }
        u32 val_9 = (detail::guestAddrOf(self) + 0x18u);
        if (!((static_cast<s32>(val_9) == 0))) {
            botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x3c), 0x3u, 0x8u,
                                  0x236824cu, 0x0u);
        }
        f32 fres_13 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_14 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_14) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_13);
        }
    }
    return;
}
BOTW_EXPORT(0x02367b30, &action_PunchAttack_PunchAttack__02367b30);

ksys::act::ai::ActionBase* action_RegistedActorSetActionBase_RegistedActorSetActionBase__0237196c(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u32 val_3 = (0x10090000u + 0x22e4u);
        detail::writeField<u32>(self, 0xc, val_3);
        botw::abi::call<void>(0x02b0f3d8u, detail::addOffset(self, 0x10), val_2);
        detail::writeField<u32>(self, 0x2a0, 0x0u);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x2a4u);
        if (!((static_cast<s32>(res_4) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_4, param_u1);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
            u32 val_6 = (0x10090000u + 0x22e4u);
            u32 val_7 = (res_4 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, val_6);
            botw::abi::call<void>(0x02b0f3d8u, val_7, val_5);
            detail::writeField<u32>(detail::globalPtr(res_4), 0x2a0, 0x0u);
        }
        mval_1 = res_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0237196c, &action_RegistedActorSetActionBase_RegistedActorSetActionBase__0237196c);

ksys::act::ai::ActionBase* action_ReloadArrow_ReloadArrow__02371c64(ksys::act::ai::ActionBase* self,
                                                                    u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02aa9b78u, self, param_u1);
        u32 val_3 = (0x10090000u + 0x248cu);
        u32 val_4 = (detail::guestAddrOf(self) + 0x10u);
        detail::writeField<u32>(self, 0xc, val_3);
        if (!((static_cast<s32>(val_4) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x0u);
        } else {
            u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_27) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_27), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x4, 0x0u);
            }
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0379393cu, detail::addOffset(self, 0x2c));
        detail::writeField<f32>(self, 0x50, 0.0f);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x54u);
        if (!((static_cast<s32>(res_28) == 0))) {
            botw::abi::call<void>(0x02aa9b78u, res_28, param_u1);
            u32 val_30 = (0x10090000u + 0x248cu);
            u32 val_31 = (res_28 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_28), 0xc, val_30);
            if (!((static_cast<s32>(val_31) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_31), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_31), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_31), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_31), 0x4, 0x0u);
            } else {
                u32 res_54 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_54) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_54), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_54), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_54), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_54), 0x4, 0x0u);
                }
            }
            u32 val_55 = (res_28 + 0x20u);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_55, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_56 = (res_28 + 0x2cu);
            botw::abi::call<void>(0x0379393cu, val_56);
            detail::writeField<f32>(detail::globalPtr(res_28), 0x50, 0.0f);
        }
        mval_1 = res_28;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02371c64, &action_ReloadArrow_ReloadArrow__02371c64);

ksys::act::ai::ActionBase*
action_RemainsElectricWeakPointWait_RemainsElectricWeakPointWait__02376240(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        detail::writeField<u32>(self, 0xc, 0x10092e34u);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x10, 0x10092c60u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
        } else {
            u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x14u);
            if (!((static_cast<s32>(res_27) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_27), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x10, 0x10092c60u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x4, 0x0u);
            }
        }
        u32 val_28 = (0x10090000u + 0x2e0cu);
        u32 val_29 = (detail::guestAddrOf(self) + 0x24u);
        detail::writeField<u32>(self, 0x20, val_28);
        if (!((static_cast<s32>(val_29) == 0))) {
            botw::abi::call<void>(0x0378dca0u, val_29);
        } else {
            u32 res_53 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_53) == 0))) {
                botw::abi::call<void>(0x0378dca0u, res_53);
            }
        }
        u32 val_55 = detail::readField<u32>(self, 0x0);
        u32 mval_56 = val_55;
        if (!((static_cast<s32>(val_55) == 0))) {
            u32 val_57 = (val_55 + 0xf0u);
            mval_56 = val_57;
        }
        botw::abi::call<void>(0x037d6948u, detail::addOffset(self, 0x30), mval_56);
        detail::writeField<u32>(self, 0x5c, 0xffffffffu);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_58 = botw::abi::call<u32>(0x0308e578u, 0x60u);
        if (!((static_cast<s32>(res_58) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_58, param_u1);
            u32 val_60 = (res_58 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_58), 0xc, 0x10092e34u);
            if (!((static_cast<s32>(val_60) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_60), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_60), 0x10, 0x10092c60u);
                detail::writeField<u32>(detail::globalPtr(val_60), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_60), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_60), 0x4, 0x0u);
            } else {
                u32 res_84 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!((static_cast<s32>(res_84) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_84), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_84), 0x10, 0x10092c60u);
                    detail::writeField<u32>(detail::globalPtr(res_84), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_84), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_84), 0x4, 0x0u);
                }
            }
            u32 val_85 = (0x10090000u + 0x2e0cu);
            u32 val_86 = (res_58 + 0x24u);
            detail::writeField<u32>(detail::globalPtr(res_58), 0x20, val_85);
            if (!((static_cast<s32>(val_86) == 0))) {
                botw::abi::call<void>(0x0378dca0u, val_86);
            } else {
                u32 res_110 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_110) == 0))) {
                    botw::abi::call<void>(0x0378dca0u, res_110);
                }
            }
            u32 val_112 = detail::readField<u32>(detail::globalPtr(res_58), 0x0);
            u32 mval_113 = val_112;
            if (!((static_cast<s32>(val_112) == 0))) {
                u32 val_114 = (val_112 + 0xf0u);
                mval_113 = val_114;
            }
            u32 val_115 = (res_58 + 0x30u);
            botw::abi::call<void>(0x037d6948u, val_115, mval_113);
            detail::writeField<u32>(detail::globalPtr(res_58), 0x5c, 0xffffffffu);
        }
        mval_1 = res_58;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02376240,

            &action_RemainsElectricWeakPointWait_RemainsElectricWeakPointWait__02376240);

void action_RemainsElectricWeakPointWait_RemainsElectricWeakPointWait__02376324(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x037d6a30u, detail::addOffset(self, 0x30), 0x2u);
        f32 fres_1 = botw::abi::call<f32>(0x0378da14u, detail::addOffset(self, 0x24));
        u32 val_2 = (detail::guestAddrOf(self) + 0x10u);
        if (!((static_cast<s32>(val_2) == 0))) {
            u32 val_5 = detail::readField<u32>(self, 0x18);
            u32 val_6 = (0x10090000u + 0x2c60u);
            detail::writeField<u32>(self, 0x20, val_6);
            if (!((static_cast<s32>(val_5) == 0))) {
                u32 val_9 = detail::readField<u32>(detail::globalPtr(val_5), 0x1c);
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x64);
                botw::abi::call<void>(val_10, val_5, detail::addOffset(self, 0x10), fres_1);
            }
        }
        f32 fres_12 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_13 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_13) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_12);
        }
    }
    return;
}
BOTW_EXPORT(0x02376324,
            &action_RemainsElectricWeakPointWait_RemainsElectricWeakPointWait__02376324);

void action_RemainsWindBarrier_RemainsWindBarrier__02383474(ksys::act::ai::ActionBase* self,
                                                            u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x18);
        detail::writeField<u32>(self, 0xc, 0x100945a4u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x14);
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x1c);
            botw::abi::call<void>(val_4, val_1, 0x3u);
            detail::writeField<u32>(self, 0x18, 0x0u);
        }
        f32 fres_6 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_7 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_7) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_6);
        }
    }
    return;
}
BOTW_EXPORT(0x02383474, &action_RemainsWindBarrier_RemainsWindBarrier__02383474);

void action_RisingAirOneTime_updateForPreDelete__0238dac8(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x036703fcu, detail::addOffset(self, 0x14));
    return;
}
BOTW_EXPORT(0x0238dac8, &action_RisingAirOneTime_updateForPreDelete__0238dac8);

void action_SandwormJumpTackle_SandwormJumpTackle__02394964(ksys::act::ai::ActionBase* self,
                                                            u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        detail::writeField<u32>(self, 0xc, 0x10097bbcu);
        botw::abi::call<void>(0x02b53620u, detail::addOffset(self, 0x70));
        f32 fres_1 = botw::abi::call<f32>(0x039883bcu, detail::addOffset(self, 0xa0), 0x2u);
        f32 fmv_2 = fres_1;
        if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
            u32 val_4 = (detail::guestAddrOf(self) + 0x28u);
            if (!((static_cast<s32>(val_4) == 0))) {
                u32 val_8 = detail::readField<u32>(self, 0x30);
                u32 val_9 = (0x10090000u + 0x7ab8u);
                detail::writeField<u32>(self, 0x38, val_9);
                if (!((static_cast<s32>(val_8) == 0))) {
                    u32 val_13 = detail::readField<u32>(detail::globalPtr(val_8), 0x1c);
                    u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x64);
                    botw::abi::call<void>(val_14, val_8, detail::addOffset(self, 0x28), fres_1);
                }
            }
            f32 fres_16 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
            fmv_2 = fres_16;
        }
        u32 val_17 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_17) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fmv_2);
        }
    }
    return;
}
BOTW_EXPORT(0x02394964, &action_SandwormJumpTackle_SandwormJumpTackle__02394964);

ksys::act::ai::ActionBase*
action_SeqPunchByASEvent_SeqPunchByASEvent__0239d388(ksys::act::ai::ActionBase* self,
                                                     u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x023455c0u, self, param_u1);
        u32 val_3 = (0x100a0000u + 0xffff9790u);
        u32 val_4 = (detail::guestAddrOf(self) + 0x18u);
        detail::writeField<u32>(self, 0xc, val_3);
        if (!((static_cast<s32>(val_4) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x0u);
            u32 val_27 = (val_4 + 0x8u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x0u);
            if (!((static_cast<s32>(val_27) == 0))) {
                u32 val_50 = (0x10260000u + 0x3a00u);
                detail::writeField<u32>(detail::globalPtr(val_27), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(val_27), 0x0, val_50);
            } else {
                u32 res_51 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_51) == 0))) {
                    u32 val_52 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x0, val_52);
                }
            }
        } else {
            u32 res_53 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_53) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_53), 0x0, 0x0u);
                u32 val_54 = (res_53 + 0x8u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0x4, 0x0u);
                if (!((static_cast<s32>(val_54) == 0))) {
                    u32 val_77 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(val_54), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(val_54), 0x0, val_77);
                } else {
                    u32 res_78 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_78) == 0))) {
                        u32 val_79 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x0, val_79);
                    }
                }
            }
        }
        u32 val_80 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b550ecu, detail::addOffset(self, 0x28), val_80);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_81 = botw::abi::call<u32>(0x0308e578u, 0x58u);
        if (!((static_cast<s32>(res_81) == 0))) {
            botw::abi::call<void>(0x023455c0u, res_81, param_u1);
            u32 val_83 = (0x100a0000u + 0xffff9790u);
            u32 val_84 = (res_81 + 0x18u);
            detail::writeField<u32>(detail::globalPtr(res_81), 0xc, val_83);
            if (!((static_cast<s32>(val_84) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_84), 0x0, 0x0u);
                u32 val_107 = (val_84 + 0x8u);
                detail::writeField<u32>(detail::globalPtr(val_84), 0x4, 0x0u);
                if (!((static_cast<s32>(val_107) == 0))) {
                    u32 val_130 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(val_107), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(val_107), 0x0, val_130);
                } else {
                    u32 res_131 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_131) == 0))) {
                        u32 val_132 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(res_131), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_131), 0x0, val_132);
                    }
                }
            } else {
                u32 res_133 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_133) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x0, 0x0u);
                    u32 val_134 = (res_133 + 0x8u);
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x4, 0x0u);
                    if (!((static_cast<s32>(val_134) == 0))) {
                        u32 val_157 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(val_134), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(val_134), 0x0, val_157);
                    } else {
                        u32 res_158 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_158) == 0))) {
                            u32 val_159 = (0x10260000u + 0x3a00u);
                            detail::writeField<u32>(detail::globalPtr(res_158), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_158), 0x0, val_159);
                        }
                    }
                }
            }
            u32 val_160 = detail::readField<u32>(detail::globalPtr(res_81), 0x0);
            u32 val_161 = (res_81 + 0x28u);
            botw::abi::call<void>(0x02b550ecu, val_161, val_160);
        }
        mval_1 = res_81;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0239d388, &action_SeqPunchByASEvent_SeqPunchByASEvent__0239d388);

ksys::act::ai::ActionBase* action_SetGetFlag_SetGetFlag__023a472c(ksys::act::ai::ActionBase* self,
                                                                  u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x023a3bb0u, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        detail::writeField<u32>(self, 0xc, 0x1009b09cu);
        if (!((static_cast<s32>(val_3) == 0))) {
            if (!((static_cast<s32>(val_3) == 0))) {
                if (!((static_cast<s32>(val_3) == 0))) {
                    if (!((static_cast<s32>(val_3) == 0))) {
                        u32 val_27 = (val_3 + 0xcu);
                        detail::writeField<u32>(detail::globalPtr(val_3), 0x0, val_27);
                        detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x10263910u);
                    } else {
                        u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_28) == 0))) {
                            u32 val_29 = (val_3 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_28), 0x0, val_29);
                            detail::writeField<u32>(detail::globalPtr(res_28), 0x4, 0x10263910u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x80u);
                    detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x10263950u);
                    botw::abi::call<void>(0x030b0fbcu, val_3);
                } else {
                    u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_30) == 0))) {
                        if (!((static_cast<s32>(res_30) == 0))) {
                            u32 val_54 = (val_3 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_30), 0x0, val_54);
                            detail::writeField<u32>(detail::globalPtr(res_30), 0x4, 0x10263910u);
                        } else {
                            u32 res_55 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_55) == 0))) {
                                u32 val_56 = (val_3 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_55), 0x0, val_56);
                                detail::writeField<u32>(detail::globalPtr(res_55), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_30), 0x8, 0x80u);
                        detail::writeField<u32>(detail::globalPtr(res_30), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_30);
                    }
                }
                u32 val_57 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
                u32 val_58 = (0x100a0000u + 0xffffafb8u);
                detail::writeField<u32>(detail::globalPtr(val_3), 0x4, val_58);
                u8 gflag_59 = detail::readGlobal<u8>(0x10263a00u);
                detail::writeField<u8>(detail::globalPtr(val_57), 0x0,
                                       static_cast<u8>(static_cast<u32>(gflag_59)));
            } else {
                u32 res_60 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
                if (!((static_cast<s32>(res_60) == 0))) {
                    if (!((static_cast<s32>(res_60) == 0))) {
                        if (!((static_cast<s32>(res_60) == 0))) {
                            u32 val_84 = (res_60 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_60), 0x0, val_84);
                            detail::writeField<u32>(detail::globalPtr(res_60), 0x4, 0x10263910u);
                        } else {
                            u32 res_85 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_85) == 0))) {
                                u32 val_86 = (res_60 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_85), 0x0, val_86);
                                detail::writeField<u32>(detail::globalPtr(res_85), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_60), 0x8, 0x80u);
                        detail::writeField<u32>(detail::globalPtr(res_60), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_60);
                    } else {
                        u32 res_87 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_87) == 0))) {
                            if (!((static_cast<s32>(res_87) == 0))) {
                                u32 val_111 = (res_60 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_87), 0x0, val_111);
                                detail::writeField<u32>(detail::globalPtr(res_87), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_112 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_112) == 0))) {
                                    u32 val_113 = (res_60 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_112), 0x0,
                                                            val_113);
                                    detail::writeField<u32>(detail::globalPtr(res_112), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_87), 0x8, 0x80u);
                            detail::writeField<u32>(detail::globalPtr(res_87), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_87);
                        }
                    }
                    u32 val_114 = detail::readField<u32>(detail::globalPtr(res_60), 0x0);
                    u32 val_115 = (0x100a0000u + 0xffffafb8u);
                    detail::writeField<u32>(detail::globalPtr(res_60), 0x4, val_115);
                    u8 gflag_116 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_114), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_116)));
                }
            }
            u32 val_117 = (0x100a0000u + 0xffffafe8u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, val_117);
        } else {
            u32 res_118 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
            if (!((static_cast<s32>(res_118) == 0))) {
                if (!((static_cast<s32>(res_118) == 0))) {
                    if (!((static_cast<s32>(res_118) == 0))) {
                        if (!((static_cast<s32>(res_118) == 0))) {
                            u32 val_142 = (res_118 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_118), 0x0, val_142);
                            detail::writeField<u32>(detail::globalPtr(res_118), 0x4, 0x10263910u);
                        } else {
                            u32 res_143 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_143) == 0))) {
                                u32 val_144 = (res_118 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_143), 0x0, val_144);
                                detail::writeField<u32>(detail::globalPtr(res_143), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_118), 0x8, 0x80u);
                        detail::writeField<u32>(detail::globalPtr(res_118), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_118);
                    } else {
                        u32 res_145 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_145) == 0))) {
                            if (!((static_cast<s32>(res_145) == 0))) {
                                u32 val_169 = (res_118 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_145), 0x0, val_169);
                                detail::writeField<u32>(detail::globalPtr(res_145), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_170 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_170) == 0))) {
                                    u32 val_171 = (res_118 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_170), 0x0,
                                                            val_171);
                                    detail::writeField<u32>(detail::globalPtr(res_170), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_145), 0x8, 0x80u);
                            detail::writeField<u32>(detail::globalPtr(res_145), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_145);
                        }
                    }
                    u32 val_172 = detail::readField<u32>(detail::globalPtr(res_118), 0x0);
                    u32 val_173 = (0x100a0000u + 0xffffafb8u);
                    detail::writeField<u32>(detail::globalPtr(res_118), 0x4, val_173);
                    u8 gflag_174 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_172), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_174)));
                } else {
                    u32 res_175 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
                    if (!((static_cast<s32>(res_175) == 0))) {
                        if (!((static_cast<s32>(res_175) == 0))) {
                            if (!((static_cast<s32>(res_175) == 0))) {
                                u32 val_199 = (res_175 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_175), 0x0, val_199);
                                detail::writeField<u32>(detail::globalPtr(res_175), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_200 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_200) == 0))) {
                                    u32 val_201 = (res_175 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_200), 0x0,
                                                            val_201);
                                    detail::writeField<u32>(detail::globalPtr(res_200), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_175), 0x8, 0x80u);
                            detail::writeField<u32>(detail::globalPtr(res_175), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_175);
                        } else {
                            u32 res_202 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_202) == 0))) {
                                if (!((static_cast<s32>(res_202) == 0))) {
                                    u32 val_226 = (res_175 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_202), 0x0,
                                                            val_226);
                                    detail::writeField<u32>(detail::globalPtr(res_202), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_227 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_227) == 0))) {
                                        u32 val_228 = (res_175 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_227), 0x0,
                                                                val_228);
                                        detail::writeField<u32>(detail::globalPtr(res_227), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_202), 0x8, 0x80u);
                                detail::writeField<u32>(detail::globalPtr(res_202), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_202);
                            }
                        }
                        u32 val_229 = detail::readField<u32>(detail::globalPtr(res_175), 0x0);
                        u32 val_230 = (0x100a0000u + 0xffffafb8u);
                        detail::writeField<u32>(detail::globalPtr(res_175), 0x4, val_230);
                        u8 gflag_231 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_229), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_231)));
                    }
                }
                u32 val_232 = (0x100a0000u + 0xffffafe8u);
                detail::writeField<u32>(detail::globalPtr(res_118), 0x4, val_232);
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_233 = botw::abi::call<u32>(0x0308e578u, 0x9cu);
        if (!((static_cast<s32>(res_233) == 0))) {
            botw::abi::call<void>(0x023a3bb0u, res_233, param_u1);
            u32 val_235 = (res_233 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_233), 0xc, 0x1009b09cu);
            if (!((static_cast<s32>(val_235) == 0))) {
                if (!((static_cast<s32>(val_235) == 0))) {
                    if (!((static_cast<s32>(val_235) == 0))) {
                        if (!((static_cast<s32>(val_235) == 0))) {
                            u32 val_259 = (val_235 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(val_235), 0x0, val_259);
                            detail::writeField<u32>(detail::globalPtr(val_235), 0x4, 0x10263910u);
                        } else {
                            u32 res_260 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_260) == 0))) {
                                u32 val_261 = (val_235 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_260), 0x0, val_261);
                                detail::writeField<u32>(detail::globalPtr(res_260), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(val_235), 0x8, 0x80u);
                        detail::writeField<u32>(detail::globalPtr(val_235), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, val_235);
                    } else {
                        u32 res_262 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_262) == 0))) {
                            if (!((static_cast<s32>(res_262) == 0))) {
                                u32 val_286 = (val_235 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_262), 0x0, val_286);
                                detail::writeField<u32>(detail::globalPtr(res_262), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_287 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_287) == 0))) {
                                    u32 val_288 = (val_235 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_287), 0x0,
                                                            val_288);
                                    detail::writeField<u32>(detail::globalPtr(res_287), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_262), 0x8, 0x80u);
                            detail::writeField<u32>(detail::globalPtr(res_262), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_262);
                        }
                    }
                    u32 val_289 = detail::readField<u32>(detail::globalPtr(val_235), 0x0);
                    u32 val_290 = (0x100a0000u + 0xffffafb8u);
                    detail::writeField<u32>(detail::globalPtr(val_235), 0x4, val_290);
                    u8 gflag_291 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_289), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_291)));
                } else {
                    u32 res_292 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
                    if (!((static_cast<s32>(res_292) == 0))) {
                        if (!((static_cast<s32>(res_292) == 0))) {
                            if (!((static_cast<s32>(res_292) == 0))) {
                                u32 val_316 = (res_292 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_292), 0x0, val_316);
                                detail::writeField<u32>(detail::globalPtr(res_292), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_317 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_317) == 0))) {
                                    u32 val_318 = (res_292 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_317), 0x0,
                                                            val_318);
                                    detail::writeField<u32>(detail::globalPtr(res_317), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_292), 0x8, 0x80u);
                            detail::writeField<u32>(detail::globalPtr(res_292), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_292);
                        } else {
                            u32 res_319 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_319) == 0))) {
                                if (!((static_cast<s32>(res_319) == 0))) {
                                    u32 val_343 = (res_292 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_319), 0x0,
                                                            val_343);
                                    detail::writeField<u32>(detail::globalPtr(res_319), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_344 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_344) == 0))) {
                                        u32 val_345 = (res_292 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_344), 0x0,
                                                                val_345);
                                        detail::writeField<u32>(detail::globalPtr(res_344), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_319), 0x8, 0x80u);
                                detail::writeField<u32>(detail::globalPtr(res_319), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_319);
                            }
                        }
                        u32 val_346 = detail::readField<u32>(detail::globalPtr(res_292), 0x0);
                        u32 val_347 = (0x100a0000u + 0xffffafb8u);
                        detail::writeField<u32>(detail::globalPtr(res_292), 0x4, val_347);
                        u8 gflag_348 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_346), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_348)));
                    }
                }
                u32 val_349 = (0x100a0000u + 0xffffafe8u);
                detail::writeField<u32>(detail::globalPtr(val_235), 0x4, val_349);
            } else {
                u32 res_350 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
                if (!((static_cast<s32>(res_350) == 0))) {
                    if (!((static_cast<s32>(res_350) == 0))) {
                        if (!((static_cast<s32>(res_350) == 0))) {
                            if (!((static_cast<s32>(res_350) == 0))) {
                                u32 val_374 = (res_350 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_350), 0x0, val_374);
                                detail::writeField<u32>(detail::globalPtr(res_350), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_375 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_375) == 0))) {
                                    u32 val_376 = (res_350 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_375), 0x0,
                                                            val_376);
                                    detail::writeField<u32>(detail::globalPtr(res_375), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_350), 0x8, 0x80u);
                            detail::writeField<u32>(detail::globalPtr(res_350), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_350);
                        } else {
                            u32 res_377 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_377) == 0))) {
                                if (!((static_cast<s32>(res_377) == 0))) {
                                    u32 val_401 = (res_350 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_377), 0x0,
                                                            val_401);
                                    detail::writeField<u32>(detail::globalPtr(res_377), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_402 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_402) == 0))) {
                                        u32 val_403 = (res_350 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_402), 0x0,
                                                                val_403);
                                        detail::writeField<u32>(detail::globalPtr(res_402), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_377), 0x8, 0x80u);
                                detail::writeField<u32>(detail::globalPtr(res_377), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_377);
                            }
                        }
                        u32 val_404 = detail::readField<u32>(detail::globalPtr(res_350), 0x0);
                        u32 val_405 = (0x100a0000u + 0xffffafb8u);
                        detail::writeField<u32>(detail::globalPtr(res_350), 0x4, val_405);
                        u8 gflag_406 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_404), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_406)));
                    } else {
                        u32 res_407 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
                        if (!((static_cast<s32>(res_407) == 0))) {
                            if (!((static_cast<s32>(res_407) == 0))) {
                                if (!((static_cast<s32>(res_407) == 0))) {
                                    u32 val_431 = (res_407 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_407), 0x0,
                                                            val_431);
                                    detail::writeField<u32>(detail::globalPtr(res_407), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_432 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_432) == 0))) {
                                        u32 val_433 = (res_407 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_432), 0x0,
                                                                val_433);
                                        detail::writeField<u32>(detail::globalPtr(res_432), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_407), 0x8, 0x80u);
                                detail::writeField<u32>(detail::globalPtr(res_407), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_407);
                            } else {
                                u32 res_434 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                                if (!((static_cast<s32>(res_434) == 0))) {
                                    if (!((static_cast<s32>(res_434) == 0))) {
                                        u32 val_458 = (res_407 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_434), 0x0,
                                                                val_458);
                                        detail::writeField<u32>(detail::globalPtr(res_434), 0x4,
                                                                0x10263910u);
                                    } else {
                                        u32 res_459 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                        if (!((static_cast<s32>(res_459) == 0))) {
                                            u32 val_460 = (res_407 + 0xcu);
                                            detail::writeField<u32>(detail::globalPtr(res_459), 0x0,
                                                                    val_460);
                                            detail::writeField<u32>(detail::globalPtr(res_459), 0x4,
                                                                    0x10263910u);
                                        }
                                    }
                                    detail::writeField<u32>(detail::globalPtr(res_434), 0x8, 0x80u);
                                    detail::writeField<u32>(detail::globalPtr(res_434), 0x4,
                                                            0x10263950u);
                                    botw::abi::call<void>(0x030b0fbcu, res_434);
                                }
                            }
                            u32 val_461 = detail::readField<u32>(detail::globalPtr(res_407), 0x0);
                            u32 val_462 = (0x100a0000u + 0xffffafb8u);
                            detail::writeField<u32>(detail::globalPtr(res_407), 0x4, val_462);
                            u8 gflag_463 = detail::readGlobal<u8>(0x10263a00u);
                            detail::writeField<u8>(detail::globalPtr(val_461), 0x0,
                                                   static_cast<u8>(static_cast<u32>(gflag_463)));
                        }
                    }
                    u32 val_464 = (0x100a0000u + 0xffffafe8u);
                    detail::writeField<u32>(detail::globalPtr(res_350), 0x4, val_464);
                }
            }
        }
        mval_1 = res_233;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x023a472c, &action_SetGetFlag_SetGetFlag__023a472c);

ksys::act::ai::ActionBase* action_ShootArrow_ShootArrow__023af7a0(ksys::act::ai::ActionBase* self,
                                                                  u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02aa9b78u, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        u32 val_4 = (0x100a0000u + 0xffffdb48u);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x1c, 0x0u);
            u32 val_27 = (val_3 + 0x20u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x18, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x10, 0x0u);
            if (!((static_cast<s32>(val_27) == 0))) {
                u32 val_50 = (0x10260000u + 0x3a00u);
                detail::writeField<u32>(detail::globalPtr(val_27), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(val_27), 0x0, val_50);
            } else {
                u32 res_51 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_51) == 0))) {
                    u32 val_52 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x0, val_52);
                }
            }
            detail::writeField<u32>(detail::globalPtr(val_3), 0x28, 0x0u);
        } else {
            u32 res_53 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
            if (!((static_cast<s32>(res_53) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_53), 0x1c, 0x0u);
                u32 val_54 = (res_53 + 0x20u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_53), 0x10, 0x0u);
                if (!((static_cast<s32>(val_54) == 0))) {
                    u32 val_77 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(val_54), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(val_54), 0x0, val_77);
                } else {
                    u32 res_78 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_78) == 0))) {
                        u32 val_79 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x0, val_79);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_53), 0x28, 0x0u);
            }
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x3c),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0379393cu, detail::addOffset(self, 0x48));
        detail::writeField<u8>(self, 0x70, static_cast<u8>(0x0u));
        detail::writeField<f32>(self, 0x6c, 0.0f);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_80 = botw::abi::call<u32>(0x0308e578u, 0x74u);
        if (!((static_cast<s32>(res_80) == 0))) {
            botw::abi::call<void>(0x02aa9b78u, res_80, param_u1);
            u32 val_82 = (res_80 + 0x10u);
            u32 val_83 = (0x100a0000u + 0xffffdb48u);
            detail::writeField<u32>(detail::globalPtr(res_80), 0xc, val_83);
            if (!((static_cast<s32>(val_82) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_82), 0x1c, 0x0u);
                u32 val_106 = (val_82 + 0x20u);
                detail::writeField<u32>(detail::globalPtr(val_82), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_82), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_82), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_82), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_82), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_82), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_82), 0x10, 0x0u);
                if (!((static_cast<s32>(val_106) == 0))) {
                    u32 val_129 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(val_106), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(val_106), 0x0, val_129);
                } else {
                    u32 res_130 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_130) == 0))) {
                        u32 val_131 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(res_130), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_130), 0x0, val_131);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_82), 0x28, 0x0u);
            } else {
                u32 res_132 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                if (!((static_cast<s32>(res_132) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_132), 0x1c, 0x0u);
                    u32 val_133 = (res_132 + 0x20u);
                    detail::writeField<u32>(detail::globalPtr(res_132), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_132), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_132), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_132), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_132), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_132), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_132), 0x10, 0x0u);
                    if (!((static_cast<s32>(val_133) == 0))) {
                        u32 val_156 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(val_133), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(val_133), 0x0, val_156);
                    } else {
                        u32 res_157 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_157) == 0))) {
                            u32 val_158 = (0x10260000u + 0x3a00u);
                            detail::writeField<u32>(detail::globalPtr(res_157), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_157), 0x0, val_158);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_132), 0x28, 0x0u);
                }
            }
            u32 val_159 = (res_80 + 0x3cu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_159, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_160 = (res_80 + 0x48u);
            botw::abi::call<void>(0x0379393cu, val_160);
            detail::writeField<u8>(detail::globalPtr(res_80), 0x70, static_cast<u8>(0x0u));
            detail::writeField<f32>(detail::globalPtr(res_80), 0x6c, 0.0f);
        }
        mval_1 = res_80;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x023af7a0, &action_ShootArrow_ShootArrow__023af7a0);

void action_SideStep_SideStep__023b6ae4(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x58u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x60);
            u32 val_3 = (0x100a0000u + 0xffffed1cu);
            detail::writeField<u32>(self, 0x68, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x58));
            }
        }
        f32 fres_7 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_7);
        }
    }
    return;
}
BOTW_EXPORT(0x023b6ae4, &action_SideStep_SideStep__023b6ae4);

ksys::act::ai::ActionBase*
action_SideStepWait_SideStepWait__023b7c38(ksys::act::ai::ActionBase* self, u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        u32 val_4 = (0x100a0000u + 0xffffeff8u);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x18, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x24, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x28, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x1c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x20, 0x0u);
        } else {
            u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
            if (!((static_cast<s32>(res_27) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_27), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x20, 0x0u);
            }
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x3c),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_29 = (detail::guestAddrOf(self) + 0x48u);
        if (!(!((static_cast<s32>(val_29) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        u32 val_33 = (detail::guestAddrOf(self) + 0x6cu);
        if (!((static_cast<s32>(val_33) == 0))) {
            if (!((static_cast<s32>(val_33) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_33), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_33), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_33), 0x8, 0.0f);
            } else {
                u32 res_34 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_34) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_34), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_34), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_34), 0x8, 0.0f);
                }
            }
        } else {
            u32 res_35 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_35) == 0))) {
                if (!((static_cast<s32>(res_35) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_35), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_35), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_35), 0x8, 0.0f);
                } else {
                    u32 res_36 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_36) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_36), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_36), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_36), 0x8, 0.0f);
                    }
                }
            }
        }
        detail::writeField<f32>(self, 0x78, 0.0f);
        detail::writeField<u8>(self, 0x81, static_cast<u8>(0x0u));
        detail::writeField<u8>(self, 0x80, static_cast<u8>(0xffffffffu));
        detail::writeField<f32>(self, 0x7c, 0.0f);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_37 = botw::abi::call<u32>(0x0308e578u, 0x84u);
        if (!((static_cast<s32>(res_37) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_37, param_u1);
            u32 val_39 = (res_37 + 0x10u);
            u32 val_40 = (0x100a0000u + 0xffffeff8u);
            detail::writeField<u32>(detail::globalPtr(res_37), 0xc, val_40);
            if (!((static_cast<s32>(val_39) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_39), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_39), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_39), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_39), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_39), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_39), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_39), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_39), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_39), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_39), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_39), 0x20, 0x0u);
            } else {
                u32 res_63 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                if (!((static_cast<s32>(res_63) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x24, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x28, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x20, 0x0u);
                }
            }
            u32 val_64 = (res_37 + 0x3cu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_64, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_66 = (res_37 + 0x48u);
            if (!(!((static_cast<s32>(val_66) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            u32 val_70 = (res_37 + 0x6cu);
            if (!((static_cast<s32>(val_70) == 0))) {
                if (!((static_cast<s32>(val_70) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_70), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_70), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_70), 0x8, 0.0f);
                } else {
                    u32 res_71 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_71) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_71), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_71), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_71), 0x8, 0.0f);
                    }
                }
            } else {
                u32 res_72 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_72) == 0))) {
                    if (!((static_cast<s32>(res_72) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_72), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_72), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_72), 0x8, 0.0f);
                    } else {
                        u32 res_73 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_73) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_73), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_73), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_73), 0x8, 0.0f);
                        }
                    }
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_37), 0x78, 0.0f);
            detail::writeField<u8>(detail::globalPtr(res_37), 0x81, static_cast<u8>(0x0u));
            detail::writeField<u8>(detail::globalPtr(res_37), 0x80, static_cast<u8>(0xffffffffu));
            detail::writeField<f32>(detail::globalPtr(res_37), 0x7c, 0.0f);
        }
        mval_1 = res_37;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x023b7c38, &action_SideStepWait_SideStepWait__023b7c38);

u32 action_BlownOff_isChangeable__023be364(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x8c);
    u32 val_2 = (val_1 ^ 0x1u);
    u32 val_3 = detail::countLeadingZeros(val_2);
    u32 val_4 = (val_3 >> 5u);
    return val_4;
}
BOTW_EXPORT(0x023be364, &action_BlownOff_isChangeable__023be364);

u32 action_GetUpBase_isChangeable__023c43c0() { return 0x0u; }
BOTW_EXPORT(0x023c43c0, &action_GetUpBase_isChangeable__023c43c0);

u32 action_SiteBossLswordAttack_isChangeable__023c8560() { return 0x1u; }
BOTW_EXPORT(0x023c8560, &action_SiteBossLswordAttack_isChangeable__023c8560);

u32 action_SiteBossLswordAttack_isChangeable__023cf00c() { return 0x1u; }
BOTW_EXPORT(0x023cf00c, &action_SiteBossLswordAttack_isChangeable__023cf00c);

u32 action_BlownOff_isChangeable__023d8e08(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x8c);
    u32 val_2 = (val_1 ^ 0x1u);
    u32 val_3 = detail::countLeadingZeros(val_2);
    u32 val_4 = (val_3 >> 5u);
    return val_4;
}
BOTW_EXPORT(0x023d8e08, &action_BlownOff_isChangeable__023d8e08);

void action_SiteBossSwordAfterImageMove_SiteBossSwordAfterImageMove__023da260(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x18);
        u32 val_2 = (0x100a0000u + 0x4750u);
        detail::writeField<u32>(self, 0xc, val_2);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
            if (!(!((val_3 == detail::guestAddrOf(detail::addOffset(self, 0x44)))))) {
                detail::writeField<u32>(detail::globalPtr(val_1), 0x0, 0x0u);
            }
        }
        f32 fres_4 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_5 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_5) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_4);
        }
    }
    return;
}
BOTW_EXPORT(0x023da260, &action_SiteBossSwordAfterImageMove_SiteBossSwordAfterImageMove__023da260);

u32 action_KnockBackHitImpactForce_isChangeable__023ec320() { return 0x1u; }
BOTW_EXPORT(0x023ec320, &action_KnockBackHitImpactForce_isChangeable__023ec320);

void action_StalPartCatch_StalPartCatch__023f5560(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x84u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_3 = detail::readField<u32>(self, 0x8c);
            u32 val_4 = (0x100b0000u + 0xffff8b8cu);
            detail::writeField<u32>(self, 0x94, val_4);
            if (!((static_cast<s32>(val_3) == 0))) {
                u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x1c);
                u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x64);
                botw::abi::call<void>(val_7, val_3, detail::addOffset(self, 0x84));
            }
        }
        f32 fres_9 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_10 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_10) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_9);
        }
    }
    return;
}
BOTW_EXPORT(0x023f5560, &action_StalPartCatch_StalPartCatch__023f5560);

ksys::act::ai::ActionBase*
action_StepDoubleAttack_StepDoubleAttack__023f9d34(ksys::act::ai::ActionBase* self, u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (0x100b0000u + 0xffff9708u);
        u32 val_4 = (detail::guestAddrOf(self) + 0x10u);
        detail::writeField<u32>(self, 0xc, val_3);
        if (!((static_cast<s32>(val_4) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x1c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x18, 0x0u);
        } else {
            u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x20u);
            if (!((static_cast<s32>(res_28) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_28), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x18, 0x0u);
            }
        }
        u32 val_29 = (detail::guestAddrOf(self) + 0x30u);
        if (!((static_cast<s32>(val_29) == 0))) {
            if (!((static_cast<s32>(val_29) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_29), 0xc, 0x0u);
                u32 val_74 = (0x100b0000u + 0xffff961cu);
                detail::writeField<u32>(detail::globalPtr(val_29), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_29), 0x10, val_74);
                detail::writeField<u32>(detail::globalPtr(val_29), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_29), 0x0, 0x0u);
            } else {
                u32 res_75 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!((static_cast<s32>(res_75) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_75), 0xc, 0x0u);
                    u32 val_76 = (0x100b0000u + 0xffff961cu);
                    detail::writeField<u32>(detail::globalPtr(res_75), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_75), 0x10, val_76);
                    detail::writeField<u32>(detail::globalPtr(res_75), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_75), 0x0, 0x0u);
                }
            }
            detail::writeField<u8>(detail::globalPtr(val_29), 0x14, static_cast<u8>(0x0u));
            u32 val_77 = (0x101b0000u + 0x21bcu);
            detail::writeField<u32>(detail::globalPtr(val_29), 0x10, val_77);
        } else {
            u32 res_78 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_78) == 0))) {
                if (!((static_cast<s32>(res_78) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_78), 0xc, 0x0u);
                    u32 val_101 = (0x100b0000u + 0xffff961cu);
                    detail::writeField<u32>(detail::globalPtr(res_78), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_78), 0x10, val_101);
                    detail::writeField<u32>(detail::globalPtr(res_78), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_78), 0x0, 0x0u);
                } else {
                    u32 res_102 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!((static_cast<s32>(res_102) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_102), 0xc, 0x0u);
                        u32 val_103 = (0x100b0000u + 0xffff961cu);
                        detail::writeField<u32>(detail::globalPtr(res_102), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_102), 0x10, val_103);
                        detail::writeField<u32>(detail::globalPtr(res_102), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_102), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(res_78), 0x14, static_cast<u8>(0x0u));
                u32 val_104 = (0x101b0000u + 0x21bcu);
                detail::writeField<u32>(detail::globalPtr(res_78), 0x10, val_104);
            }
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x48),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_106 = (detail::guestAddrOf(self) + 0x58u);
        detail::writeField<f32>(self, 0x54, 0.0f);
        if (!(!((static_cast<s32>(val_106) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        u32 val_110 = (detail::guestAddrOf(self) + 0x7cu);
        if (!((static_cast<s32>(val_110) == 0))) {
            if (!((static_cast<s32>(val_110) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_110), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_110), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_110), 0x8, 0.0f);
            } else {
                u32 res_111 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_111) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_111), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_111), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_111), 0x8, 0.0f);
                }
            }
        } else {
            u32 res_112 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_112) == 0))) {
                if (!((static_cast<s32>(res_112) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_112), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_112), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_112), 0x8, 0.0f);
                } else {
                    u32 res_113 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_113) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_113), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_113), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_113), 0x8, 0.0f);
                    }
                }
            }
        }
        detail::writeField<u32>(self, 0x88, 0x0u);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_114 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
        if (!((static_cast<s32>(res_114) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_114, param_u1);
            u32 val_116 = (0x100b0000u + 0xffff9708u);
            u32 val_117 = (res_114 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_114), 0xc, val_116);
            if (!((static_cast<s32>(val_117) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_117), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_117), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_117), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_117), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_117), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_117), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_117), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_117), 0x18, 0x0u);
            } else {
                u32 res_141 = botw::abi::call<u32>(0x0308e578u, 0x20u);
                if (!((static_cast<s32>(res_141) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_141), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_141), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_141), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_141), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_141), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_141), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_141), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_141), 0x18, 0x0u);
                }
            }
            u32 val_142 = (res_114 + 0x30u);
            if (!((static_cast<s32>(val_142) == 0))) {
                if (!((static_cast<s32>(val_142) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_142), 0xc, 0x0u);
                    u32 val_187 = (0x100b0000u + 0xffff961cu);
                    detail::writeField<u32>(detail::globalPtr(val_142), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_142), 0x10, val_187);
                    detail::writeField<u32>(detail::globalPtr(val_142), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_142), 0x0, 0x0u);
                } else {
                    u32 res_188 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!((static_cast<s32>(res_188) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_188), 0xc, 0x0u);
                        u32 val_189 = (0x100b0000u + 0xffff961cu);
                        detail::writeField<u32>(detail::globalPtr(res_188), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_188), 0x10, val_189);
                        detail::writeField<u32>(detail::globalPtr(res_188), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_188), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(val_142), 0x14, static_cast<u8>(0x0u));
                u32 val_190 = (0x101b0000u + 0x21bcu);
                detail::writeField<u32>(detail::globalPtr(val_142), 0x10, val_190);
            } else {
                u32 res_191 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_191) == 0))) {
                    if (!((static_cast<s32>(res_191) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_191), 0xc, 0x0u);
                        u32 val_214 = (0x100b0000u + 0xffff961cu);
                        detail::writeField<u32>(detail::globalPtr(res_191), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_191), 0x10, val_214);
                        detail::writeField<u32>(detail::globalPtr(res_191), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_191), 0x0, 0x0u);
                    } else {
                        u32 res_215 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                        if (!((static_cast<s32>(res_215) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_215), 0xc, 0x0u);
                            u32 val_216 = (0x100b0000u + 0xffff961cu);
                            detail::writeField<u32>(detail::globalPtr(res_215), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_215), 0x10, val_216);
                            detail::writeField<u32>(detail::globalPtr(res_215), 0x8, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_215), 0x0, 0x0u);
                        }
                    }
                    detail::writeField<u8>(detail::globalPtr(res_191), 0x14, static_cast<u8>(0x0u));
                    u32 val_217 = (0x101b0000u + 0x21bcu);
                    detail::writeField<u32>(detail::globalPtr(res_191), 0x10, val_217);
                }
            }
            u32 val_218 = (res_114 + 0x48u);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_218, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_220 = (res_114 + 0x58u);
            detail::writeField<f32>(detail::globalPtr(res_114), 0x54, 0.0f);
            if (!(!((static_cast<s32>(val_220) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            u32 val_224 = (res_114 + 0x7cu);
            if (!((static_cast<s32>(val_224) == 0))) {
                if (!((static_cast<s32>(val_224) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_224), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_224), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_224), 0x8, 0.0f);
                } else {
                    u32 res_225 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_225) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_225), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_225), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_225), 0x8, 0.0f);
                    }
                }
            } else {
                u32 res_226 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_226) == 0))) {
                    if (!((static_cast<s32>(res_226) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_226), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_226), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_226), 0x8, 0.0f);
                    } else {
                        u32 res_227 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_227) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_227), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_227), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_227), 0x8, 0.0f);
                        }
                    }
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_114), 0x88, 0x0u);
        }
        mval_1 = res_114;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x023f9d34, &action_StepDoubleAttack_StepDoubleAttack__023f9d34);

void action_StepDoubleAttack_StepDoubleAttack__023fae40(ksys::act::ai::ActionBase* self,
                                                        u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x30u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x38);
            u32 val_3 = (0x100b0000u + 0xffff961cu);
            detail::writeField<u32>(self, 0x40, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x30));
            }
        }
        f32 fres_7 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_7);
        }
    }
    return;
}
BOTW_EXPORT(0x023fae40, &action_StepDoubleAttack_StepDoubleAttack__023fae40);

u32 action_GetUpBase_isChangeable__0240f850() { return 0x0u; }
BOTW_EXPORT(0x0240f850, &action_GetUpBase_isChangeable__0240f850);

void action_SwitchStepSliderConstraint_SwitchStepSliderConstraint__024178b0(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x10);
        detail::writeField<u32>(self, 0xc, 0x100ae7c0u);
        if (!((static_cast<s32>(val_1) == 0))) {
            botw::abi::call<void>(0x03458948u, val_1);
            detail::writeField<u32>(self, 0x10, 0x0u);
        }
        f32 fres_3 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_4 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_4) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_3);
        }
    }
    return;
}
BOTW_EXPORT(0x024178b0, &action_SwitchStepSliderConstraint_SwitchStepSliderConstraint__024178b0);

void action_Thrown_Thrown__02426bdc(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x3cu);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x44);
            u32 val_3 = (0x100b0000u + 0x1740u);
            detail::writeField<u32>(self, 0x4c, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x3c));
            }
        }
        f32 fres_7 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_7);
        }
    }
    return;
}
BOTW_EXPORT(0x02426bdc, &action_Thrown_Thrown__02426bdc);

void action_Tumble_Tumble__02430918(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x58u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x60);
            u32 val_3 = (0x100b0000u + 0x3bb8u);
            detail::writeField<u32>(self, 0x68, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x58));
            }
        }
        f32 fres_7 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_7);
        }
    }
    return;
}
BOTW_EXPORT(0x02430918, &action_Tumble_Tumble__02430918);

ksys::act::ai::ActionBase*
action_UnarmedAttack_UnarmedAttack__0243f440(ksys::act::ai::ActionBase* self, u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02aa9b78u, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        u32 val_4 = (0x100b0000u + 0x5cd8u);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x20, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x24, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x1c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x18, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
        } else {
            u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x28u);
            if (!((static_cast<s32>(res_28) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_28), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x8, 0x0u);
            }
        }
        u32 val_29 = (detail::guestAddrOf(self) + 0x38u);
        if (!((static_cast<s32>(val_29) == 0))) {
            if (!((static_cast<s32>(val_29) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_29), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_29), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_29), 0x10, 0x100b5b60u);
                detail::writeField<u32>(detail::globalPtr(val_29), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_29), 0x0, 0x0u);
            } else {
                u32 res_74 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!((static_cast<s32>(res_74) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_74), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_74), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_74), 0x10, 0x100b5b60u);
                    detail::writeField<u32>(detail::globalPtr(res_74), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_74), 0x0, 0x0u);
                }
            }
            detail::writeField<u8>(detail::globalPtr(val_29), 0x14, static_cast<u8>(0x0u));
            u32 val_75 = (0x101b0000u + 0x21bcu);
            detail::writeField<u32>(detail::globalPtr(val_29), 0x10, val_75);
        } else {
            u32 res_76 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_76) == 0))) {
                if (!((static_cast<s32>(res_76) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_76), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x10, 0x100b5b60u);
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x0, 0x0u);
                } else {
                    u32 res_99 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!((static_cast<s32>(res_99) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_99), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_99), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_99), 0x10, 0x100b5b60u);
                        detail::writeField<u32>(detail::globalPtr(res_99), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_99), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(res_76), 0x14, static_cast<u8>(0x0u));
                u32 val_100 = (0x101b0000u + 0x21bcu);
                detail::writeField<u32>(detail::globalPtr(res_76), 0x10, val_100);
            }
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x50),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0379393cu, detail::addOffset(self, 0x5c));
        u32 val_102 = (detail::guestAddrOf(self) + 0x80u);
        if (!((static_cast<s32>(val_102) == 0))) {
            if (!((static_cast<s32>(val_102) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_102), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_102), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_102), 0x8, 0.0f);
            } else {
                u32 res_103 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_103) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_103), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_103), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_103), 0x8, 0.0f);
                }
            }
        } else {
            u32 res_104 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_104) == 0))) {
                if (!((static_cast<s32>(res_104) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_104), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_104), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_104), 0x8, 0.0f);
                } else {
                    u32 res_105 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_105) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_105), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_105), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_105), 0x8, 0.0f);
                    }
                }
            }
        }
        detail::writeField<f32>(self, 0x8c, 0.0f);
        detail::writeField<f32>(self, 0x90, 0.0f);
        detail::writeField<u8>(self, 0x94, static_cast<u8>(0xffffffffu));
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_106 = botw::abi::call<u32>(0x0308e578u, 0x98u);
        if (!((static_cast<s32>(res_106) == 0))) {
            botw::abi::call<void>(0x02aa9b78u, res_106, param_u1);
            u32 val_108 = (res_106 + 0x10u);
            u32 val_109 = (0x100b0000u + 0x5cd8u);
            detail::writeField<u32>(detail::globalPtr(res_106), 0xc, val_109);
            if (!((static_cast<s32>(val_108) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_108), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_108), 0x8, 0x0u);
            } else {
                u32 res_133 = botw::abi::call<u32>(0x0308e578u, 0x28u);
                if (!((static_cast<s32>(res_133) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_133), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x24, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_133), 0x8, 0x0u);
                }
            }
            u32 val_134 = (res_106 + 0x38u);
            if (!((static_cast<s32>(val_134) == 0))) {
                if (!((static_cast<s32>(val_134) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_134), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_134), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_134), 0x10, 0x100b5b60u);
                    detail::writeField<u32>(detail::globalPtr(val_134), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_134), 0x0, 0x0u);
                } else {
                    u32 res_179 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!((static_cast<s32>(res_179) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_179), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_179), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_179), 0x10, 0x100b5b60u);
                        detail::writeField<u32>(detail::globalPtr(res_179), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_179), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(val_134), 0x14, static_cast<u8>(0x0u));
                u32 val_180 = (0x101b0000u + 0x21bcu);
                detail::writeField<u32>(detail::globalPtr(val_134), 0x10, val_180);
            } else {
                u32 res_181 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_181) == 0))) {
                    if (!((static_cast<s32>(res_181) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_181), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_181), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_181), 0x10, 0x100b5b60u);
                        detail::writeField<u32>(detail::globalPtr(res_181), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_181), 0x0, 0x0u);
                    } else {
                        u32 res_204 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                        if (!((static_cast<s32>(res_204) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_204), 0xc, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_204), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_204), 0x10, 0x100b5b60u);
                            detail::writeField<u32>(detail::globalPtr(res_204), 0x8, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_204), 0x0, 0x0u);
                        }
                    }
                    detail::writeField<u8>(detail::globalPtr(res_181), 0x14, static_cast<u8>(0x0u));
                    u32 val_205 = (0x101b0000u + 0x21bcu);
                    detail::writeField<u32>(detail::globalPtr(res_181), 0x10, val_205);
                }
            }
            u32 val_206 = (res_106 + 0x50u);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_206, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_207 = (res_106 + 0x5cu);
            botw::abi::call<void>(0x0379393cu, val_207);
            u32 val_209 = (res_106 + 0x80u);
            if (!((static_cast<s32>(val_209) == 0))) {
                if (!((static_cast<s32>(val_209) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_209), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_209), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_209), 0x8, 0.0f);
                } else {
                    u32 res_210 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_210) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_210), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_210), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_210), 0x8, 0.0f);
                    }
                }
            } else {
                u32 res_211 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_211) == 0))) {
                    if (!((static_cast<s32>(res_211) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_211), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_211), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_211), 0x8, 0.0f);
                    } else {
                        u32 res_212 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_212) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_212), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_212), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_212), 0x8, 0.0f);
                        }
                    }
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_106), 0x8c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_106), 0x90, 0.0f);
            detail::writeField<u8>(detail::globalPtr(res_106), 0x94, static_cast<u8>(0xffffffffu));
        }
        mval_1 = res_106;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0243f440, &action_UnarmedAttack_UnarmedAttack__0243f440);

void action_UnarmedAttack_UnarmedAttack__02440afc(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x38u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x40);
            u32 val_3 = (0x100b0000u + 0x5b60u);
            detail::writeField<u32>(self, 0x48, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x38));
            }
        }
        f32 fres_7 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_7);
        }
    }
    return;
}
BOTW_EXPORT(0x02440afc, &action_UnarmedAttack_UnarmedAttack__02440afc);

ksys::act::ai::ActionBase* action_VacuumedItemShootToTarget_VacuumedItemShootToTarget__02444d78(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02344874u, self, param_u1);
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u32 val_3 = (0x100b0000u + 0x699cu);
        detail::writeField<u32>(self, 0xc, val_3);
        botw::abi::call<void>(0x02b7dfe0u, detail::addOffset(self, 0x24), val_2);
        detail::writeField<u32>(self, 0x78, 0x0u);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
        if (!((static_cast<s32>(res_4) == 0))) {
            botw::abi::call<void>(0x02344874u, res_4, param_u1);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
            u32 val_6 = (0x100b0000u + 0x699cu);
            u32 val_7 = (res_4 + 0x24u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, val_6);
            botw::abi::call<void>(0x02b7dfe0u, val_7, val_5);
            detail::writeField<u32>(detail::globalPtr(res_4), 0x78, 0x0u);
        }
        mval_1 = res_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02444d78, &action_VacuumedItemShootToTarget_VacuumedItemShootToTarget__02444d78);

void action_WindControl_updateForPreDelete__02468bfc(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0362bf54u, detail::addOffset(self, 0xac));
    return;
}
BOTW_EXPORT(0x02468bfc, &action_WindControl_updateForPreDelete__02468bfc);

ksys::act::ai::ActionBase*
action_WolfLinkAmiiboWarp_WolfLinkAmiiboWarp__0246d9c8(ksys::act::ai::ActionBase* self,
                                                       u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(self, 0xc, 0x100be3dcu);
        u32 val_4 = (detail::guestAddrOf(self) + 0x14u);
        detail::writeField<u32>(self, 0x10, 0x0u);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                u32 val_28 = (val_3 + 0x3d4u);
                detail::writeField<u8>(detail::globalPtr(val_4), 0x8, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_28);
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x100be374u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x80000a8u);
            } else {
                u32 res_29 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_29) == 0))) {
                    u32 val_30 = (val_3 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(res_29), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_29), 0x0, val_30);
                    detail::writeField<u32>(detail::globalPtr(res_29), 0xc, 0x100be374u);
                    detail::writeField<u32>(detail::globalPtr(res_29), 0x4, 0x80000a8u);
                }
            }
            u32 val_31 = (0x100c0000u + 0xffffe38cu);
            u32 val_32 = (val_4 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_31);
            if (!((static_cast<s32>(val_32) == 0))) {
                u32 val_33 = (val_32 + 0x4u);
                detail::writeField<u32>(detail::globalPtr(val_32), 0x0, 0x0u);
                botw::abi::call<void>(0x04211384u, val_33, 0x4u);
                u32 val_35 = (val_32 + 0x4u);
                if (!((static_cast<s32>(val_35) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_35), 0x0, 0x0u);
                } else {
                    u32 res_36 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                    if (!((static_cast<s32>(res_36) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_36), 0x0, 0x0u);
                    }
                }
            } else {
                u32 res_37 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_37) == 0))) {
                    u32 val_38 = (res_37 + 0x4u);
                    detail::writeField<u32>(detail::globalPtr(res_37), 0x0, 0x0u);
                    botw::abi::call<void>(0x04211384u, val_38, 0x4u);
                    u32 val_40 = (res_37 + 0x4u);
                    if (!((static_cast<s32>(val_40) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_40), 0x0, 0x0u);
                    } else {
                        u32 res_41 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                        if (!((static_cast<s32>(res_41) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_41), 0x0, 0x0u);
                        }
                    }
                }
            }
        } else {
            u32 res_42 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_42) == 0))) {
                if (!((static_cast<s32>(res_42) == 0))) {
                    u32 val_66 = (val_3 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(res_42), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_42), 0x0, val_66);
                    detail::writeField<u32>(detail::globalPtr(res_42), 0xc, 0x100be374u);
                    detail::writeField<u32>(detail::globalPtr(res_42), 0x4, 0x80000a8u);
                } else {
                    u32 res_67 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_67) == 0))) {
                        u32 val_68 = (val_3 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_67), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_67), 0x0, val_68);
                        detail::writeField<u32>(detail::globalPtr(res_67), 0xc, 0x100be374u);
                        detail::writeField<u32>(detail::globalPtr(res_67), 0x4, 0x80000a8u);
                    }
                }
                u32 val_69 = (0x100c0000u + 0xffffe38cu);
                u32 val_70 = (res_42 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(res_42), 0xc, val_69);
                if (!((static_cast<s32>(val_70) == 0))) {
                    u32 val_71 = (val_70 + 0x4u);
                    detail::writeField<u32>(detail::globalPtr(val_70), 0x0, 0x0u);
                    botw::abi::call<void>(0x04211384u, val_71, 0x4u);
                    u32 val_73 = (val_70 + 0x4u);
                    if (!((static_cast<s32>(val_73) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_73), 0x0, 0x0u);
                    } else {
                        u32 res_74 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                        if (!((static_cast<s32>(res_74) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_74), 0x0, 0x0u);
                        }
                    }
                } else {
                    u32 res_75 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_75) == 0))) {
                        u32 val_76 = (res_75 + 0x4u);
                        detail::writeField<u32>(detail::globalPtr(res_75), 0x0, 0x0u);
                        botw::abi::call<void>(0x04211384u, val_76, 0x4u);
                        u32 val_78 = (res_75 + 0x4u);
                        if (!((static_cast<s32>(val_78) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(val_78), 0x0, 0x0u);
                        } else {
                            u32 res_79 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                            if (!((static_cast<s32>(res_79) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_79), 0x0, 0x0u);
                            }
                        }
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_80 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
        if (!((static_cast<s32>(res_80) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_80, param_u1);
            u32 val_82 = detail::readField<u32>(detail::globalPtr(res_80), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_80), 0xc, 0x100be3dcu);
            u32 val_83 = (res_80 + 0x14u);
            detail::writeField<u32>(detail::globalPtr(res_80), 0x10, 0x0u);
            if (!((static_cast<s32>(val_83) == 0))) {
                if (!((static_cast<s32>(val_83) == 0))) {
                    u32 val_107 = (val_82 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(val_83), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(val_83), 0x0, val_107);
                    detail::writeField<u32>(detail::globalPtr(val_83), 0xc, 0x100be374u);
                    detail::writeField<u32>(detail::globalPtr(val_83), 0x4, 0x80000a8u);
                } else {
                    u32 res_108 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_108) == 0))) {
                        u32 val_109 = (val_82 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_108), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_108), 0x0, val_109);
                        detail::writeField<u32>(detail::globalPtr(res_108), 0xc, 0x100be374u);
                        detail::writeField<u32>(detail::globalPtr(res_108), 0x4, 0x80000a8u);
                    }
                }
                u32 val_110 = (0x100c0000u + 0xffffe38cu);
                u32 val_111 = (val_83 + 0x10u);
                detail::writeField<u32>(detail::globalPtr(val_83), 0xc, val_110);
                if (!((static_cast<s32>(val_111) == 0))) {
                    u32 val_112 = (val_111 + 0x4u);
                    detail::writeField<u32>(detail::globalPtr(val_111), 0x0, 0x0u);
                    botw::abi::call<void>(0x04211384u, val_112, 0x4u);
                    u32 val_114 = (val_111 + 0x4u);
                    if (!((static_cast<s32>(val_114) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_114), 0x0, 0x0u);
                    } else {
                        u32 res_115 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                        if (!((static_cast<s32>(res_115) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_115), 0x0, 0x0u);
                        }
                    }
                } else {
                    u32 res_116 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_116) == 0))) {
                        u32 val_117 = (res_116 + 0x4u);
                        detail::writeField<u32>(detail::globalPtr(res_116), 0x0, 0x0u);
                        botw::abi::call<void>(0x04211384u, val_117, 0x4u);
                        u32 val_119 = (res_116 + 0x4u);
                        if (!((static_cast<s32>(val_119) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(val_119), 0x0, 0x0u);
                        } else {
                            u32 res_120 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                            if (!((static_cast<s32>(res_120) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_120), 0x0, 0x0u);
                            }
                        }
                    }
                }
            } else {
                u32 res_121 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_121) == 0))) {
                    if (!((static_cast<s32>(res_121) == 0))) {
                        u32 val_145 = (val_82 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_121), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_121), 0x0, val_145);
                        detail::writeField<u32>(detail::globalPtr(res_121), 0xc, 0x100be374u);
                        detail::writeField<u32>(detail::globalPtr(res_121), 0x4, 0x80000a8u);
                    } else {
                        u32 res_146 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_146) == 0))) {
                            u32 val_147 = (val_82 + 0x3d4u);
                            detail::writeField<u8>(detail::globalPtr(res_146), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_146), 0x0, val_147);
                            detail::writeField<u32>(detail::globalPtr(res_146), 0xc, 0x100be374u);
                            detail::writeField<u32>(detail::globalPtr(res_146), 0x4, 0x80000a8u);
                        }
                    }
                    u32 val_148 = (0x100c0000u + 0xffffe38cu);
                    u32 val_149 = (res_121 + 0x10u);
                    detail::writeField<u32>(detail::globalPtr(res_121), 0xc, val_148);
                    if (!((static_cast<s32>(val_149) == 0))) {
                        u32 val_150 = (val_149 + 0x4u);
                        detail::writeField<u32>(detail::globalPtr(val_149), 0x0, 0x0u);
                        botw::abi::call<void>(0x04211384u, val_150, 0x4u);
                        u32 val_152 = (val_149 + 0x4u);
                        if (!((static_cast<s32>(val_152) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(val_152), 0x0, 0x0u);
                        } else {
                            u32 res_153 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                            if (!((static_cast<s32>(res_153) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_153), 0x0, 0x0u);
                            }
                        }
                    } else {
                        u32 res_154 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_154) == 0))) {
                            u32 val_155 = (res_154 + 0x4u);
                            detail::writeField<u32>(detail::globalPtr(res_154), 0x0, 0x0u);
                            botw::abi::call<void>(0x04211384u, val_155, 0x4u);
                            u32 val_157 = (res_154 + 0x4u);
                            if (!((static_cast<s32>(val_157) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(val_157), 0x0, 0x0u);
                            } else {
                                u32 res_158 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                                if (!((static_cast<s32>(res_158) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_158), 0x0, 0x0u);
                                }
                            }
                        }
                    }
                }
            }
        }
        mval_1 = res_80;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0246d9c8, &action_WolfLinkAmiiboWarp_WolfLinkAmiiboWarp__0246d9c8);

u32 action_ArrowChargeAndShoot_getChild__024e54f0(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    u32 mval_3 = val_2;
    if (!(!((param_u1 < val_1)))) {
        u32 val_4 = (param_u1 << 2u);
        u32 val_5 = (val_2 + val_4);
        mval_3 = val_5;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_3), 0x0);
    return val_6;
}
BOTW_EXPORT(0x024e54f0, &action_ArrowChargeAndShoot_getChild__024e54f0);

void action_ArrowChargeAndShoot_postLeave__024e5518() {
    botw::abi::call<void>(0x037b7cd4u);
    return;
}
BOTW_EXPORT(0x024e5518, &action_ArrowChargeAndShoot_postLeave__024e5518);

void action_AssassinBossIronBallAttack_handlePendingChildChange__024f234c(
    ksys::act::ai::ActionBase* self) {
    u16 hval_1 = detail::readField<u16>(self, 0x14);
    botw::abi::call<void>(0x037b7e9cu, self, static_cast<u32>(hval_1), 0x0u);
    return;
}
BOTW_EXPORT(0x024f234c, &action_AssassinBossIronBallAttack_handlePendingChildChange__024f234c);

u32 action_AssassinBossIronBallAttack_getChild__024f2360(ksys::act::ai::ActionBase* self,
                                                         u32 param_u1) {
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    u32 mval_3 = val_2;
    if (!(!((param_u1 < val_1)))) {
        u32 val_4 = (param_u1 << 2u);
        u32 val_5 = (val_2 + val_4);
        mval_3 = val_5;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_3), 0x0);
    return val_6;
}
BOTW_EXPORT(0x024f2360, &action_AssassinBossIronBallAttack_getChild__024f2360);

void action_AssassinBossIronBallAttack_postLeave__024f2388() {
    botw::abi::call<void>(0x037b7cd4u);
    return;
}
BOTW_EXPORT(0x024f2388, &action_AssassinBossIronBallAttack_postLeave__024f2388);

void action_JumpAttack_handlePendingChildChange__026dd5a8(ksys::act::ai::ActionBase* self) {
    u16 hval_1 = detail::readField<u16>(self, 0x14);
    botw::abi::call<void>(0x037b7e9cu, self, static_cast<u32>(hval_1), 0x0u);
    return;
}
BOTW_EXPORT(0x026dd5a8, &action_JumpAttack_handlePendingChildChange__026dd5a8);

u32 action_JumpAttack_getChild__026dd5bc(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    u32 mval_3 = val_2;
    if (!(!((param_u1 < val_1)))) {
        u32 val_4 = (param_u1 << 2u);
        u32 val_5 = (val_2 + val_4);
        mval_3 = val_5;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_3), 0x0);
    return val_6;
}
BOTW_EXPORT(0x026dd5bc, &action_JumpAttack_getChild__026dd5bc);

void action_JumpAttack_postLeave__026dd5e4() {
    botw::abi::call<void>(0x037b7cd4u);
    return;
}
BOTW_EXPORT(0x026dd5e4, &action_JumpAttack_postLeave__026dd5e4);

void action_StalEnemyBlownOff_handlePendingChildChange__028eb8b8(ksys::act::ai::ActionBase* self) {
    u16 hval_1 = detail::readField<u16>(self, 0x14);
    botw::abi::call<void>(0x037b7e9cu, self, static_cast<u32>(hval_1), 0x0u);
    return;
}
BOTW_EXPORT(0x028eb8b8, &action_StalEnemyBlownOff_handlePendingChildChange__028eb8b8);

u32 action_StalEnemyBlownOff_getChild__028eb8cc(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    u32 mval_3 = val_2;
    if (!(!((param_u1 < val_1)))) {
        u32 val_4 = (param_u1 << 2u);
        u32 val_5 = (val_2 + val_4);
        mval_3 = val_5;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_3), 0x0);
    return val_6;
}
BOTW_EXPORT(0x028eb8cc, &action_StalEnemyBlownOff_getChild__028eb8cc);

void action_StalEnemyBlownOff_postLeave__028eb8f4() {
    botw::abi::call<void>(0x037b7cd4u);
    return;
}
BOTW_EXPORT(0x028eb8f4, &action_StalEnemyBlownOff_postLeave__028eb8f4);

u32 action_StalEnemyBlownOff_isFailed__028eba20(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 val_2 = ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
    u32 mval_3 = 0x1u;
    if (!(!((static_cast<s32>(val_2) == 0)))) {
        u32 val_4 = detail::readField<u32>(self, 0xc);
        (void)detail::readField<u32>(detail::globalPtr(val_4), 0xd4);
        u32 res_6 = detail::vcallAt<u32>(self, 0xc, 0xd4);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(res_6), 0xc);
        (void)detail::readField<u32>(detail::globalPtr(val_7), 0x24);
        u32 res_9 = detail::vcallWithThis<u32>(detail::globalPtr(res_6), 0xc, 0x24, res_6);
        u32 mval_10 = 0x1u;
        if (!(!((static_cast<s32>(res_9) == 0)))) {
            mval_10 = 0x0u;
        }
        mval_3 = mval_10;
    }
    u32 val_11 = (mval_3 & 0xffu);
    return val_11;
}
BOTW_EXPORT(0x028eba20, &action_StalEnemyBlownOff_isFailed__028eba20);

void action_StalPartCatch_handlePendingChildChange__028fc688(ksys::act::ai::ActionBase* self) {
    u16 hval_1 = detail::readField<u16>(self, 0x14);
    botw::abi::call<void>(0x037b7e9cu, self, static_cast<u32>(hval_1), 0x0u);
    return;
}
BOTW_EXPORT(0x028fc688, &action_StalPartCatch_handlePendingChildChange__028fc688);

u32 action_StalPartCatch_getChild__028fc69c(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    u32 mval_3 = val_2;
    if (!(!((param_u1 < val_1)))) {
        u32 val_4 = (param_u1 << 2u);
        u32 val_5 = (val_2 + val_4);
        mval_3 = val_5;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_3), 0x0);
    return val_6;
}
BOTW_EXPORT(0x028fc69c, &action_StalPartCatch_getChild__028fc69c);

void action_StalPartCatch_postLeave__028fc6c4() {
    botw::abi::call<void>(0x037b7cd4u);
    return;
}
BOTW_EXPORT(0x028fc6c4, &action_StalPartCatch_postLeave__028fc6c4);

ksys::act::ai::ActionBase*
action_CameraAiming_CameraAiming__02b906e0(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02b8f3fcu, self, param_u1);
        detail::writeField<u32>(self, 0xc, 0x101b2b4cu);
        detail::writeField<f32>(self, 0x28, 0.0f);
        u32 val_2 = (0x101b0000u + 0x2b3cu);
        detail::writeField<f32>(self, 0x2c, 0.0f);
        detail::writeField<u32>(self, 0x14, val_2);
        u32 gval_3 = detail::readGlobal<u32>(0x10549dd0u);
        u32 val_4 = (0x10550000u + 0xffff9dd0u);
        detail::writeField<u32>(self, 0x30, gval_3);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x4);
        detail::writeField<u32>(self, 0x34, val_5);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x8);
        detail::writeField<u32>(self, 0x38, val_6);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        detail::writeField<u32>(self, 0x3c, val_7);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_4), 0x4);
        detail::writeField<u32>(self, 0x40, val_8);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_4), 0x8);
        detail::writeField<f32>(self, 0x4c, 0.0f);
        detail::writeField<u32>(self, 0x44, val_9);
        detail::writeField<f32>(self, 0x48, 0.0f);
        botw::abi::call<void>(0x02dbc3c0u, detail::addOffset(self, 0x50));
        f32 fres_10 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x12c, fres_10);
        f32 fres_11 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x130, fres_11);
        f32 fres_12 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x134, fres_12);
        f32 fres_13 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x148, 0.0f);
        detail::writeField<f32>(self, 0x140, 0.0f);
        detail::writeField<u32>(self, 0x13c, 0x0u);
        detail::writeField<f32>(self, 0x144, 0.0f);
        detail::writeField<f32>(self, 0x138, fres_13);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        detail::writeField<u32>(self, 0x14c, val_14);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_4), 0x4);
        detail::writeField<u32>(self, 0x150, val_15);
        u32 val_16 = detail::readField<u32>(detail::globalPtr(val_4), 0x8);
        detail::writeField<u32>(self, 0x154, val_16);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        detail::writeField<u32>(self, 0x158, val_17);
        u32 val_18 = detail::readField<u32>(detail::globalPtr(val_4), 0x4);
        detail::writeField<u32>(self, 0x15c, val_18);
        u32 val_19 = detail::readField<u32>(detail::globalPtr(val_4), 0x8);
        detail::writeField<f32>(self, 0x180, 0.0f);
        detail::writeField<f32>(self, 0x174, 0.0f);
        detail::writeField<f32>(self, 0x164, 0.6f);
        detail::writeField<f32>(self, 0x168, 0.9f);
        detail::writeField<f32>(self, 0x16c, 0.4f);
        detail::writeField<u32>(self, 0x160, val_19);
        detail::writeField<f32>(self, 0x17c, 0.0f);
        detail::writeField<f32>(self, 0x178, 0.0f);
        detail::writeField<f32>(self, 0x170, 0.9f);
        botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x184));
        f32 fres_20 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<u32>(self, 0x1a8, 0x0u);
        detail::writeField<u32>(self, 0x1a0, 0x0u);
        detail::writeField<u8>(self, 0x200, static_cast<u8>(0x2u));
        detail::writeField<u32>(self, 0x1f4, 0x0u);
        detail::writeField<u8>(self, 0x201, static_cast<u8>(0x2u));
        detail::writeField<u32>(self, 0x1d4, 0x0u);
        detail::writeField<u8>(self, 0x202, static_cast<u8>(0x2u));
        detail::writeField<f32>(self, 0x1f8, 0.0f);
        detail::writeField<u32>(self, 0x1b4, 0x0u);
        detail::writeField<f32>(self, 0x1fc, 0.0f);
        detail::writeField<f32>(self, 0x19c, fres_20);
        detail::writeField<u32>(self, 0x1c8, 0x0u);
        detail::writeField<u32>(self, 0x1d0, 0x0u);
        detail::writeField<u32>(self, 0x1e8, 0x0u);
        detail::writeField<u32>(self, 0x1e4, 0x0u);
        detail::writeField<u32>(self, 0x1b0, 0x0u);
        detail::writeField<u32>(self, 0x1ac, 0x0u);
        detail::writeField<u32>(self, 0x1bc, 0x0u);
        detail::writeField<u32>(self, 0x1dc, 0x0u);
        detail::writeField<u32>(self, 0x1cc, 0x0u);
        detail::writeField<u32>(self, 0x1c4, 0x0u);
        detail::writeField<u32>(self, 0x1ec, 0x0u);
        detail::writeField<u8>(self, 0x203, static_cast<u8>(0x0u));
        detail::writeField<u32>(self, 0x1b8, 0x0u);
        detail::writeField<u32>(self, 0x1c0, 0x0u);
        detail::writeField<u32>(self, 0x1d8, 0x0u);
        detail::writeField<u32>(self, 0x1e0, 0x0u);
        detail::writeField<u32>(self, 0x1f0, 0x0u);
        detail::writeField<u32>(self, 0x1a4, 0x0u);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0x204u);
        if (!((static_cast<s32>(res_21) == 0))) {
            botw::abi::call<void>(0x02b8f3fcu, res_21, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_21), 0xc, 0x101b2b4cu);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x28, 0.0f);
            u32 val_22 = (0x101b0000u + 0x2b3cu);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x2c, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x14, val_22);
            u32 gval_23 = detail::readGlobal<u32>(0x10549dd0u);
            u32 val_24 = (0x10550000u + 0xffff9dd0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x30, gval_23);
            u32 val_25 = detail::readField<u32>(detail::globalPtr(val_24), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x34, val_25);
            u32 val_26 = detail::readField<u32>(detail::globalPtr(val_24), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x38, val_26);
            u32 val_27 = detail::readField<u32>(detail::globalPtr(val_24), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x3c, val_27);
            u32 val_28 = detail::readField<u32>(detail::globalPtr(val_24), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x40, val_28);
            u32 val_29 = detail::readField<u32>(detail::globalPtr(val_24), 0x8);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x4c, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x44, val_29);
            u32 val_30 = (res_21 + 0x50u);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x48, 0.0f);
            botw::abi::call<void>(0x02dbc3c0u, val_30);
            f32 fres_31 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x12c, fres_31);
            f32 fres_32 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x130, fres_32);
            f32 fres_33 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x134, fres_33);
            f32 fres_34 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x148, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x140, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x13c, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x144, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x138, fres_34);
            u32 val_35 = detail::readField<u32>(detail::globalPtr(val_24), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x14c, val_35);
            u32 val_36 = detail::readField<u32>(detail::globalPtr(val_24), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x150, val_36);
            u32 val_37 = detail::readField<u32>(detail::globalPtr(val_24), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x154, val_37);
            u32 val_38 = detail::readField<u32>(detail::globalPtr(val_24), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x158, val_38);
            u32 val_39 = detail::readField<u32>(detail::globalPtr(val_24), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x15c, val_39);
            u32 val_40 = detail::readField<u32>(detail::globalPtr(val_24), 0x8);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x180, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x174, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x164, 0.6f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x168, 0.9f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x16c, 0.4f);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x160, val_40);
            u32 val_41 = (res_21 + 0x184u);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x17c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x178, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x170, 0.9f);
            botw::abi::call<void>(0x02c11290u, val_41);
            f32 fres_42 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1a8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1a0, 0x0u);
            detail::writeField<u8>(detail::globalPtr(res_21), 0x200, static_cast<u8>(0x2u));
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1f4, 0x0u);
            detail::writeField<u8>(detail::globalPtr(res_21), 0x201, static_cast<u8>(0x2u));
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1d4, 0x0u);
            detail::writeField<u8>(detail::globalPtr(res_21), 0x202, static_cast<u8>(0x2u));
            detail::writeField<f32>(detail::globalPtr(res_21), 0x1f8, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1b4, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x1fc, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_21), 0x19c, fres_42);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1c8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1d0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1e8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1e4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1b0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1ac, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1bc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1dc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1cc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1c4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1ec, 0x0u);
            detail::writeField<u8>(detail::globalPtr(res_21), 0x203, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1b8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1c0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1d8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1e0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1f0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_21), 0x1a4, 0x0u);
        }
        mval_1 = res_21;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02b906e0, &action_CameraAiming_CameraAiming__02b906e0);

ksys::act::ai::ActionBase*
action_CameraAiming2_CameraAiming2__02b93738(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02b8f3fcu, self, param_u1);
        detail::writeField<u32>(self, 0xc, 0x101b2eb4u);
        detail::writeField<f32>(self, 0x34, 0.0f);
        detail::writeField<f32>(self, 0x28, 0.0f);
        detail::writeField<u32>(self, 0x14, 0x101b2ea4u);
        detail::writeField<f32>(self, 0x30, 0.0f);
        detail::writeField<f32>(self, 0x2c, 0.0f);
        u32 gval_2 = detail::readGlobal<u32>(0x10549dd0u);
        u32 val_3 = (0x10550000u + 0xffff9dd0u);
        detail::writeField<u32>(self, 0x38, gval_2);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
        detail::writeField<u32>(self, 0x3c, val_4);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
        detail::writeField<u32>(self, 0x40, val_5);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        detail::writeField<u32>(self, 0x44, val_6);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
        detail::writeField<u32>(self, 0x48, val_7);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
        detail::writeField<f32>(self, 0x54, 0.0f);
        detail::writeField<u32>(self, 0x4c, val_8);
        detail::writeField<f32>(self, 0x50, 0.0f);
        botw::abi::call<void>(0x02dbc3c0u, detail::addOffset(self, 0x58));
        f32 fres_9 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x134, fres_9);
        f32 fres_10 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x150, 0.0f);
        detail::writeField<f32>(self, 0x14c, 0.0f);
        detail::writeField<f32>(self, 0x138, fres_10);
        detail::writeField<f32>(self, 0x144, 0.4f);
        detail::writeField<f32>(self, 0x154, 0.0f);
        detail::writeField<f32>(self, 0x140, 0.9f);
        detail::writeField<f32>(self, 0x148, 0.9f);
        detail::writeField<f32>(self, 0x13c, 0.6f);
        detail::writeField<f32>(self, 0x158, 0.0f);
        botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x15c));
        f32 fres_11 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x1ec, 0.0f);
        detail::writeField<u32>(self, 0x188, 0x0u);
        detail::writeField<f32>(self, 0x1fc, 0.0f);
        detail::writeField<u32>(self, 0x1b4, 0x0u);
        detail::writeField<f32>(self, 0x1f8, 0.0f);
        detail::writeField<u32>(self, 0x18c, 0x0u);
        detail::writeField<u32>(self, 0x17c, 0x0u);
        detail::writeField<u32>(self, 0x184, 0x0u);
        detail::writeField<u32>(self, 0x1b8, 0x0u);
        detail::writeField<u32>(self, 0x1b0, 0x0u);
        detail::writeField<u32>(self, 0x19c, 0x0u);
        detail::writeField<u32>(self, 0x198, 0x0u);
        detail::writeField<u8>(self, 0x210, static_cast<u8>(0x2u));
        detail::writeField<u32>(self, 0x1c4, 0x0u);
        detail::writeField<u32>(self, 0x1d4, 0x0u);
        detail::writeField<f32>(self, 0x1e8, 0.0f);
        detail::writeField<u32>(self, 0x1ac, 0x0u);
        detail::writeField<u32>(self, 0x1a4, 0x0u);
        detail::writeField<u32>(self, 0x1d8, 0x0u);
        detail::writeField<u32>(self, 0x190, 0x0u);
        detail::writeField<u32>(self, 0x194, 0x0u);
        detail::writeField<f32>(self, 0x1f4, 0.0f);
        detail::writeField<u32>(self, 0x1d0, 0x0u);
        detail::writeField<u32>(self, 0x180, 0x0u);
        detail::writeField<u32>(self, 0x20c, 0x0u);
        detail::writeField<f32>(self, 0x1f0, 0.0f);
        detail::writeField<u32>(self, 0x1dc, 0x0u);
        detail::writeField<f32>(self, 0x200, 0.0f);
        detail::writeField<u32>(self, 0x178, 0x0u);
        detail::writeField<f32>(self, 0x174, fres_11);
        detail::writeField<u32>(self, 0x1cc, 0x0u);
        detail::writeField<u32>(self, 0x1a0, 0x0u);
        detail::writeField<f32>(self, 0x208, 0.0f);
        detail::writeField<u32>(self, 0x1c0, 0x0u);
        detail::writeField<f32>(self, 0x1e0, 0.0f);
        detail::writeField<f32>(self, 0x1e4, 0.0f);
        detail::writeField<u32>(self, 0x1a8, 0x0u);
        detail::writeField<f32>(self, 0x204, 0.0f);
        detail::writeField<u32>(self, 0x1c8, 0x0u);
        detail::writeField<u32>(self, 0x1bc, 0x0u);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x214u);
        if (!((static_cast<s32>(res_12) == 0))) {
            botw::abi::call<void>(0x02b8f3fcu, res_12, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_12), 0xc, 0x101b2eb4u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x34, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x28, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x14, 0x101b2ea4u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x30, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x2c, 0.0f);
            u32 gval_13 = detail::readGlobal<u32>(0x10549dd0u);
            u32 val_14 = (0x10550000u + 0xffff9dd0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x38, gval_13);
            u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x3c, val_15);
            u32 val_16 = detail::readField<u32>(detail::globalPtr(val_14), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x40, val_16);
            u32 val_17 = detail::readField<u32>(detail::globalPtr(val_14), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x44, val_17);
            u32 val_18 = detail::readField<u32>(detail::globalPtr(val_14), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x48, val_18);
            u32 val_19 = detail::readField<u32>(detail::globalPtr(val_14), 0x8);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x54, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x4c, val_19);
            u32 val_20 = (res_12 + 0x58u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x50, 0.0f);
            botw::abi::call<void>(0x02dbc3c0u, val_20);
            f32 fres_21 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x134, fres_21);
            f32 fres_22 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x150, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x14c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x138, fres_22);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x144, 0.4f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x154, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x140, 0.9f);
            u32 val_23 = (res_12 + 0x15cu);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x148, 0.9f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x13c, 0.6f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x158, 0.0f);
            botw::abi::call<void>(0x02c11290u, val_23);
            f32 fres_24 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x1ec, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x188, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x1fc, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1b4, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x1f8, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x18c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x17c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x184, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1b8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1b0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x19c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x198, 0x0u);
            detail::writeField<u8>(detail::globalPtr(res_12), 0x210, static_cast<u8>(0x2u));
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1c4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1d4, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x1e8, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1ac, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1a4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1d8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x190, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x194, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x1f4, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1d0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x180, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x20c, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x1f0, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1dc, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x200, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x178, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x174, fres_24);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1cc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1a0, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x208, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1c0, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x1e0, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x1e4, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1a8, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x204, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1c8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1bc, 0x0u);
        }
        mval_1 = res_12;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02b93738, &action_CameraAiming2_CameraAiming2__02b93738);

ksys::act::ai::ActionBase*
action_CameraClimbObj_CameraClimbObj__02b9e064(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02b8f3fcu, self, param_u1);
        detail::writeField<u32>(self, 0xc, 0x101b3710u);
        detail::writeField<u32>(self, 0x14, 0x101b3700u);
        u32 gval_2 = detail::readGlobal<u32>(0x10549dd0u);
        u32 val_3 = (0x10550000u + 0xffff9dd0u);
        detail::writeField<u32>(self, 0x28, gval_2);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
        detail::writeField<u32>(self, 0x2c, val_4);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
        detail::writeField<u32>(self, 0x30, val_5);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        detail::writeField<u32>(self, 0x34, val_6);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
        detail::writeField<u32>(self, 0x38, val_7);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
        detail::writeField<f32>(self, 0x40, 0.0f);
        detail::writeField<u32>(self, 0x3c, val_8);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        detail::writeField<u32>(self, 0x44, val_9);
        u32 val_10 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
        detail::writeField<u32>(self, 0x48, val_10);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
        detail::writeField<u32>(self, 0x4c, val_11);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        detail::writeField<u32>(self, 0x50, val_12);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
        detail::writeField<u32>(self, 0x54, val_13);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
        detail::writeField<f32>(self, 0x5c, 0.0f);
        detail::writeField<u32>(self, 0x58, val_14);
        f32 fres_15 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x60, fres_15);
        f32 fres_16 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x64, fres_16);
        f32 fres_17 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x68, fres_17);
        f32 fres_18 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x70, 0.0f);
        detail::writeField<f32>(self, 0x74, 0.0f);
        detail::writeField<f32>(self, 0x7c, 0.0f);
        detail::writeField<f32>(self, 0x78, 0.0f);
        detail::writeField<f32>(self, 0x6c, fres_18);
        botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x80));
        f32 fres_19 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0xbc, 0.0f);
        detail::writeField<f32>(self, 0xc8, 0.0f);
        detail::writeField<u32>(self, 0xa8, 0x0u);
        detail::writeField<f32>(self, 0x98, fres_19);
        detail::writeField<u32>(self, 0xb0, 0x0u);
        detail::writeField<f32>(self, 0xcc, 0.0f);
        detail::writeField<u32>(self, 0x9c, 0x0u);
        detail::writeField<f32>(self, 0xc0, 0.0f);
        detail::writeField<u32>(self, 0xb8, 0x0u);
        detail::writeField<f32>(self, 0xc4, 0.0f);
        detail::writeField<u32>(self, 0xa0, 0x0u);
        detail::writeField<u32>(self, 0xa4, 0x0u);
        detail::writeField<u32>(self, 0xac, 0x0u);
        detail::writeField<u32>(self, 0xb4, 0x0u);
        botw::abi::call<void>(0x02b9e004u, detail::addOffset(self, 0xd0));
        detail::writeField<u8>(self, 0xd1, static_cast<u8>(0x3u));
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_20 = botw::abi::call<u32>(0x0308e578u, 0xd4u);
        if (!((static_cast<s32>(res_20) == 0))) {
            botw::abi::call<void>(0x02b8f3fcu, res_20, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_20), 0xc, 0x101b3710u);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x14, 0x101b3700u);
            u32 gval_21 = detail::readGlobal<u32>(0x10549dd0u);
            u32 val_22 = (0x10550000u + 0xffff9dd0u);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x28, gval_21);
            u32 val_23 = detail::readField<u32>(detail::globalPtr(val_22), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x2c, val_23);
            u32 val_24 = detail::readField<u32>(detail::globalPtr(val_22), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x30, val_24);
            u32 val_25 = detail::readField<u32>(detail::globalPtr(val_22), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x34, val_25);
            u32 val_26 = detail::readField<u32>(detail::globalPtr(val_22), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x38, val_26);
            u32 val_27 = detail::readField<u32>(detail::globalPtr(val_22), 0x8);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x40, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x3c, val_27);
            u32 val_28 = detail::readField<u32>(detail::globalPtr(val_22), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x44, val_28);
            u32 val_29 = detail::readField<u32>(detail::globalPtr(val_22), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x48, val_29);
            u32 val_30 = detail::readField<u32>(detail::globalPtr(val_22), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x4c, val_30);
            u32 val_31 = detail::readField<u32>(detail::globalPtr(val_22), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x50, val_31);
            u32 val_32 = detail::readField<u32>(detail::globalPtr(val_22), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x54, val_32);
            u32 val_33 = detail::readField<u32>(detail::globalPtr(val_22), 0x8);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x5c, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x58, val_33);
            f32 fres_34 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x60, fres_34);
            f32 fres_35 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x64, fres_35);
            f32 fres_36 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x68, fres_36);
            f32 fres_37 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x70, 0.0f);
            u32 val_38 = (res_20 + 0x80u);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x74, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x7c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x78, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x6c, fres_37);
            botw::abi::call<void>(0x02c11290u, val_38);
            f32 fres_39 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_20), 0xbc, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_20), 0xc8, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_20), 0xa8, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_20), 0x98, fres_39);
            detail::writeField<u32>(detail::globalPtr(res_20), 0xb0, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_20), 0xcc, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_20), 0x9c, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_20), 0xc0, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_20), 0xb8, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_20), 0xc4, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_20), 0xa0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_20), 0xa4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_20), 0xac, 0x0u);
            u32 val_40 = (res_20 + 0xd0u);
            detail::writeField<u32>(detail::globalPtr(res_20), 0xb4, 0x0u);
            botw::abi::call<void>(0x02b9e004u, val_40);
            detail::writeField<u8>(detail::globalPtr(res_20), 0xd1, static_cast<u8>(0x3u));
        }
        mval_1 = res_20;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02b9e064, &action_CameraClimbObj_CameraClimbObj__02b9e064);

ksys::act::ai::ActionBase*
action_CameraEventTalk_CameraEventTalk__02bc66b0(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02ba8bf0u, self, param_u1);
        detail::writeField<u32>(self, 0xc, 0x101b8e64u);
        u32 val_3 = (detail::guestAddrOf(self) + 0x28u);
        detail::writeField<u32>(self, 0x14, 0x101b8e54u);
        if (!(!((static_cast<s32>(val_3) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        u32 val_6 = (detail::guestAddrOf(self) + 0x34u);
        if (!((static_cast<s32>(val_6) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_6), 0x0, 0.0f);
            f32 fres_30 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_6), 0x4, fres_30);
            f32 fres_31 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_6), 0x8, fres_31);
        } else {
            u32 res_32 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_32) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_32), 0x0, 0.0f);
                f32 fres_33 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_32), 0x4, fres_33);
                f32 fres_34 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_32), 0x8, fres_34);
            }
        }
        detail::writeField<f32>(self, 0x40, 0.0f);
        detail::writeField<f32>(self, 0x44, 0.0f);
        detail::writeField<f32>(self, 0x48, 0.0f);
        botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x4c));
        detail::writeField<f32>(self, 0x64, 0.0f);
        detail::writeField<u32>(self, 0x68, 0x0u);
        detail::writeField<u8>(self, 0xac, static_cast<u8>(0x1u));
        detail::writeField<u32>(self, 0x98, 0x0u);
        detail::writeField<u32>(self, 0xa8, 0x0u);
        detail::writeField<u32>(self, 0x78, 0x0u);
        detail::writeField<u32>(self, 0x6c, 0x0u);
        detail::writeField<u32>(self, 0x7c, 0x0u);
        detail::writeField<u32>(self, 0x8c, 0x0u);
        detail::writeField<u32>(self, 0x9c, 0x0u);
        detail::writeField<u32>(self, 0xa4, 0x0u);
        detail::writeField<u32>(self, 0x94, 0x0u);
        detail::writeField<u32>(self, 0x84, 0x0u);
        detail::writeField<u32>(self, 0x74, 0x0u);
        detail::writeField<u32>(self, 0x70, 0x0u);
        detail::writeField<u32>(self, 0x80, 0x0u);
        detail::writeField<u32>(self, 0x90, 0x0u);
        detail::writeField<u32>(self, 0xa0, 0x0u);
        detail::writeField<u32>(self, 0x88, 0x0u);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_35 = botw::abi::call<u32>(0x0308e578u, 0xb0u);
        if (!((static_cast<s32>(res_35) == 0))) {
            botw::abi::call<void>(0x02ba8bf0u, res_35, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_35), 0xc, 0x101b8e64u);
            u32 val_37 = (res_35 + 0x28u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x14, 0x101b8e54u);
            if (!(!((static_cast<s32>(val_37) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            u32 val_40 = (res_35 + 0x34u);
            if (!((static_cast<s32>(val_40) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_40), 0x0, 0.0f);
                f32 fres_64 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_40), 0x4, fres_64);
                f32 fres_65 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_40), 0x8, fres_65);
            } else {
                u32 res_66 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_66) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_66), 0x0, 0.0f);
                    f32 fres_67 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_66), 0x4, fres_67);
                    f32 fres_68 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_66), 0x8, fres_68);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_35), 0x40, 0.0f);
            u32 val_69 = (res_35 + 0x4cu);
            detail::writeField<f32>(detail::globalPtr(res_35), 0x44, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_35), 0x48, 0.0f);
            botw::abi::call<void>(0x02c11290u, val_69);
            detail::writeField<f32>(detail::globalPtr(res_35), 0x64, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x68, 0x0u);
            detail::writeField<u8>(detail::globalPtr(res_35), 0xac, static_cast<u8>(0x1u));
            detail::writeField<u32>(detail::globalPtr(res_35), 0x98, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0xa8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x78, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x6c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x7c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x8c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x9c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0xa4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x94, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x84, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x74, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x70, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x80, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x90, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0xa0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_35), 0x88, 0x0u);
        }
        mval_1 = res_35;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02bc66b0, &action_CameraEventTalk_CameraEventTalk__02bc66b0);

ksys::act::ai::ActionBase* action_CameraHorse_CameraHorse__02bcfef0(ksys::act::ai::ActionBase* self,
                                                                    u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02b8f3fcu, self, param_u1);
        detail::writeField<f32>(self, 0x2c, 0.5f);
        detail::writeField<f32>(self, 0x28, 0.0f);
        u32 val_2 = (0x101c0000u + 0xffff9f9cu);
        detail::writeField<f32>(self, 0x30, 0.0f);
        detail::writeField<u32>(self, 0x14, val_2);
        detail::writeField<f32>(self, 0x38, 0.0f);
        detail::writeField<f32>(self, 0x34, 0.0f);
        detail::writeField<u32>(self, 0xc, 0x101b9facu);
        f32 fres_3 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x3c, fres_3);
        f32 fres_4 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x40, fres_4);
        u32 val_5 = (detail::guestAddrOf(self) + 0x48u);
        detail::writeField<f32>(self, 0x44, 0.0f);
        if (!(!((static_cast<s32>(val_5) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        u32 gval_9 = detail::readGlobal<u32>(0x10549dd0u);
        u32 val_10 = (0x10550000u + 0xffff9dd0u);
        detail::writeField<u32>(self, 0x54, gval_9);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_10), 0x4);
        detail::writeField<u32>(self, 0x58, val_11);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_10), 0x8);
        detail::writeField<f32>(self, 0x60, 0.0f);
        detail::writeField<u32>(self, 0x5c, val_12);
        detail::writeField<f32>(self, 0x64, 0.0f);
        detail::writeField<f32>(self, 0x68, 0.0f);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
        detail::writeField<u32>(self, 0x6c, val_13);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_10), 0x4);
        detail::writeField<u32>(self, 0x70, val_14);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_10), 0x8);
        detail::writeField<f32>(self, 0x78, 0.0f);
        detail::writeField<f32>(self, 0x84, 0.0f);
        detail::writeField<f32>(self, 0x94, 0.0f);
        detail::writeField<f32>(self, 0x80, 0.0f);
        detail::writeField<f32>(self, 0x8c, 0.0f);
        detail::writeField<f32>(self, 0x90, 0.0f);
        detail::writeField<f32>(self, 0x98, 0.0f);
        detail::writeField<f32>(self, 0x7c, 0.0f);
        detail::writeField<f32>(self, 0x88, 0.0f);
        detail::writeField<u32>(self, 0x74, val_15);
        u32 val_16 = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
        detail::writeField<u32>(self, 0x9c, val_16);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(val_10), 0x4);
        detail::writeField<u32>(self, 0xa0, val_17);
        u32 val_18 = detail::readField<u32>(detail::globalPtr(val_10), 0x8);
        detail::writeField<u32>(self, 0xa4, val_18);
        u32 val_19 = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
        detail::writeField<u32>(self, 0xa8, val_19);
        u32 val_20 = detail::readField<u32>(detail::globalPtr(val_10), 0x4);
        detail::writeField<u32>(self, 0xac, val_20);
        u32 val_21 = detail::readField<u32>(detail::globalPtr(val_10), 0x8);
        detail::writeField<f32>(self, 0xb4, 0.0f);
        detail::writeField<u32>(self, 0xb0, val_21);
        detail::writeField<f32>(self, 0xb8, 0.0f);
        botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0xbc), 0x10u);
        botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0xcc), 0x10u);
        botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0xdc));
        detail::writeField<f32>(self, 0xf4, 0.0f);
        detail::writeField<f32>(self, 0x180, 0.0f);
        detail::writeField<u32>(self, 0x174, 0x0u);
        detail::writeField<u32>(self, 0x14c, 0x0u);
        detail::writeField<f32>(self, 0x1a0, 1.0f);
        detail::writeField<u32>(self, 0x13c, 0x0u);
        detail::writeField<f32>(self, 0x198, 0.0f);
        detail::writeField<u32>(self, 0x158, 0x0u);
        detail::writeField<f32>(self, 0x104, 0.0f);
        detail::writeField<f32>(self, 0x100, 0.0f);
        detail::writeField<f32>(self, 0x184, 0.0f);
        detail::writeField<f32>(self, 0xf8, 0.0f);
        detail::writeField<u32>(self, 0x15c, 0x0u);
        detail::writeField<u32>(self, 0x144, 0x0u);
        detail::writeField<f32>(self, 0x190, 0.0f);
        detail::writeField<u32>(self, 0x114, 0x0u);
        detail::writeField<u32>(self, 0x168, 0x0u);
        detail::writeField<u32>(self, 0x11c, 0x0u);
        detail::writeField<f32>(self, 0x188, 0.0f);
        detail::writeField<f32>(self, 0xfc, 0.0f);
        detail::writeField<u32>(self, 0x160, 0x0u);
        detail::writeField<u32>(self, 0x118, 0x0u);
        detail::writeField<u32>(self, 0x108, 0x0u);
        detail::writeField<u32>(self, 0x154, 0x0u);
        detail::writeField<u32>(self, 0x170, 0x0u);
        detail::writeField<u32>(self, 0x140, 0x0u);
        detail::writeField<u32>(self, 0x17c, 0x0u);
        detail::writeField<u32>(self, 0x130, 0x0u);
        detail::writeField<u32>(self, 0x164, 0x0u);
        detail::writeField<u32>(self, 0x148, 0x0u);
        detail::writeField<u32>(self, 0x124, 0x0u);
        detail::writeField<u32>(self, 0x10c, 0x0u);
        detail::writeField<u32>(self, 0x178, 0x0u);
        detail::writeField<u32>(self, 0x120, 0x0u);
        detail::writeField<f32>(self, 0x18c, 0.0f);
        detail::writeField<u32>(self, 0x12c, 0x0u);
        detail::writeField<u32>(self, 0x16c, 0x0u);
        detail::writeField<u32>(self, 0x110, 0x0u);
        detail::writeField<u32>(self, 0x150, 0x0u);
        detail::writeField<u32>(self, 0x134, 0x0u);
        detail::writeField<f32>(self, 0x19c, 0.0f);
        detail::writeField<u32>(self, 0x128, 0x0u);
        detail::writeField<f32>(self, 0x194, 0.0f);
        detail::writeField<u32>(self, 0x138, 0x0u);
        detail::writeField<f32>(self, 0x1a4, 0.01f);
        u32 val_23 = (detail::guestAddrOf(self) + 0x1a8u);
        if (!((static_cast<s32>(val_23) == 0))) {
            detail::writeField<u8>(detail::globalPtr(val_23), 0x0, static_cast<u8>(0x0u));
        } else {
            u32 res_47 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!((static_cast<s32>(res_47) == 0))) {
                detail::writeField<u8>(detail::globalPtr(res_47), 0x0, static_cast<u8>(0x0u));
            }
        }
        u32 val_48 = (detail::guestAddrOf(self) + 0x1a9u);
        if (!((static_cast<s32>(val_48) == 0))) {
            detail::writeField<u8>(detail::globalPtr(val_48), 0x0, static_cast<u8>(0x0u));
        } else {
            u32 res_72 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!((static_cast<s32>(res_72) == 0))) {
                detail::writeField<u8>(detail::globalPtr(res_72), 0x0, static_cast<u8>(0x0u));
            }
        }
        u32 val_73 = (detail::guestAddrOf(self) + 0x1aau);
        if (!((static_cast<s32>(val_73) == 0))) {
            detail::writeField<u8>(detail::globalPtr(val_73), 0x0, static_cast<u8>(0x0u));
        } else {
            u32 res_74 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!((static_cast<s32>(res_74) == 0))) {
                detail::writeField<u8>(detail::globalPtr(res_74), 0x0, static_cast<u8>(0x0u));
            }
        }
        detail::writeField<u8>(self, 0x1ab, static_cast<u8>(0x4u));
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_75 = botw::abi::call<u32>(0x0308e578u, 0x1acu);
        if (!((static_cast<s32>(res_75) == 0))) {
            botw::abi::call<void>(0x02b8f3fcu, res_75, param_u1);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x2c, 0.5f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x28, 0.0f);
            u32 val_76 = (0x101c0000u + 0xffff9f9cu);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x30, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x14, val_76);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x38, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x34, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0xc, 0x101b9facu);
            f32 fres_77 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x3c, fres_77);
            f32 fres_78 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x40, fres_78);
            u32 val_79 = (res_75 + 0x48u);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x44, 0.0f);
            if (!(!((static_cast<s32>(val_79) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            u32 gval_83 = detail::readGlobal<u32>(0x10549dd0u);
            u32 val_84 = (0x10550000u + 0xffff9dd0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x54, gval_83);
            u32 val_85 = detail::readField<u32>(detail::globalPtr(val_84), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x58, val_85);
            u32 val_86 = detail::readField<u32>(detail::globalPtr(val_84), 0x8);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x60, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x5c, val_86);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x64, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x68, 0.0f);
            u32 val_87 = detail::readField<u32>(detail::globalPtr(val_84), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x6c, val_87);
            u32 val_88 = detail::readField<u32>(detail::globalPtr(val_84), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x70, val_88);
            u32 val_89 = detail::readField<u32>(detail::globalPtr(val_84), 0x8);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x78, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x84, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x94, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x80, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x8c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x90, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x98, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x7c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x88, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x74, val_89);
            u32 val_90 = detail::readField<u32>(detail::globalPtr(val_84), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x9c, val_90);
            u32 val_91 = detail::readField<u32>(detail::globalPtr(val_84), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_75), 0xa0, val_91);
            u32 val_92 = detail::readField<u32>(detail::globalPtr(val_84), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_75), 0xa4, val_92);
            u32 val_93 = detail::readField<u32>(detail::globalPtr(val_84), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_75), 0xa8, val_93);
            u32 val_94 = detail::readField<u32>(detail::globalPtr(val_84), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_75), 0xac, val_94);
            u32 val_95 = detail::readField<u32>(detail::globalPtr(val_84), 0x8);
            detail::writeField<f32>(detail::globalPtr(res_75), 0xb4, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0xb0, val_95);
            u32 val_96 = (res_75 + 0xbcu);
            detail::writeField<f32>(detail::globalPtr(res_75), 0xb8, 0.0f);
            botw::abi::call<void>(0x04211384u, val_96, 0x10u);
            u32 val_97 = (res_75 + 0xccu);
            botw::abi::call<void>(0x04211384u, val_97, 0x10u);
            u32 val_98 = (res_75 + 0xdcu);
            botw::abi::call<void>(0x02c11290u, val_98);
            detail::writeField<f32>(detail::globalPtr(res_75), 0xf4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x180, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x174, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x14c, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x1a0, 1.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x13c, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x198, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x158, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x104, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x100, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x184, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0xf8, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x15c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x144, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x190, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x114, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x168, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x11c, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x188, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_75), 0xfc, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x160, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x118, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x108, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x154, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x170, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x140, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x17c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x130, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x164, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x148, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x124, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x10c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x178, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x120, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x18c, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x12c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x16c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x110, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x150, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x134, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x19c, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x128, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x194, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_75), 0x138, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_75), 0x1a4, 0.01f);
            u32 val_100 = (res_75 + 0x1a8u);
            if (!((static_cast<s32>(val_100) == 0))) {
                detail::writeField<u8>(detail::globalPtr(val_100), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_124 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!((static_cast<s32>(res_124) == 0))) {
                    detail::writeField<u8>(detail::globalPtr(res_124), 0x0, static_cast<u8>(0x0u));
                }
            }
            u32 val_125 = (res_75 + 0x1a9u);
            if (!((static_cast<s32>(val_125) == 0))) {
                detail::writeField<u8>(detail::globalPtr(val_125), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_149 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!((static_cast<s32>(res_149) == 0))) {
                    detail::writeField<u8>(detail::globalPtr(res_149), 0x0, static_cast<u8>(0x0u));
                }
            }
            u32 val_150 = (res_75 + 0x1aau);
            if (!((static_cast<s32>(val_150) == 0))) {
                detail::writeField<u8>(detail::globalPtr(val_150), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_151 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!((static_cast<s32>(res_151) == 0))) {
                    detail::writeField<u8>(detail::globalPtr(res_151), 0x0, static_cast<u8>(0x0u));
                }
            }
            detail::writeField<u8>(detail::globalPtr(res_75), 0x1ab, static_cast<u8>(0x4u));
        }
        mval_1 = res_75;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02bcfef0, &action_CameraHorse_CameraHorse__02bcfef0);

ksys::act::ai::ActionBase*
action_CameraMagneCatch_CameraMagneCatch__02bd8678(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02bef7f8u, self, param_u1);
        detail::writeField<u32>(self, 0xc, 0x101bab4cu);
        u32 val_2 = (0x101c0000u + 0xffffad34u);
        detail::writeField<u32>(self, 0x14, val_2);
        botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x140), 0x30u);
        botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x140), 0x3u, 0x10u, 0x2bd98b4u);
        botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x170), 0xccu);
        botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x170), 0x3u, 0x44u, 0x2bf203cu);
        u32 val_4 = (detail::guestAddrOf(self) + 0x23cu);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x8, 0x0u);
            } else {
                u32 res_48 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_48) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_48), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_48), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_48), 0x8, 0x0u);
                }
            }
            botw::abi::call<void>(0x0308ea24u, val_4, 0x3u);
        } else {
            u32 res_51 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_51) == 0))) {
                if (!((static_cast<s32>(res_51) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x8, 0x0u);
                } else {
                    u32 res_73 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_73) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_73), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_73), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_73), 0x8, 0x0u);
                    }
                }
                botw::abi::call<void>(0x0308ea24u, res_51, 0x3u);
            }
        }
        botw::abi::call<void>(0x02bf22d8u, detail::addOffset(self, 0x254), self);
        botw::abi::call<void>(0x02bf22d8u, detail::addOffset(self, 0x298), self);
        botw::abi::call<void>(0x02bf2274u, detail::addOffset(self, 0x2dc), self);
        u32 val_77 = (detail::guestAddrOf(self) + 0x320u);
        if (!((static_cast<s32>(val_77) == 0))) {
            if (!((static_cast<s32>(val_77) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_77), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_77), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_77), 0x8, 0x0u);
            } else {
                u32 res_122 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_122) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_122), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_122), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_122), 0x8, 0x0u);
                }
            }
            botw::abi::call<void>(0x0308ea24u, val_77, 0x3u);
        } else {
            u32 res_125 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_125) == 0))) {
                if (!((static_cast<s32>(res_125) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_125), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_125), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_125), 0x8, 0x0u);
                } else {
                    u32 res_148 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_148) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_148), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_148), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_148), 0x8, 0x0u);
                    }
                }
                botw::abi::call<void>(0x0308ea24u, res_125, 0x3u);
            }
        }
        f32 fres_151 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x33c, 0.0f);
        detail::writeField<f32>(self, 0x338, fres_151);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_152 = botw::abi::call<u32>(0x0308e578u, 0x340u);
        if (!((static_cast<s32>(res_152) == 0))) {
            botw::abi::call<void>(0x02bef7f8u, res_152, param_u1);
            u32 val_153 = (res_152 + 0x140u);
            detail::writeField<u32>(detail::globalPtr(res_152), 0xc, 0x101bab4cu);
            u32 val_154 = (0x101c0000u + 0xffffad34u);
            detail::writeField<u32>(detail::globalPtr(res_152), 0x14, val_154);
            botw::abi::call<void>(0x04211384u, val_153, 0x30u);
            u32 val_155 = (res_152 + 0x140u);
            botw::abi::call<void>(0x0420cbd8u, val_155, 0x3u, 0x10u, 0x2bd98b4u);
            u32 val_156 = (res_152 + 0x170u);
            botw::abi::call<void>(0x04211384u, val_156, 0xccu);
            u32 val_157 = (res_152 + 0x170u);
            botw::abi::call<void>(0x0420cbd8u, val_157, 0x3u, 0x44u, 0x2bf203cu);
            u32 val_159 = (res_152 + 0x23cu);
            if (!((static_cast<s32>(val_159) == 0))) {
                if (!((static_cast<s32>(val_159) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_159), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_159), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_159), 0x8, 0x0u);
                } else {
                    u32 res_203 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_203) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_203), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_203), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_203), 0x8, 0x0u);
                    }
                }
                botw::abi::call<void>(0x0308ea24u, val_159, 0x3u);
            } else {
                u32 res_206 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_206) == 0))) {
                    if (!((static_cast<s32>(res_206) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_206), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_206), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_206), 0x8, 0x0u);
                    } else {
                        u32 res_228 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_228) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_228), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_228), 0x0, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_228), 0x8, 0x0u);
                        }
                    }
                    botw::abi::call<void>(0x0308ea24u, res_206, 0x3u);
                }
            }
            u32 val_231 = (res_152 + 0x254u);
            botw::abi::call<void>(0x02bf22d8u, val_231, res_152);
            u32 val_232 = (res_152 + 0x298u);
            botw::abi::call<void>(0x02bf22d8u, val_232, res_152);
            u32 val_233 = (res_152 + 0x2dcu);
            botw::abi::call<void>(0x02bf2274u, val_233, res_152);
            u32 val_235 = (res_152 + 0x320u);
            if (!((static_cast<s32>(val_235) == 0))) {
                if (!((static_cast<s32>(val_235) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_235), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_235), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_235), 0x8, 0x0u);
                } else {
                    u32 res_280 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_280) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_280), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_280), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_280), 0x8, 0x0u);
                    }
                }
                botw::abi::call<void>(0x0308ea24u, val_235, 0x3u);
            } else {
                u32 res_283 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_283) == 0))) {
                    if (!((static_cast<s32>(res_283) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_283), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_283), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_283), 0x8, 0x0u);
                    } else {
                        u32 res_306 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_306) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_306), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_306), 0x0, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_306), 0x8, 0x0u);
                        }
                    }
                    botw::abi::call<void>(0x0308ea24u, res_283, 0x3u);
                }
            }
            f32 fres_309 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_152), 0x33c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_152), 0x338, fres_309);
        }
        mval_1 = res_152;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02bd8678, &action_CameraMagneCatch_CameraMagneCatch__02bd8678);

ksys::act::ai::ActionBase*
action_CameraWaterfallClimb_CameraWaterfallClimb__02bf8028(ksys::act::ai::ActionBase* self,
                                                           u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02b8f3fcu, self, param_u1);
        detail::writeField<u32>(self, 0x28, 0x3u);
        detail::writeField<u32>(self, 0xc, 0x101bcf68u);
        detail::writeField<u32>(self, 0x14, 0x101bcf58u);
        u32 gval_2 = detail::readGlobal<u32>(0x10549dd0u);
        u32 val_3 = (0x10550000u + 0xffff9dd0u);
        detail::writeField<u32>(self, 0x2c, gval_2);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
        detail::writeField<u32>(self, 0x30, val_4);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
        detail::writeField<u32>(self, 0x34, val_5);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        detail::writeField<u32>(self, 0x38, val_6);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
        detail::writeField<u32>(self, 0x3c, val_7);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
        detail::writeField<u32>(self, 0x40, val_8);
        f32 fres_9 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x44, fres_9);
        f32 fres_10 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x58, 0.0f);
        detail::writeField<f32>(self, 0x6c, 0.0f);
        detail::writeField<f32>(self, 0x4c, 0.0f);
        detail::writeField<f32>(self, 0x54, 0.0f);
        detail::writeField<f32>(self, 0x48, fres_10);
        detail::writeField<f32>(self, 0x70, 0.0f);
        detail::writeField<f32>(self, 0x60, 0.0f);
        detail::writeField<f32>(self, 0x64, 0.0f);
        detail::writeField<f32>(self, 0x50, 0.0f);
        detail::writeField<f32>(self, 0x5c, 0.0f);
        detail::writeField<f32>(self, 0x68, 0.0f);
        botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x74));
        detail::writeField<f32>(self, 0xac, 0.0f);
        detail::writeField<u32>(self, 0x90, 0x0u);
        detail::writeField<f32>(self, 0xb0, 0.0f);
        detail::writeField<u32>(self, 0x8c, 0x0u);
        detail::writeField<f32>(self, 0xb4, 0.0f);
        detail::writeField<u32>(self, 0xa4, 0x0u);
        detail::writeField<f32>(self, 0xb8, 0.0f);
        detail::writeField<u32>(self, 0xa8, 0x0u);
        detail::writeField<f32>(self, 0xbc, 0.0f);
        detail::writeField<u32>(self, 0xa0, 0x0u);
        detail::writeField<u32>(self, 0x98, 0x0u);
        detail::writeField<u32>(self, 0x9c, 0x0u);
        detail::writeField<u32>(self, 0x94, 0x0u);
        botw::abi::call<void>(0x02bf7fc8u, detail::addOffset(self, 0xc0));
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0xc4u);
        if (!((static_cast<s32>(res_11) == 0))) {
            botw::abi::call<void>(0x02b8f3fcu, res_11, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x28, 0x3u);
            detail::writeField<u32>(detail::globalPtr(res_11), 0xc, 0x101bcf68u);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x14, 0x101bcf58u);
            u32 gval_12 = detail::readGlobal<u32>(0x10549dd0u);
            u32 val_13 = (0x10550000u + 0xffff9dd0u);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x2c, gval_12);
            u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x30, val_14);
            u32 val_15 = detail::readField<u32>(detail::globalPtr(val_13), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x34, val_15);
            u32 val_16 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x38, val_16);
            u32 val_17 = detail::readField<u32>(detail::globalPtr(val_13), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x3c, val_17);
            u32 val_18 = detail::readField<u32>(detail::globalPtr(val_13), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x40, val_18);
            f32 fres_19 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x44, fres_19);
            f32 fres_20 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x58, 0.0f);
            u32 val_21 = (res_11 + 0x74u);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x6c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x4c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x54, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x48, fres_20);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x70, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x60, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x64, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x50, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x5c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x68, 0.0f);
            botw::abi::call<void>(0x02c11290u, val_21);
            detail::writeField<f32>(detail::globalPtr(res_11), 0xac, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x90, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_11), 0xb0, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x8c, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_11), 0xb4, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_11), 0xa4, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_11), 0xb8, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_11), 0xa8, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_11), 0xbc, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_11), 0xa0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x98, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x9c, 0x0u);
            u32 val_22 = (res_11 + 0xc0u);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x94, 0x0u);
            botw::abi::call<void>(0x02bf7fc8u, val_22);
        }
        mval_1 = res_11;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02bf8028, &action_CameraWaterfallClimb_CameraWaterfallClimb__02bf8028);

ksys::act::ai::ActionBase* action_CameraWaterRemainsHowling_CameraWaterRemainsHowling__02bf9af8(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02b8f3fcu, self, param_u1);
        detail::writeField<u32>(self, 0xc, 0x101bd1a0u);
        detail::writeField<u32>(self, 0x14, 0x101bd190u);
        f32 fres_2 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x28, fres_2);
        f32 fres_3 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x2c, fres_3);
        detail::writeField<f32>(self, 0x30, 1.0f);
        u32 gval_4 = detail::readGlobal<u32>(0x10549dd0u);
        u32 val_5 = (0x10550000u + 0xffff9dd0u);
        detail::writeField<u32>(self, 0x34, gval_4);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x4);
        detail::writeField<u32>(self, 0x38, val_6);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x8);
        detail::writeField<u32>(self, 0x3c, val_7);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<u32>(self, 0x40, val_8);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_5), 0x4);
        detail::writeField<u32>(self, 0x44, val_9);
        u32 val_10 = detail::readField<u32>(detail::globalPtr(val_5), 0x8);
        detail::writeField<u32>(self, 0x48, val_10);
        f32 fres_11 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x4c, fres_11);
        f32 fres_12 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(self, 0x54, 0.0f);
        detail::writeField<f32>(self, 0x50, fres_12);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<u32>(self, 0x58, val_13);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_5), 0x4);
        detail::writeField<u32>(self, 0x5c, val_14);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_5), 0x8);
        detail::writeField<u32>(self, 0x60, val_15);
        u32 val_16 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<u32>(self, 0x64, val_16);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(val_5), 0x4);
        detail::writeField<u32>(self, 0x68, val_17);
        u32 val_18 = detail::readField<u32>(detail::globalPtr(val_5), 0x8);
        detail::writeField<f32>(self, 0x70, 0.0f);
        detail::writeField<u32>(self, 0x6c, val_18);
        detail::writeField<f32>(self, 0x74, 0.0f);
        botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x78));
        detail::writeField<f32>(self, 0xb0, 0.0f);
        detail::writeField<u32>(self, 0x90, 0x0u);
        detail::writeField<u32>(self, 0x98, 0x0u);
        detail::writeField<u32>(self, 0xa0, 0x0u);
        detail::writeField<u32>(self, 0x9c, 0x0u);
        detail::writeField<u32>(self, 0xa8, 0x0u);
        detail::writeField<u32>(self, 0x94, 0x0u);
        detail::writeField<f32>(self, 0xb4, 0.0f);
        detail::writeField<u8>(self, 0xc0, static_cast<u8>(0x0u));
        detail::writeField<f32>(self, 0xb8, 0.0f);
        detail::writeField<u32>(self, 0xa4, 0x0u);
        detail::writeField<f32>(self, 0xbc, 0.0f);
        detail::writeField<u32>(self, 0xac, 0x0u);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_19 = botw::abi::call<u32>(0x0308e578u, 0xc4u);
        if (!((static_cast<s32>(res_19) == 0))) {
            botw::abi::call<void>(0x02b8f3fcu, res_19, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_19), 0xc, 0x101bd1a0u);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x14, 0x101bd190u);
            f32 fres_20 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_19), 0x28, fres_20);
            f32 fres_21 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_19), 0x2c, fres_21);
            detail::writeField<f32>(detail::globalPtr(res_19), 0x30, 1.0f);
            u32 gval_22 = detail::readGlobal<u32>(0x10549dd0u);
            u32 val_23 = (0x10550000u + 0xffff9dd0u);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x34, gval_22);
            u32 val_24 = detail::readField<u32>(detail::globalPtr(val_23), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x38, val_24);
            u32 val_25 = detail::readField<u32>(detail::globalPtr(val_23), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x3c, val_25);
            u32 val_26 = detail::readField<u32>(detail::globalPtr(val_23), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x40, val_26);
            u32 val_27 = detail::readField<u32>(detail::globalPtr(val_23), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x44, val_27);
            u32 val_28 = detail::readField<u32>(detail::globalPtr(val_23), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x48, val_28);
            f32 fres_29 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_19), 0x4c, fres_29);
            f32 fres_30 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_19), 0x54, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_19), 0x50, fres_30);
            u32 val_31 = detail::readField<u32>(detail::globalPtr(val_23), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x58, val_31);
            u32 val_32 = detail::readField<u32>(detail::globalPtr(val_23), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x5c, val_32);
            u32 val_33 = detail::readField<u32>(detail::globalPtr(val_23), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x60, val_33);
            u32 val_34 = detail::readField<u32>(detail::globalPtr(val_23), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x64, val_34);
            u32 val_35 = detail::readField<u32>(detail::globalPtr(val_23), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x68, val_35);
            u32 val_36 = detail::readField<u32>(detail::globalPtr(val_23), 0x8);
            detail::writeField<f32>(detail::globalPtr(res_19), 0x70, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x6c, val_36);
            u32 val_37 = (res_19 + 0x78u);
            detail::writeField<f32>(detail::globalPtr(res_19), 0x74, 0.0f);
            botw::abi::call<void>(0x02c11290u, val_37);
            detail::writeField<f32>(detail::globalPtr(res_19), 0xb0, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x90, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x98, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_19), 0xa0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x9c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_19), 0xa8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_19), 0x94, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_19), 0xb4, 0.0f);
            detail::writeField<u8>(detail::globalPtr(res_19), 0xc0, static_cast<u8>(0x0u));
            detail::writeField<f32>(detail::globalPtr(res_19), 0xb8, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_19), 0xa4, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_19), 0xbc, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_19), 0xac, 0x0u);
        }
        mval_1 = res_19;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02bf9af8, &action_CameraWaterRemainsHowling_CameraWaterRemainsHowling__02bf9af8);

u32 action_PlayerCutHorseJumpLand_isChangeable__02c6fde0(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x10);
    return static_cast<u32>(flag_1);
}
BOTW_EXPORT(0x02c6fde0, &action_PlayerCutHorseJumpLand_isChangeable__02c6fde0);

u32 action_PlayerCutJump_isChangeable__02c71e1c(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x10);
    return static_cast<u32>(flag_1);
}
BOTW_EXPORT(0x02c71e1c, &action_PlayerCutJump_isChangeable__02c71e1c);

u32 action_PlayerLand_isChangeable__02ca9160(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x10);
    return static_cast<u32>(flag_1);
}
BOTW_EXPORT(0x02ca9160, &action_PlayerLand_isChangeable__02ca9160);

ksys::act::ai::ActionBase*
action_PlayerSetVisibleWeapon_PlayerSetVisibleWeapon__02ccb0a0(ksys::act::ai::ActionBase* self,
                                                               u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02c6430cu, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(self, 0xc, 0x101d719cu);
        detail::writeField<u32>(self, 0x14, 0x0u);
        u32 mval_4 = val_3;
        if (!((static_cast<s32>(val_3) == 0))) {
            u32 val_5 = (val_3 + 0xf0u);
            mval_4 = val_5;
        }
        botw::abi::call<void>(0x037d6948u, detail::addOffset(self, 0x18), mval_4);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x44u);
        if (!((static_cast<s32>(res_6) == 0))) {
            botw::abi::call<void>(0x02c6430cu, res_6, param_u1);
            u32 val_8 = detail::readField<u32>(detail::globalPtr(res_6), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x101d719cu);
            detail::writeField<u32>(detail::globalPtr(res_6), 0x14, 0x0u);
            u32 mval_9 = val_8;
            if (!((static_cast<s32>(val_8) == 0))) {
                u32 val_10 = (val_8 + 0xf0u);
                mval_9 = val_10;
            }
            u32 val_11 = (res_6 + 0x18u);
            botw::abi::call<void>(0x037d6948u, val_11, mval_9);
        }
        mval_1 = res_6;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02ccb0a0, &action_PlayerSetVisibleWeapon_PlayerSetVisibleWeapon__02ccb0a0);

bool action_PlayerCaught_isFinished__02d01568(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0xd4);
    u32 res_3 = detail::vcallAt<u32>(self, 0xc, 0xd4);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_3), 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_4), 0x2c);
    u32 res_6 = detail::vcallWithThis<u32>(detail::globalPtr(res_3), 0xc, 0x2c, res_3);
    u32 mval_7 = 0x1u;
    if (!(!((static_cast<s32>(res_6) == 0)))) {
        u32 val_8 = detail::readField<u32>(detail::globalPtr(res_3), 0xc);
        (void)detail::readField<u32>(detail::globalPtr(val_8), 0x24);
        u32 res_10 = detail::vcallWithThis<u32>(detail::globalPtr(res_3), 0xc, 0x24, res_3);
        u32 mval_11 = 0x1u;
        if (!(!((static_cast<s32>(res_10) == 0)))) {
            mval_11 = 0x0u;
        }
        mval_7 = mval_11;
    }
    u32 val_12 = (mval_7 & 0xffu);
    u32 val_13 = (val_12 + 0xffffffffu);
    u32 val_14 =
        (~(val_13) + val_12 + static_cast<u32>(((static_cast<u64>(val_12) + 0xffffffffull) >> 32)));
    return (val_14 & 0xffu) != 0u;
}
BOTW_EXPORT(0x02d01568, &action_PlayerCaught_isFinished__02d01568);

void action_PlayerCaught_handlePendingChildChange__02d01b34(ksys::act::ai::ActionBase* self) {
    u16 hval_1 = detail::readField<u16>(self, 0x14);
    botw::abi::call<void>(0x037b7e9cu, self, static_cast<u32>(hval_1), 0x0u);
    return;
}
BOTW_EXPORT(0x02d01b34, &action_PlayerCaught_handlePendingChildChange__02d01b34);

u32 action_PlayerCaught_getChild__02d01b48(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    u32 mval_3 = val_2;
    if (!(!((param_u1 < val_1)))) {
        u32 val_4 = (param_u1 << 2u);
        u32 val_5 = (val_2 + val_4);
        mval_3 = val_5;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_3), 0x0);
    return val_6;
}
BOTW_EXPORT(0x02d01b48, &action_PlayerCaught_getChild__02d01b48);

void action_PlayerCaught_postLeave__02d01b70() {
    botw::abi::call<void>(0x037b7cd4u);
    return;
}
BOTW_EXPORT(0x02d01b70, &action_PlayerCaught_postLeave__02d01b70);

void action_PlayerCutJump_handlePendingChildChange__02d03550(ksys::act::ai::ActionBase* self) {
    u16 hval_1 = detail::readField<u16>(self, 0x14);
    botw::abi::call<void>(0x037b7e9cu, self, static_cast<u32>(hval_1), 0x0u);
    return;
}
BOTW_EXPORT(0x02d03550, &action_PlayerCutJump_handlePendingChildChange__02d03550);

u32 action_PlayerCutJump_getChild__02d03564(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    u32 mval_3 = val_2;
    if (!(!((param_u1 < val_1)))) {
        u32 val_4 = (param_u1 << 2u);
        u32 val_5 = (val_2 + val_4);
        mval_3 = val_5;
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_3), 0x0);
    return val_6;
}
BOTW_EXPORT(0x02d03564, &action_PlayerCutJump_getChild__02d03564);

void action_PlayerCutJump_postLeave__02d0358c() {
    botw::abi::call<void>(0x037b7cd4u);
    return;
}
BOTW_EXPORT(0x02d0358c, &action_PlayerCutJump_postLeave__02d0358c);

ksys::act::ai::ActionBase*
action_DemoVisibleOff_DemoVisibleOff__0311347c(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        detail::writeField<u32>(self, 0xc, 0x102817c0u);
        if (!((static_cast<s32>(val_3) == 0))) {
            if (!((static_cast<s32>(val_3) == 0))) {
                if (!((static_cast<s32>(val_3) == 0))) {
                    if (!((static_cast<s32>(val_3) == 0))) {
                        u32 val_27 = (val_3 + 0xcu);
                        detail::writeField<u32>(detail::globalPtr(val_3), 0x0, val_27);
                        detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x10263910u);
                    } else {
                        u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_28) == 0))) {
                            u32 val_29 = (val_3 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_28), 0x0, val_29);
                            detail::writeField<u32>(detail::globalPtr(res_28), 0x4, 0x10263910u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x20u);
                    detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x10263950u);
                    botw::abi::call<void>(0x030b0fbcu, val_3);
                } else {
                    u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_30) == 0))) {
                        if (!((static_cast<s32>(res_30) == 0))) {
                            u32 val_54 = (val_3 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_30), 0x0, val_54);
                            detail::writeField<u32>(detail::globalPtr(res_30), 0x4, 0x10263910u);
                        } else {
                            u32 res_55 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_55) == 0))) {
                                u32 val_56 = (val_3 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_55), 0x0, val_56);
                                detail::writeField<u32>(detail::globalPtr(res_55), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_30), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(res_30), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_30);
                    }
                }
                u32 val_57 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
                u32 val_58 = (0x10280000u + 0x1558u);
                detail::writeField<u32>(detail::globalPtr(val_3), 0x4, val_58);
                u8 gflag_59 = detail::readGlobal<u8>(0x10263a00u);
                detail::writeField<u8>(detail::globalPtr(val_57), 0x0,
                                       static_cast<u8>(static_cast<u32>(gflag_59)));
            } else {
                u32 res_60 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                if (!((static_cast<s32>(res_60) == 0))) {
                    if (!((static_cast<s32>(res_60) == 0))) {
                        if (!((static_cast<s32>(res_60) == 0))) {
                            u32 val_84 = (res_60 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_60), 0x0, val_84);
                            detail::writeField<u32>(detail::globalPtr(res_60), 0x4, 0x10263910u);
                        } else {
                            u32 res_85 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_85) == 0))) {
                                u32 val_86 = (res_60 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_85), 0x0, val_86);
                                detail::writeField<u32>(detail::globalPtr(res_85), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_60), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(res_60), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_60);
                    } else {
                        u32 res_87 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_87) == 0))) {
                            if (!((static_cast<s32>(res_87) == 0))) {
                                u32 val_111 = (res_60 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_87), 0x0, val_111);
                                detail::writeField<u32>(detail::globalPtr(res_87), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_112 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_112) == 0))) {
                                    u32 val_113 = (res_60 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_112), 0x0,
                                                            val_113);
                                    detail::writeField<u32>(detail::globalPtr(res_112), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_87), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_87), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_87);
                        }
                    }
                    u32 val_114 = detail::readField<u32>(detail::globalPtr(res_60), 0x0);
                    u32 val_115 = (0x10280000u + 0x1558u);
                    detail::writeField<u32>(detail::globalPtr(res_60), 0x4, val_115);
                    u8 gflag_116 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_114), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_116)));
                }
            }
            u32 val_117 = (0x10280000u + 0x1588u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, val_117);
        } else {
            u32 res_118 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
            if (!((static_cast<s32>(res_118) == 0))) {
                if (!((static_cast<s32>(res_118) == 0))) {
                    if (!((static_cast<s32>(res_118) == 0))) {
                        if (!((static_cast<s32>(res_118) == 0))) {
                            u32 val_142 = (res_118 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_118), 0x0, val_142);
                            detail::writeField<u32>(detail::globalPtr(res_118), 0x4, 0x10263910u);
                        } else {
                            u32 res_143 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_143) == 0))) {
                                u32 val_144 = (res_118 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_143), 0x0, val_144);
                                detail::writeField<u32>(detail::globalPtr(res_143), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_118), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(res_118), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_118);
                    } else {
                        u32 res_145 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_145) == 0))) {
                            if (!((static_cast<s32>(res_145) == 0))) {
                                u32 val_169 = (res_118 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_145), 0x0, val_169);
                                detail::writeField<u32>(detail::globalPtr(res_145), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_170 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_170) == 0))) {
                                    u32 val_171 = (res_118 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_170), 0x0,
                                                            val_171);
                                    detail::writeField<u32>(detail::globalPtr(res_170), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_145), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_145), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_145);
                        }
                    }
                    u32 val_172 = detail::readField<u32>(detail::globalPtr(res_118), 0x0);
                    u32 val_173 = (0x10280000u + 0x1558u);
                    detail::writeField<u32>(detail::globalPtr(res_118), 0x4, val_173);
                    u8 gflag_174 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_172), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_174)));
                } else {
                    u32 res_175 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                    if (!((static_cast<s32>(res_175) == 0))) {
                        if (!((static_cast<s32>(res_175) == 0))) {
                            if (!((static_cast<s32>(res_175) == 0))) {
                                u32 val_199 = (res_175 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_175), 0x0, val_199);
                                detail::writeField<u32>(detail::globalPtr(res_175), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_200 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_200) == 0))) {
                                    u32 val_201 = (res_175 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_200), 0x0,
                                                            val_201);
                                    detail::writeField<u32>(detail::globalPtr(res_200), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_175), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_175), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_175);
                        } else {
                            u32 res_202 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_202) == 0))) {
                                if (!((static_cast<s32>(res_202) == 0))) {
                                    u32 val_226 = (res_175 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_202), 0x0,
                                                            val_226);
                                    detail::writeField<u32>(detail::globalPtr(res_202), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_227 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_227) == 0))) {
                                        u32 val_228 = (res_175 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_227), 0x0,
                                                                val_228);
                                        detail::writeField<u32>(detail::globalPtr(res_227), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_202), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_202), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_202);
                            }
                        }
                        u32 val_229 = detail::readField<u32>(detail::globalPtr(res_175), 0x0);
                        u32 val_230 = (0x10280000u + 0x1558u);
                        detail::writeField<u32>(detail::globalPtr(res_175), 0x4, val_230);
                        u8 gflag_231 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_229), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_231)));
                    }
                }
                u32 val_232 = (0x10280000u + 0x1588u);
                detail::writeField<u32>(detail::globalPtr(res_118), 0x4, val_232);
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_233 = botw::abi::call<u32>(0x0308e578u, 0x3cu);
        if (!((static_cast<s32>(res_233) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_233, param_u1);
            u32 val_235 = (res_233 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_233), 0xc, 0x102817c0u);
            if (!((static_cast<s32>(val_235) == 0))) {
                if (!((static_cast<s32>(val_235) == 0))) {
                    if (!((static_cast<s32>(val_235) == 0))) {
                        if (!((static_cast<s32>(val_235) == 0))) {
                            u32 val_259 = (val_235 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(val_235), 0x0, val_259);
                            detail::writeField<u32>(detail::globalPtr(val_235), 0x4, 0x10263910u);
                        } else {
                            u32 res_260 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_260) == 0))) {
                                u32 val_261 = (val_235 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_260), 0x0, val_261);
                                detail::writeField<u32>(detail::globalPtr(res_260), 0x4,
                                                        0x10263910u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(val_235), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(val_235), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, val_235);
                    } else {
                        u32 res_262 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_262) == 0))) {
                            if (!((static_cast<s32>(res_262) == 0))) {
                                u32 val_286 = (val_235 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_262), 0x0, val_286);
                                detail::writeField<u32>(detail::globalPtr(res_262), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_287 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_287) == 0))) {
                                    u32 val_288 = (val_235 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_287), 0x0,
                                                            val_288);
                                    detail::writeField<u32>(detail::globalPtr(res_287), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_262), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_262), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_262);
                        }
                    }
                    u32 val_289 = detail::readField<u32>(detail::globalPtr(val_235), 0x0);
                    u32 val_290 = (0x10280000u + 0x1558u);
                    detail::writeField<u32>(detail::globalPtr(val_235), 0x4, val_290);
                    u8 gflag_291 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_289), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_291)));
                } else {
                    u32 res_292 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                    if (!((static_cast<s32>(res_292) == 0))) {
                        if (!((static_cast<s32>(res_292) == 0))) {
                            if (!((static_cast<s32>(res_292) == 0))) {
                                u32 val_316 = (res_292 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_292), 0x0, val_316);
                                detail::writeField<u32>(detail::globalPtr(res_292), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_317 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_317) == 0))) {
                                    u32 val_318 = (res_292 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_317), 0x0,
                                                            val_318);
                                    detail::writeField<u32>(detail::globalPtr(res_317), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_292), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_292), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_292);
                        } else {
                            u32 res_319 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_319) == 0))) {
                                if (!((static_cast<s32>(res_319) == 0))) {
                                    u32 val_343 = (res_292 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_319), 0x0,
                                                            val_343);
                                    detail::writeField<u32>(detail::globalPtr(res_319), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_344 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_344) == 0))) {
                                        u32 val_345 = (res_292 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_344), 0x0,
                                                                val_345);
                                        detail::writeField<u32>(detail::globalPtr(res_344), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_319), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_319), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_319);
                            }
                        }
                        u32 val_346 = detail::readField<u32>(detail::globalPtr(res_292), 0x0);
                        u32 val_347 = (0x10280000u + 0x1558u);
                        detail::writeField<u32>(detail::globalPtr(res_292), 0x4, val_347);
                        u8 gflag_348 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_346), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_348)));
                    }
                }
                u32 val_349 = (0x10280000u + 0x1588u);
                detail::writeField<u32>(detail::globalPtr(val_235), 0x4, val_349);
            } else {
                u32 res_350 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                if (!((static_cast<s32>(res_350) == 0))) {
                    if (!((static_cast<s32>(res_350) == 0))) {
                        if (!((static_cast<s32>(res_350) == 0))) {
                            if (!((static_cast<s32>(res_350) == 0))) {
                                u32 val_374 = (res_350 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_350), 0x0, val_374);
                                detail::writeField<u32>(detail::globalPtr(res_350), 0x4,
                                                        0x10263910u);
                            } else {
                                u32 res_375 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_375) == 0))) {
                                    u32 val_376 = (res_350 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_375), 0x0,
                                                            val_376);
                                    detail::writeField<u32>(detail::globalPtr(res_375), 0x4,
                                                            0x10263910u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_350), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_350), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_350);
                        } else {
                            u32 res_377 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_377) == 0))) {
                                if (!((static_cast<s32>(res_377) == 0))) {
                                    u32 val_401 = (res_350 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_377), 0x0,
                                                            val_401);
                                    detail::writeField<u32>(detail::globalPtr(res_377), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_402 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_402) == 0))) {
                                        u32 val_403 = (res_350 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_402), 0x0,
                                                                val_403);
                                        detail::writeField<u32>(detail::globalPtr(res_402), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_377), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_377), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_377);
                            }
                        }
                        u32 val_404 = detail::readField<u32>(detail::globalPtr(res_350), 0x0);
                        u32 val_405 = (0x10280000u + 0x1558u);
                        detail::writeField<u32>(detail::globalPtr(res_350), 0x4, val_405);
                        u8 gflag_406 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_404), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_406)));
                    } else {
                        u32 res_407 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                        if (!((static_cast<s32>(res_407) == 0))) {
                            if (!((static_cast<s32>(res_407) == 0))) {
                                if (!((static_cast<s32>(res_407) == 0))) {
                                    u32 val_431 = (res_407 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_407), 0x0,
                                                            val_431);
                                    detail::writeField<u32>(detail::globalPtr(res_407), 0x4,
                                                            0x10263910u);
                                } else {
                                    u32 res_432 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_432) == 0))) {
                                        u32 val_433 = (res_407 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_432), 0x0,
                                                                val_433);
                                        detail::writeField<u32>(detail::globalPtr(res_432), 0x4,
                                                                0x10263910u);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_407), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_407), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_407);
                            } else {
                                u32 res_434 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                                if (!((static_cast<s32>(res_434) == 0))) {
                                    if (!((static_cast<s32>(res_434) == 0))) {
                                        u32 val_458 = (res_407 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_434), 0x0,
                                                                val_458);
                                        detail::writeField<u32>(detail::globalPtr(res_434), 0x4,
                                                                0x10263910u);
                                    } else {
                                        u32 res_459 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                        if (!((static_cast<s32>(res_459) == 0))) {
                                            u32 val_460 = (res_407 + 0xcu);
                                            detail::writeField<u32>(detail::globalPtr(res_459), 0x0,
                                                                    val_460);
                                            detail::writeField<u32>(detail::globalPtr(res_459), 0x4,
                                                                    0x10263910u);
                                        }
                                    }
                                    detail::writeField<u32>(detail::globalPtr(res_434), 0x8, 0x20u);
                                    detail::writeField<u32>(detail::globalPtr(res_434), 0x4,
                                                            0x10263950u);
                                    botw::abi::call<void>(0x030b0fbcu, res_434);
                                }
                            }
                            u32 val_461 = detail::readField<u32>(detail::globalPtr(res_407), 0x0);
                            u32 val_462 = (0x10280000u + 0x1558u);
                            detail::writeField<u32>(detail::globalPtr(res_407), 0x4, val_462);
                            u8 gflag_463 = detail::readGlobal<u8>(0x10263a00u);
                            detail::writeField<u8>(detail::globalPtr(val_461), 0x0,
                                                   static_cast<u8>(static_cast<u32>(gflag_463)));
                        }
                    }
                    u32 val_464 = (0x10280000u + 0x1588u);
                    detail::writeField<u32>(detail::globalPtr(res_350), 0x4, val_464);
                }
            }
        }
        mval_1 = res_233;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0311347c, &action_DemoVisibleOff_DemoVisibleOff__0311347c);

void action_ArmorBindAction_ArmorBindAction__0325f420(ksys::act::ai::ActionBase* self,
                                                      u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x14);
        u32 val_2 = (0x102a0000u + 0xffff9704u);
        detail::writeField<u32>(self, 0xc, val_2);
        if (!((static_cast<s32>(val_1) == 0))) {
            botw::abi::call<void>(0x0420cd64u, val_1, 0xffffffffu, 0x74u, 0x325ff08u, 0x1u);
        }
        f32 fres_4 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_5 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_5) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_4);
        }
    }
    return;
}
BOTW_EXPORT(0x0325f420, &action_ArmorBindAction_ArmorBindAction__0325f420);

void action_CameraRumbleLoop_onPreDelete__03263bd8() {
    botw::abi::call<void>(0x03263668u);
    return;
}
BOTW_EXPORT(0x03263bd8, &action_CameraRumbleLoop_onPreDelete__03263bd8);

void action_DemoVoiceTrigger_DemoVoiceTrigger__03264d7c(ksys::act::ai::ActionBase* self,
                                                        u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x24);
        detail::writeField<u32>(self, 0xc, 0x1029a71cu);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 res_2 = botw::abi::call<u32>(0x03bb14f0u, self, param_u1);
            if (!((static_cast<s32>(res_2) == 0))) {
                u32 val_3 = detail::readField<u32>(self, 0x24);
                botw::abi::call<void>(0x03ba8858u, res_2, val_3);
                detail::writeField<u32>(self, 0x24, 0x0u);
            }
        }
        f32 fres_5 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_6 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_6) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_5);
        }
    }
    return;
}
BOTW_EXPORT(0x03264d7c, &action_DemoVoiceTrigger_DemoVoiceTrigger__03264d7c);

ksys::act::ai::ActionBase*
action_EquipedAction_EquipedAction__032676b0(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        u32 val_4 = (0x102a0000u + 0xffffa8acu);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            if (!((static_cast<s32>(val_3) == 0))) {
                u32 val_51 = (0x10260000u + 0x3a00u);
                detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(val_3), 0x0, val_51);
            } else {
                u32 res_52 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_52) == 0))) {
                    u32 val_53 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(res_52), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_52), 0x0, val_53);
                }
            }
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
        } else {
            u32 res_54 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_54) == 0))) {
                if (!((static_cast<s32>(res_54) == 0))) {
                    u32 val_78 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(res_54), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_54), 0x0, val_78);
                } else {
                    u32 res_79 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_79) == 0))) {
                        u32 val_80 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(res_79), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_79), 0x0, val_80);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_54), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_54), 0x8, 0x0u);
            }
        }
        u32 res_81 = botw::abi::call<u32>(0x03267614u, self);
        if (!((static_cast<s32>(res_81) == 0))) {
            detail::writeField<u32>(detail::globalPtr(res_81), 0x6c, 0x0u);
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_82 = botw::abi::call<u32>(0x0308e578u, 0x20u);
        if (!((static_cast<s32>(res_82) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_82, param_u1);
            u32 val_84 = (res_82 + 0x10u);
            u32 val_85 = (0x102a0000u + 0xffffa8acu);
            detail::writeField<u32>(detail::globalPtr(res_82), 0xc, val_85);
            if (!((static_cast<s32>(val_84) == 0))) {
                if (!((static_cast<s32>(val_84) == 0))) {
                    u32 val_132 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(val_84), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(val_84), 0x0, val_132);
                } else {
                    u32 res_133 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_133) == 0))) {
                        u32 val_134 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(res_133), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_133), 0x0, val_134);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_84), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_84), 0x8, 0x0u);
            } else {
                u32 res_135 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_135) == 0))) {
                    if (!((static_cast<s32>(res_135) == 0))) {
                        u32 val_159 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(res_135), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_135), 0x0, val_159);
                    } else {
                        u32 res_160 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_160) == 0))) {
                            u32 val_161 = (0x10260000u + 0x3a00u);
                            detail::writeField<u32>(detail::globalPtr(res_160), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_160), 0x0, val_161);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_135), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_135), 0x8, 0x0u);
                }
            }
            u32 res_162 = botw::abi::call<u32>(0x03267614u, res_82);
            if (!((static_cast<s32>(res_162) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_162), 0x6c, 0x0u);
            }
        }
        mval_1 = res_82;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x032676b0, &action_EquipedAction_EquipedAction__032676b0);

void action_TerrainCalcCenter_TerrainCalcCenter__0326d2ec(ksys::act::ai::ActionBase* self,
                                                          u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x20);
        u32 val_2 = (val_1 & 0x1u);
        detail::writeField<u32>(self, 0xc, 0x1029bca0u);
        if (!((static_cast<s32>(val_2) == 0))) {
            botw::abi::call<void>(0x0326d28cu, self);
        }
        f32 fres_5 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_6 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_6) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_5);
        }
    }
    return;
}
BOTW_EXPORT(0x0326d2ec, &action_TerrainCalcCenter_TerrainCalcCenter__0326d2ec);

ksys::act::ai::ActionBase*
action_TerrainHideCenter_TerrainHideCenter__0326e69c(ksys::act::ai::ActionBase* self,
                                                     u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        detail::writeField<u32>(self, 0xc, 0x1029be5cu);
        detail::writeField<u8>(self, 0x10, static_cast<u8>(0x0u));
        f32 gfval_2 = detail::readGlobal<f32>(0x1046d634u);
        u32 val_3 = (0x10470000u + 0xffffd634u);
        if (!(!((static_cast<f64>(gfval_2) > static_cast<f64>(0.0f))))) {
            u32 gval_4 = detail::readGlobal<u32>(0x1047bf14u);
            f32 fval_5 = detail::readField<f32>(detail::globalPtr(gval_4), 0x344);
            detail::writeField<f32>(detail::globalPtr(val_3), 0x0, fval_5);
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x14u);
        if (!((static_cast<s32>(res_6) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_6, param_u1);
            detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x1029be5cu);
            detail::writeField<u8>(detail::globalPtr(res_6), 0x10, static_cast<u8>(0x0u));
            f32 gfval_7 = detail::readGlobal<f32>(0x1046d634u);
            u32 val_8 = (0x10470000u + 0xffffd634u);
            if (!(!((static_cast<f64>(gfval_7) > static_cast<f64>(0.0f))))) {
                u32 gval_9 = detail::readGlobal<u32>(0x1047bf14u);
                f32 fval_10 = detail::readField<f32>(detail::globalPtr(gval_9), 0x344);
                detail::writeField<f32>(detail::globalPtr(val_8), 0x0, fval_10);
            }
        }
        mval_1 = res_6;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0326e69c, &action_TerrainHideCenter_TerrainHideCenter__0326e69c);

void action_TerrainHideCenter_TerrainHideCenter__0326e984(ksys::act::ai::ActionBase* self,
                                                          u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u8 flag_1 = detail::readField<u8>(self, 0x10);
        u32 val_2 = (0x102a0000u + 0xffffbe5cu);
        detail::writeField<u32>(self, 0xc, val_2);
        if (!((static_cast<s32>(static_cast<u32>(flag_1)) == 0))) {
            detail::writeField<u8>(self, 0x10, static_cast<u8>(0x0u));
            botw::abi::call<void>(0x0326e730u, self, 0x1u, 0x1u, 0x1u, 0x1u);
        }
        f32 fres_5 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_6 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_6) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_5);
        }
    }
    return;
}
BOTW_EXPORT(0x0326e984, &action_TerrainHideCenter_TerrainHideCenter__0326e984);

void action_SpotBgmTriggerAction_SpotBgmTriggerAction__0350dfd4(ksys::act::ai::ActionBase* self,
                                                                u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x24);
        detail::writeField<u32>(self, 0xc, 0x102d3dd0u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_3 = (val_1 + 0x4u);
            botw::abi::call<void>(0x035487d8u, val_3);
            u32 val_5 = detail::readField<u32>(self, 0x24);
            if (!((static_cast<s32>(val_5) == 0))) {
                u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
                u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0xc);
                botw::abi::call<void>(val_7, val_5, 0x3u);
            }
            detail::writeField<u32>(self, 0x24, 0x0u);
        }
        f32 fres_9 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_10 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_10) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_9);
        }
    }
    return;
}
BOTW_EXPORT(0x0350dfd4, &action_SpotBgmTriggerAction_SpotBgmTriggerAction__0350dfd4);

void action_EventSetFixed_oneShot__021be29c(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (static_cast<s32>(res_2) == 0) {
        if (!((static_cast<s32>(val_3) == 0))) {
            u32 res_4 = botw::abi::call<u32>(0x0348609cu, val_3);
            if (!(!((static_cast<s32>(res_4) == 0)))) {
                (void)detail::readField<u32>(detail::globalPtr(val_3), 0x50);
                if (!(!((static_cast<s32>(res_4) == 0)))) {
                    botw::abi::call<void>(0x0348da08u, val_3, 0x1u, 0x0u);
                    u32 val_9 = detail::readField<u32>(self, 0x10);
                    detail::writeField<u8>(detail::globalPtr(val_9), 0x0, static_cast<u8>(0x1u));
                }
            }
        }
    } else {
        u32 val_10 = detail::readField<u32>(detail::globalPtr(res_2), 0xe8);
        u32 val_11 = (val_10 | 0xc00u);
        detail::writeField<u32>(detail::globalPtr(res_2), 0xe8, val_11);
        botw::abi::call<void>(0x0344ae90u, res_2, 0x10549dd0u);
        botw::abi::call<void>(0x0344afc8u, res_2, 0x10549dd0u);
        u32 val_12 = detail::readField<u32>(self, 0x10);
        detail::writeField<u8>(detail::globalPtr(val_12), 0x0, static_cast<u8>(0x1u));
    }
    return;
}
BOTW_EXPORT(0x021be29c, &action_EventSetFixed_oneShot__021be29c);

} // namespace uking::action
