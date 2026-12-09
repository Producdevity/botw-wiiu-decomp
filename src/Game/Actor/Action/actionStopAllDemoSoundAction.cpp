#include "Game/Actor/Action/actionStopAllDemoSoundAction.h"

namespace uking::action {

bool StopAllDemoSoundAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049012cu, 0x104940dcu, 0x102d3ef0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d3ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d3ed0u>>(type);
}

BOTW_EXPORT(0x0350e934, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0350ebf4, &StopAllDemoSoundAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
