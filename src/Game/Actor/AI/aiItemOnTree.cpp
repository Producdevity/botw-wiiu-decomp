// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiItemOnTree.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void helper_ItemOnTree_026dbba8(void* self);
void enter_ItemRoot_026dc578(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params);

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

void ItemOnTree::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsFallen = 0u;
    mFallInterval = 0.0f;
    mFallTimer = 0.0f;
    helper_ItemOnTree_026dbba8(this);
    enter_ItemRoot_026dc578(this, params);
}

void ItemOnTree::leave_() { botw::abi::call<void>(0x026dc8d4u, this); }

bool ItemOnTree::handleMessage_(const ksys::Message& message) {
    if (aiIsCurrentChildRaw(this, rodataStr<0x101154d0u>("")) && msgType(message) == 0x0800001cu) {
        if (msgData(message) != nullptr) {
            const auto* data = static_cast<const be<u32>*>(msgData(message));
            fieldAt<be<u32>>(this, 0x58u) = *data;
        }
        mPad64 = 1u;
    }
    return false;
}

bool ItemOnTree::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b21cu, 0x1048b220u, 0x10115428u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b214u, 0x1048b218u, 0x10115418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10115408u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101153f8u>>(type);
}

BOTW_EXPORT(0x026dbf40, &ItemOnTree::loadParams_);

BOTW_EXPORT(0x026dbba4, &ItemOnTree::init_);
BOTW_EXPORT(0x026dbbb8, &ItemOnTree::enter_);
BOTW_EXPORT(0x026dbf3c, &ItemOnTree::leave_);
BOTW_EXPORT(0x026dc07c, &ItemOnTree::handleMessage_);
BOTW_EXPORT(0x026dc310, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026dc358, &ItemOnTree::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026dc454, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026dc51cu>);

} // namespace uking::ai
