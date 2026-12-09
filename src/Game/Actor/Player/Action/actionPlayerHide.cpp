// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHide.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerHide::loadParams_() { getStaticParam(&mHidden_s, "Hidden"); }

bool PlayerHide::init_(sead::Heap* heap) { return true; }

bool PlayerHide::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff48u, 0x10490fe8u, 0x101d0c5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0c4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0c3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d0c2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d0c1cu>>(type);
}

BOTW_EXPORT(0x02c99494, &PlayerHide::loadParams_);

BOTW_EXPORT(0x02c99400, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c9948c, &PlayerHide::init_);
BOTW_EXPORT(0x02c9979c, &PlayerHide::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02c99394, &constructActionWithPad<PlayerHide, 0x101d0c88u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
