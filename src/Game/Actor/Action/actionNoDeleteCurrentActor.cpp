// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNoDeleteCurrentActor.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NoDeleteCurrentActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c48u, 0x10489c4cu, 0x1008105cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008104cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008103cu>>(type);
}

bool NoDeleteCurrentActor::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x1046d3acu);
    if (gval_1 == nullptr) {
        return true;
    }
    botw::abi::call<void>(0x031cb4e8u, gval_1, 0x1u);
    return true;
}

BOTW_EXPORT(0x0230a648, &NoDeleteCurrentActor::oneShot_);
BOTW_EXPORT(0x0230a590, &constructAction<NoDeleteCurrentActor, 0x10081260u>);
BOTW_EXPORT(0x0230a5f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230ae48, &NoDeleteCurrentActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
