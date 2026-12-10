// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLookAtTheFront.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLookAtTheFront::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffacu, 0x1049104cu, 0x101d4044u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d4034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d4024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d4014u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d4004u>>(type);
}

void PlayerLookAtTheFront::loadParams_() { getDynamicParam(&mIsValid_d, "IsValid"); }

BOTW_EXPORT(0x02caf870, &PlayerLookAtTheFront::loadParams_);
BOTW_EXPORT(0x02caf7d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cafe74, &PlayerLookAtTheFront::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02caf764,
            &constructActionWithPad<PlayerLookAtTheFront, 0x101d4070u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
