// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHellNoFade.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerHellNoFade::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff40u, 0x10490fe0u, 0x101d0744u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d0734u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d0724u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d0714u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d0704u>>(type);
}

void PlayerHellNoFade::loadParams_() { getStaticParam(&mCleaningTime_s, "CleaningTime"); }

BOTW_EXPORT(0x02c980dc, &PlayerHellNoFade::loadParams_);
BOTW_EXPORT(0x02c983e0, &PlayerHellNoFade::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c98520, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c97c14, &constructActionWithPad<PlayerHellNoFade, 0x101d07bcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
