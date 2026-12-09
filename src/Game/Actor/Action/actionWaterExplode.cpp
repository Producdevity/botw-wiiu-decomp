// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterExplode.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WaterExplode::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mSpeed_s, "Speed");
}

bool WaterExplode::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af44u, 0x1048af40u, 0x100bacbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bacacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bac9cu>>(type);
}

BOTW_EXPORT(0x0245c3fc, &constructAction<WaterExplode, 0x100bad0cu>);
BOTW_EXPORT(0x0245c46c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0245c6f8, &WaterExplode::loadParams_);
BOTW_EXPORT(0x0245c84c, &WaterExplode::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
