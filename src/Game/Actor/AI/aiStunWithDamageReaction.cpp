// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStunWithDamageReaction.h"

namespace uking::ai {

bool StunWithDamageReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dcf4u, 0x1048dcf8u, 0x101605c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101605b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101605a8u>>(type);
}

bool StunWithDamageReaction::init_(sead::Heap* heap) { return true; }

void StunWithDamageReaction::loadParams_() {
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mForceEndLifeRatio_s, "ForceEndLifeRatio");
}

BOTW_EXPORT(0x0290577c, &StunWithDamageReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02904f54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02904fa8, &StunWithDamageReaction::init_);
BOTW_EXPORT(0x0290544c, &StunWithDamageReaction::loadParams_);

} // namespace uking::ai
