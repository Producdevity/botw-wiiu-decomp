// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainElectricCannonBeamHerald.h"

namespace uking::action {

bool RemainElectricCannonBeamHerald::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a220u, 0x1048a224u, 0x100927b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100927a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10092794u>>(type);
}

bool RemainElectricCannonBeamHerald::init_(sead::Heap* heap) { return true; }

void RemainElectricCannonBeamHerald::loadParams_() {
    getStaticParam(&mHeraldTime_s, "HeraldTime");
    getDynamicParam(&mWillBeProtected_d, "WillBeProtected");
}

BOTW_EXPORT(0x02375848, &RemainElectricCannonBeamHerald::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023744d8, &RemainElectricCannonBeamHerald::init_);
BOTW_EXPORT(0x02374e44, &RemainElectricCannonBeamHerald::loadParams_);

} // namespace uking::action
