// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerSquatWait.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerSquatWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490038u, 0x104910d4u, 0x101d9008u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d8ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d8fe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d8fd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d8fc8u>>(type);
}

void PlayerSquatWait::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mAtnTurnDiffAng_s, "AtnTurnDiffAng");
}

bool PlayerSquatWait::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cdac34, &PlayerSquatWait::isChangeable);
BOTW_EXPORT(0x02cda768, &PlayerSquatWait::loadParams_);
BOTW_EXPORT(0x02cdaaa0, &PlayerSquatWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdabe0, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cd93b0, &constructActionWithPad<PlayerSquatWait, 0x101d90fcu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
