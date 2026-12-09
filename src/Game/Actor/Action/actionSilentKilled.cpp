// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSilentKilled.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SilentKilled::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a674u, 0x1048a678u, 0x1009f2dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x1009f2ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009f2acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009f29cu>>(type);
}

BOTW_EXPORT(0x023b8d2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0236ac44u>);
BOTW_EXPORT(0x023b8ffc, &SilentKilled::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023b8cc8, &constructActionWithPad<SilentKilled, 0x1009f308u, 0x0236aa4cu, 0x9cu>);

} // namespace uking::action
