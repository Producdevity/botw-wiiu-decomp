// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabLeft.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GrabLeft::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489204u, 0x10489208u, 0x10066b14u>,
        sead::RuntimeTypeInfo::TypeNode<0x104891ecu, 0x104891f0u, 0x10066b04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10066af4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10066ae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066ad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066ac4u>>(type);
}

BOTW_EXPORT(0x022693a8, &GrabLeft::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02269528, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02269284, &constructActionWithPad<GrabLeft, 0x10066b34u, 0x02266c2cu, 0x18u>);

} // namespace uking::action
