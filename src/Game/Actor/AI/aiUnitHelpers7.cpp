// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_LynelRecognizeTarget_0274cb94(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_LynelRoot_02752d60(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MagicBattle_0275649c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MagicBattle_027564b0(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MagicBattle_0275745c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MagicBattle_02757618(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MasterSwordRoot_02760590(void* self) {
    if ((reinterpret_cast<u8*>(self) + 0xb4u) == 0) {
        return;
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xb4u)) != 0)) {
        if (fieldAt<u8>(self, 0xb8u) == 0) {
            return;
        }
    }
    botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0xb4u));
}

void helper_MergedDungeonPartsRoot_02760c98(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MergedDungeonPartsRoot_02760cac(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MergedDungeonPartsRoot_02760e68(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MoriblinSpearNearBattle_0276e6ac(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0) {
        return;
    }
    botw::abi::call<void>(0x02b67054u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
}

void helper_MoveRemainsElectric_027798cc(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MoveRemainsElectric_02779ab8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MoveRemainsElectric_02779acc(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MoveRemainsElectric_02779d1c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_MoveToCameraFrontXZ_0277a058(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NavMeshTurnAwayFromHitPos_0277d3b4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NavMeshTurnAwayFromHitPos_0277d570(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NavMove_0277f008(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0) {
        return;
    }
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x4u) = 0xffffffffu;
}

void helper_NavMoveTarget_0278374c(void* self, void* param_b) {
    if (param_b == 0) {
        return;
    }
    fieldAt<be<u32>>(param_b, 0x0u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x258u)), 0x0u));
    fieldAt<be<u32>>(param_b, 0x4u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x258u)), 0x4u));
    fieldAt<be<u32>>(param_b, 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x258u)), 0x8u));
}

void helper_NavMoveTarget_02784190(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NavMoveTarget_027842d8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCClerkRoot_02796d38(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCClerkRoot_02796d7c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCClerkRoot_02796df8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCClerkRoot_02796e40(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCMamonoShopRoot_027b04c4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCMamonoShopRoot_027b0590(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCMamonoShopRoot_027b074c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCRoot_027b7eec(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCRoot_027b80a8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCRoot_027beba0(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCRoot_027bf01c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCRoot_027bf030(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCRoot_027bf044(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCRoot_027bf200(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCRoot_027bf4ac(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCRoot_027bf760(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCTalkBalloon_027ca4d8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCTalkBalloon_027ca4ec(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NpcTebaRoot_027cb878(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NpcTebaRoot_027cb88c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NpcTebaTrainingRoot_027cbe34(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NpcTebaTrainingRoot_027cbe48(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCTravel_027d0168(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_NPCTravelerRoot_027d1c34(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) == 0) {
        return;
    }
    botw::abi::call<void>(
        0x030b0cb8u, (reinterpret_cast<u8*>(self) + 0x88u),
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
         0xc0u));
}

void helper_OctarockRoot_027dd15c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_OctarockRoot_027dd1bc(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_OctarockRoot_027dd1d0(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_OctarockServiceHideWait_027ddc18(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0) {
        return;
    }
    botw::abi::call<void>(
        0x0317f700u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)), 0x0u);
}

void helper_OctarockServiceHideWait_027ddca0(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0) {
        return;
    }
    botw::abi::call<void>(
        0x0317f7bcu,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)), 0x0u);
}

void helper_PrevSomeASSelect_027ec758(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PrevSomeASSelect_027ec7b8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PrevSomeASSelect_027ec7cc(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PreyReaction_027fa9b0(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PreyReaction_027fab6c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossActorGiantRoot_02804edc(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossActorGiantRoot_02805098(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossActorNormalMode_0280a388(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossActorNormalMode_0280a544(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossCircleFormationRush_0281029c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossCircleFormationRush_02810458(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossEyeBeam_028151e4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossEyeBeam_028153a0(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossEyeBeam_028153b4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossGiantEnemyRoot_0281ecec(void* self, u32 param_b) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)) == 0) {
        return;
    }
    if (((param_b ^ 0x1u) & 0xffu) == 0) {
        fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x10u) =
            (static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                 0x10u)) &
             0xfffffffdu);
        return;
    } else {
        fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x10u) =
            (static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                 0x10u)) |
             0x2u);
        return;
    }
}

void helper_PriestBossGiantEnemyRoot_0282050c(void* self, void* param_b, void* param_c,
                                              void* param_d, void* param_e, void* param_f) {
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u))) < 0)) {
        fieldAt<be<u32>>(self, 0x14u) = 0x0u;
        botw::abi::call<void>(0x02820354u, self);
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x14u)) != 0x1u)) {
            fieldAt<be<u32>>(param_b, 0x0u) = 0x0u;
            fieldAt<be<u32>>(param_c, 0x0u) = 0x0u;
            fieldAt<be<u32>>(param_d, 0x0u) = 0x0u;
            fieldAt<be<u32>>(param_f, 0x0u) = 0xffffffffu;
            fieldAt<be<u32>>(param_e, 0x0u) = 0xffffffffu;
        }
    }
}

