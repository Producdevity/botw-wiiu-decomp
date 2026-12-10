// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_AirOctaState_024c7078(void* self) {
    if ((((static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) >> 0x2u) & 0x1u) ^ 0x1u) != 0) {
        return;
    }
    fieldAt<be<u32>>(self, 0x1acu) =
        (static_cast<u32>(fieldAt<be<u32>>(self, 0x1acu)) & 0xfffffffbu);
}

void helper_ArmorSearchKorokRoot_024e4a00(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_ArmorSearchKorokRoot_024e4a14(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_ArmorSearchKorokRoot_024e4c64(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_ArrowStickAndPick_024e606c(void* self) {
    if (fieldAt<u8>(self, 0x9cu) != 0) {
        return;
    }
    fieldAt<u8>(self, 0x9cu) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x02551534u, self);
}

void helper_AssassinBossEscapeFromTarget_024ec240(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinBossEscapeFromTarget_024ec3fc(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinBossFirstBattle_024ee8c0(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinBossFirstBattle_024eea7c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinBossLastAttack_024f2c08(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinBossLastAttack_024f2dc4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinBossRoot_024f55b4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinBossRoot_024f5770(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinBossRootBase_024f775c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinBossRootBase_024f7918(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinMiddleAzitoDlcRoot_024f9a90(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinMiddleAzitoDlcRoot_024f9aa4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinMiddleAzitoDlcRoot_024f9ab8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinMiddleAzitoDlcRoot_024f9c74(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinMiddleDlcGrabAdapter_024ffbfc(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinMiddleDlcGrabAdapter_024ffc10(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_AssassinRoot_02501b88(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BalloonPlantNormal_0250bdc4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BalloonPlantNormal_0250bdd8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BirdDead_02513818(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BirdDead_0251382c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BirdDead_025139e8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BowEquiped_02525798(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BowEquiped_02525954(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BowShoot_02527878(u32 self, u32 param_b) {
    if (param_b == 0) {
        return;
    }
    botw::abi::call<void>(0x03394870u, param_b);
}

void helper_BowShoot_0252b5d8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BowShoot_0252b5ec(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BowShoot_0252b600(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BowShoot_0252b614(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_BowShoot_0252bc28(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_CapturedActorRoot_02535d8c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_CapturedActorRoot_02535da0(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_CapturedActorRoot_02535db4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_ChemicalGiantArmorRoot_0253d4f0(void* self, u32 param_b) {
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(param_b);
    if (param_b != 0) {
        return;
    }
    fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
}

void helper_ChildDeviceReflectArrow_0253fd30(void* self) {
    if (fieldAt<u8>(self, 0xceu) == 0) {
        return;
    }
    botw::abi::call<void>(0x0297e238u, self);
}

void helper_CircleMovePos_025498b4(void* self, void* param_b) {
    if (param_b == 0) {
        return;
    }
    fieldAt<be<u32>>(param_b, 0x0u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
    fieldAt<be<u32>>(param_b, 0x4u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x4u));
    fieldAt<be<u32>>(param_b, 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x8u));
}

void helper_CircleMovePos_02549e88(void* self, void* param_b) {
    if (param_b == 0) {
        return;
    }
    fieldAt<be<u32>>(param_b, 0x0u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
    fieldAt<be<u32>>(param_b, 0x4u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x4u));
    fieldAt<be<u32>>(param_b, 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x8u));
}

void helper_CommonPickedItem_025518e0(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_CommonPickedItem_025518f4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_CookPotRoot_025554d0(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_CookPotRoot_025570f4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_CookPotRoot_02557108(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_CookPotRoot_0255762c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

u32 helper_DogNormal_02567400(void* self) {
    if ((((static_cast<f32>(fieldAt<be<f32>>(self, 0x2f8u)) -
           static_cast<f32>(fieldAt<be<f32>>(self, 0x2ecu))) *
          (static_cast<f32>(fieldAt<be<f32>>(self, 0x2f8u)) -
           static_cast<f32>(fieldAt<be<f32>>(self, 0x2ecu)))) +
         ((static_cast<f32>(fieldAt<be<f32>>(self, 0x300u)) -
           static_cast<f32>(fieldAt<be<f32>>(self, 0x2f4u))) *
          (static_cast<f32>(fieldAt<be<f32>>(self, 0x300u)) -
           static_cast<f32>(fieldAt<be<f32>>(self, 0x2f4u))))) >
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2d0u)), 0x0u)) *
         static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2d0u)), 0x0u)))) {
        return 0x1u;
    }
    return 0x0u;
}

void helper_DragonFireRoot_0256e300() {
    if (static_cast<u32>(botw::global_at<be<u32>, 0x10463c60u>()) == 0) {
        return;
    }
    botw::abi::call<void>(0x0256e294u);
}

void helper_DragonRoot_0257e63c(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_DragonRoot_0257e7f8(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_EnemyBaseArrowAttack_02592d98(void* self) {
    if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x84u)) > 0.0f)) {
        return;
    }
    botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x84u), -1.0f);
}

void helper_EnemyBaseArrowAttack_02592fe4(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) == 0) {
        return;
    }
    botw::abi::call<void>(0x02b3defcu);
}

void helper_EnemyHideShootingBattle_025b6fdc(void* self) {
    if (static_cast<s32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x54u)) == 3) {
        return;
    }
    botw::abi::call<void>(0x032ddc08u, self);
}

void helper_EnemyNoiseTarget_025c8110(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0) {
        return;
    }
    botw::abi::call<void>(
        0x0317f94cu,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x0u)));
}

void helper_EnemyRangeKeepMove_025dba48(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_EnemyRangeKeepMove_025dbb90(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_EnemyTargetInSightSelect_025fa944(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_FishRoot_0260d370(void* self) {
    if (static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(self, 0x0u))) == -1) {
        return;
    }
    if (static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(self, 0x2u))) == -1) {
        return;
    }
    botw::abi::call<void>(0x03988318u, (reinterpret_cast<u8*>(self) + 0x4u));
}

void helper_FishRoot_026129c4(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

void helper_FishRoot_02612b80(u32 self, u32 param_b) {
    if (self == 0) {
        return;
    }
    if ((param_b & 0x1u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0308e6d0u, self);
}

BOTW_EXPORT(0x024c7078, &helper_AirOctaState_024c7078);
BOTW_EXPORT(0x024e4a00, &helper_ArmorSearchKorokRoot_024e4a00);
BOTW_EXPORT(0x024e4a14, &helper_ArmorSearchKorokRoot_024e4a14);
BOTW_EXPORT(0x024e4c64, &helper_ArmorSearchKorokRoot_024e4c64);
BOTW_EXPORT(0x024e606c, &helper_ArrowStickAndPick_024e606c);
BOTW_EXPORT(0x024ec240, &helper_AssassinBossEscapeFromTarget_024ec240);
BOTW_EXPORT(0x024ec3fc, &helper_AssassinBossEscapeFromTarget_024ec3fc);
BOTW_EXPORT(0x024ee8c0, &helper_AssassinBossFirstBattle_024ee8c0);
BOTW_EXPORT(0x024eea7c, &helper_AssassinBossFirstBattle_024eea7c);
BOTW_EXPORT(0x024f2c08, &helper_AssassinBossLastAttack_024f2c08);
BOTW_EXPORT(0x024f2dc4, &helper_AssassinBossLastAttack_024f2dc4);
BOTW_EXPORT(0x024f55b4, &helper_AssassinBossRoot_024f55b4);
BOTW_EXPORT(0x024f5770, &helper_AssassinBossRoot_024f5770);
BOTW_EXPORT(0x024f775c, &helper_AssassinBossRootBase_024f775c);
BOTW_EXPORT(0x024f7918, &helper_AssassinBossRootBase_024f7918);
BOTW_EXPORT(0x024f9a90, &helper_AssassinMiddleAzitoDlcRoot_024f9a90);
BOTW_EXPORT(0x024f9aa4, &helper_AssassinMiddleAzitoDlcRoot_024f9aa4);
BOTW_EXPORT(0x024f9ab8, &helper_AssassinMiddleAzitoDlcRoot_024f9ab8);
BOTW_EXPORT(0x024f9c74, &helper_AssassinMiddleAzitoDlcRoot_024f9c74);
BOTW_EXPORT(0x024ffbfc, &helper_AssassinMiddleDlcGrabAdapter_024ffbfc);
BOTW_EXPORT(0x024ffc10, &helper_AssassinMiddleDlcGrabAdapter_024ffc10);
BOTW_EXPORT(0x02501b88, &helper_AssassinRoot_02501b88);
BOTW_EXPORT(0x0250bdc4, &helper_BalloonPlantNormal_0250bdc4);
BOTW_EXPORT(0x0250bdd8, &helper_BalloonPlantNormal_0250bdd8);
BOTW_EXPORT(0x02513818, &helper_BirdDead_02513818);
BOTW_EXPORT(0x0251382c, &helper_BirdDead_0251382c);
BOTW_EXPORT(0x025139e8, &helper_BirdDead_025139e8);
BOTW_EXPORT(0x02525798, &helper_BowEquiped_02525798);
BOTW_EXPORT(0x02525954, &helper_BowEquiped_02525954);
BOTW_EXPORT(0x02527878, &helper_BowShoot_02527878);
BOTW_EXPORT(0x0252b5d8, &helper_BowShoot_0252b5d8);
BOTW_EXPORT(0x0252b5ec, &helper_BowShoot_0252b5ec);
BOTW_EXPORT(0x0252b600, &helper_BowShoot_0252b600);
BOTW_EXPORT(0x0252b614, &helper_BowShoot_0252b614);
BOTW_EXPORT(0x0252bc28, &helper_BowShoot_0252bc28);
BOTW_EXPORT(0x02535d8c, &helper_CapturedActorRoot_02535d8c);
BOTW_EXPORT(0x02535da0, &helper_CapturedActorRoot_02535da0);
BOTW_EXPORT(0x02535db4, &helper_CapturedActorRoot_02535db4);
BOTW_EXPORT(0x0253d4f0, &helper_ChemicalGiantArmorRoot_0253d4f0);
BOTW_EXPORT(0x0253fd30, &helper_ChildDeviceReflectArrow_0253fd30);
BOTW_EXPORT(0x025498b4, &helper_CircleMovePos_025498b4);
BOTW_EXPORT(0x02549e88, &helper_CircleMovePos_02549e88);
BOTW_EXPORT(0x025518e0, &helper_CommonPickedItem_025518e0);
BOTW_EXPORT(0x025518f4, &helper_CommonPickedItem_025518f4);
BOTW_EXPORT(0x025554d0, &helper_CookPotRoot_025554d0);
BOTW_EXPORT(0x025570f4, &helper_CookPotRoot_025570f4);
BOTW_EXPORT(0x02557108, &helper_CookPotRoot_02557108);
BOTW_EXPORT(0x0255762c, &helper_CookPotRoot_0255762c);
BOTW_EXPORT(0x02567400, &helper_DogNormal_02567400);
BOTW_EXPORT(0x0256e300, &helper_DragonFireRoot_0256e300);
BOTW_EXPORT(0x0257e63c, &helper_DragonRoot_0257e63c);
BOTW_EXPORT(0x0257e7f8, &helper_DragonRoot_0257e7f8);
BOTW_EXPORT(0x02592d98, &helper_EnemyBaseArrowAttack_02592d98);
BOTW_EXPORT(0x02592fe4, &helper_EnemyBaseArrowAttack_02592fe4);
BOTW_EXPORT(0x025b6fdc, &helper_EnemyHideShootingBattle_025b6fdc);
BOTW_EXPORT(0x025c8110, &helper_EnemyNoiseTarget_025c8110);
BOTW_EXPORT(0x025dba48, &helper_EnemyRangeKeepMove_025dba48);
BOTW_EXPORT(0x025dbb90, &helper_EnemyRangeKeepMove_025dbb90);
BOTW_EXPORT(0x025fa944, &helper_EnemyTargetInSightSelect_025fa944);
BOTW_EXPORT(0x0260d370, &helper_FishRoot_0260d370);
BOTW_EXPORT(0x026129c4, &helper_FishRoot_026129c4);
BOTW_EXPORT(0x02612b80, &helper_FishRoot_02612b80);

} // namespace uking::ai
