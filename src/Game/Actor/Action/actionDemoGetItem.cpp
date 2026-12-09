// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoGetItem.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DemoGetItem::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e38u, 0x10487e3cu, 0x10281164u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10281154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10281144u>>(type);
}

BOTW_EXPORT(0x031123d0, &constructAction<DemoGetItem, 0x1028117cu>);
BOTW_EXPORT(0x03112434, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x031125e8, &DemoGetItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
