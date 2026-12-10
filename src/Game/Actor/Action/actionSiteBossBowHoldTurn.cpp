// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossBowHoldTurn.h"

namespace uking::action {

bool SiteBossBowHoldTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6c8u, 0x1048a6c4u, 0x100a0678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x100a0668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a0658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0648u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0638u>>(type);
}

void SiteBossBowHoldTurn::leave_() { botw::abi::tail_call<void>(0x02438dfcu, this); }

void SiteBossBowHoldTurn::loadParams_() {
    botw::abi::call<void>(0x0243800cu, this);
    getStaticParam(&mSpineControlOffsetAngleLR_s, "SpineControlOffsetAngleLR");
    getStaticParam(&mSpineControlOffsetAngleUD_s, "SpineControlOffsetAngleUD");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x023bec50, &SiteBossBowHoldTurn::loadParams_);
BOTW_EXPORT(0x023bec4c, &SiteBossBowHoldTurn::leave_);
BOTW_EXPORT(0x023bee4c, &SiteBossBowHoldTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
