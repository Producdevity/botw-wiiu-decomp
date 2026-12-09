// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuard.h"

namespace uking::action {

void Guard::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this); // uking::action::KnockBackHitImpactForce::loadParams_
    getStaticParam(&mRotSubsAngRate_s, "RotSubsAngRate");
}

bool Guard::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489250u, 0x1048924cu, 0x1006760cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100675fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100675ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100675dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100675ccu>>(type);
}

bool Guard::isChangeable() const { return true; }

BOTW_EXPORT(0x0226b3cc, &Guard::loadParams_);

BOTW_EXPORT(0x0226b52c, &Guard::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0226b66c, &Guard::isChangeable);

} // namespace uking::action
