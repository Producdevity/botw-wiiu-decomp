// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCHorseReceptionResurrect.h"

namespace uking::action {

bool NPCHorseReceptionResurrect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d20u, 0x10489d24u, 0x10083a44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083a34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083a24u>>(type);
}

BOTW_EXPORT(0x0231701c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023174a4, &NPCHorseReceptionResurrect::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
