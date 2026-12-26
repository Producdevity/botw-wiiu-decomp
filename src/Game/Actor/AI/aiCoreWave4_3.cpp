// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool init_PriestBossShadowCloneThrow_0283d19c(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (!((reinterpret_cast<u8*>(self) + 0x78u) == (reinterpret_cast<u8*>(self) + 0x278u))) {
        void* loop_ptr_1 = (reinterpret_cast<u8*>(self) + 0x78u);
        while (true) {
            fieldAt<be<u32>>(loop_ptr_1, 0x0u) =
                (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x3d4u);
            if ((reinterpret_cast<u8*>(loop_ptr_1) + 0x40u) !=
                (reinterpret_cast<u8*>(self) + 0x278u)) {
                loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x40u);
                continue;
            } else {
                loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x40u);
                break;
            }
        }
    }
    return true;
}

u32 getRuntimeTypeInfoWolfLinkFollowPlayerRoot_02992ae4(void* self) {
    if (static_cast<u32>(botw::global_at<be<u32>, 0x1048e344u>()) != 0u) {
        return 0x1048e340u;
    }
    botw::global_at<be<u32>, 0x1048e344u>() = 1u;
    botw::global_at<be<u32>, 0x1048e340u>() = 0x10175678u;
    return 0x1048e340u;
}

u32 getRuntimeTypeInfoWolfLinkGoToTarget_02993d5c(void* self) {
    if (static_cast<u32>(botw::global_at<be<u32>, 0x1048e350u>()) != 0u) {
        return 0x1048e354u;
    }
    botw::global_at<be<u32>, 0x1048e350u>() = 1u;
    botw::global_at<be<u32>, 0x1048e354u>() = 0x10175b28u;
    return 0x1048e354u;
}

void enter_MetalObjectFixed_02763c64(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<u8>(self, 0x24u)) == 0u) {
        botw::abi::call<void>(0x02763bf4u, self);
        return;
    } else {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
        fieldAt<u8>(self, 0x24u) = static_cast<u8>(0u);
        if (static_cast<u32>(fieldAt<u8>(tmp_2, 0x0u)) == 0u) {
            botw::abi::call<void>(0x02763bf4u, self);
            return;
        } else {
            botw::abi::call<void>(0x02763b90u, self);
            return;
        }
    }
}

u32 updateForPreDeleteStoneStickRoot_029034e4(void* self) {
    if (rawPtr(fieldAt<gptr<void>>(self, 0x30u)) == nullptr) {
        return 1u;
    } else {
        if ((static_cast<u32>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x24u)) &
             0x1u) == 0u) {
            return 1u;
        } else {
            return 0u;
        }
    }
}

void enter_EnemyTired_025faf44(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfdffffffu);
    fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_2;
    const u32 tmp_3 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(tmp_4, 0x364u) = tmp_3;
    botw::abi::call<void>(0x025faf34u, self, params);
    return;
}

void enter_EnemyMimicrySelect_025bba6c(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0xffffffffu);
    if (static_cast<u32>(fieldAt<u8>(tmp_1, 0x0u)) == 0u) {
        botw::abi::call<void>(0x025bb990u, self, params);
        return;
    } else {
        botw::abi::call<void>(0x025bb5dcu, self, params);
        return;
    }
}

bool isChangeableGuideBeamAttackEnemyBattle_026a4acc(const ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)), 0x0u)) == 0u) {
        return false;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x037b7e30u, self);
        return (res_1 != 0u);
    }
}

void enter_LynelWarp_02755cdc(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)) ==
          nullptr)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u));
        const u32 tmp_3 =
            (static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                 0x90u)) &
             0xfff7ffffu);
        fieldAt<be<u32>>(tmp_2, 0x90u) = tmp_3;
    }
    botw::abi::call<void>(0x02755cccu, self, params);
    return;
}

