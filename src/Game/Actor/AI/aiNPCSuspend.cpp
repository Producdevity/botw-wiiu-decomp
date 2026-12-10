// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCSuspend.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool NPCSuspend::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cec8u, 0x1048ceccu, 0x101320d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101320c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101320b8u>>(type);
}

bool NPCSuspend::init_(sead::Heap* heap) { return true; }

void NPCSuspend::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mRetryCount = *mRetryCount_s;
    const f32 wait_time = static_cast<f32>(static_cast<s32>(*mWaitTime_s));
    mWaitTimer = wait_time;
    mWaitDuration = wait_time;
    mSuspendTimer = -1.0f;
    aiChangeChildRaw(this, rodataStr<0x101320fcu>("停止"));
}

void NPCSuspend::leave_() {}

void NPCSuspend::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mEndMoveTime_s, "EndMoveTime");
    getStaticParam(&mRetryCount_s, "RetryCount");
    getStaticParam(&mSearchRadius_s, "SearchRadius");
    getDynamicParam(&mASName_d, "ASName");
}

BOTW_EXPORT(0x027c94a8, &NPCSuspend::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027c8954, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027c89a8, &NPCSuspend::init_);
BOTW_EXPORT(0x027c89b0, &NPCSuspend::enter_);
BOTW_EXPORT(0x027c8f14, &NPCSuspend::leave_);
BOTW_EXPORT(0x027c8f18, &NPCSuspend::loadParams_);

} // namespace uking::ai
