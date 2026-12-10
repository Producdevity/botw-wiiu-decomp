// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionArmorBindNodeAction.h"

namespace uking::action {

void ArmorBindNodeAction::loadParams_() {
    getDynamicParam(&mBoneName_d, "BoneName");
    getDynamicParam(&mPosOffset_d, "PosOffset");
    getDynamicParam(&mRotOffsetXyz_d, "RotOffsetXyz");
}

bool ArmorBindNodeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487680u, 0x10487684u, 0x10299834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10299814u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10299804u>>(type);
}

void ArmorBindNodeAction::calc_() { botw::abi::tail_call<void>(0x03260264u, this); }

BOTW_EXPORT(0x032602d0, &ArmorBindNodeAction::calc_);
BOTW_EXPORT(0x032600b8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326031c, &ArmorBindNodeAction::loadParams_);
BOTW_EXPORT(0x03260798, &ArmorBindNodeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
