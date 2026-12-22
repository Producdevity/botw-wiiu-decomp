// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsWaterBattleRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool RemainsWaterBattleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d76cu, 0x1048d768u, 0x10148f1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10148f0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10148efcu>>(type);
}

bool RemainsWaterBattleRoot::init_(sead::Heap* heap) { return true; }

void RemainsWaterBattleRoot::loadParams_() {
    getStaticParam(&mCallClearDemoTimer_s, "CallClearDemoTimer");
    getStaticParam(&mAfterDamageTimer_s, "AfterDamageTimer");
    getStaticParam(&mAfterPaooonTimer_s, "AfterPaooonTimer");
    getStaticParam(&mAfterHellTimer_s, "AfterHellTimer");
    getStaticParam(&mFirstBulletTimer_s, "FirstBulletTimer");
    getAITreeVariable(&mRemainsWaterBattleInfo_a, "RemainsWaterBattleInfo");
}

bool RemainsWaterBattleRoot::handleMessage_(const ksys::Message& message) {
    if (msgType(message) != 0x08000069u)
        return false;
    fieldAt<u8>(this, 0x71u) = 1u;
    if (auto* sub = botw::abi::call<u8*>(0x028638fcu, this)) {
        fieldAt<u8>(sub, 0x18u) = 1u;
        fieldAt<be<s32>>(sub, 0x1cu) = static_cast<s32>(fieldAt<be<s32>>(sub, 0x1cu)) + 1;
    }
    const f32 after_damage = static_cast<f32>(*rawPtr(mAfterDamageTimer_s));
    const f32 zero = static_cast<f32>(botw::global_at<be<f32>, 0x10148f78u>());
    fieldAt<be<f32>>(this, 0x64u) = zero;
    fieldAt<be<f32>>(this, 0x60u) = after_damage;
    fieldAt<u8>(this, 0x6du) = 0u;
    fieldAt<be<f32>>(this, 0x5cu) = after_damage;
    if (auto* global_obj = rawPtr(botw::global_at<gptr<u8>, 0x10463780u>())) {
        fieldAt<u8>(global_obj, 0xceu) = 1u;
    }
    return true;
}

BOTW_EXPORT(0x02864c30, &RemainsWaterBattleRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028638f4, &RemainsWaterBattleRoot::init_);
BOTW_EXPORT(0x02864688, &RemainsWaterBattleRoot::loadParams_);
BOTW_EXPORT(0x0286477c, &RemainsWaterBattleRoot::handleMessage_);

} // namespace uking::ai
