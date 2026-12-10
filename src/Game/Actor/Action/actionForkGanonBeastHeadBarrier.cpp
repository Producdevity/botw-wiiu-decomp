// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastHeadBarrier.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkGanonBeastHeadBarrier::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b14u, 0x10488b10u, 0x10053484u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10053434u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10053424u>>(type);
}

bool ForkGanonBeastHeadBarrier::init_(sead::Heap* heap) { return true; }

void ForkGanonBeastHeadBarrier::leave_() {}

void ForkGanonBeastHeadBarrier::loadParams_() {
    getStaticParam(&mBarrierRad_s, "BarrierRad");
    getStaticParam(&mBarrierFront_s, "BarrierFront");
    getStaticParam(&mBarrierBack_s, "BarrierBack");
    getStaticParam(&mBarrierHeight_s, "BarrierHeight");
    getStaticParam(&mBarrierHeightMax_s, "BarrierHeightMax");
}

void ForkGanonBeastHeadBarrier::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x022088b8, &ForkGanonBeastHeadBarrier::enter_);
BOTW_EXPORT(0x022090c8, &ForkGanonBeastHeadBarrier::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022088b0, &ForkGanonBeastHeadBarrier::init_);
BOTW_EXPORT(0x02208ce4, &ForkGanonBeastHeadBarrier::leave_);
BOTW_EXPORT(0x02208ce8, &ForkGanonBeastHeadBarrier::loadParams_);

} // namespace uking::action
