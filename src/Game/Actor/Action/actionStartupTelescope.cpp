// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStartupTelescope.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool StartupTelescope::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a970u, 0x1048a974u, 0x100a94e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a94d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a94c4u>>(type);
}

void StartupTelescope::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x10463798u);
    if (gval_1 == nullptr) {
        return;
    }
    botw::abi::tail_call<void>(0x02a2cbb0u, gval_1);
}

void StartupTelescope::calc_() {
    detail::setFinished(this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x023f9b3c, &StartupTelescope::enter_);
BOTW_EXPORT(0x023f9b5c, &StartupTelescope::calc_);
BOTW_EXPORT(0x023f9a84, &constructAction<StartupTelescope, 0x100a94fcu>);
BOTW_EXPORT(0x023f9ae8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f9c78, &StartupTelescope::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
