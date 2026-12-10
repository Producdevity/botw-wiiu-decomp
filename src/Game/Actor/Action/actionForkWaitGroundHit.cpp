// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkWaitGroundHit.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ForkWaitGroundHit::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
}

bool ForkWaitGroundHit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e74u, 0x10488e78u, 0x1005b720u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005b710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005b700u>>(type);
}

void ForkWaitGroundHit::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsChangeable_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x02228270, &ForkWaitGroundHit::enter_);
BOTW_EXPORT(0x022281a4, &constructAction<ForkWaitGroundHit, 0x1005b75cu>);
BOTW_EXPORT(0x02228214, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02228298, &ForkWaitGroundHit::loadParams_);
BOTW_EXPORT(0x02228508, &ForkWaitGroundHit::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
