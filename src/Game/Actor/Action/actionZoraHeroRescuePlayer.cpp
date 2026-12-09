// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionZoraHeroRescuePlayer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ZoraHeroRescuePlayer::loadParams_() {
    getAITreeVariable(&mZoraHeroShowMsgUnit_a, "ZoraHeroShowMsgUnit");
}

bool ZoraHeroRescuePlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b074u, 0x1048b070u, 0x100be678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be658u>>(type);
}

BOTW_EXPORT(0x0246e990, &constructAction<ZoraHeroRescuePlayer, 0x100be6f4u>);
BOTW_EXPORT(0x0246e9fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0246f464, &ZoraHeroRescuePlayer::loadParams_);
BOTW_EXPORT(0x0246f7bc, &ZoraHeroRescuePlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
