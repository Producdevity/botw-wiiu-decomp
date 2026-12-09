// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossFlameBall.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SiteBossFlameBall::loadParams_() {
    botw::abi::call<void>(0x02640d0cu, this); // uking::ai::GanonFlameBall::loadParams_
    getStaticParam(&mChemicalIndex_s, "ChemicalIndex");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveOffset_s, "MoveOffset");
    getStaticParam(&mCountOffset_s, "CountOffset");
    getStaticParam(&mIsInfluence_s, "IsInfluence");
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

bool SiteBossFlameBall::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0263e43cu, this, heap);
}

void SiteBossFlameBall::leave_() { botw::abi::call<void>(0x02640d08u, this); }

bool SiteBossFlameBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dac0u, 0x1048dac4u, 0x1015574cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488fc8u, 0x1048c144u, 0x1015573cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015572cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015571cu>>(type);
}

BOTW_EXPORT(0x028b1a38, &SiteBossFlameBall::loadParams_);

BOTW_EXPORT(0x028b16d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0263e390u>);
BOTW_EXPORT(0x028b1728, &SiteBossFlameBall::init_);
BOTW_EXPORT(0x028b1a34, &SiteBossFlameBall::leave_);
BOTW_EXPORT(0x028b2674, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028b2810, &SiteBossFlameBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
