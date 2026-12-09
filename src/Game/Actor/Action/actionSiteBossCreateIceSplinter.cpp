// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossCreateIceSplinter.h"

namespace uking::action {

void SiteBossCreateIceSplinter::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIgnitionNum_d, "IgnitionNum");
}

bool SiteBossCreateIceSplinter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6e4u, 0x1048a6e8u, 0x100a0ec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0eb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0ea8u>>(type);
}

BOTW_EXPORT(0x023c1a68, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c20f4, &SiteBossCreateIceSplinter::loadParams_);
BOTW_EXPORT(0x023c2708, &SiteBossCreateIceSplinter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
