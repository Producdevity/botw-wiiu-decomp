// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBindOff.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void BindOff::loadParams_() { getAITreeVariable(&mEventBindUnit_a, "EventBindUnit"); }

bool BindOff::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a18u, 0x10487a1cu, 0x10025d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10025cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10025ce0u>>(type);
}

BOTW_EXPORT(0x0211854c, &constructAction<BindOff, 0x10025d38u>);
BOTW_EXPORT(0x021185b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021186d0, &BindOff::loadParams_);
BOTW_EXPORT(0x021187f0, &BindOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
