// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAtOnWait.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void AtOnWait::loadParams_() { getStaticParam(&mAtkAttrType_s, "AtkAttrType"); }

bool AtOnWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d80u, 0x10486d84u, 0x1001e568u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e558u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e548u>>(type);
}

BOTW_EXPORT(0x020f1fc4, &constructAction<AtOnWait, 0x1001e5a4u>);
BOTW_EXPORT(0x020f2374, &AtOnWait::loadParams_);
BOTW_EXPORT(0x020f24a8, &AtOnWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020f2564, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
