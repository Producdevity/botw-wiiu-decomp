// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerBackJump.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerBackJump::loadParams_() {
    getStaticParam(&mBJSpeedF_s, "BJSpeedF");
    getStaticParam(&mBJHeight_s, "BJHeight");
    getStaticParam(&mNoDamageTime_s, "NoDamageTime");
    getStaticParam(&mJustAvoidTime_s, "JustAvoidTime");
    getStaticParam(&mForceSlowTime_s, "ForceSlowTime");
    getStaticParam(&mMySlowStartFrame_s, "MySlowStartFrame");
    getDynamicParam(&mEnableSwordInput_d, "EnableSwordInput");
}

bool PlayerBackJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe54u, 0x10490ec8u, 0x101c8878u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c8868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c8838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c8828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c8818u>>(type);
}

bool PlayerBackJump::isChangeable() const { return true; }

bool PlayerBackJump::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return ((0u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x02c62258u, this);
    if (res_2 == 0) {
        return ((0u & 0xffu)) != 0;
    }
    return ((1u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02c623bc, &PlayerBackJump::isFinished);
BOTW_EXPORT(0x02c631d0, &PlayerBackJump::loadParams_);

BOTW_EXPORT(0x02c63880, &PlayerBackJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c639c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c63a14, &PlayerBackJump::isChangeable);

} // namespace uking::action