void enter_GanonNearAttackOnFloorRoot_02642c90(ksys::act::ai::Ai* self,
                                               ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) == 0u)) {
        fieldAt<be<u32>>(self, 0x30u) = 4u;
    }
    botw::abi::call<void>(0x02642a48u, self);
    return;
}

void enter_InitFromInCarryBoxSelect_026d1b4c(ksys::act::ai::Ai* self,
                                             ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u) {
        botw::abi::call<void>(0x026d1b3cu, self, 0x0u);
        return;
    } else {
        botw::abi::call<void>(0x026d1b10u, self, 0x0u);
        return;
    }
}

void enter_LastBossShieldBash_02720fac(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0u) {
        botw::abi::call<void>(0x02720f04u, self);
        return;
    } else {
        botw::abi::call<void>(0x02720e40u, self);
        return;
    }
}

bool isChangeableMoveAroundTarget_027751cc(const ksys::act::ai::Ai* self) {
    if (((static_cast<u32>(fieldAt<u8>(self, 0xbu)) >> 2u) & 0x1u) == 0u) {
        return false;
    } else {
        const u32 res_1 = botw::abi::call<u32>(0x037b7e30u, self);
        return (res_1 != 0u);
    }
}

void enter_GambleTreasureBoxRoot_0262b2b4(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0u) {
        botw::abi::call<void>(0x0262b228u, self);
        return;
    } else {
        botw::abi::call<void>(0x0262b1c8u, self);
        return;
    }
}

void enter_LastBossSwordWhirlSlash_02726068(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u) {
        botw::abi::call<void>(0x02725fc0u, self);
        return;
    } else {
        botw::abi::call<void>(0x02725f18u, self);
        return;
    }
}

void calc_DgnObj_DLC_Faucet_025627f0(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<u8>(self, 0x40u)) == 0u) {
        botw::abi::call<void>(0x02562650u, self);
        return;
    } else {
        botw::abi::call<void>(0x025622e8u, self);
        return;
    }
}

void leave_EnemyNoticeLimit_025ceb20(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02a26a9cu,
                          (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x3d0u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return;
}
BOTW_EXPORT(0x0283d19c, &init_PriestBossShadowCloneThrow_0283d19c);
BOTW_EXPORT(0x02992ae4, &getRuntimeTypeInfoWolfLinkFollowPlayerRoot_02992ae4);
BOTW_EXPORT(0x02993d5c, &getRuntimeTypeInfoWolfLinkGoToTarget_02993d5c);
BOTW_EXPORT(0x02763c64, &enter_MetalObjectFixed_02763c64);
BOTW_EXPORT(0x029034e4, &updateForPreDeleteStoneStickRoot_029034e4);
BOTW_EXPORT(0x025faf44, &enter_EnemyTired_025faf44);
BOTW_EXPORT(0x025bba6c, &enter_EnemyMimicrySelect_025bba6c);
BOTW_EXPORT(0x026a4acc, &isChangeableGuideBeamAttackEnemyBattle_026a4acc);
BOTW_EXPORT(0x02755cdc, &enter_LynelWarp_02755cdc);
BOTW_EXPORT(0x02642c90, &enter_GanonNearAttackOnFloorRoot_02642c90);
BOTW_EXPORT(0x026d1b4c, &enter_InitFromInCarryBoxSelect_026d1b4c);
BOTW_EXPORT(0x02720fac, &enter_LastBossShieldBash_02720fac);
BOTW_EXPORT(0x027751cc, &isChangeableMoveAroundTarget_027751cc);
BOTW_EXPORT(0x0262b2b4, &enter_GambleTreasureBoxRoot_0262b2b4);
BOTW_EXPORT(0x02726068, &enter_LastBossSwordWhirlSlash_02726068);
BOTW_EXPORT(0x025627f0, &calc_DgnObj_DLC_Faucet_025627f0);
BOTW_EXPORT(0x025ceb20, &leave_EnemyNoticeLimit_025ceb20);

} // namespace uking::ai
