// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSmallDamageDirectPreTargetBone.h"

namespace uking::action {

void SmallDamageDirectPreTargetBone::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this); // uking::action::KnockBackHitImpactForce::loadParams_
    getStaticParam(&mPreTargetBone_s, "PreTargetBone");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mIsSetHitPosSelecter_s, "IsSetHitPosSelecter");
}

bool SmallDamageDirectPreTargetBone::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a878u, 0x1048a87cu, 0x100a7918u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a868u, 0x1048a86cu, 0x100a7908u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x100a78f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100a78e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a78d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a78c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a78b8u>>(type);
}

bool SmallDamageDirectPreTargetBone::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x023ece04, &SmallDamageDirectPreTargetBone::isFinished);
BOTW_EXPORT(0x023eca08, &SmallDamageDirectPreTargetBone::loadParams_);

BOTW_EXPORT(0x023ece10, &SmallDamageDirectPreTargetBone::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
