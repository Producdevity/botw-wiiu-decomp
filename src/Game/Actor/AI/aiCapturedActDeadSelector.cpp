#include "Game/Actor/AI/aiCapturedActDeadSelector.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void CapturedActDeadSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* sub = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
    if (!sub || static_cast<s32>(*sub) > 0) {
        if (*mIsDrop_s != 0u) {
            aiChangeChildRaw(
                this, rodataStr<0x100d7b9cu>("\343\203\211\343\203\255\343\203\203\343\203\227"));
            return;
        }
        if (*mIsHandPlace_s != 0u) {
            aiChangeChildRaw(this, rodataStr<0x100d7b90u>("\346\211\213\347\275\256\343\201\215"));
            return;
        }
    }
    aiChangeChildRaw(this, rodataStr<0x100d7b88u>("\351\200\232\345\270\270"));
}

bool CapturedActDeadSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b71cu, 0x1048b720u, 0x100d7b78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d7b68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d7b58u>>(type);
}

BOTW_EXPORT(0x02532b5c, (&constructAiZero<CapturedActDeadSelector, kAiCtor, 0x100d7bc8u>));
BOTW_EXPORT(0x02532bcc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02532c28, &CapturedActDeadSelector::enter_);
BOTW_EXPORT(0x02532de8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02532e24, &aiPostLeave);
BOTW_EXPORT(0x02532e30, &CapturedActDeadSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
