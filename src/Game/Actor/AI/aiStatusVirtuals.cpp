// Dual-mode Wii U / native layout.
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool isFailed_AddSwarmMove(const ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(self, 0x40u) != 0)
        return true;
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isFinished_AmbushableWeaponShoot(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    return (fieldAt<u8>(self, 0xbu) & 0x1u) != 0;
}

bool isFailed_AmbushableWeaponShoot(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFailed(child))
        return true;
    return (fieldAt<u8>(self, 0xbu) & 0x2u) != 0;
}

bool isChangeable_AssassinBattleRange(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x100cd270u>("\xe6\x88\xa6\xe9\x97\x98\xe6\x94\xbb\xe6\x92\x83")))
        return false;
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x100cd280u>("\xe5\xa4\x89\xe3\x82\x8f\xe3\x82\x8a\xe8\xba\xab")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    return !(!aiIsChildChangeable(child));
}

bool isChangeable_AssassinBossFirstBattleMove(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildChangeable(child))
        return false;
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x100cdfd8u>(
                      "\xe7\x9b\xb4\xe9\x80\xb2\xe6\x8e\xa5\xe8\xbf\x91\xe4\xb8\x8d\xe8\x83\xbd")))
        return false;
    return !(botw::abi::call<bool>(0x024eee4cu, self));
}

bool isFailed_BackStepAndAttack(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isFinished_BeeSwarmFindPlayer(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    if (!aiIsCurrentChildRaw(self, rodataStr<0x100d39e0u>("\xe6\x88\xa6\xe9\x97\x98")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    return aiIsChildFailed(child);
}

bool isFinished_BokoblinHoldArrow(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    return aiIsCurrentChildRaw(self, rodataStr<0x100d57e0u>("\xe7\x99\xba\xe5\xb0\x84"));
}

bool isChangeable_BokoblinNoise(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildChangeable(child))
        return true;
    if (!aiIsCurrentChildRaw(
            self,
            rodataStr<0x100d5998u>("\xe5\x9b\x83\xe3\x81\x97\xe7\xab\x8b\xe3\x81\xa6\xe3\x82\x8b")))
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child_2))
        return true;
    return aiIsChildFailed(child_2);
}

bool isChangeable_BokoblinRestraint(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildChangeable(child))
        return true;
    auto* child_2 = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child_2))
        return true;
    return aiIsChildFailed(child_2);
}

bool isChangeable_BokoblinRoam(const ksys::act::ai::Ai* self) {
    if (botw::abi::call<bool>(0x037b7e30u, self))
        return true;
    if (aiIsCurrentChildRaw(self, rodataStr<0x100d5d40u>("\xe7\xb4\xa2\xe6\x95\xb5")))
        return true;
    return aiIsCurrentChildRaw(
        self, rodataStr<0x100d5d88u>("\xe6\x9a\x87\xe3\x81\xa4\xe3\x81\xb6\xe3\x81\x97"));
}

bool isFinished_CheckLineOfSightSelector(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    if (child == 0)
        return false;
    return aiIsChildFinished(child);
}

bool isFailed_CheckLineOfSightSelector(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    if (child == 0)
        return false;
    return aiIsChildFailed(child);
}

bool isFailed_ChildFavoriteSelector(const ksys::act::ai::Ai* self) {
    if (aiIsChildFinished(self))
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFailed(child))
        return true;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0)
        return false;
    return !(botw::abi::call<bool>(0x0378af4cu, rawPtr(fieldAt<gptr<void>>(self, 0x0u))));
}

bool isFinished_ChildHaveSelect(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return aiIsChildFinished(child_2);
}

bool isFailed_ChildHaveSelect(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return aiIsChildFailed(child_2);
}

bool isFailed_ChildSelector(const ksys::act::ai::Ai* self) {
    if (aiIsChildFinished(self))
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFailed(child))
        return true;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0)
        return false;
    return !(botw::abi::call<bool>(0x0378af4cu, rawPtr(fieldAt<gptr<void>>(self, 0x0u))));
}

bool isChangeable_CloseSmallAttack(const ksys::act::ai::Ai* self) {
    if (aiIsChildFinished(self))
        return true;
    return aiIsChildFailed(self);
}

bool isFinished_DeadOrOtherState(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(self, rodataStr<0x100df520u>("\xe6\xad\xbb\xe4\xba\xa1")))
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFinished(child);
}

bool isFailed_DeadOrOtherState(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(self, rodataStr<0x100df528u>("\xe6\xad\xbb\xe4\xba\xa1")))
        return ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0);
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isFailed_DrawnWeaponSelector(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isFinished_EnemyAttackAndAway(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child)) {
        if (!aiIsCurrentChildRaw(
                self, rodataStr<0x100e7978u>("\xe6\x88\xa6\xe9\x97\x98\xe6\x94\xbb\xe6\x92\x83")))
            return true;
        auto* child_2 = self->vcallGetCurrentChild();
        if (!aiIsChildFinished(child_2))
            return true;
        if (!botw::abi::call<bool>(0x0258f74cu, self))
            return true;
        return !(!botw::abi::call<bool>(0x0258f800u, self));
    }
    if (!aiIsChildFailed(child))
        return false;
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x100e7978u>("\xe6\x88\xa6\xe9\x97\x98\xe6\x94\xbb\xe6\x92\x83")))
        return true;
    auto* child_3 = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child_3))
        return true;
    if (!botw::abi::call<bool>(0x0258f74cu, self))
        return true;
    return !(!botw::abi::call<bool>(0x0258f800u, self));
}

bool isFinished_EnemyBaseArrowAttack(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    return aiIsCurrentChildRaw(self, rodataStr<0x100e7b10u>("\xe6\x94\xbb\xe6\x92\x83"));
}

bool isFinished_EnemyFeintBattle(const ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u) == 0)
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child)) {
        if (0x0u == 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
        return true;
    }
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x100ea75cu>("\xe6\x88\xa6\xe9\x97\x98\xe6\x94\xbb\xe6\x92\x83"))) {
        if (0x0u == 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
        return true;
    }
    if (0x1u == 0)
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    return true;
}

bool isFailed_EnemyFeintBattle(const ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u) == 0)
        return ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0);
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFailed(child)) {
        if (0x0u == 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0);
        return true;
    }
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x100ea76cu>("\xe6\x88\xa6\xe9\x97\x98\xe6\x94\xbb\xe6\x92\x83"))) {
        if (0x0u == 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0);
        return true;
    }
    if (0x1u == 0)
        return ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0);
    return true;
}

bool isFinished_EnemyWaitViewItem(const ksys::act::ai::Ai* self) {
    return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
}

bool isChangeable_EnemyFortressWait(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildChangeable(child))
        return true;
    return (fieldAt<u8>(self, 0x2b8u) & 0x1u) != 0;
}

bool isChangeable_EnemyFortressWatchKeepingWait(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildChangeable(child))
        return true;
    if ((fieldAt<u8>(self, 0x2ccu) & 0x1u) != 0)
        return true;
    return aiIsCurrentChildRaw(self,
                               rodataStr<0x100eb9a8u>("\xe3\x82\xb5\xe3\x83\x9c\xe3\x82\x8a"));
}

