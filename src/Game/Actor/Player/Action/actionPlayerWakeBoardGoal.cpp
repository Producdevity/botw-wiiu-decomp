// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoardGoal.h"

namespace uking::action {

bool PlayerWakeBoardGoal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900b0u, 0x10491154u, 0x101dcaf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dcae8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dcad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dcac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dcab8u>>(type);
}

void PlayerWakeBoardGoal::loadParams_() { getDynamicParam(&mASName_d, "ASName"); }

BOTW_EXPORT(0x02cf4428, &PlayerWakeBoardGoal::loadParams_);
BOTW_EXPORT(0x02cf4a0c, &PlayerWakeBoardGoal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf4b4c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
