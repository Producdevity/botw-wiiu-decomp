// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFixedMagneSliderBlock.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FixedMagneSliderBlock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f44u, 0x10486f48u, 0x1000db84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f38u, 0x10486f3cu, 0x1000db74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000db64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000db54u>>(type);
}

BOTW_EXPORT(0x0207aa20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d2430u>);
BOTW_EXPORT(0x0207aec4, &FixedMagneSliderBlock::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0207a9bc,
            &constructActionWithPad<FixedMagneSliderBlock, 0x1000dbb4u, 0x021d2360u, 0x2cu>);

} // namespace uking::action
