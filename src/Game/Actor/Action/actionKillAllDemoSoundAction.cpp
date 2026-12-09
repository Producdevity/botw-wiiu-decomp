#include "Game/Actor/Action/actionKillAllDemoSoundAction.h"

namespace uking::action {

bool KillAllDemoSoundAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe08u, 0x10494050u, 0x102d1fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d1fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d1fc0u>>(type);
}

BOTW_EXPORT(0x0350361c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03503834, &KillAllDemoSoundAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
