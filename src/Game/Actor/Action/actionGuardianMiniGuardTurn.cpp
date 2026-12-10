// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniGuardTurn.h"

namespace uking::action {

bool GuardianMiniGuardTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489304u, 0x10489300u, 0x10068fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892fcu, 0x104892f8u, 0x10068fc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x10068fb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10068fa0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10068f90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10068f80u>>(type);
}

void GuardianMiniGuardTurn::loadParams_() {
    botw::abi::call<void>(0x0243800cu, this);
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mASName_s, "ASName");
}

void GuardianMiniGuardTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02430a14u, this);
    botw::abi::call<void>(0x02271be4u, this);
}

BOTW_EXPORT(0x02271cd4, &GuardianMiniGuardTurn::enter_);
BOTW_EXPORT(0x02271d08, &GuardianMiniGuardTurn::loadParams_);
BOTW_EXPORT(0x02271ed8, &GuardianMiniGuardTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