bool isFinished_EnemyMoveBattle(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    return aiIsCurrentChildRaw(
        self, rodataStr<0x100ecd50u>("\xe6\x88\xa6\xe9\x97\x98\xe6\x94\xbb\xe6\x92\x83"));
}

bool isChangeable_EnemyNoticeLimit(const ksys::act::ai::Ai* self) {
    if (botw::abi::call<bool>(0x037b7e30u, self))
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child);
}

bool isFinished_EnemySyncAttack(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    if (!aiIsCurrentChildRaw(self, rodataStr<0x100f2c48u>("\xe8\xa1\x8c\xe5\x8b\x95")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    return botw::abi::call<bool>(0x025f67ecu, self);
}

bool isFailed_EnemySyncAttack(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    if (!aiIsCurrentChildRaw(self, rodataStr<0x100f2c50u>("\xe8\xa1\x8c\xe5\x8b\x95")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFailed(child))
        return false;
    return botw::abi::call<bool>(0x025f67ecu, self);
}

bool isChangeable_EnemySyncAttack(const ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(self, 0x68u) != 0)
        return false;
    auto* child = self->vcallGetCurrentChild();
    return !(!aiIsChildChangeable(child));
}

bool isChangeable_FishSafeReturn(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(self, rodataStr<0x100f6d68u>("\xe7\xa7\xbb\xe5\x8b\x95")))
        return true;
    return aiIsCurrentChildRaw(self, rodataStr<0x100f6d70u>("\xe9\x80\x83\xe8\xb5\xb0"));
}

bool isChangeable_ForestGiantChanceWait(const ksys::act::ai::Ai* self) {
    if (botw::abi::call<bool>(0x037b7e30u, self))
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    return aiIsChildFailed(child);
}

bool isChangeable_BokoblinRoam_02624ca0(const ksys::act::ai::Ai* self) {
    if (botw::abi::call<bool>(0x037b7e30u, self))
        return true;
    if (aiIsCurrentChildRaw(self, rodataStr<0x100f9b40u>("\xe7\xb4\xa2\xe6\x95\xb5")))
        return true;
    return aiIsCurrentChildRaw(
        self, rodataStr<0x100f9bd8u>("\xe6\x9a\x87\xe3\x81\xa4\xe3\x81\xb6\xe3\x81\x97"));
}

bool isFinished_FreezeInWaterSelect(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x100fa938u>("\xe5\x87\x8d\xe7\xb5\x90\xe8\xa7\xa3\xe9\x99\xa4")))
        return false;
    return (fieldAt<u8>(self, 0xbu) & 0x1u) != 0;
}

bool isFinished_GanonBattleOnFloorRoot(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x100fbaf8u>("\xe8\xbf\x91\xe6\x8e\xa5\xe6\x94\xbb\xe6\x92\x83"))) {
        if (0x1u == 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
        return aiIsChildFinished(child);
    }
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x100fbae8u>(
                                "\xe9\x81\xa0\xe8\xb7\x9d\xe9\x9b\xa2\xe6\x94\xbb\xe6\x92\x83"))) {
        if (0x1u == 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
        return aiIsChildFinished(child);
    }
    if (0x0u == 0)
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    return aiIsChildFinished(child);
}

bool isFinished_GanonFarAttackRootOnWall(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    auto* child_2 = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child_2)) {
        if (aiIsCurrentChildRaw(self, rodataStr<0x100fd7f4u>("\xe8\x90\xbd\xe9\x9b\xb7"))) {
            if (0x1u != 0)
                return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
            return true;
        }
        if (aiIsCurrentChildRaw(
                self, rodataStr<0x100fd7fcu>(
                          "\xe8\x90\xbd\xe9\x9b\xb7\xe5\xbe\x8c\xe5\xbe\x85\xe6\xa9\x9f"))) {
            if (0x1u != 0)
                return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
            return true;
        }
        if (0x0u != 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
        return true;
    }
    if (!aiIsChildFailed(child_2))
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    if (aiIsCurrentChildRaw(self, rodataStr<0x100fd7f4u>("\xe8\x90\xbd\xe9\x9b\xb7"))) {
        if (0x1u != 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
        return true;
    }
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x100fd7fcu>(
                                "\xe8\x90\xbd\xe9\x9b\xb7\xe5\xbe\x8c\xe5\xbe\x85\xe6\xa9\x9f"))) {
        if (0x1u != 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
        return true;
    }
    if (0x0u != 0)
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    return true;
}

bool isFinished_GanonNearAttackOnFloorRoot(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    return !(!aiIsChildFinished(child));
}

bool isFailed_GanonNearAttackOnFloorRoot(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    return !(!aiIsChildFailed(child));
}

bool isFinished_GanonWeaponAttackOnFloor(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(self, rodataStr<0x100ff704u>("\xe6\x94\xbb\xe6\x92\x83")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    return !(!aiIsChildFailed(child));
}

bool isFinished_GiantRoamSelect(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return aiIsChildFinished(child_2);
}

bool isFailed_GiantRoamSelect(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return aiIsChildFailed(child_2);
}

bool isChangeable_SleepNormal(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(self,
                             rodataStr<0x10101598u>(
                                 "\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8b"))) {
        if (aiIsCurrentChildRaw(self, rodataStr<0x101014c8u>("\xe5\xbe\x85\xe6\xa9\x9f"))) {
            auto* child = self->vcallGetCurrentChild();
            return aiIsChildChangeable(child);
        }
        if (!aiIsCurrentChildRaw(
                self, rodataStr<0x101015a8u>("\xe6\xa8\xaa\xe3\x81\xab\xe3\x81\xaa\xe3\x82\x8b")))
            return false;
        auto* child_2 = self->vcallGetCurrentChild();
        return aiIsChildChangeable(child_2);
    }
    auto* child_3 = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child_3))
        return true;
    if (aiIsChildFailed(child_3))
        return true;
    if (aiIsCurrentChildRaw(self, rodataStr<0x101014c8u>("\xe5\xbe\x85\xe6\xa9\x9f"))) {
        auto* child_4 = self->vcallGetCurrentChild();
        return aiIsChildChangeable(child_4);
    }
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x101015a8u>("\xe6\xa8\xaa\xe3\x81\xab\xe3\x81\xaa\xe3\x82\x8b")))
        return false;
    auto* child_5 = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child_5);
}

bool isChangeable_GolemSleepNormal(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(self,
                             rodataStr<0x10103cf4u>(
                                 "\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8b"))) {
        if (aiIsCurrentChildRaw(self, rodataStr<0x10103bdcu>("\xe5\xbe\x85\xe6\xa9\x9f"))) {
            auto* child = self->vcallGetCurrentChild();
            return aiIsChildChangeable(child);
        }
        if (!aiIsCurrentChildRaw(
                self, rodataStr<0x10103d04u>("\xe6\xa8\xaa\xe3\x81\xab\xe3\x81\xaa\xe3\x82\x8b")))
            return false;
        auto* child_2 = self->vcallGetCurrentChild();
        return aiIsChildChangeable(child_2);
    }
    auto* child_3 = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child_3))
        return true;
    if (aiIsChildFailed(child_3))
        return true;
    if (aiIsCurrentChildRaw(self, rodataStr<0x10103bdcu>("\xe5\xbe\x85\xe6\xa9\x9f"))) {
        auto* child_4 = self->vcallGetCurrentChild();
        return aiIsChildChangeable(child_4);
    }
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x10103d04u>("\xe6\xa8\xaa\xe3\x81\xab\xe3\x81\xaa\xe3\x82\x8b")))
        return false;
    auto* child_5 = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child_5);
}

