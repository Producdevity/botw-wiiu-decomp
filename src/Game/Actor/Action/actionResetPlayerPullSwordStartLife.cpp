// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionResetPlayerPullSwordStartLife.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ResetPlayerPullSwordStartLife::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a320u, 0x1048a324u, 0x10095a3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095a2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10095a1cu>>(type);
}

bool ResetPlayerPullSwordStartLife::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x10463f38u);
    if (gval_1 == nullptr) {
        return true;
    }
    botw::abi::call<void>(0x02d49bbcu, gval_1);
    return true;
}

BOTW_EXPORT(0x02388300, &ResetPlayerPullSwordStartLife::oneShot_);
BOTW_EXPORT(0x02388248, &constructAction<ResetPlayerPullSwordStartLife, 0x10095a60u>);
BOTW_EXPORT(0x023882ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0238860c, &ResetPlayerPullSwordStartLife::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
