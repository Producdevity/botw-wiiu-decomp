// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKeeseNormal.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void KeeseNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0379864cu, rawPtr(mActor), &mHomePos);
    auto copyF32 = [](f32 v) { return static_cast<f32>(static_cast<f64>(v)); };
    mRoamPos.x = copyF32(mHomePos.x);
    mRoamPos.y = copyF32(mHomePos.y);
    mRoamPos.z = copyF32(mHomePos.z);
    botw::abi::call<void>(0x025c2408u, this, params);
    mSpeedScale = 1.0f;
    mIsAlerted = false;
    mTimerA = 0.0f;
    mTimerB = 0.0f;
    botw::abi::call<void>(0x0294f720u, rawPtr(mActor), 1, mGlowSensor);
}

void KeeseNormal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mRoamHeightFromGlowObj_s, "RoamHeightFromGlowObj");
    getMapUnitParam(&mIsCreateOnFace_m, "IsCreateOnFace");
}

bool KeeseNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c778u, 0x1048c77cu, 0x1011632cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x101162c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101162b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101162a4u>>(type);
}

BOTW_EXPORT(0x026e11ac, &KeeseNormal::enter_);
BOTW_EXPORT(0x026e1c44, &KeeseNormal::loadParams_);

BOTW_EXPORT(0x026e2824, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e2894, &KeeseNormal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
