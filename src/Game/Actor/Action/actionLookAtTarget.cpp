// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLookAtTarget.h"

namespace uking::action {

bool LookAtTarget::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899c0u, 0x104899bcu, 0x1007a5f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x1007a5e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007a5d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007a5c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007a5b4u>>(type);
}

void LookAtTarget::calc_() { botw::abi::tail_call<void>(0x024384e0u, this); }
void LookAtTarget::leave_() { botw::abi::tail_call<void>(0x02438dfcu, this); }

void LookAtTarget::loadParams_() {
    botw::abi::call<void>(0x0243800cu, this);
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

BOTW_EXPORT(0x022e8ff0, &LookAtTarget::loadParams_);
BOTW_EXPORT(0x022e8fe8, &LookAtTarget::calc_);
BOTW_EXPORT(0x022e8fec, &LookAtTarget::leave_);
BOTW_EXPORT(0x022e9184, &LookAtTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