bool isFinished_GuardAndRevenge(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    if (aiIsCurrentChildRaw(self, rodataStr<0x10105a88u>("\xe3\x82\xac\xe3\x83\xbc\xe3\x83\x89")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFinished(child);
}

bool isChangeable_GuardianMiniBattle(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x10107d28u>("\xe6\x88\xa6\xe9\x97\x98\xe6\xba\x96\xe5\x82\x99")))
        return true;
    return aiIsCurrentChildRaw(
        self, rodataStr<0x10107d38u>("\xe6\x97\x8b\xe5\x9b\x9e\xe7\xa7\xbb\xe5\x8b\x95"));
}

bool isChangeable_GuardianMiniBattle_026821fc(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x101082e8u>("\xe6\x88\xa6\xe9\x97\x98\xe6\xba\x96\xe5\x82\x99")))
        return true;
    return aiIsCurrentChildRaw(
        self, rodataStr<0x101082f8u>("\xe6\x97\x8b\xe5\x9b\x9e\xe7\xa7\xbb\xe5\x8b\x95"));
}

bool isChangeable_GuardianMiniBeamAttack(const ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x188u)), 0x0u) != 0))
        return false;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child);
}

bool isChangeable_HiddenOctarockFindPlayer(const ksys::act::ai::Ai* self) {
    if (!botw::abi::call<bool>(0x037b7e30u, self))
        return false;
    return !(
        aiIsCurrentChildRaw(self, rodataStr<0x1010e5b8u>("\xe8\xbf\x91\xe3\x81\xa5\xe3\x81\x8d")));
}

bool isChangeable_HiddenOctarockNormal(const ksys::act::ai::Ai* self) {
    if (!botw::abi::call<bool>(0x037b7e30u, self))
        return false;
    return !(aiIsCurrentChildRaw(
        self, rodataStr<0x1010e770u>("\xe6\x94\xbb\xe6\x92\x83\xe5\x8f\x8d\xe5\xbf\x9c")));
}

bool isFinished_HorseCheckLineOfSightSelector(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    if (child == 0)
        return false;
    return aiIsChildFinished(child);
}

bool isFailed_HorseCheckLineOfSightSelector(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    if (child == 0)
        return false;
    return aiIsChildFailed(child);
}

bool isFinished_HorseDamageTypeSelect(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    if (child == 0)
        return false;
    return aiIsChildFinished(child);
}

bool isFailed_HorseDamageTypeSelect(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    if (child == 0)
        return false;
    return aiIsChildFailed(child);
}

bool isChangeable_InvincibleNearTargetBase(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildChangeable(child))
        return false;
    return !(!aiIsCurrentChildRaw(self, rodataStr<0x101146f8u>("\xe9\x80\x9a\xe5\xb8\xb8")));
}

bool isFinished_InWaterSelect(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFinished(child);
}

bool isChangeable_LastBossBeamAttackRoot(const ksys::act::ai::Ai* self) {
    return (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u) != 0);
}

bool isChangeable_LastBossShieldBash(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    return aiIsChildChangeable(child);
}

bool isFinished_LastBossShootNormalArrowRoot(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(self, rodataStr<0x1011dd9cu>("\xe7\xb5\x82\xe4\xba\x86")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    return aiIsChildFailed(child);
}

bool isFinished_LynelArrowBattle(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    if ((static_cast<s32>(static_cast<u32>(
             fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u))) <= 0))
        return false;
    return (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x60u))) <= 0);
}

bool isFailed_LynelAttackThroughMove(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isFinished_LynelCloseBattle(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x10121c10u>("\xe6\x88\xa6\xe9\x97\x98\xe6\x94\xbb\xe6\x92\x83")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    if ((static_cast<s32>(static_cast<u32>(
             fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u))) != 1))
        return true;
    return !botw::abi::call<bool>(0x027404dcu, self);
}

bool isFailed_LynelLineMoveAttack(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isFailed_LynelTackleMove(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isFinished_LynelWarp(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(self, rodataStr<0x1012497cu>("\xe5\x87\xba\xe7\x8f\xbe")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    return !(!aiIsChildFailed(child));
}

bool isChangeable_MiniGolemSleep(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(self,
                             rodataStr<0x10128cd4u>(
                                 "\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8b"))) {
        if (aiIsCurrentChildRaw(self, rodataStr<0x10128c1cu>("\xe5\xbe\x85\xe6\xa9\x9f"))) {
            auto* child = self->vcallGetCurrentChild();
            return aiIsChildChangeable(child);
        }
        if (!aiIsCurrentChildRaw(
                self, rodataStr<0x10128cf4u>("\xe6\xa8\xaa\xe3\x81\xab\xe3\x81\xaa\xe3\x82\x8b")))
            return false;
        auto* child_2 = self->vcallGetCurrentChild();
        return aiIsChildChangeable(child_2);
    }
    auto* child_3 = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child_3))
        return true;
    if (aiIsChildFailed(child_3))
        return true;
    if (aiIsCurrentChildRaw(self, rodataStr<0x10128c1cu>("\xe5\xbe\x85\xe6\xa9\x9f"))) {
        auto* child_4 = self->vcallGetCurrentChild();
        return aiIsChildChangeable(child_4);
    }
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x10128cf4u>("\xe6\xa8\xaa\xe3\x81\xab\xe3\x81\xaa\xe3\x82\x8b")))
        return false;
    auto* child_5 = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child_5);
}

bool isFinished_MoriblinSpearNearBattle(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    if (!aiIsCurrentChildRaw(self, rodataStr<0x10129560u>("\xe5\xbe\x8c\xe9\x80\x80"))) {
        if (aiIsCurrentChildRaw(
                self, rodataStr<0x10129568u>("\xe3\x83\x90\xe3\x83\x83\xe3\x82\xaf\xe3\x82\xb9\xe3"
                                             "\x83\x86\xe3\x83\x83\xe3\x83\x97"))) {
            if (botw::abi::call<bool>(0x0276c790u, self))
                return false;
            auto* child = self->vcallGetCurrentChild();
            return aiIsChildFinished(child);
        }
        if (!aiIsCurrentChildRaw(self,
                                 rodataStr<0x10129580u>("\xe5\xa4\xa7\xe6\x94\xbb\xe6\x92\x83")))
            return false;
        if (botw::abi::call<bool>(0x0276c790u, self))
            return false;
        auto* child_2 = self->vcallGetCurrentChild();
        return aiIsChildFinished(child_2);
    }
    auto* child_3 = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child_3))
        return true;
    if (aiIsChildFailed(child_3))
        return true;
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x10129568u>("\xe3\x83\x90\xe3\x83\x83\xe3\x82\xaf\xe3\x82"
                                                   "\xb9\xe3\x83\x86\xe3\x83\x83\xe3\x83\x97"))) {
        if (botw::abi::call<bool>(0x0276c790u, self))
            return false;
        auto* child_4 = self->vcallGetCurrentChild();
        return aiIsChildFinished(child_4);
    }
    if (!aiIsCurrentChildRaw(self, rodataStr<0x10129580u>("\xe5\xa4\xa7\xe6\x94\xbb\xe6\x92\x83")))
        return false;
    if (botw::abi::call<bool>(0x0276c790u, self))
        return false;
    auto* child_5 = self->vcallGetCurrentChild();
    return aiIsChildFinished(child_5);
}

