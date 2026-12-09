// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKeepPosInWater.h"

namespace uking::action {

bool KeepPosInWater::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489800u, 0x104897fcu, 0x10074ba4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x10074b94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10074b84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10074b74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10074b64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10074b54u>>(type);
}

bool KeepPosInWater::init_(sead::Heap* heap) { return true; }

void KeepPosInWater::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

void KeepPosInWater::loadParams_() {
    botw::abi::call<void>(0x024468d0u, this); // base::loadParams_
    getStaticParam(&mForceTurnLimitSpeedStream_s, "ForceTurnLimitSpeedStream");
    getStaticParam(&mChaceFrontRate_s, "ChaceFrontRate");
    getStaticParam(&mChaceAngSpeedMax_s, "ChaceAngSpeedMax");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

BOTW_EXPORT(0x022c2b58, &KeepPosInWater::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022c2488, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c24dc, &KeepPosInWater::init_);
BOTW_EXPORT(0x022c29a4, &KeepPosInWater::leave_);
BOTW_EXPORT(0x022c29a8, &KeepPosInWater::loadParams_);

} // namespace uking::action
