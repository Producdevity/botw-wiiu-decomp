#include "Game/Actor/AI/aiSignalFlowchartRootAI.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void SignalFlowchartRootAI::leave_() {
    ListNode* next = rawPtr(mListHead.mNext);
    ListNode* prev = rawPtr(mListHead.mPrev);
    ListNode* next_prev = rawPtr(next->mPrev);
    prev->mNext = next;
    ListNode* prev_reloaded = rawPtr(mListHead.mPrev);
    next->mPrev = prev_reloaded;
    next_prev->mNext = &mListHead;
    mListCount = 0u;
    mFlag1EC = 0u;
    mFlag1ED = 1u;
    mListHead.mPrev = next_prev;
    mField1E4 = -1;
    mField1E0 = -1;
    mField1E8 = 0u;
    botw::abi::call<void>(0x03c60530u, mSubobject38);
}

bool SignalFlowchartRootAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490244u, 0x1049295cu, 0x1029d14cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029d13cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029d12cu>>(type);
}

BOTW_EXPORT(0x03275830, &SignalFlowchartRootAI::leave_);
BOTW_EXPORT(0x03276390, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032763cc, &aiPostLeave);
BOTW_EXPORT(0x032763d8, &SignalFlowchartRootAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
