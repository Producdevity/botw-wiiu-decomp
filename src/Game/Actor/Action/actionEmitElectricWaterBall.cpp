// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEmitElectricWaterBall.h"

namespace uking::action {

void EmitElectricWaterBall::loadParams_() { getStaticParam(&mActorName_s, "ActorName"); }

bool EmitElectricWaterBall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488148u, 0x1048814cu, 0x100386a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10038680u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10038670u>>(type);
}

BOTW_EXPORT(0x02182c3c, &EmitElectricWaterBall::loadParams_);
BOTW_EXPORT(0x02182d70, &EmitElectricWaterBall::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