bool isFinished_NearCreateAppearTypeSelect(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFinished(child);
}

bool isFailed_NearCreateAppearTypeSelect(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isChangeable_NPCAvoid(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x1012d794u>("\xe3\x82\xa2\xe3\x83\xa9\xe3\x83\xbc\xe3\x83\x88")))
        return true;
    return aiIsCurrentChildRaw(
        self, rodataStr<0x1012d7a4u>("\xe8\x84\x85\xe5\xa8\x81\xe8\xa7\xa3\xe9\x99\xa4"));
}

bool isFinished_TargetActorPos(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFinished(child);
}

bool isFailed_OnNavFaceSelect(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isChangeable_PreyDead(const ksys::act::ai::Ai* self) {
    return aiIsCurrentChildRaw(self, rodataStr<0x1013832cu>("\xe5\x81\x9c\xe6\xad\xa2"));
}

bool isChangeable_PriestBossEyeBeam(const ksys::act::ai::Ai* self) {
    return (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u) != 0);
}

bool isFinished_RegistedActorNumTwoSelect(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    return (fieldAt<u8>(self, 0xbu) & 0x1u) != 0;
}

bool isFailed_RegistedActorNumTwoSelect(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFailed(child))
        return true;
    return (fieldAt<u8>(self, 0xbu) & 0x2u) != 0;
}

bool isFinished_ReturnFromReactionSelect(const ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
        auto* child = self->vcallGetCurrentChild();
        return aiIsChildFinished(child);
    }
    if (!aiIsCurrentChildRaw(self, rodataStr<0x1014b014u>("\xe9\x80\x9a\xe5\xb8\xb8")))
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return !(!aiIsChildFinished(child_2));
}

bool isFinished_SeqAnimalAttack(const ksys::act::ai::Ai* self) {
    if (!((fieldAt<u8>(self, 0xbu) & 0x1u) == 0))
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0)
        return aiIsCurrentChildRaw(self, rodataStr<0x1014eefcu>("\xe6\x94\xbb\xe6\x92\x83"));
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x1014ef04u>(
                      "\xe6\x94\xbb\xe6\x92\x83\xe3\x83\x92\xe3\x83\x83\xe3\x83\x88\xe5\xbe\x8c")))
        return true;
    return aiIsCurrentChildRaw(
        self, rodataStr<0x1014ef18u>(
                  "\xe6\x94\xbb\xe6\x92\x83\xe3\x83\x8f\xe3\x82\xba\xe3\x83\xac\xe5\xbe\x8c"));
}

bool isFailed_SeqAnimalAttack(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isFinished_SeqGroundHit(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    if (aiIsCurrentChildRaw(self, rodataStr<0x1014f710u>("\xe5\x9c\xb0\xe4\xb8\x8a")))
        return true;
    return fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) != 0;
}

bool isFailed_SeqGroundHit(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFailed(child))
        return false;
    if (aiIsCurrentChildRaw(self, rodataStr<0x1014f718u>("\xe5\x9c\xb0\xe4\xb8\x8a")))
        return true;
    return fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) != 0;
}

bool isFinished_SeqGroundHitAssassinBoss(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    if (aiIsCurrentChildRaw(self, rodataStr<0x1014f8acu>("\xe5\x9c\xb0\xe4\xb8\x8a")))
        return true;
    return fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) != 0;
}

bool isFailed_SeqGroundHitAssassinBoss(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFailed(child))
        return false;
    if (aiIsCurrentChildRaw(self, rodataStr<0x1014f8b4u>("\xe5\x9c\xb0\xe4\xb8\x8a")))
        return true;
    return fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) != 0;
}

bool isFailed_SeqIfFailAction(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(
            self,
            rodataStr<0x1014fddcu>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95\xe5\xa4\xb1\xe6\x95\x97")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isChangeable_SeqIfFailAction(const ksys::act::ai::Ai* self) {
    if (botw::abi::call<bool>(0x037b7e30u, self))
        return true;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0)
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    return aiIsChildFailed(child);
}

bool isFailed_SeqTwoAction(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) != 0) {
        auto* child = self->vcallGetCurrentChild();
        return aiIsChildFailed(child);
    }
    if (!aiIsCurrentChildRaw(self, rodataStr<0x10151530u>("\xe5\xbe\x8c\xe8\xa1\x8c\xe5\x8b\x95")))
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return aiIsChildFailed(child_2);
}

bool isChangeable_SiteBossLswordAttackRoot(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(self, rodataStr<0x101560e0u>("\xe5\xbe\x85\xe6\xa9\x9f"))) {
        if (0x1u != 0)
            return true;
        return botw::abi::call<bool>(0x037b7e30u, self);
    }
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x101560e8u>(
                                "\xe6\x94\xbb\xe6\x92\x83\xe5\x89\x8d\xe5\xbe\x85\xe6\xa9\x9f"))) {
        if (0x1u != 0)
            return true;
        return botw::abi::call<bool>(0x037b7e30u, self);
    }
    if (0x0u != 0)
        return true;
    return botw::abi::call<bool>(0x037b7e30u, self);
}

bool isFinished_SiteBossSmallDamageRoot(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    auto* child_2 = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child_2))
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    return true;
}

bool isFinished_SiteBossSpearLifeSelector(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return !(!aiIsChildFinished(child_2));
}

bool isFailed_SiteBossSpearLifeSelector(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return !(!aiIsChildFailed(child_2));
}

bool isFinished_SiteBossSpearThrow(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return !(!aiIsChildFinished(child_2));
}

bool isFailed_SiteBossSpearThrow(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return !(!aiIsChildFailed(child_2));
}

bool isChangeable_SiteBossSwordAttackRoot(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(self, rodataStr<0x1015a660u>("\xe5\xbe\x85\xe6\xa9\x9f")))
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildChangeable(child))
        return botw::abi::call<bool>(0x037b7e30u, self);
    return true;
}

bool isFinished_StalEnemyChasePart(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x1015cc60u>("\xe6\x8c\x81\xe3\x81\x9f\xe3\x82\x8c\xe3\x83\x91\xe3\x83"
                                         "\xbc\xe3\x83\x84\xe8\xbf\xbd\xe8\xb7\xa1"))) {
        if (0x1u != 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
        if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
            return true;
        auto* child = self->vcallGetCurrentChild();
        return aiIsChildFinished(child);
    }
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x1015cc48u>("\xe9\x80\x9a\xe5\xb8\xb8\xe3\x83\x91\xe3\x83"
                                                   "\xbc\xe3\x83\x84\xe8\xbf\xbd\xe8\xb7\xa1"))) {
        if (0x1u != 0)
            return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
        if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
            return true;
        auto* child_2 = self->vcallGetCurrentChild();
        return aiIsChildFinished(child_2);
    }
    if (0x0u != 0)
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    auto* child_3 = self->vcallGetCurrentChild();
    return aiIsChildFinished(child_3);
}

