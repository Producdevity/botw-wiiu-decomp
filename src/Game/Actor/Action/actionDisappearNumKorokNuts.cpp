// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDisappearNumKorokNuts.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DisappearNumKorokNuts::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487f18u, 0x10487f1cu, 0x10032ab4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10032aa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10032a94u>>(type);
}

bool DisappearNumKorokNuts::oneShot_() { return botw::abi::tail_call<bool>(0x03074970u, this); }

BOTW_EXPORT(0x02163080, &DisappearNumKorokNuts::oneShot_);
BOTW_EXPORT(0x02162fc8, &constructAction<DisappearNumKorokNuts, 0x10032ad8u>);
BOTW_EXPORT(0x0216302c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02163348, &DisappearNumKorokNuts::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
