// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinMiddleRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AssassinMiddleRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mPodModelUnitIdx_s, "PodModelUnitIdx");
    getStaticParam(&mPodNodeName_s, "PodNodeName");
    getStaticParam(&mSheathOffset_s, "SheathOffset");
    getStaticParam(&mMagicUsePartsName_s, "MagicUsePartsName");
}

bool AssassinMiddleRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025e7548u, this, heap);
}

void AssassinMiddleRoot::leave_() { botw::abi::call<void>(0x025e83d8u, this); }

bool AssassinMiddleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b480u, 0x1048b484u, 0x100d11acu>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100d115cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d114cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d113cu>>(type);
}

BOTW_EXPORT(0x02500a94, &AssassinMiddleRoot::loadParams_);

BOTW_EXPORT(0x025008d0, &AssassinMiddleRoot::init_);
BOTW_EXPORT(0x02500a90, &AssassinMiddleRoot::leave_);
BOTW_EXPORT(0x02501348, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02501500, &AssassinMiddleRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
