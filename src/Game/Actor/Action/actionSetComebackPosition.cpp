// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetComebackPosition.h"

namespace uking::action {

bool SetComebackPosition::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a484u, 0x1048a488u, 0x10099ed8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x10099ec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10099eb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10099ea8u>>(type);
}

void SetComebackPosition::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}
void SetComebackPosition::calc_() { botw::abi::tail_call<void>(0x0327eed4u, this); }

void SetComebackPosition::loadParams_() { getMapUnitParam(&mAngleY_m, "AngleY"); }

BOTW_EXPORT(0x0239f638, &SetComebackPosition::loadParams_);
BOTW_EXPORT(0x0239f62c, &SetComebackPosition::enter_);
BOTW_EXPORT(0x0239f630, &SetComebackPosition::calc_);
BOTW_EXPORT(0x0239f948, &SetComebackPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
