// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoBeastGanonGrudgeDrop.h"

namespace uking::action {

void DemoBeastGanonGrudgeDrop::loadParams_() {
    getStaticParam(&mGrudeRainObject_s, "GrudeRainObject");
    getDynamicParam(&mTimer_d, "Timer");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mFallPoint1_d, "FallPoint1");
}

bool DemoBeastGanonGrudgeDrop::init_(sead::Heap* heap) { return true; }

void DemoBeastGanonGrudgeDrop::leave_() {}

bool DemoBeastGanonGrudgeDrop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487df8u, 0x10487dfcu, 0x1002f840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f820u>>(type);
}

BOTW_EXPORT(0x02154204, &DemoBeastGanonGrudgeDrop::loadParams_);

BOTW_EXPORT(0x02153dec, &DemoBeastGanonGrudgeDrop::init_);
BOTW_EXPORT(0x02154200, &DemoBeastGanonGrudgeDrop::leave_);
BOTW_EXPORT(0x02154c00, &DemoBeastGanonGrudgeDrop::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
