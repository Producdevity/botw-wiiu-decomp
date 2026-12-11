// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

using RemainsRootTypeNode = sead::RuntimeTypeInfo::TypeNode<0x1048d718u, 0x1048d71cu, 0x10148d6cu>;

} // namespace

bool RemainsRoot::reenter_(ksys::act::ai::ActionBase* other) {
    if (botw::abi::call<u32>(0x030ea334u, this, other, 1) == 0u)
        return false;
    if (auto* prev =
            reinterpret_cast<RemainsRoot*>(dynamicCast<RemainsRootTypeNode>(other, 0xcu))) {
        botw::abi::call<void>(0x03077d58u, rawPtr(mActor));
        mFlag28 = prev->mFlag28;
        botw::abi::call<void>(0x02862e30u, this);
        return true;
    }
    return false;
}

void RemainsRoot::loadParams_() {
    getStaticParam(&mRemainsTypeID_s, "RemainsTypeID");
    getStaticParam(&mIsAllowRotAxisX_s, "IsAllowRotAxisX");
}

bool RemainsRoot::init_(sead::Heap* heap) { return true; }

void RemainsRoot::leave_() {}

bool RemainsRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d718u, 0x1048d71cu, 0x10148d6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148d5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148d4cu>>(type);
}

BOTW_EXPORT(0x02863284, &RemainsRoot::loadParams_);

BOTW_EXPORT(0x02862dd4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02862e28, &RemainsRoot::init_);
BOTW_EXPORT(0x02863158, &RemainsRoot::reenter_);
BOTW_EXPORT(0x02863280, &RemainsRoot::leave_);
BOTW_EXPORT(0x0286366c, &RemainsRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
