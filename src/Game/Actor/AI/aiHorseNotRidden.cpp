// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiHorseNotRidden.h"

namespace uking::ai {

namespace {

using HorseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x1048688cu, 0x104868f0u, 0x1010fd04u>;
using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1010fcf4u>;

struct ActorLockIterStorage {
    be<bool> valid;
    u8 pad[3];
    be<u32> idx;
    be<bool> flag;
    u8 pad2[3];
};

} // namespace

bool HorseNotRidden::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5acu, 0x1048c5c8u, 0x1010fce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010fcd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010fcc4u>>(type);
}

bool HorseNotRidden::init_(sead::Heap* heap) {
    (void)heap;
    if (auto* horse = dynamicCast<HorseActorTypeNode>(static_cast<void*>(mActor), 0xE8u)) {
        if (botw::abi::call<s32>(0x032e59d0u, horse) == 9) {
            botw::abi::call<void>(0x026b7ba0u, this);
            void* mgr = botw::global_at<gptr<void>, 0x1046d5b0u>();
            botw::abi::call<void>(0x03205fb8u, mgr, &fieldAt<u8>(this, 0xBC));
        }
    }
    return true;
}

void HorseNotRidden::loadParams_() {
    getStaticParam(&mEscapeCountThreshold_s, "EscapeCountThreshold");
    getStaticParam(&mNearHorseAssociationDistance_s, "NearHorseAssociationDistance");
    getStaticParam(&mEscapeDelayFramesMin_s, "EscapeDelayFramesMin");
    getStaticParam(&mEscapeDelayFramesMax_s, "EscapeDelayFramesMax");
    getStaticParam(&mCallDelayFrames_s, "CallDelayFrames");
    getStaticParam(&mAttackFrontDistance_s, "AttackFrontDistance");
    getStaticParam(&mAttackFrontAngleCos_s, "AttackFrontAngleCos");
    getStaticParam(&mAttackBackDistance_s, "AttackBackDistance");
    getStaticParam(&mAttackBackAngleCos_s, "AttackBackAngleCos");
    getStaticParam(&mAttackDefinitelyDistance_s, "AttackDefinitelyDistance");
    getStaticParam(&mAttackIntervalFrames_s, "AttackIntervalFrames");
    getStaticParam(&mMoveAttackCLOSDistanceByRadius_s, "MoveAttackCLOSDistanceByRadius");
    getStaticParam(&mCarriedItemCosThresholdForEat_s, "CarriedItemCosThresholdForEat");
    getStaticParam(&mStaggerVelocityThreshold_s, "StaggerVelocityThreshold");
    getStaticParam(&mCarriedItemPosRTYOffset_s, "CarriedItemPosRTYOffset");
    getStaticParam(&mCarriedItemPosRTYWidth_s, "CarriedItemPosRTYWidth");
    getDynamicParam(&mChildSelectAtFirst_d, "ChildSelectAtFirst");
}

BOTW_EXPORT(0x026bcd7c, &HorseNotRidden::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026b7c28, &HorseNotRidden::init_);
BOTW_EXPORT(0x026bbde0, &HorseNotRidden::loadParams_);

} // namespace uking::ai
