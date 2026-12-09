#include "Game/Actor/AI/aiEnemyTimelineAI.h"

namespace uking::ai {

bool EnemyTimelineAI::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x03276d5cu, this, heap);
}

bool EnemyTimelineAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be84u, 0x1048be88u, 0x100f35fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b304u, 0x1048b308u, 0x100f35ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f35dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f35ccu>>(type);
}

bool EnemyTimelineAI::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool EnemyTimelineAI::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x025f9e88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025f9edc, &EnemyTimelineAI::init_);
BOTW_EXPORT(0x025fad14, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025fad50, &aiPostLeave);
BOTW_EXPORT(0x025fad5c, &EnemyTimelineAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025fae58, &EnemyTimelineAI::isFinished);
BOTW_EXPORT(0x025fae94, &EnemyTimelineAI::isFailed);

BOTW_EXPORT(0x025f9e1c, (&constructAiZero<EnemyTimelineAI, 0x03276cf0u, 0x100f36b4u, 0x4u>));

} // namespace uking::ai
