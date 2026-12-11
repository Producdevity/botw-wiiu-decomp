// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinBossBattle.h"
#include "Game/Actor/AI/aiGuest.h"
#include <cmath>

namespace uking::ai {

namespace {

struct AssassinActorPosView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
};
BOTW_CHECK_OFFSET(AssassinActorPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(AssassinActorPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(AssassinActorPosView, mPosZ, 0x224);

struct AssassinVec3 {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
};
BOTW_CHECK_SIZE(AssassinVec3, 0x0c);

} // namespace

bool AssassinBossBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b40cu, 0x1048b408u, 0x100cd718u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cd708u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cd6f8u>>(type);
}

bool AssassinBossBattle::init_(sead::Heap* heap) { return true; }

void AssassinBossBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<AssassinActorPosView*>(rawPtr(mActor));
    if (botw::abi::call<s32>(0x030e9a80u, this, 0) == 0)
        botw::abi::call<void>(0x024eaa98u, this);

    botw::GuestLocal<AssassinVec3> anchorPos;
    botw::abi::call<void>(0x024eac20u, this, anchorPos.ptr());

    const f32 ax = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosX)));
    const f32 az = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosZ)));
    const f32 dx = static_cast<f32>(anchorPos->x) - ax;
    const f32 dz = static_cast<f32>(anchorPos->z) - az;
    const f32 distSq = dx * dx + dz * dz;
    const f32 dist = (distSq > 0.0f) ? std::sqrt(distSq) : 0.0f;

    if (dist > static_cast<f32>(*mHomeDist_s))
        botw::abi::call<void>(0x024eac90u, this, anchorPos.ptr());
    else
        botw::abi::call<void>(0x024ead44u, this);
}

void AssassinBossBattle::leave_() {}

bool AssassinBossBattle::handleMessage_(const ksys::Message& message) { return false; }

void AssassinBossBattle::loadParams_() {
    getStaticParam(&mRetFrmDmgAtkTimer_s, "RetFrmDmgAtkTimer");
    getStaticParam(&mIntervalIntensity_s, "IntervalIntensity");
    getStaticParam(&mHomeDist_s, "HomeDist");
    getStaticParam(&mBattleDist_s, "BattleDist");
    getStaticParam(&mDyingLifeRatio_s, "DyingLifeRatio");
    getStaticParam(&mBattleDistSecond_s, "BattleDistSecond");
    getStaticParam(&mAnchorName_s, "AnchorName");
    getStaticParam(&mReturnHeight_s, "ReturnHeight");
}

BOTW_EXPORT(0x024ebd20, &AssassinBossBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024eaa3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024eaa90, &AssassinBossBattle::init_);
BOTW_EXPORT(0x024eadf4, &AssassinBossBattle::enter_);
BOTW_EXPORT(0x024eb64c, &AssassinBossBattle::leave_);
BOTW_EXPORT(0x024eb784, &AssassinBossBattle::handleMessage_);
BOTW_EXPORT(0x024eb650, &AssassinBossBattle::loadParams_);

} // namespace uking::ai
