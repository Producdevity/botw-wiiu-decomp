// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeamTailDelete.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BeamTailDelete::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487988u, 0x1048798cu, 0x100249b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100249a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10024998u>>(type);
}

BOTW_EXPORT(0x02113304, &constructAction<BeamTailDelete, 0x10024a10u>);
BOTW_EXPORT(0x02113368, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021135e0, &BeamTailDelete::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
