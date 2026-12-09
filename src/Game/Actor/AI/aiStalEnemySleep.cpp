// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalEnemySleep.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void StalEnemySleep::loadParams_() {
    botw::abi::call<void>(0x028e85b4u, this); // base::loadParams_
    getStaticParam(&mUseAwarenessWakeUp_s, "UseAwarenessWakeUp");
    getStaticParam(&mUseNoticeActiveWakeUp_s, "UseNoticeActiveWakeUp");
}

bool StalEnemySleep::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028e7fd8u, this, heap);
}

bool StalEnemySleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc4cu, 0x1048dc48u, 0x1015dbf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c218u, 0x1048c21cu, 0x1015dbe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015dbd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015dbc4u>>(type);
}

BOTW_EXPORT(0x028f64e0, &StalEnemySleep::loadParams_);

BOTW_EXPORT(0x028f6238, &ksys::act::ai::ActionBase::destroyBaseDefault<0x028e7f84u>);
BOTW_EXPORT(0x028f628c, &StalEnemySleep::init_);
BOTW_EXPORT(0x028f66c8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028f6860, &StalEnemySleep::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
