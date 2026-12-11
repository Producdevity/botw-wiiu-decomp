#include "Game/Actor/AI/aiDeadOrOtherState.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void DeadOrOtherState::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* life = virtualCall<const be<s32>*>(rawPtr(mActor), 0xe8u, 86u);
    if (!life || static_cast<s32>(*life) > 0)
        aiChangeChildRaw(this, rodataStr<0x100df50cu>("その他"));
    else
        aiChangeChildRaw(this, rodataStr<0x100df504u>("死亡"));
}

bool DeadOrOtherState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b954u, 0x1048b958u, 0x100df4f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100df4e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100df4d4u>>(type);
}

BOTW_EXPORT(0x0255e948, (&constructAiZero<DeadOrOtherState, kAiCtor, 0x100df538u>));
BOTW_EXPORT(0x0255e9b4, &DeadOrOtherState::enter_);
BOTW_EXPORT(0x0255ece8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0255ed24, &aiPostLeave);
BOTW_EXPORT(0x0255ed30, &DeadOrOtherState::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0255edec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