void helper_PriestBossIronBall_02826cf8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossIronBall_02826eb4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossLineFormationFall_0282c980(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossLineFormationFall_0282cb3c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossLineFormationRush_0282d75c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossLineFormationRush_0282d918(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossMakeClone_0282f5d8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossMakeClone_0282f794(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossMeta_028301f8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossMeta_02831b3c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossMeta_02831b50(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossPhase_028361a4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossPhase_028361b8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossPhase_02836374(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossSynchroMode_028417e8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_PriestBossSynchroMode_028419a4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

u32 helper_RailMoveRemains_0284a644(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x7ccu)) !=
            0) {
            return static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x7ccu));
        }
    }
    return 0x0u;
}

void helper_RemainElectricCannonBeamAttack_0285a428(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_RemainElectricCannonBeamAttack_0285a43c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_RemainsWaterBulletController_02867ed0(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_RemainsWaterBulletController_0286808c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_RemainsWaterNormal_0286a800(void* self) {
    auto* res = botw::abi::call<void*>(0x0286a78cu, self, 0x0u,
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                                       static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
    botw::abi::call<void>(0x0286a78cu, res, 0x1u, static_cast<u32>(fieldAt<be<u32>>(res, 0x2cu)),
                          static_cast<u32>(fieldAt<be<u32>>(res, 0x28u)));
}

void helper_SeqOctarockAttack_02892f64(void* self, u32 param_b) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)) == 0) {
        return;
    }
    if (param_b == 0) {
        fieldAt<be<u16>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x26u) =
            static_cast<u16>(
                (static_cast<u16>(fieldAt<be<u16>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x26u)) &
                 0xfffffffeu));
        return;
    } else {
        fieldAt<be<u16>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x26u) =
            static_cast<u16>(
                (static_cast<u16>(fieldAt<be<u16>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x26u)) |
                 0x1u));
        return;
    }
}

void helper_SeqPredictOctarockAttack_028937fc(void* self, u32 param_b) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)) == 0) {
        return;
    }
    if (param_b == 0) {
        fieldAt<be<u16>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x26u) =
            static_cast<u16>(
                (static_cast<u16>(fieldAt<be<u16>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x26u)) &
                 0xfffffffeu));
        return;
    } else {
        fieldAt<be<u16>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x26u) =
            static_cast<u16>(
                (static_cast<u16>(fieldAt<be<u16>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x26u)) |
                 0x1u));
        return;
    }
}

