#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiNPCTalkBalloon.h"

namespace uking::ai {

void NPCTalkBalloon::leave_() {
    if (auto* mgr = rawPtr(botw::global_at<gptr<void>, 0x1047b054u>())) {
        if (botw::abi::call<bool>(0x035fd888u, mgr, rawPtr(mActor)))
            botw::abi::call<void>(0x035fed0cu, mgr, rawPtr(mActor), 0u);
    }
}

bool NPCTalkBalloon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ced4u, 0x1048ced0u, 0x101322b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101322a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10132290u>>(type);
}

void NPCTalkBalloon::loadParams_() {
    getStaticParam(&mDurationTime_s, "DurationTime");
    getStaticParam(&mDelayFrame_s, "DelayFrame");
    getDynamicParam(&mMessageId_d, "MessageId");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x027ca1bc, &NPCTalkBalloon::loadParams_);
BOTW_EXPORT(0x027c96a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027ca158, &NPCTalkBalloon::leave_);
BOTW_EXPORT(0x027cad40, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027cad7c, &aiPostLeave);
BOTW_EXPORT(0x027cad88, &NPCTalkBalloon::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
