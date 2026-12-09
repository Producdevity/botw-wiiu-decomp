// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCHorseReceptionRelease.h"

namespace uking::action {

bool NPCHorseReceptionRelease::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d18u, 0x10489d1cu, 0x100838ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100838dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100838ccu>>(type);
}

BOTW_EXPORT(0x02316a6c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02316ef4, &NPCHorseReceptionRelease::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
