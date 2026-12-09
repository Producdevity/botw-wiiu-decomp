// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIchigekiHeartUiOpen.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool IchigekiHeartUiOpen::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487014u, 0x10487018u, 0x1000ecb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000eca4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000ec94u>>(type);
}

BOTW_EXPORT(0x0207fff8, &constructAction<IchigekiHeartUiOpen, 0x1000ed18u>);
BOTW_EXPORT(0x0208005c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02080504, &IchigekiHeartUiOpen::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