void helper_SeqTwoWeakPointOnFirstDo_02899490(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

BOTW_EXPORT(0x0274cb94, &helper_LynelRecognizeTarget_0274cb94);
BOTW_EXPORT(0x02752d60, &helper_LynelRoot_02752d60);
BOTW_EXPORT(0x0275649c, &helper_MagicBattle_0275649c);
BOTW_EXPORT(0x027564b0, &helper_MagicBattle_027564b0);
BOTW_EXPORT(0x0275745c, &helper_MagicBattle_0275745c);
BOTW_EXPORT(0x02757618, &helper_MagicBattle_02757618);
BOTW_EXPORT(0x02760590, &helper_MasterSwordRoot_02760590);
BOTW_EXPORT(0x02760c98, &helper_MergedDungeonPartsRoot_02760c98);
BOTW_EXPORT(0x02760cac, &helper_MergedDungeonPartsRoot_02760cac);
BOTW_EXPORT(0x02760e68, &helper_MergedDungeonPartsRoot_02760e68);
BOTW_EXPORT(0x0276e6ac, &helper_MoriblinSpearNearBattle_0276e6ac);
BOTW_EXPORT(0x027798cc, &helper_MoveRemainsElectric_027798cc);
BOTW_EXPORT(0x02779ab8, &helper_MoveRemainsElectric_02779ab8);
BOTW_EXPORT(0x02779acc, &helper_MoveRemainsElectric_02779acc);
BOTW_EXPORT(0x02779d1c, &helper_MoveRemainsElectric_02779d1c);
BOTW_EXPORT(0x0277a058, &helper_MoveToCameraFrontXZ_0277a058);
BOTW_EXPORT(0x0277d3b4, &helper_NavMeshTurnAwayFromHitPos_0277d3b4);
BOTW_EXPORT(0x0277d570, &helper_NavMeshTurnAwayFromHitPos_0277d570);
BOTW_EXPORT(0x0277f008, &helper_NavMove_0277f008);
BOTW_EXPORT(0x0278374c, &helper_NavMoveTarget_0278374c);
BOTW_EXPORT(0x02784190, &helper_NavMoveTarget_02784190);
BOTW_EXPORT(0x027842d8, &helper_NavMoveTarget_027842d8);
BOTW_EXPORT(0x02796d38, &helper_NPCClerkRoot_02796d38);
BOTW_EXPORT(0x02796d7c, &helper_NPCClerkRoot_02796d7c);
BOTW_EXPORT(0x02796df8, &helper_NPCClerkRoot_02796df8);
BOTW_EXPORT(0x02796e40, &helper_NPCClerkRoot_02796e40);
BOTW_EXPORT(0x027b04c4, &helper_NPCMamonoShopRoot_027b04c4);
BOTW_EXPORT(0x027b0590, &helper_NPCMamonoShopRoot_027b0590);
BOTW_EXPORT(0x027b074c, &helper_NPCMamonoShopRoot_027b074c);
BOTW_EXPORT(0x027b7eec, &helper_NPCRoot_027b7eec);
BOTW_EXPORT(0x027b80a8, &helper_NPCRoot_027b80a8);
BOTW_EXPORT(0x027beba0, &helper_NPCRoot_027beba0);
BOTW_EXPORT(0x027bf01c, &helper_NPCRoot_027bf01c);
BOTW_EXPORT(0x027bf030, &helper_NPCRoot_027bf030);
BOTW_EXPORT(0x027bf044, &helper_NPCRoot_027bf044);
BOTW_EXPORT(0x027bf200, &helper_NPCRoot_027bf200);
BOTW_EXPORT(0x027bf4ac, &helper_NPCRoot_027bf4ac);
BOTW_EXPORT(0x027bf760, &helper_NPCRoot_027bf760);
BOTW_EXPORT(0x027ca4d8, &helper_NPCTalkBalloon_027ca4d8);
BOTW_EXPORT(0x027ca4ec, &helper_NPCTalkBalloon_027ca4ec);
BOTW_EXPORT(0x027cb878, &helper_NpcTebaRoot_027cb878);
BOTW_EXPORT(0x027cb88c, &helper_NpcTebaRoot_027cb88c);
BOTW_EXPORT(0x027cbe34, &helper_NpcTebaTrainingRoot_027cbe34);
BOTW_EXPORT(0x027cbe48, &helper_NpcTebaTrainingRoot_027cbe48);
BOTW_EXPORT(0x027d0168, &helper_NPCTravel_027d0168);
BOTW_EXPORT(0x027d1c34, &helper_NPCTravelerRoot_027d1c34);
BOTW_EXPORT(0x027dd15c, &helper_OctarockRoot_027dd15c);
BOTW_EXPORT(0x027dd1bc, &helper_OctarockRoot_027dd1bc);
BOTW_EXPORT(0x027dd1d0, &helper_OctarockRoot_027dd1d0);
BOTW_EXPORT(0x027ddc18, &helper_OctarockServiceHideWait_027ddc18);
BOTW_EXPORT(0x027ddca0, &helper_OctarockServiceHideWait_027ddca0);
BOTW_EXPORT(0x027ec758, &helper_PrevSomeASSelect_027ec758);
BOTW_EXPORT(0x027ec7b8, &helper_PrevSomeASSelect_027ec7b8);
BOTW_EXPORT(0x027ec7cc, &helper_PrevSomeASSelect_027ec7cc);
BOTW_EXPORT(0x027fa9b0, &helper_PreyReaction_027fa9b0);
BOTW_EXPORT(0x027fab6c, &helper_PreyReaction_027fab6c);
BOTW_EXPORT(0x02804edc, &helper_PriestBossActorGiantRoot_02804edc);
BOTW_EXPORT(0x02805098, &helper_PriestBossActorGiantRoot_02805098);
BOTW_EXPORT(0x0280a388, &helper_PriestBossActorNormalMode_0280a388);
BOTW_EXPORT(0x0280a544, &helper_PriestBossActorNormalMode_0280a544);
BOTW_EXPORT(0x0281029c, &helper_PriestBossCircleFormationRush_0281029c);
BOTW_EXPORT(0x02810458, &helper_PriestBossCircleFormationRush_02810458);
BOTW_EXPORT(0x028151e4, &helper_PriestBossEyeBeam_028151e4);
BOTW_EXPORT(0x028153a0, &helper_PriestBossEyeBeam_028153a0);
BOTW_EXPORT(0x028153b4, &helper_PriestBossEyeBeam_028153b4);
BOTW_EXPORT(0x0281ecec, &helper_PriestBossGiantEnemyRoot_0281ecec);
BOTW_EXPORT(0x0282050c, &helper_PriestBossGiantEnemyRoot_0282050c);
BOTW_EXPORT(0x02826cf8, &helper_PriestBossIronBall_02826cf8);
BOTW_EXPORT(0x02826eb4, &helper_PriestBossIronBall_02826eb4);
BOTW_EXPORT(0x0282c980, &helper_PriestBossLineFormationFall_0282c980);
BOTW_EXPORT(0x0282cb3c, &helper_PriestBossLineFormationFall_0282cb3c);
BOTW_EXPORT(0x0282d75c, &helper_PriestBossLineFormationRush_0282d75c);
BOTW_EXPORT(0x0282d918, &helper_PriestBossLineFormationRush_0282d918);
BOTW_EXPORT(0x0282f5d8, &helper_PriestBossMakeClone_0282f5d8);
BOTW_EXPORT(0x0282f794, &helper_PriestBossMakeClone_0282f794);
BOTW_EXPORT(0x028301f8, &helper_PriestBossMeta_028301f8);
BOTW_EXPORT(0x02831b3c, &helper_PriestBossMeta_02831b3c);
BOTW_EXPORT(0x02831b50, &helper_PriestBossMeta_02831b50);
BOTW_EXPORT(0x028361a4, &helper_PriestBossPhase_028361a4);
BOTW_EXPORT(0x028361b8, &helper_PriestBossPhase_028361b8);
BOTW_EXPORT(0x02836374, &helper_PriestBossPhase_02836374);
BOTW_EXPORT(0x028417e8, &helper_PriestBossSynchroMode_028417e8);
BOTW_EXPORT(0x028419a4, &helper_PriestBossSynchroMode_028419a4);
BOTW_EXPORT(0x0284a644, &helper_RailMoveRemains_0284a644);
BOTW_EXPORT(0x0285a428, &helper_RemainElectricCannonBeamAttack_0285a428);
BOTW_EXPORT(0x0285a43c, &helper_RemainElectricCannonBeamAttack_0285a43c);
BOTW_EXPORT(0x02867ed0, &helper_RemainsWaterBulletController_02867ed0);
BOTW_EXPORT(0x0286808c, &helper_RemainsWaterBulletController_0286808c);
BOTW_EXPORT(0x0286a800, &helper_RemainsWaterNormal_0286a800);
BOTW_EXPORT(0x02892f64, &helper_SeqOctarockAttack_02892f64);
BOTW_EXPORT(0x028937fc, &helper_SeqPredictOctarockAttack_028937fc);
BOTW_EXPORT(0x02899490, &helper_SeqTwoWeakPointOnFirstDo_02899490);

} // namespace uking::ai