bool isChangeable_StalEnemyChasePart(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x1015cc7cu>("\xe9\x80\x9a\xe5\xb8\xb8\xe3\x83\x91\xe3\x83"
                                                   "\xbc\xe3\x83\x84\xe5\xbe\x85\xe6\xa9\x9f")))
        return true;
    return botw::abi::call<bool>(0x037b7e30u, self);
}

bool isChangeable_SleepNormal_028f6710(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(self,
                             rodataStr<0x1015dc04u>(
                                 "\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8b"))) {
        if (aiIsCurrentChildRaw(self, rodataStr<0x1015dbbcu>("\xe5\xbe\x85\xe6\xa9\x9f"))) {
            auto* child = self->vcallGetCurrentChild();
            return aiIsChildChangeable(child);
        }
        if (!aiIsCurrentChildRaw(
                self, rodataStr<0x1015dc24u>("\xe6\xa8\xaa\xe3\x81\xab\xe3\x81\xaa\xe3\x82\x8b")))
            return false;
        auto* child_2 = self->vcallGetCurrentChild();
        return aiIsChildChangeable(child_2);
    }
    auto* child_3 = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child_3))
        return true;
    if (aiIsChildFailed(child_3))
        return true;
    if (aiIsCurrentChildRaw(self, rodataStr<0x1015dbbcu>("\xe5\xbe\x85\xe6\xa9\x9f"))) {
        auto* child_4 = self->vcallGetCurrentChild();
        return aiIsChildChangeable(child_4);
    }
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x1015dc24u>("\xe6\xa8\xaa\xe3\x81\xab\xe3\x81\xaa\xe3\x82\x8b")))
        return false;
    auto* child_5 = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child_5);
}

bool isChangeable_StalGiantSleepNormal(const ksys::act::ai::Ai* self) {
    return aiIsCurrentChildRaw(self, rodataStr<0x1015e394u>("\xe5\xbe\x85\xe6\xa9\x9f"));
}

bool isChangeable_StoneOctarockWait(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildChangeable(child))
        return false;
    return !(!aiIsCurrentChildRaw(self, rodataStr<0x1015fb38u>("\xe9\x80\x9a\xe5\xb8\xb8")));
}

bool isChangeable_SunazarashiTowing(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x10161464u>("\xe7\x89\xbd\xe5\xbc\x95\xe9\x96\x8b\xe5\xa7\x8b"))) {
        if (0x1u != 0)
            return false;
        auto* child = self->vcallGetCurrentChild();
        if (!aiIsCurrentChildRaw(
                self, rodataStr<0x10161490u>("\xe7\x89\xbd\xe5\xbc\x95\xe7\xb5\x82\xe4\xba\x86")))
            return botw::abi::call<bool>(0x037b7e30u, self);
        return !(!aiIsChildFinished(child));
    }
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x10161474u>("\xe3\x83\x97\xe3\x83\xac\xe3\x82\xa4\xe3\x83\xa4\xe3\x83"
                                         "\xbc\xe3\x82\x92\xe7\x89\xbd\xe5\xbc\x95"))) {
        if (0x1u != 0)
            return false;
        auto* child_2 = self->vcallGetCurrentChild();
        if (!aiIsCurrentChildRaw(
                self, rodataStr<0x10161490u>("\xe7\x89\xbd\xe5\xbc\x95\xe7\xb5\x82\xe4\xba\x86")))
            return botw::abi::call<bool>(0x037b7e30u, self);
        return !(!aiIsChildFinished(child_2));
    }
    if (0x0u != 0)
        return false;
    auto* child_3 = self->vcallGetCurrentChild();
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x10161490u>("\xe7\x89\xbd\xe5\xbc\x95\xe7\xb5\x82\xe4\xba\x86")))
        return botw::abi::call<bool>(0x037b7e30u, self);
    return !(!aiIsChildFinished(child_3));
}

bool isFinished_SwarmRangeKeepCircleMove(const ksys::act::ai::Ai* self) {
    return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
}

bool isFailed_SwarmRangeKeepCircleMove(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    if (!aiIsChildChangeable(self))
        return false;
    return botw::abi::call<bool>(0x0290d098u, self);
}

bool isFinished_TargetAngerSelect(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x10164b68u>("\xe6\x80\x92\xe3\x82\x8a\xe7\xa7\xbb\xe8\xa1\x8c")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    return !(!aiIsChildFinished(child));
}

bool isFailed_TargetAngerSelect(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x10164b78u>("\xe6\x80\x92\xe3\x82\x8a\xe7\xa7\xbb\xe8\xa1\x8c")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    return !(!aiIsChildFailed(child));
}

bool isChangeable_TargetBeatGetDrop(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(
            self,
            rodataStr<0x101653f8u>(
                "\xe3\x83\x89\xe3\x83\xad\xe3\x83\x83\xe3\x83\x97\xe5\x8f\x96\xe5\xbe\x97"))) {
        return !(!botw::abi::call<bool>(0x037b7e30u, self));
    }
    if (fieldAt<u8>(self, 0x48u) == 0)
        return false;
    return !(!botw::abi::call<bool>(0x037b7e30u, self));
}

bool isChangeable_TargetInFanAreaSelect(const ksys::act::ai::Ai* self) {
    if (botw::abi::call<bool>(0x037b7e30u, self))
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child);
}

bool isChangeable_TargetPickedItem(const ksys::act::ai::Ai* self) {
    if (!botw::abi::call<bool>(0x037b7e30u, self))
        return false;
    return !(fieldAt<u8>(self, 0x64u) != 0);
}

bool isFailed_TargetPosDirLRSelect(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isFailed_TargetRepeat(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildFailed(child);
}

bool isChangeable_TargetStateSelect(const ksys::act::ai::Ai* self) {
    if (botw::abi::call<bool>(0x037b7e30u, self))
        return true;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child);
}

bool isChangeable_TargetTypeSelector(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return true;
    auto* child_2 = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child_2);
}

bool isFinished_TargetTypeSelector(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return true;
    auto* child_2 = self->vcallGetCurrentChild();
    return aiIsChildFinished(child_2);
}

bool isFailed_TargetTypeSelector(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (child == 0)
        return true;
    auto* child_2 = self->vcallGetCurrentChild();
    return aiIsChildFailed(child_2);
}

bool isFinished_WeatherReactionCheck(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0)
        return true;
    return !(!aiIsCurrentChildRaw(self, rodataStr<0x10171ed8u>("\xe9\x80\x9a\xe5\xb8\xb8")));
}

bool isFailed_WeatherReactionCheck(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFailed(child))
        return false;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0)
        return true;
    return !(!aiIsCurrentChildRaw(self, rodataStr<0x10171ee0u>("\xe9\x80\x9a\xe5\xb8\xb8")));
}

bool isChangeable_WeatherReactionCheck(const ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u) != 0)
        return true;
    return botw::abi::call<bool>(0x037b7e30u, self);
}

bool isFinished_WizzrobeBlownOff(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x101738c8u>(
                                "\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a"))) {
        if (0x1u == 0)
            return false;
        auto* child = self->vcallGetCurrentChild();
        return !(!aiIsChildFinished(child));
    }
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x101738d8u>("\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xb3\xe3\x82"
                                                   "\xb9\xe3\x82\xbf\xe3\x82\xa4\xe3\x83\xa0"))) {
        if (0x1u == 0)
            return false;
        auto* child_2 = self->vcallGetCurrentChild();
        return !(!aiIsChildFinished(child_2));
    }
    if (0x0u == 0)
        return false;
    auto* child_3 = self->vcallGetCurrentChild();
    return !(!aiIsChildFinished(child_3));
}

