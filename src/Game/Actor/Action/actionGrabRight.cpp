// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabRight.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GrabRight::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489224u, 0x10489228u, 0x10066fbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104891ecu, 0x104891f0u, 0x10066facu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10066f9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10066f8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066f7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066f6cu>>(type);
}

BOTW_EXPORT(0x02269d08, &GrabRight::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02269e88, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02269be4, &constructActionWithPad<GrabRight, 0x10066fdcu, 0x02266c2cu, 0x18u>);

} // namespace uking::action
