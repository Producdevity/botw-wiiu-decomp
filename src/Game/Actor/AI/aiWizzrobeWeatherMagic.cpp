#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiWizzrobeWeatherMagic.h"

namespace uking::ai {

void WizzrobeWeatherMagic::leave_() {
    auto* mgr = rawPtr(botw::global_at<gptr<u8>, 0x1046378cu>());
    auto* sub = mgr + 0x5c0;
    if (sub && botw::abi::call<bool>(0x02a27aa8u, sub, rawPtr(mActor)))
        return;
    if (auto* handle = rawPtr(mWeatherHandle))
        handle->mState = 2u;
}

bool WizzrobeWeatherMagic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e320u, 0x1048e324u, 0x10174a70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10174a50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10174a40u>>(type);
}

void WizzrobeWeatherMagic::loadParams_() {
    getStaticParam(&mRiseLength_s, "RiseLength");
    getStaticParam(&mTimer_s, "Timer");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mWizzrobeMagicWeatherUnit_a, "WizzrobeMagicWeatherUnit");
}

BOTW_EXPORT(0x02988e74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0298a108, &WizzrobeWeatherMagic::leave_);
BOTW_EXPORT(0x0298a164, &WizzrobeWeatherMagic::loadParams_);
BOTW_EXPORT(0x0298a844, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0298a880, &aiPostLeave);
BOTW_EXPORT(0x0298a88c, &WizzrobeWeatherMagic::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
