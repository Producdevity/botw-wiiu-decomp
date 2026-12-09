// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiItemOnTree.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ItemOnTree::loadParams_() {
    botw::abi::call<void>(0x026dc8d8u, this); // uking::ai::ItemRoot::loadParams_
    getStaticParam(&mFallPowerMin_s, "FallPowerMin");
    getStaticParam(&mFallPowerMax_s, "FallPowerMax");
    getStaticParam(&mFallOddsMin_s, "FallOddsMin");
    getStaticParam(&mFallOddsMax_s, "FallOddsMax");
    getStaticParam(&mFallIntervalRange_s, "FallIntervalRange");
    getStaticParam(&mFallCheckSpeedTh_s, "FallCheckSpeedTh");
    getStaticParam(&mAttOnTree_s, "AttOnTree");
    getStaticParam(&mAttOnGround_s, "AttOnGround");
}

bool ItemOnTree::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x026dc570u, this, heap); }

void ItemOnTree::leave_() { botw::abi::call<void>(0x026dc8d4u, this); }

bool ItemOnTree::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b21cu, 0x1048b220u, 0x10115428u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b214u, 0x1048b218u, 0x10115418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10115408u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101153f8u>>(type);
}

BOTW_EXPORT(0x026dbf40, &ItemOnTree::loadParams_);

BOTW_EXPORT(0x026dbba4, &ItemOnTree::init_);
BOTW_EXPORT(0x026dbf3c, &ItemOnTree::leave_);
BOTW_EXPORT(0x026dc310, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026dc358, &ItemOnTree::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026dc454, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026dc51cu>);

} // namespace uking::ai