bool isFailed_WizzrobeBlownOff(const ksys::act::ai::Ai* self) {
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x101738f0u>(
                                "\xe8\xb5\xb7\xe3\x81\x8d\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a"))) {
        if (0x1u == 0)
            return false;
        auto* child = self->vcallGetCurrentChild();
        return !(!aiIsChildFailed(child));
    }
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x10173900u>("\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xb3\xe3\x82"
                                                   "\xb9\xe3\x82\xbf\xe3\x82\xa4\xe3\x83\xa0"))) {
        if (0x1u == 0)
            return false;
        auto* child_2 = self->vcallGetCurrentChild();
        return !(!aiIsChildFailed(child_2));
    }
    if (0x0u == 0)
        return false;
    auto* child_3 = self->vcallGetCurrentChild();
    return !(!aiIsChildFailed(child_3));
}

bool isChangeable_WizzrobeCombat(const ksys::act::ai::Ai* self) {
    if (botw::abi::call<bool>(0x037b7e30u, self))
        return true;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    return aiIsChildFailed(child);
}

bool isFinished_WizzrobeCombatMove(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(self, rodataStr<0x101741ccu>("\xe7\x8f\xbe\xe3\x82\x8c\xe3\x82\x8b")))
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0);
    return true;
}

bool isChangeable_PlayerAttack(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(self,
                             rodataStr<0x101de268u>(
                                 "\xe3\x82\xac\xe3\x83\xbc\xe3\x83\x89\xe6\x94\xbb\xe6\x92\x83"))) {
        auto* child = self->vcallGetCurrentChild();
        return !(!aiIsChildChangeable(child));
    }
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x83cu)) &
         0x200u) != 0)
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return !(!aiIsChildChangeable(child_2));
}

bool isFinished_PlayerClimb(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFinished(child))
        return false;
    return !(
        !aiIsCurrentChildRaw(self, rodataStr<0x101deb38u>("\xe5\xa3\x81\xe7\x99\xbb\xe3\x82\x8a")));
}

bool isFailed_PlayerClimb(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildFailed(child))
        return false;
    return !(
        !aiIsCurrentChildRaw(self, rodataStr<0x101deb44u>("\xe5\xa3\x81\xe7\x99\xbb\xe3\x82\x8a")));
}

bool isFinished_PlayerDead(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x101df0a4u>(
                      "\xe6\xad\xbb\xe4\xba\xa1\xe3\x83\x87\xe3\x83\xa2\xe9\x96\x8b\xe5\xa7\x8b")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child))
        return true;
    return !(!aiIsChildFailed(child));
}

bool isChangeable_PlayerDead(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x101df0b8u>(
                      "\xe6\xad\xbb\xe4\xba\xa1\xe3\x83\x87\xe3\x83\xa2\xe9\x96\x8b\xe5\xa7\x8b")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    return !(!aiIsChildChangeable(child));
}

bool isChangeable_PlayerGrab(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildChangeable(child))
        return false;
    if (aiIsCurrentChildRaw(self, rodataStr<0x101df4bcu>("\xe6\x8a\x95\xe3\x81\x92"))) {
        return !(0x1u == 0);
    }
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x101df4c4u>(
                                "\xe7\xab\x8b\xe3\x81\xa1\xe4\xb8\x8a\xe3\x81\x8c\xe3\x82\x8a"))) {
        return !(0x1u == 0);
    }
    return !(0x0u == 0);
}

bool isFinished_PlayerLadder(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child)) {
        if (aiIsCurrentChildRaw(
                self, rodataStr<0x101df850u>(
                          "\xe7\x99\xbb\xe3\x82\x8a\xe7\xb5\x82\xe3\x82\x8f\xe3\x82\x8a"))) {
            return !(0x1u == 0);
        }
        if (aiIsCurrentChildRaw(
                self, rodataStr<0x101df860u>(
                          "\xe4\xb8\x8b\xe3\x82\x8a\xe7\xb5\x82\xe3\x82\x8f\xe3\x82\x8a"))) {
            return !(0x1u == 0);
        }
        return !(0x0u == 0);
    }
    if (!aiIsChildFailed(child))
        return false;
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x101df850u>(
                                "\xe7\x99\xbb\xe3\x82\x8a\xe7\xb5\x82\xe3\x82\x8f\xe3\x82\x8a"))) {
        return !(0x1u == 0);
    }
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x101df860u>(
                                "\xe4\xb8\x8b\xe3\x82\x8a\xe7\xb5\x82\xe3\x82\x8f\xe3\x82\x8a"))) {
        return !(0x1u == 0);
    }
    return !(0x0u == 0);
}

bool isChangeable_PlayerLadder(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(
            self,
            rodataStr<0x101df870u>("\xe7\x99\xbb\xe3\x82\x8a\xe7\xb5\x82\xe3\x82\x8f\xe3\x82\x8a")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child);
}

bool isChangeable_PlayerNormal(const ksys::act::ai::Ai* self) { return true; }

bool isFinished_PlayerSit(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFinished(child)) {
        return !(!aiIsCurrentChildRaw(self, rodataStr<0x101e1cb4u>("\xe7\xb5\x82\xe4\xba\x86")));
    }
    if (!aiIsChildFailed(child))
        return false;
    return !(!aiIsCurrentChildRaw(self, rodataStr<0x101e1cb4u>("\xe7\xb5\x82\xe4\xba\x86")));
}

bool isChangeable_PlayerSwim(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (!aiIsChildChangeable(child))
        return false;
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x101e2068u>("\xe6\xb3\xb3\xe3\x81\x8e\xe5\xbe\x85\xe6\xa9\x9f"))) {
        return !(0x1u == 0);
    }
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x101e2078u>("\xe6\xb3\xb3\xe3\x81\x8e\xe7\xa7\xbb\xe5\x8b\x95"))) {
        return !(0x1u == 0);
    }
    if (aiIsCurrentChildRaw(
            self,
            rodataStr<0x101e2088u>(
                "\xe6\xb3\xb3\xe3\x81\x8e\xe3\x83\x80\xe3\x83\x83\xe3\x82\xb7\xe3\x83\xa5"))) {
        return !(0x1u == 0);
    }
    if (aiIsCurrentChildRaw(self,
                            rodataStr<0x101e2050u>("\xe3\x82\xb9\xe3\x83\x94\xe3\x83\xb3\xe3\x82"
                                                   "\xa2\xe3\x82\xbf\xe3\x83\x83\xe3\x82\xaf"))) {
        return !(0x1u == 0);
    }
    return !(0x0u == 0);
}

bool isFinished_PlayerWaterFall(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x101e2458u>("\xe3\x82\xb8\xe3\x83\xa3\xe3\x83\xb3\xe3\x83\x97")))
        return false;
    auto* child = self->vcallGetCurrentChild();
    return !(!aiIsChildFinished(child));
}

