// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSoundOcclusionTagRemainsWater.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SoundOcclusionTagRemainsWater::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a8e0u, 0x1048a8e4u, 0x100a7b1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a7b0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a7afcu>>(type);
}

BOTW_EXPORT(0x023ed054, &constructAction<SoundOcclusionTagRemainsWater, 0x100a7b40u>);
BOTW_EXPORT(0x023ed0b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023ed594, &SoundOcclusionTagRemainsWater::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
