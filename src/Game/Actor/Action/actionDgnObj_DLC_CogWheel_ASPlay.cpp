// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObj_DLC_CogWheel_ASPlay.h"

namespace uking::action {

bool DgnObj_DLC_CogWheel_ASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486eacu, 0x10486eb0u, 0x1000cc3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000cc2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000cc1cu>>(type);
}

BOTW_EXPORT(0x02076184, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020763a0, &DgnObj_DLC_CogWheel_ASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
