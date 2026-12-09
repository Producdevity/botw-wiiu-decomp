// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWolfLinkAmiiboWarp.h"

namespace uking::action {

void WolfLinkAmiiboWarp::loadParams_() { getDynamicParam(&mTargetPos_d, "TargetPos"); }

bool WolfLinkAmiiboWarp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b058u, 0x1048b05cu, 0x100be3a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be354u>>(type);
}

BOTW_EXPORT(0x0246daec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0246dc10, &WolfLinkAmiiboWarp::loadParams_);
BOTW_EXPORT(0x0246e2a0, &WolfLinkAmiiboWarp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
