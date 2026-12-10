// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDead.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerDead::loadParams_() { getStaticParam(&mRagdollChangeTime_s, "RagdollChangeTime"); }

bool PlayerDead::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048feb4u, 0x10490f30u, 0x101cbc7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cbc6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cbc2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cbc1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cbc0cu>>(type);
}

bool PlayerDead::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c7ab28, &PlayerDead::isChangeable);
BOTW_EXPORT(0x02c79f0c, &PlayerDead::loadParams_);

BOTW_EXPORT(0x02c7a994, &PlayerDead::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c7aad4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
