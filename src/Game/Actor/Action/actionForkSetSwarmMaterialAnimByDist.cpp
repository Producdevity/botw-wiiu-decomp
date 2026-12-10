// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSetSwarmMaterialAnimByDist.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkSetSwarmMaterialAnimByDist::loadParams_() {
    getStaticParam(&mApplyMaterialAnimNumPerFrame_s, "ApplyMaterialAnimNumPerFrame");
    getStaticParam(&mSetState_s, "SetState");
    getStaticParam(&mApplyMaterialAnimDist_s, "ApplyMaterialAnimDist");
    getStaticParam(&mMaterialAnimFrame_s, "MaterialAnimFrame");
    getStaticParam(&mMaterialAnimName_s, "MaterialAnimName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool ForkSetSwarmMaterialAnimByDist::init_(sead::Heap* heap) { return true; }

void ForkSetSwarmMaterialAnimByDist::leave_() {}

bool ForkSetSwarmMaterialAnimByDist::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488dbcu, 0x10488dc0u, 0x10059458u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10059448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10059438u>>(type);
}

void ForkSetSwarmMaterialAnimByDist::calc_() { botw::abi::tail_call<void>(0x0221f02cu, this); }

void ForkSetSwarmMaterialAnimByDist::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x0221f01c, &ForkSetSwarmMaterialAnimByDist::enter_);
BOTW_EXPORT(0x0221f1fc, &ForkSetSwarmMaterialAnimByDist::calc_);
BOTW_EXPORT(0x0221f204, &ForkSetSwarmMaterialAnimByDist::loadParams_);

BOTW_EXPORT(0x0221efc0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221f014, &ForkSetSwarmMaterialAnimByDist::init_);
BOTW_EXPORT(0x0221f200, &ForkSetSwarmMaterialAnimByDist::leave_);
BOTW_EXPORT(0x0221f8a4, &ForkSetSwarmMaterialAnimByDist::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
