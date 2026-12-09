// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerBeetleSubject.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void PlayerBeetleSubject::loadParams_() { getStaticParam(&mAimRange_s, "AimRange"); }

bool PlayerBeetleSubject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe5cu, 0x10490ed0u, 0x101c8da0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c8d90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c8d80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c8d70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c8d60u>>(type);
}

bool PlayerBeetleSubject::isChangeable() const { return false; }

BOTW_EXPORT(0x02c64c40, &PlayerBeetleSubject::loadParams_);

BOTW_EXPORT(0x02c64f44, &PlayerBeetleSubject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c65084, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c650d8, &PlayerBeetleSubject::isChangeable);

BOTW_EXPORT(0x02c64948,
            &constructActionWithPad<PlayerBeetleSubject, 0x101c8decu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
