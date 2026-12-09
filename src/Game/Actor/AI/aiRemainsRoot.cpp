// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsRoot.h"

namespace uking::ai {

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
BOTW_EXPORT(0x02863280, &RemainsRoot::leave_);
BOTW_EXPORT(0x0286366c, &RemainsRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
