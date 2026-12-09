// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRemainsWaterBulletController.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool RemainsWaterBulletController::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d774u, 0x1048d770u, 0x1014923cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101491c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101491b4u>>(type);
}

void RemainsWaterBulletController::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    fieldAt<be<s32>>(this, 0x1DC) = 0;
    fieldAt<be<f32>>(this, 0x21C) = 0.0f;
    fieldAt<be<f32>>(this, 0x218) = 0.0f;
    fieldAt<be<f32>>(this, 0x220) = -1.0f;
    fieldAt<be<s32>>(this, 0x1A8) = 0;

    const auto& width = *mInsideAreaWidth_s;
    const auto& center = *mInsideAreaCenter_s;
    const f32 hx = static_cast<f32>(width.x) * 0.5f;
    const f32 hy = static_cast<f32>(width.y) * 0.5f;
    const f32 hz = static_cast<f32>(width.z) * 0.5f;
    fieldAt<be<f32>>(this, 0x1F8) = static_cast<f32>(center.x) - hx;
    fieldAt<be<f32>>(this, 0x1FC) = static_cast<f32>(center.y) - hy;
    fieldAt<be<f32>>(this, 0x200) = static_cast<f32>(center.z) - hz;
    fieldAt<be<f32>>(this, 0x204) = static_cast<f32>(center.x) + hx;
    fieldAt<be<f32>>(this, 0x208) = static_cast<f32>(center.y) + hy;
    fieldAt<be<f32>>(this, 0x20C) = static_cast<f32>(center.z) + hz;

    botw::abi::call<void>(0x028657a0u, this);
    if (botw::abi::call<bool>(0x02e1aeecu, 0))
        botw::abi::call<void>(0x02865a98u, this);
    else
        botw::abi::call<void>(0x02865afcu, this);
}

void RemainsWaterBulletController::leave_() {
    botw::abi::call<void>(0x028650bcu, this, -1);
    botw::abi::call<void>(0x02865c54u, this, -1);
    fieldAt<be<s32>>(this, 0x1A8) = 0;
    fieldAt<be<s32>>(this, 0x1DC) = 0;
}

void RemainsWaterBulletController::loadParams_() {
    getStaticParam(&mInsideAreaRadius_s, "InsideAreaRadius");
    getStaticParam(&mFirstBulletTimer_s, "FirstBulletTimer");
    getStaticParam(&mSecondBulletTimer_s, "SecondBulletTimer");
    getStaticParam(&mNextBulletTimerSuccess_s, "NextBulletTimerSuccess");
    getStaticParam(&mNextBulletTimerFail_s, "NextBulletTimerFail");
    getStaticParam(&mChaseBulletNum_s, "ChaseBulletNum");
    getStaticParam(&mExplodeBulletNum_s, "ExplodeBulletNum");
    getStaticParam(&mChaseBulletActorName_s, "ChaseBulletActorName");
    getStaticParam(&mExplodeBulletActorName_s, "ExplodeBulletActorName");
    getStaticParam(&mInsideAreaCenter_s, "InsideAreaCenter");
    getStaticParam(&mInsideAreaWidth_s, "InsideAreaWidth");
    getAITreeVariable(&mRemainsWaterBattleInfo_a, "RemainsWaterBattleInfo");
}

BOTW_EXPORT(0x02865b60, &RemainsWaterBulletController::enter_);
BOTW_EXPORT(0x02867a8c, &RemainsWaterBulletController::leave_);
BOTW_EXPORT(0x02867ad4, &RemainsWaterBulletController::loadParams_);
BOTW_EXPORT(0x028684ac, &RemainsWaterBulletController::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
