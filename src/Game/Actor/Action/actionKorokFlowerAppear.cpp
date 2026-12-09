// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKorokFlowerAppear.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool KorokFlowerAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489860u, 0x10489864u, 0x10075e8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10075e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10075e6cu>>(type);
}

BOTW_EXPORT(0x022c838c, &constructAction<KorokFlowerAppear, 0x10075ea4u>);
BOTW_EXPORT(0x022c83f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c85f0, &KorokFlowerAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
