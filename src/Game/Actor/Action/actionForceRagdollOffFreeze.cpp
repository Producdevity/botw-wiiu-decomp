// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceRagdollOffFreeze.h"

namespace uking::action {

bool ForceRagdollOffFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048877cu, 0x10488780u, 0x1004a008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x10049ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10049fd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10049fc8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10049fb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10049fa8u>>(type);
}

void ForceRagdollOffFreeze::calc_() { botw::abi::tail_call<void>(0x02232060u, this); }
void ForceRagdollOffFreeze::leave_() { botw::abi::tail_call<void>(0x022321ecu, this); }

void ForceRagdollOffFreeze::loadParams_() {
    botw::abi::call<void>(0x02232514u, this);
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

BOTW_EXPORT(0x021df720, &ForceRagdollOffFreeze::loadParams_);
BOTW_EXPORT(0x021df718, &ForceRagdollOffFreeze::calc_);
BOTW_EXPORT(0x021df71c, &ForceRagdollOffFreeze::leave_);
BOTW_EXPORT(0x021df9f0, &ForceRagdollOffFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
