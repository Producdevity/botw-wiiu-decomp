#include "Game/Actor/AI/aiTargetDynamicActorPos.h"

namespace uking::ai {

bool TargetDynamicActorPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void TargetDynamicActorPos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool TargetDynamicActorPos::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetDynamicActorPos::isFailed() const { return forwardChildBool<0x24u>(this); }

bool TargetDynamicActorPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048de7cu, 0x1048de80u, 0x10165c2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x10165c1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10165c0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10165bfcu>>(type);
}

void TargetDynamicActorPos::loadParams_() {
    botw::abi::call<void>(0x02919b40u, this);
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x0292011c, &TargetDynamicActorPos::loadParams_);
BOTW_EXPORT(0x029200b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x0292010c, &TargetDynamicActorPos::init_);
BOTW_EXPORT(0x02920118, &TargetDynamicActorPos::leave_);
BOTW_EXPORT(0x0292065c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02920698, &aiPostLeave);
BOTW_EXPORT(0x029206a4, &TargetDynamicActorPos::isFinished);
BOTW_EXPORT(0x029206e0, &TargetDynamicActorPos::isFailed);
BOTW_EXPORT(0x0292071c, &TargetDynamicActorPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
