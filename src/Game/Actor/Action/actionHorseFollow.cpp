// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseFollow.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseFollow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489430u, 0x10489434u, 0x1006c0b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487478u, 0x1048747cu, 0x1006c0a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006c098u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006c088u>>(type);
}

bool HorseFollow::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02281eacu, this, heap);
}
void HorseFollow::calc_() { botw::abi::tail_call<void>(0x022820f4u, this); }

void HorseFollow::loadParams_() {
    botw::abi::call<void>(0x022832e8u, this);
    getDynamicParam(&mDistanceKept_d, "DistanceKept");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

BOTW_EXPORT(0x022814ac, &HorseFollow::loadParams_);
BOTW_EXPORT(0x022813ec, &HorseFollow::init_);
BOTW_EXPORT(0x0228144c, &HorseFollow::calc_);
BOTW_EXPORT(0x02281398, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02281e58u>);
BOTW_EXPORT(0x02281c34, &HorseFollow::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02281328, &constructActionWithPad<HorseFollow, 0x1006c0ecu, 0x02281d44u, 0x58u>);

} // namespace uking::action
