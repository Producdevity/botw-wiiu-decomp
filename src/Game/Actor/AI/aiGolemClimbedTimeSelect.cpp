#include "Game/Actor/AI/aiGolemClimbedTimeSelect.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void GolemClimbedTimeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const f32 limit = static_cast<f32>(static_cast<s32>(*mClimbTime_s));
    const char* child = (*mGolemClimbedTime_a > limit) ? rodataStr<0x10101fc4u>("時間超過")
                                                       : rodataStr<0x10101fb8u>("時間内");
    aiChangeChildRaw(this, child, params);
}

bool GolemClimbedTimeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c250u, 0x1048c254u, 0x10101fa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10101f90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10101f80u>>(type);
}

bool GolemClimbedTimeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool GolemClimbedTimeSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0265a1bc, (&constructAiZero<GolemClimbedTimeSelect, kAiCtor, 0x10102018u>));
BOTW_EXPORT(0x0265a22c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0265a288, &GolemClimbedTimeSelect::enter_);
BOTW_EXPORT(0x0265a4f4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0265a530, &aiPostLeave);
BOTW_EXPORT(0x0265a53c, &GolemClimbedTimeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0265a5f8, &GolemClimbedTimeSelect::isFinished);

BOTW_EXPORT(0x0265a634, &GolemClimbedTimeSelect::isFailed);

} // namespace uking::ai
