// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutDash.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerCutDash::loadParams_() { getStaticParam(&mSearchAngle_s, "SearchAngle"); }

bool PlayerCutDash::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe8cu, 0x10490f00u, 0x101ca0b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101ca0a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101ca064u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101ca054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101ca044u>>(type);
}

bool PlayerCutDash::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c6d4dc, &PlayerCutDash::isChangeable);
BOTW_EXPORT(0x02c6d044, &PlayerCutDash::loadParams_);

BOTW_EXPORT(0x02c6d348, &PlayerCutDash::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6d488, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02c6c918, &constructActionWithPad<PlayerCutDash, 0x101ca100u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
