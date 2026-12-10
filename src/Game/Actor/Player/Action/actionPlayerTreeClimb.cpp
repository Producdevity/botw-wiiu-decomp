// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTreeClimb.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerTreeClimb::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490088u, 0x1049112cu, 0x101db340u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101db330u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101db320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101db310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101db300u>>(type);
}

bool PlayerTreeClimb::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cea85c, &PlayerTreeClimb::isChangeable);
BOTW_EXPORT(0x02cea6c8, &PlayerTreeClimb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cea808, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ce99ec, &constructActionWithPad<PlayerTreeClimb, 0x101db3acu, 0x02c6430cu, 0x4u>);

} // namespace uking::action
