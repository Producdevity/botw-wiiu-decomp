// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMultiVacuumRotScaleTimeByDist.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool MultiVacuumRotScaleTimeByDist::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b98u, 0x10489b9cu, 0x1007ef10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489b8cu, 0x10489b88u, 0x1007ef00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489b84u, 0x10489b80u, 0x1007eef0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007eee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007eed0u>>(type);
}

bool MultiVacuumRotScaleTimeByDist::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02303d54u, this, heap);
}

void MultiVacuumRotScaleTimeByDist::leave_() { botw::abi::tail_call<void>(0x023041ccu, this); }

void MultiVacuumRotScaleTimeByDist::loadParams_() {
    botw::abi::call<void>(0x023041d0u, this); // base::loadParams_
    getStaticParam(&mMaxTimeDist_s, "MaxTimeDist");
}

void MultiVacuumRotScaleTimeByDist::calc_() { botw::abi::tail_call<void>(0x02303da0u, this); }

BOTW_EXPORT(0x023048f8, &MultiVacuumRotScaleTimeByDist::calc_);
BOTW_EXPORT(0x02304a2c, &MultiVacuumRotScaleTimeByDist::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023047f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02303d00u>);
BOTW_EXPORT(0x0230484c, &MultiVacuumRotScaleTimeByDist::init_);
BOTW_EXPORT(0x023048fc, &MultiVacuumRotScaleTimeByDist::leave_);
BOTW_EXPORT(0x02304900, &MultiVacuumRotScaleTimeByDist::loadParams_);

BOTW_EXPORT(
    0x0230478c,
    &constructActionWithPad<MultiVacuumRotScaleTimeByDist, 0x1007ef3cu, 0x02303c58u, 0x140u>);

} // namespace uking::action
