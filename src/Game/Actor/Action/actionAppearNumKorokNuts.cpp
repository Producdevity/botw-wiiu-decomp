// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearNumKorokNuts.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AppearNumKorokNuts::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875ecu, 0x104875f0u, 0x1001af50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001af40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001af30u>>(type);
}

bool AppearNumKorokNuts::oneShot_() { return botw::abi::tail_call<bool>(0x0307470cu, nullptr); }

BOTW_EXPORT(0x020d9fe8, &AppearNumKorokNuts::oneShot_);
BOTW_EXPORT(0x020d9f30, &constructAction<AppearNumKorokNuts, 0x1001af74u>);
BOTW_EXPORT(0x020d9f94, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020da2b4, &AppearNumKorokNuts::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
