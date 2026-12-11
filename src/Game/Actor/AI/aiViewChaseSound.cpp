#include "Game/Actor/AI/aiViewChaseSound.h"

namespace uking::ai {

bool ViewChaseSound::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e14cu, 0x1048e148u, 0x1016ddb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016dda0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016dd90u>>(type);
}

void ViewChaseSound::loadParams_() {
    getStaticParam(&mTurnDir_s, "TurnDir");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0295d260, &ViewChaseSound::loadParams_);
BOTW_EXPORT(0x0295c4f8, (&constructAiZero<ViewChaseSound, kAiCtor, 0x1016ded0u>));
BOTW_EXPORT(0x0295c568, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0295d938, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0295d974, &aiPostLeave);
BOTW_EXPORT(0x0295d9f8, &ViewChaseSound::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
