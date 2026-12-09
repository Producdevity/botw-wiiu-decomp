// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeastASPlayFromActiveWp.h"

namespace uking::action {

bool GanonBeastASPlayFromActiveWp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f64u, 0x10488f68u, 0x1005f014u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048888cu, 0x10488890u, 0x1005f004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005eff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005efe4u>>(type);
}

BOTW_EXPORT(0x0223d0d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021eadecu>);
BOTW_EXPORT(0x0223d414, &GanonBeastASPlayFromActiveWp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
