// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSSMagneStickAcceptorAccept.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SSMagneStickAcceptorAccept::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048719cu, 0x104871a0u, 0x10012210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10012200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100121f0u>>(type);
}

BOTW_EXPORT(0x02092380, &constructAction<SSMagneStickAcceptorAccept, 0x10012228u>);
BOTW_EXPORT(0x020923e4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0209253c, &SSMagneStickAcceptorAccept::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
