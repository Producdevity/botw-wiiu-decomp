// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRopeNormal.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RopeNormal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a380u, 0x1048a384u, 0x10096df8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10096de8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10096dd8u>>(type);
}

void RopeNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02390dc4, &RopeNormal::enter_);
BOTW_EXPORT(0x02390d58, &constructAction<RopeNormal, 0x10096e08u>);
BOTW_EXPORT(0x02390e80, &RopeNormal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02390f3c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
