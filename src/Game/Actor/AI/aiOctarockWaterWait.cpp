// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiOctarockWaterWait.h"

namespace uking::ai {

bool OctarockWaterWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf54u, 0x1048cf58u, 0x10134e78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10134e58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10134e48u>>(type);
}

bool OctarockWaterWait::init_(sead::Heap* heap) { return true; }

void OctarockWaterWait::leave_() {
    using UnitType = sead::RuntimeTypeInfo::TypeNode<0x10488cc8u, 0x10488cccu, 0x10134e68u>;
    auto* unit = rawPtr(*reinterpret_cast<gptr<void>*>(rawPtr(mOctarockFormChangeUnit_a)));
    if (auto* form_unit = dynamicCast<UnitType>(unit, 0x0u))
        botw::abi::call<void>(0x02b442fcu, form_unit);
    virtualCall<void>(rawPtr(mActor), 0xe8u, 92u, 0u, 0.0f);
}

void OctarockWaterWait::loadParams_() {
    getStaticParam(&mNoRiseTime_s, "NoRiseTime");
    getStaticParam(&mRiseDelayTimeMin_s, "RiseDelayTimeMin");
    getStaticParam(&mRiseDelayTimeMax_s, "RiseDelayTimeMax");
    getStaticParam(&mFinishFloatDelayTimeMin_s, "FinishFloatDelayTimeMin");
    getStaticParam(&mFinishFloatDelayTimeMax_s, "FinishFloatDelayTimeMax");
    getStaticParam(&mMinHeightFromWater_s, "MinHeightFromWater");
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

BOTW_EXPORT(0x027e0880, &OctarockWaterWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ded5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027dedb0, &OctarockWaterWait::init_);
BOTW_EXPORT(0x027e0320, &OctarockWaterWait::leave_);
BOTW_EXPORT(0x027e03d8, &OctarockWaterWait::loadParams_);

} // namespace uking::ai
