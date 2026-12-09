// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSoundTrigger.h"

namespace uking::action {

bool SoundTrigger::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490124u, 0x10492930u, 0x1029b3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029b39cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029b38cu>>(type);
}

BOTW_EXPORT(0x0326af64, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326c23c, &SoundTrigger::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