bool isFailed_PlayerWaterFall(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if (aiIsChildFailed(child))
        return true;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1aa7u) != 0)
        return false;
    if (aiIsCurrentChildRaw(
            self, rodataStr<0x101e2470u>("\xe6\xbd\x9c\xe6\xb0\xb4\xe7\xa7\xbb\xe5\x8b\x95"))) {
        return !(0x1u == 0);
    }
    if (aiIsCurrentChildRaw(self, rodataStr<0x101e2468u>("\xe7\x99\xbb\xe3\x82\x8a"))) {
        return !(0x1u == 0);
    }
    return !(0x0u == 0);
}

bool isChangeable_DefWanderAI(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    return aiIsChildChangeable(child);
}

bool isFinished_HorseNatureSelectAI(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if ((fieldAt<u8>(self, 0xbu) & 0x1u) != 0)
        return true;
    if (child == 0)
        return false;
    return aiIsChildFinished(child);
}

bool isFailed_HorseNatureSelectAI(const ksys::act::ai::Ai* self) {
    auto* child = self->vcallGetCurrentChild();
    if ((fieldAt<u8>(self, 0xbu) & 0x2u) != 0)
        return true;
    if (child == 0)
        return false;
    return aiIsChildFailed(child);
}

bool isChangeable_NPCTerrorAI(const ksys::act::ai::Ai* self) {
    if (aiIsCurrentChildRaw(self, rodataStr<0x102b14b4u>("\xe9\x80\x83\xe8\xb5\xb0"))) {
        auto* child = self->vcallGetCurrentChild();
        return !(!aiIsChildChangeable(child));
    }
    if (!aiIsCurrentChildRaw(
            self, rodataStr<0x102b14ecu>("\xe5\x85\xa8\xe5\x8a\x9b\xe9\x80\x83\xe8\xb5\xb0")))
        return false;
    auto* child_2 = self->vcallGetCurrentChild();
    return !(!aiIsChildChangeable(child_2));
}

