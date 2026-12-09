// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEndByDistance.h"

namespace uking::action {

bool ForkEndByDistance::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a98u, 0x10488a94u, 0x100520ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x100520bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100520acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005209cu>>(type);
}

bool ForkEndByDistance::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}

void ForkEndByDistance::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0221d9f4u, this, params);
}

void ForkEndByDistance::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkEndByDistance::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mEndMode_s, "EndMode");
    getStaticParam(&mEndDist_s, "EndDist");
    getStaticParam(&mIsOnlyXZ_s, "IsOnlyXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x02203438, &ForkEndByDistance::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02202dd4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x02202e28, &ForkEndByDistance::init_);
BOTW_EXPORT(0x02202e2c, &ForkEndByDistance::enter_);
BOTW_EXPORT(0x02202f80, &ForkEndByDistance::leave_);
BOTW_EXPORT(0x02202f84, &ForkEndByDistance::loadParams_);

} // namespace uking::action
