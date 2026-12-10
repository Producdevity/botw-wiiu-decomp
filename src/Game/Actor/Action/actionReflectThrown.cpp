// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReflectThrown.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ReflectThrown::loadParams_() {
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mFinishWaterDepth_s, "FinishWaterDepth");
    getDynamicParam(&mPower_d, "Power");
    getDynamicParam(&mTargetDir_d, "TargetDir");
    getAITreeVariable(&mIsReflectThrownBullet_a, "IsReflectThrownBullet");
}

bool ReflectThrown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487374u, 0x10487378u, 0x10091cf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10091ce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10091cd8u>>(type);
}

void ReflectThrown::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 == 0) {
        detail::writeField<u8>(this, 0x25, static_cast<u8>(0u));
        return;
    }
    botw::abi::call<void>(0x023703ccu, this);
    detail::setFinished(this);
    detail::writeField<u8>(this, 0x25, static_cast<u8>(0u));
}

void ReflectThrown::leave_() {
    botw::abi::call<void>(0x023703ccu, this);
    if (detail::ptrOf(mIsReflectThrownBullet_a) == nullptr) {
        return;
    }
    detail::writeField<u8>(detail::ptrOf(mIsReflectThrownBullet_a), 0x0, static_cast<u8>(0u));
}

BOTW_EXPORT(0x02370420, &ReflectThrown::calc_);
BOTW_EXPORT(0x02370478, &ReflectThrown::leave_);
BOTW_EXPORT(0x0236fffc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023704b8, &ReflectThrown::loadParams_);
BOTW_EXPORT(0x02370c10, &ReflectThrown::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