BOTW_EXPORT(0x024c2ce0, &isFailed_AddSwarmMove);
BOTW_EXPORT(0x024cbe84, &isFinished_AmbushableWeaponShoot);
BOTW_EXPORT(0x024cbef4, &isFailed_AmbushableWeaponShoot);
BOTW_EXPORT(0x024ea23c, &isChangeable_AssassinBattleRange);
BOTW_EXPORT(0x024f0138, &isChangeable_AssassinBossFirstBattleMove);
BOTW_EXPORT(0x0250a50c, &isFailed_BackStepAndAttack);
BOTW_EXPORT(0x0250e174, &isFinished_BeeSwarmFindPlayer);
BOTW_EXPORT(0x0251aa34, &isFinished_BokoblinHoldArrow);
BOTW_EXPORT(0x0251c5d4, &isChangeable_BokoblinNoise);
BOTW_EXPORT(0x0251c7e8, &isChangeable_BokoblinRestraint);
BOTW_EXPORT(0x02520714, &isChangeable_BokoblinRoam);
BOTW_EXPORT(0x0253b954, &isFinished_CheckLineOfSightSelector);
BOTW_EXPORT(0x0253b9c4, &isFailed_CheckLineOfSightSelector);
BOTW_EXPORT(0x02540708, &isFailed_ChildFavoriteSelector);
BOTW_EXPORT(0x02540cec, &isFinished_ChildHaveSelect);
BOTW_EXPORT(0x02540d7c, &isFailed_ChildHaveSelect);
BOTW_EXPORT(0x02541350, &isFailed_ChildSelector);
BOTW_EXPORT(0x0254eb28, &isChangeable_CloseSmallAttack);
BOTW_EXPORT(0x0255eaf0, &isFinished_DeadOrOtherState);
BOTW_EXPORT(0x0255eba8, &isFailed_DeadOrOtherState);
BOTW_EXPORT(0x02581f90, &isFailed_DrawnWeaponSelector);
BOTW_EXPORT(0x0258ff3c, &isFinished_EnemyAttackAndAway);
BOTW_EXPORT(0x02590798, &isFinished_EnemyBaseArrowAttack);
BOTW_EXPORT(0x025a8be4, &isFinished_EnemyFeintBattle);
BOTW_EXPORT(0x025a8cb8, &isFailed_EnemyFeintBattle);
BOTW_EXPORT(0x025aeec0, &isFinished_EnemyWaitViewItem);
BOTW_EXPORT(0x025af02c, &isChangeable_EnemyFortressWait);
BOTW_EXPORT(0x025b37b4, &isChangeable_EnemyFortressWatchKeepingWait);
BOTW_EXPORT(0x025bc398, &isFinished_EnemyMoveBattle);
BOTW_EXPORT(0x025cf088, &isChangeable_EnemyNoticeLimit);
BOTW_EXPORT(0x025f6848, &isFinished_EnemySyncAttack);
BOTW_EXPORT(0x025f6900, &isFailed_EnemySyncAttack);
BOTW_EXPORT(0x025f69b8, &isChangeable_EnemySyncAttack);
BOTW_EXPORT(0x026133c0, &isChangeable_FishSafeReturn);
BOTW_EXPORT(0x0261eed8, &isChangeable_ForestGiantChanceWait);
BOTW_EXPORT(0x02624ca0, &isChangeable_BokoblinRoam_02624ca0);
BOTW_EXPORT(0x026297a4, &isFinished_FreezeInWaterSelect);
BOTW_EXPORT(0x026315fc, &isFinished_GanonBattleOnFloorRoot);
BOTW_EXPORT(0x0263c05c, &isFinished_GanonFarAttackRootOnWall);
BOTW_EXPORT(0x026424f0, &isFinished_GanonNearAttackOnFloorRoot);
BOTW_EXPORT(0x02642554, &isFailed_GanonNearAttackOnFloorRoot);
BOTW_EXPORT(0x0264b6e4, &isFinished_GanonWeaponAttackOnFloor);
BOTW_EXPORT(0x026570f4, &isFinished_GiantRoamSelect);
BOTW_EXPORT(0x02657184, &isFailed_GiantRoamSelect);
BOTW_EXPORT(0x0265801c, &isChangeable_SleepNormal);
BOTW_EXPORT(0x026653f4, &isChangeable_GolemSleepNormal);
BOTW_EXPORT(0x026720b4, &isFinished_GuardAndRevenge);
BOTW_EXPORT(0x0267cb18, &isChangeable_GuardianMiniBattle);
BOTW_EXPORT(0x026821fc, &isChangeable_GuardianMiniBattle_026821fc);
BOTW_EXPORT(0x02682f44, &isChangeable_GuardianMiniBeamAttack);
BOTW_EXPORT(0x026ac394, &isChangeable_HiddenOctarockFindPlayer);
BOTW_EXPORT(0x026ae698, &isChangeable_HiddenOctarockNormal);
BOTW_EXPORT(0x026b2ff0, &isFinished_HorseCheckLineOfSightSelector);
BOTW_EXPORT(0x026b3060, &isFailed_HorseCheckLineOfSightSelector);
BOTW_EXPORT(0x026b3578, &isFinished_HorseDamageTypeSelect);
BOTW_EXPORT(0x026b35e8, &isFailed_HorseDamageTypeSelect);
BOTW_EXPORT(0x026d71a0, &isChangeable_InvincibleNearTargetBase);
BOTW_EXPORT(0x026d8198, &isFinished_InWaterSelect);
BOTW_EXPORT(0x02717624, &isChangeable_LastBossBeamAttackRoot);
BOTW_EXPORT(0x02720de0, &isChangeable_LastBossShieldBash);
BOTW_EXPORT(0x02723130, &isFinished_LastBossShootNormalArrowRoot);
BOTW_EXPORT(0x0273a020, &isFinished_LynelArrowBattle);
BOTW_EXPORT(0x0273b62c, &isFailed_LynelAttackThroughMove);
BOTW_EXPORT(0x02740b78, &isFinished_LynelCloseBattle);
BOTW_EXPORT(0x0274414c, &isFailed_LynelLineMoveAttack);
BOTW_EXPORT(0x027541c8, &isFailed_LynelTackleMove);
BOTW_EXPORT(0x02755fec, &isFinished_LynelWarp);
BOTW_EXPORT(0x02769ac4, &isChangeable_MiniGolemSleep);
BOTW_EXPORT(0x0276c884, &isFinished_MoriblinSpearNearBattle);
BOTW_EXPORT(0x02786eec, &isFinished_NearCreateAppearTypeSelect);
BOTW_EXPORT(0x02786f50, &isFailed_NearCreateAppearTypeSelect);
BOTW_EXPORT(0x02794404, &isChangeable_NPCAvoid);
BOTW_EXPORT(0x027e1024, &isFinished_TargetActorPos);
BOTW_EXPORT(0x027e421c, &isFailed_OnNavFaceSelect);
BOTW_EXPORT(0x027edcd0, &isChangeable_PreyDead);
BOTW_EXPORT(0x028156b8, &isChangeable_PriestBossEyeBeam);
BOTW_EXPORT(0x028589c0, &isFinished_RegistedActorNumTwoSelect);
BOTW_EXPORT(0x02858a30, &isFailed_RegistedActorNumTwoSelect);
BOTW_EXPORT(0x028747a8, &isFinished_ReturnFromReactionSelect);
BOTW_EXPORT(0x0288e1c0, &isFinished_SeqAnimalAttack);
BOTW_EXPORT(0x0288e320, &isFailed_SeqAnimalAttack);
BOTW_EXPORT(0x02891038, &isFinished_SeqGroundHit);
BOTW_EXPORT(0x028910f0, &isFailed_SeqGroundHit);
BOTW_EXPORT(0x02891380, &isFinished_SeqGroundHitAssassinBoss);
BOTW_EXPORT(0x02891438, &isFailed_SeqGroundHitAssassinBoss);
BOTW_EXPORT(0x028923d0, &isFailed_SeqIfFailAction);
BOTW_EXPORT(0x02892610, &isChangeable_SeqIfFailAction);
BOTW_EXPORT(0x02898818, &isFailed_SeqTwoAction);
BOTW_EXPORT(0x028b6720, &isChangeable_SiteBossLswordAttackRoot);
BOTW_EXPORT(0x028cf1c4, &isFinished_SiteBossSmallDamageRoot);
BOTW_EXPORT(0x028d3a34, &isFinished_SiteBossSpearLifeSelector);
BOTW_EXPORT(0x028d3ab4, &isFailed_SiteBossSpearLifeSelector);
BOTW_EXPORT(0x028da118, &isFinished_SiteBossSpearThrow);
BOTW_EXPORT(0x028da198, &isFailed_SiteBossSpearThrow);
BOTW_EXPORT(0x028dd520, &isChangeable_SiteBossSwordAttackRoot);
BOTW_EXPORT(0x028ec774, &isFinished_StalEnemyChasePart);
BOTW_EXPORT(0x028ec874, &isChangeable_StalEnemyChasePart);
BOTW_EXPORT(0x028f6710, &isChangeable_SleepNormal_028f6710);
BOTW_EXPORT(0x028fafec, &isChangeable_StalGiantSleepNormal);
BOTW_EXPORT(0x02901fdc, &isChangeable_StoneOctarockWait);
BOTW_EXPORT(0x0290a3e4, &isChangeable_SunazarashiTowing);
BOTW_EXPORT(0x0290d08c, &isFinished_SwarmRangeKeepCircleMove);
BOTW_EXPORT(0x0290d13c, &isFailed_SwarmRangeKeepCircleMove);
BOTW_EXPORT(0x0291a7e0, &isFinished_TargetAngerSelect);
BOTW_EXPORT(0x0291a870, &isFailed_TargetAngerSelect);
BOTW_EXPORT(0x0291dd04, &isChangeable_TargetBeatGetDrop);
BOTW_EXPORT(0x02923154, &isChangeable_TargetInFanAreaSelect);
BOTW_EXPORT(0x02929b38, &isChangeable_TargetPickedItem);
BOTW_EXPORT(0x0292b0d0, &isFailed_TargetPosDirLRSelect);
BOTW_EXPORT(0x02931074, &isFailed_TargetRepeat);
BOTW_EXPORT(0x02932188, &isChangeable_TargetStateSelect);
BOTW_EXPORT(0x02933094, &isChangeable_TargetTypeSelector);
BOTW_EXPORT(0x02933114, &isFinished_TargetTypeSelector);
BOTW_EXPORT(0x02933194, &isFailed_TargetTypeSelector);
BOTW_EXPORT(0x029749e0, &isFinished_WeatherReactionCheck);
BOTW_EXPORT(0x02974a88, &isFailed_WeatherReactionCheck);
BOTW_EXPORT(0x02974b30, &isChangeable_WeatherReactionCheck);
BOTW_EXPORT(0x0297f22c, &isFinished_WizzrobeBlownOff);
BOTW_EXPORT(0x0297f328, &isFailed_WizzrobeBlownOff);
BOTW_EXPORT(0x02982f80, &isChangeable_WizzrobeCombat);
BOTW_EXPORT(0x02985598, &isFinished_WizzrobeCombatMove);
BOTW_EXPORT(0x02cff1c4, &isChangeable_PlayerAttack);
BOTW_EXPORT(0x02d01d08, &isFinished_PlayerClimb);
BOTW_EXPORT(0x02d01da0, &isFailed_PlayerClimb);
BOTW_EXPORT(0x02d03724, &isFinished_PlayerDead);
BOTW_EXPORT(0x02d037dc, &isChangeable_PlayerDead);
BOTW_EXPORT(0x02d05a74, &isChangeable_PlayerGrab);
BOTW_EXPORT(0x02d06ae4, &isFinished_PlayerLadder);
BOTW_EXPORT(0x02d06bf0, &isChangeable_PlayerLadder);
BOTW_EXPORT(0x02d21b40, &isChangeable_PlayerNormal);
BOTW_EXPORT(0x02d2bd20, &isFinished_PlayerSit);
BOTW_EXPORT(0x02d2c564, &isChangeable_PlayerSwim);
BOTW_EXPORT(0x02d2fb4c, &isFinished_PlayerWaterFall);
BOTW_EXPORT(0x02d2fbe4, &isFailed_PlayerWaterFall);
BOTW_EXPORT(0x032c26ec, &isChangeable_DefWanderAI);
BOTW_EXPORT(0x032d9590, &isFinished_HorseNatureSelectAI);
BOTW_EXPORT(0x032d9600, &isFailed_HorseNatureSelectAI);
BOTW_EXPORT(0x0332bba0, &isChangeable_NPCTerrorAI);

} // namespace uking::ai
