#include "Game/Actor/AI/aiWildHorseDefWanderAI.h"
#include "Game/Actor/AI/aiGuest.h"

#include <cmath>

namespace uking::ai {

void WildHorseDefWanderAI::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 min_time = static_cast<f32>(*mMinWaitTime_s);
    const f32 diff = static_cast<f32>(*mMaxWaitTime_s) - min_time;
    const f32 t = randomF32(globalRandom());
    mFlag = 0u;
    mWaitTimer = std::fmaf(t, diff, min_time);
    aiChangeChildRaw(this, rodataStr<0x102aae24u>("\345\276\205\346\251\237"));
}

bool WildHorseDefWanderAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490258u, 0x10492d94u, 0x102aae54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aae44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aae34u>>(type);
}

BOTW_EXPORT(0x032dded4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x032ddf30, &WildHorseDefWanderAI::enter_);
BOTW_EXPORT(0x032de960, &aiHandlePendingChildChange);
BOTW_EXPORT(0x032de99c, &aiPostLeave);
BOTW_EXPORT(0x032de9a8, &WildHorseDefWanderAI::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
