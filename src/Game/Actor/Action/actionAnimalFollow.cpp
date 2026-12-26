// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalFollow.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnimalFollow::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487480u, 0x10487484u, 0x10017508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487478u, 0x1048747cu, 0x100174f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100174e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100174d8u>>(type);
}

bool AnimalFollow::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02281eacu, this, heap);
}
void AnimalFollow::calc_() { botw::abi::tail_call<void>(0x022820f4u, this); }
void AnimalFollow::leave_() { botw::abi::tail_call<void>(0x022831f8u, this); }

void AnimalFollow::loadParams_() {
    botw::abi::call<void>(0x022832e8u, this);
    getStaticParam(&mDistanceKept_s, "DistanceKept");
}

void AnimalFollow::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x424, params);
    if (res_1 != 0) {
        botw::abi::call<void>(0x032fdfbcu, (res_1 + 8u), 0u);
        botw::abi::call<void>(0x02281eb4u, this, params);
        return;
    }
    detail::setFailed(this);
}

BOTW_EXPORT(0x020c3d68, &AnimalFollow::enter_);
BOTW_EXPORT(0x020c3df8, &AnimalFollow::loadParams_);
BOTW_EXPORT(0x020c3d64, &AnimalFollow::init_);
BOTW_EXPORT(0x020c3df0, &AnimalFollow::calc_);
BOTW_EXPORT(0x020c3df4, &AnimalFollow::leave_);
BOTW_EXPORT(0x020c3d10, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02281e58u>);
BOTW_EXPORT(0x020c3f78, &AnimalFollow::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c3ca4, &constructActionWithPad<AnimalFollow, 0x10017530u, 0x02281d44u, 0x58u>);

} // namespace uking::action
