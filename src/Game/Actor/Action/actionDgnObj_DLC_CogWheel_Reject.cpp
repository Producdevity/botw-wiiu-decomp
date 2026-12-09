// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObj_DLC_CogWheel_Reject.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DgnObj_DLC_CogWheel_Reject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486eb4u, 0x10486eb8u, 0x1000cd90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000cd80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000cd70u>>(type);
}

BOTW_EXPORT(0x0207645c, &constructAction<DgnObj_DLC_CogWheel_Reject, 0x1000cdb8u>);
BOTW_EXPORT(0x020764c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020766cc, &DgnObj_DLC_CogWheel_Reject::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
